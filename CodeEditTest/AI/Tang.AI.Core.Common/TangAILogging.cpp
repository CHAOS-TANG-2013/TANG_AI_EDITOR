/*@file
*************************************************************************
模块:  AI
文件:  TangAILogging.cpp
功能:  Tang.AI 分级日志、异步文件写入与日志上下文关联实现
作者:  tangweichao, 2026.12.17
************************************************************************/

#include "TangAILogging.h"
#include "TangAIEncoding.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <ctime>
#include <deque>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <thread>
#include <vector>
#include <windows.h>

namespace Tang { namespace AI { namespace Common {

namespace {

struct LogContextFrame
{
	Contracts::String sessionId;
	Contracts::String turnId;
};

thread_local std::vector<LogContextFrame> g_logScopes;

std::mutex g_logPathMutex;
Contracts::String g_currentLogFilePath;

const wchar_t* LevelName(LogLevel level)
{
	switch (level)
	{
	case LogLevel::Debug: return L"Debug";
	case LogLevel::Info: return L"Info";
	case LogLevel::Warning: return L"Warning";
	case LogLevel::Error: return L"Error";
	default: return L"Fatal";
	}
}

Contracts::String ShortCategoryName(const Contracts::String& categoryName)
{
	Contracts::String name = categoryName;
	const size_t tick = name.find(L'`');
	if (tick != Contracts::String::npos)
	{
		name = name.substr(0, tick);
	}
	const size_t dot = name.find_last_of(L'.');
	return dot == Contracts::String::npos ? name : name.substr(dot + 1);
}

Contracts::String FormatLocalTime(const std::chrono::system_clock::time_point& now, int* outMillis = nullptr,
	std::time_t* outTime = nullptr)
{
	const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count();
	const std::time_t seconds = static_cast<std::time_t>(ms / 1000);
	int millis = static_cast<int>(ms % 1000);
	if (millis < 0)
	{
		millis += 1000;
	}
	if (outMillis) *outMillis = millis;
	if (outTime) *outTime = seconds;

	tm local = {};
	localtime_s(&local, &seconds);
	wchar_t buffer[64] = { 0 };
	swprintf_s(buffer, L"%04d-%02d-%02d %02d:%02d:%02d.%03d",
		local.tm_year + 1900, local.tm_mon + 1, local.tm_mday,
		local.tm_hour, local.tm_min, local.tm_sec, millis);
	return Contracts::String(buffer);
}

struct LogEntry
{
	std::time_t time = 0;
	Contracts::String text;
};

class LogFileWriter
{
public:
	explicit LogFileWriter(const AppLogOptions& options)
		: m_options(options)
	{
		if (m_options.directory.empty())
		{
			throw std::invalid_argument("Log directory must not be empty.");
		}
		m_maxFileBytes = static_cast<std::uint64_t>((std::max)(1, m_options.maxFileSizeMB)) * 1024ULL * 1024ULL;
		std::error_code ec;
		std::filesystem::create_directories(std::filesystem::path(m_options.directory), ec);
		m_writerThread = std::thread(&LogFileWriter::ThreadMain, this);
	}

	~LogFileWriter()
	{
		Stop();
	}

	void Enqueue(const LogEntry& entry)
	{
		std::lock_guard<std::mutex> lock(m_mutex);
		if (m_stopping)
		{
			return;
		}
		if (static_cast<int>(m_queue.size()) >= m_options.queueCapacity)
		{
			++m_dropped;
			return;
		}
		m_queue.push_back(entry);
		m_condition.notify_one();
	}

	Contracts::String CurrentPath() const
	{
		std::lock_guard<std::mutex> lock(m_pathMutex);
		return m_currentPath;
	}

	void Stop()
	{
		bool expected = false;
		if (!m_stopping.compare_exchange_strong(expected, true))
		{
			return;
		}
		{
			std::lock_guard<std::mutex> lock(m_mutex);
			m_condition.notify_all();
		}
		if (m_writerThread.joinable())
		{
			m_writerThread.join();
		}
		CloseStream();
	}

private:
	void ThreadMain()
	{
		std::vector<LogEntry> batch;
		batch.reserve(256);
		while (true)
		{
			{
				std::unique_lock<std::mutex> lock(m_mutex);
				m_condition.wait(lock, [this] { return m_stopping.load() || !m_queue.empty(); });
				if (m_queue.empty() && m_stopping.load())
				{
					break;
				}
				const size_t count = (std::min)(m_queue.size(), static_cast<size_t>(256));
				for (size_t i = 0; i < count; ++i)
				{
					batch.push_back(std::move(m_queue.front()));
					m_queue.pop_front();
				}
			}
			WriteBatch(batch);
			batch.clear();
		}
		WriteBatch(batch);
		CloseStream();
	}

