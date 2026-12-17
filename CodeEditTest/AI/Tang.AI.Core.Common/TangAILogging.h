/*@file
*************************************************************************
模块:  AI
文件:  TangAILogging.h
功能:  Tang.AI 分级日志、异步文件写入与日志上下文关联
作者:  tangweichao, 2026.12.17
************************************************************************/

#pragma once

#include <functional>
#include <map>
#include <memory>
#include <string>
#include "TangAITypes.h"

#ifndef TANG_AI_COMMON_LOGGING_H
#define TANG_AI_COMMON_LOGGING_H

namespace Tang { namespace AI { namespace Common {

enum class LogLevel
{
	Debug = 0,
	Info = 1,
	Warning = 2,
	Error = 3,
	Fatal = 4,
};

// 日志文件配置，对应原 .NET 的 AppLogOptions。
struct AppLogOptions
{
	Contracts::String directory;
	Contracts::String appName = L"PBAI";
	int retainedDays = 14;
	int maxFileSizeMB = 10;
	int queueCapacity = 10000;
	LogLevel minLevel = LogLevel::Info;
	std::map<Contracts::String, LogLevel> categoryLevels;
};

class IAppLogger
{
public:
	virtual ~IAppLogger() {}

	virtual bool IsEnabled(LogLevel level) const = 0;
	virtual void Log(LogLevel level, const Contracts::String& message,
		const Contracts::String& details = Contracts::String()) = 0;
	virtual void Debug(const Contracts::String& message, const Contracts::String& details = Contracts::String()) = 0;
	virtual void Info(const Contracts::String& message, const Contracts::String& details = Contracts::String()) = 0;
	virtual void Warn(const Contracts::String& message, const Contracts::String& details = Contracts::String()) = 0;
	virtual void Error(const Contracts::String& message, const Contracts::String& details = Contracts::String()) = 0;
	virtual void Fatal(const Contracts::String& message, const Contracts::String& details = Contracts::String()) = 0;
};

class IAppLoggerFactory
{
public:
	virtual ~IAppLoggerFactory() {}

	virtual std::shared_ptr<IAppLogger> CreateLogger(const Contracts::String& categoryName) = 0;
	virtual Contracts::String CurrentLogPath() const = 0;
};

class LogScope
{
public:
	LogScope();
	~LogScope();
	LogScope(LogScope&& other) noexcept;
	LogScope& operator=(LogScope&& other) noexcept;
	LogScope(const LogScope&) = delete;
	LogScope& operator=(const LogScope&) = delete;

private:
	friend class LogContext;
	explicit LogScope(size_t previousDepth);
	void Restore();

	size_t m_previousDepth = 0;
	bool m_active = false;
};

class LogContext
{
public:
	static LogScope BeginScope(const Contracts::String& sessionId, const Contracts::String& turnId);
	static LogScope SuppressTurn();

	static Contracts::String CurrentLogFilePath();
	static void SetCurrentLogFilePath(const Contracts::String& filePath);
	static Contracts::String ShortId(const Contracts::String& id);
	static Contracts::String CurrentPrefix();

private:
	friend class LogScope;
	static void RestoreTo(size_t depth);
};

class AppLoggerFactory : public IAppLoggerFactory
{
public:
	explicit AppLoggerFactory(const AppLogOptions& options);
	~AppLoggerFactory() override;

	std::shared_ptr<IAppLogger> CreateLogger(const Contracts::String& categoryName) override;
	Contracts::String CurrentLogPath() const override;

private:
	struct Impl;
	std::unique_ptr<Impl> m_impl;
};

} } }

#endif // TANG_AI_COMMON_LOGGING_H