	void WriteBatch(std::vector<LogEntry>& batch)
	{
		try
		{
			int dropped = 0;
			{
				std::lock_guard<std::mutex> lock(m_mutex);
				dropped = m_dropped.exchange(0);
			}
			if (dropped > 0)
			{
				const auto now = std::chrono::system_clock::now();
				std::time_t time = 0;
				const Contracts::String timestamp = FormatLocalTime(now, nullptr, &time);
				LogEntry warning;
				warning.time = time;
				warning.text = timestamp + L" [Warning] [FileLogger] Log queue was full; " +
					std::to_wstring(dropped) + L" entries dropped.";
				WriteEntry(warning);
			}
			for (const auto& entry : batch)
			{
				WriteEntry(entry);
			}
			if (m_stream.is_open())
			{
				m_stream.flush();
			}
		}
		catch (...)
		{
			CloseStream();
		}
	}

	void WriteEntry(const LogEntry& entry)
	{
		const std::string utf8 = WideToUtf8(entry.text) + "\r\n";
		EnsureStream(entry.time, static_cast<std::uint64_t>(utf8.size()));
		if (m_stream.is_open())
		{
			m_stream.write(utf8.data(), static_cast<std::streamsize>(utf8.size()));
			m_currentSize += static_cast<std::uint64_t>(utf8.size());
		}
	}

	void EnsureStream(std::time_t time, std::uint64_t nextWriteBytes)
	{
		tm local = {};
		localtime_s(&local, &time);
		wchar_t dayBuffer[16] = { 0 };
		swprintf_s(dayBuffer, L"%04d%02d%02d", local.tm_year + 1900, local.tm_mon + 1, local.tm_mday);
		const Contracts::String day(dayBuffer);

		if (m_stream.is_open() && m_streamDay != day)
		{
			CloseStream();
			m_rollIndex = 0;
			CleanupOldFiles();
		}
		else if (m_stream.is_open() && m_currentSize > 0 && m_currentSize + nextWriteBytes > m_maxFileBytes)
		{
			CloseStream();
			++m_rollIndex;
		}

		if (m_stream.is_open())
		{
			return;
		}

		if (m_streamDay.empty())
		{
			CleanupOldFiles();
		}
		m_streamDay = day;

		while (true)
		{
			const Contracts::String suffix = m_rollIndex == 0 ? L"" : (L"-" + std::to_wstring(m_rollIndex));
			const Contracts::String pathText = m_options.directory + L"\\" + m_options.appName + L"-" + day +
				L"-" + std::to_wstring(static_cast<unsigned long>(::GetCurrentProcessId())) + suffix + L".log";
			const std::filesystem::path path(pathText);
			std::error_code ec;
			if (std::filesystem::exists(path, ec) && std::filesystem::is_regular_file(path, ec) &&
				std::filesystem::file_size(path, ec) >= m_maxFileBytes)
			{
				++m_rollIndex;
				continue;
			}

			m_stream.open(path, std::ios::binary | std::ios::app);
			if (!m_stream.is_open())
			{
				return;
			}
			m_currentSize = std::filesystem::exists(path, ec) ? std::filesystem::file_size(path, ec) : 0;
			{
				std::lock_guard<std::mutex> lock(m_pathMutex);
				m_currentPath = pathText;
			}
			LogContext::SetCurrentLogFilePath(pathText);
			return;
		}
	}

	void CleanupOldFiles()
	{
		if (m_options.retainedDays <= 0)
		{
			return;
		}
		try
		{
			std::error_code ec;
			const std::filesystem::path dir(m_options.directory);
			if (!std::filesystem::exists(dir, ec))
			{
				return;
			}
			const auto expire = std::filesystem::file_time_type::clock::now() -
				std::chrono::hours(24 * m_options.retainedDays);
			const Contracts::String prefix = m_options.appName + L"-";
			for (const auto& entry : std::filesystem::directory_iterator(dir, ec))
			{
				if (ec) break;
				if (!entry.is_regular_file(ec)) continue;
				const Contracts::String fileName = entry.path().filename().wstring();
				if (fileName.size() <= 4 || fileName.substr(fileName.size() - 4) != L".log") continue;
				if (!StartsWithIgnoreCase(fileName, prefix)) continue;
				const auto writeTime = entry.last_write_time(ec);
				if (!ec && writeTime < expire)
				{
					std::filesystem::remove(entry.path(), ec);
				}
			}
		}
		catch (...)
		{
		}
	}

	void CloseStream()
	{
		if (m_stream.is_open())
		{
			m_stream.flush();
			m_stream.close();
		}
		m_currentSize = 0;
	}

	AppLogOptions m_options;
	std::uint64_t m_maxFileBytes = 10ULL * 1024ULL * 1024ULL;
	std::atomic<bool> m_stopping{ false };
	std::mutex m_mutex;
	std::condition_variable m_condition;
	std::deque<LogEntry> m_queue;
	std::atomic<int> m_dropped{ 0 };
	std::thread m_writerThread;

	mutable std::mutex m_pathMutex;
	Contracts::String m_currentPath;

	std::ofstream m_stream;
	Contracts::String m_streamDay;
	int m_rollIndex = 0;
	std::uint64_t m_currentSize = 0;
};

class AppLogger : public IAppLogger
{
public:
	AppLogger(const Contracts::String& categoryName, std::shared_ptr<LogFileWriter> writer, LogLevel minLevel)
		: m_shortName(ShortCategoryName(categoryName))
		, m_writer(std::move(writer))
		, m_minLevel(minLevel)
	{
	}

	bool IsEnabled(LogLevel level) const override
	{
		return static_cast<int>(level) >= static_cast<int>(m_minLevel);
	}

	void Log(LogLevel level, const Contracts::String& message, const Contracts::String& details) override
	{
		if (!IsEnabled(level) || !m_writer)
		{
			return;
		}
		const auto now = std::chrono::system_clock::now();
		std::time_t time = 0;
		const Contracts::String timestamp = FormatLocalTime(now, nullptr, &time);
		Contracts::String text = timestamp + L" [" + LevelName(level) + L"] [" + m_shortName + L"] " +
			LogContext::CurrentPrefix() + message;
		if (!details.empty())
		{
			text += L"\n" + details;
		}
		LogEntry entry;
		entry.time = time;
		entry.text = std::move(text);
		m_writer->Enqueue(entry);
	}

	void Debug(const Contracts::String& message, const Contracts::String& details) override { Log(LogLevel::Debug, message, details); }
	void Info(const Contracts::String& message, const Contracts::String& details) override { Log(LogLevel::Info, message, details); }
	void Warn(const Contracts::String& message, const Contracts::String& details) override { Log(LogLevel::Warning, message, details); }
	void Error(const Contracts::String& message, const Contracts::String& details) override { Log(LogLevel::Error, message, details); }
	void Fatal(const Contracts::String& message, const Contracts::String& details) override { Log(LogLevel::Fatal, message, details); }

private:
	Contracts::String m_shortName;
	std::shared_ptr<LogFileWriter> m_writer;
	LogLevel m_minLevel;
};

} // namespace

LogScope::LogScope() = default;

LogScope::LogScope(size_t previousDepth)
	: m_previousDepth(previousDepth)
	, m_active(true)
{
}

LogScope::~LogScope()
{
	Restore();
}

LogScope::LogScope(LogScope&& other) noexcept
	: m_previousDepth(other.m_previousDepth)
	, m_active(other.m_active)
{
	other.m_active = false;
}

LogScope& LogScope::operator=(LogScope&& other) noexcept
{
	if (this != &other)
	{
		Restore();
		m_previousDepth = other.m_previousDepth;
		m_active = other.m_active;
		other.m_active = false;
	}
	return *this;
}

void LogScope::Restore()
{
	if (m_active)
	{
		LogContext::RestoreTo(m_previousDepth);
		m_active = false;
	}
}

LogScope LogContext::BeginScope(const Contracts::String& sessionId, const Contracts::String& turnId)
{
	const size_t previous = g_logScopes.size();
	LogContextFrame frame;
	if (!sessionId.empty())
	{
		frame.sessionId = ShortId(sessionId);
	}
	else if (!g_logScopes.empty())
	{
		frame.sessionId = g_logScopes.back().sessionId;
	}
	if (!turnId.empty())
	{
		frame.turnId = ShortId(turnId);
	}
	else if (!g_logScopes.empty())
	{
		frame.turnId = g_logScopes.back().turnId;
	}
	g_logScopes.push_back(std::move(frame));
	return LogScope(previous);
}

LogScope LogContext::SuppressTurn()
{
	const size_t previous = g_logScopes.size();
	LogContextFrame frame;
	if (!g_logScopes.empty())
	{
		frame.sessionId = g_logScopes.back().sessionId;
	}
	g_logScopes.push_back(std::move(frame));
	return LogScope(previous);
}

void LogContext::RestoreTo(size_t depth)
{
	if (depth <= g_logScopes.size())
	{
		g_logScopes.resize(depth);
	}
}

Contracts::String LogContext::CurrentLogFilePath()
{
	std::lock_guard<std::mutex> lock(g_logPathMutex);
	return g_currentLogFilePath;
}

void LogContext::SetCurrentLogFilePath(const Contracts::String& filePath)
{
	std::lock_guard<std::mutex> lock(g_logPathMutex);
	g_currentLogFilePath = filePath;
}

Contracts::String LogContext::ShortId(const Contracts::String& id)
{
	Contracts::String raw;
	raw.reserve(id.size());
	for (wchar_t ch : id)
	{
		if (ch != L'-')
		{
			raw.push_back(ch);
		}
	}
	if (raw.size() > 8)
	{
		raw.resize(8);
	}
	return ToLowerAscii(raw);
}

Contracts::String LogContext::CurrentPrefix()
{
	if (g_logScopes.empty())
	{
		return Contracts::String();
	}
	const LogContextFrame& frame = g_logScopes.back();
	if (frame.sessionId.empty() && frame.turnId.empty())
	{
		return Contracts::String();
	}
	Contracts::String prefix;
	if (!frame.sessionId.empty())
	{
		prefix += L"[sid=" + frame.sessionId + L"]";
	}
	if (!frame.turnId.empty())
	{
		prefix += L"[turn=" + frame.turnId + L"]";
	}
	prefix += L" ";
	return prefix;
}

struct AppLoggerFactory::Impl
{
	explicit Impl(const AppLogOptions& options)
		: options(options)
		, writer(std::make_shared<LogFileWriter>(options))
	{
	}

	LogLevel ResolveLevel(const Contracts::String& categoryName) const
	{
		Contracts::String current = categoryName;
		while (true)
		{
			for (const auto& kv : options.categoryLevels)
			{
				if (EqualsIgnoreCase(current, kv.first))
				{
					return kv.second;
				}
			}
			const size_t dot = current.find_last_of(L'.');
			if (dot == Contracts::String::npos)
			{
				return options.minLevel;
			}
			current = current.substr(0, dot);
		}
	}

	AppLogOptions options;
	std::shared_ptr<LogFileWriter> writer;
	std::mutex loggersMutex;
	std::map<Contracts::String, std::shared_ptr<IAppLogger>> loggers;
};

AppLoggerFactory::AppLoggerFactory(const AppLogOptions& options)
	: m_impl(new Impl(options))
{
}

AppLoggerFactory::~AppLoggerFactory() = default;

std::shared_ptr<IAppLogger> AppLoggerFactory::CreateLogger(const Contracts::String& categoryName)
{
	std::lock_guard<std::mutex> lock(m_impl->loggersMutex);
	auto it = m_impl->loggers.find(categoryName);
	if (it != m_impl->loggers.end())
	{
		return it->second;
	}
	auto logger = std::make_shared<AppLogger>(categoryName, m_impl->writer, m_impl->ResolveLevel(categoryName));
	m_impl->loggers[categoryName] = logger;
	return logger;
}

Contracts::String AppLoggerFactory::CurrentLogPath() const
{
	return m_impl->writer->CurrentPath();
}

} } }
