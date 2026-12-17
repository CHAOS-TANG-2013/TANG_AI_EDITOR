/*@file
*************************************************************************
模块:  AI
文件:  TangAISettingsStore.cpp
功能:  Tang.AI 用户级 JSON 配置存储与敏感信息保护实现
作者:  tangweichao, 2026.12.17
************************************************************************/

#include "TangAISettingsStore.h"
#include "TangAIEncoding.h"

#include <cstdint>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <sstream>
#include <stdexcept>
#include <vector>
#include <windows.h>
#include <wincrypt.h>

#pragma comment(lib, "crypt32.lib")

namespace Tang { namespace AI { namespace Common {

namespace {

std::string Base64Encode(const std::vector<std::uint8_t>& data)
{
	static const char table[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
	std::string out;
	out.reserve(((data.size() + 2) / 3) * 4);
	for (size_t i = 0; i < data.size(); i += 3)
	{
		const unsigned int b0 = data[i];
		const unsigned int b1 = i + 1 < data.size() ? data[i + 1] : 0;
		const unsigned int b2 = i + 2 < data.size() ? data[i + 2] : 0;
		out.push_back(table[(b0 >> 2) & 0x3F]);
		out.push_back(table[((b0 & 0x03) << 4) | ((b1 >> 4) & 0x0F)]);
		out.push_back(i + 1 < data.size() ? table[((b1 & 0x0F) << 2) | ((b2 >> 6) & 0x03)] : '=');
		out.push_back(i + 2 < data.size() ? table[b2 & 0x3F] : '=');
	}
	return out;
}

std::vector<std::uint8_t> Base64Decode(const std::string& text)
{
	int values[256];
	for (int& v : values) v = -1;
	for (int i = 0; i < 64; ++i)
	{
		values[static_cast<unsigned char>("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[i])] = i;
	}
	std::vector<std::uint8_t> out;
	int buffer = 0;
	int bits = 0;
	for (unsigned char ch : text)
	{
		if (ch == '=') break;
		const int val = values[ch];
		if (val < 0) continue;
		buffer = (buffer << 6) | val;
		bits += 6;
		if (bits >= 8)
		{
			bits -= 8;
			out.push_back(static_cast<std::uint8_t>((buffer >> bits) & 0xFF));
		}
	}
	return out;
}

// 与 .NET JsonSerializerOptions 兼容的预处理：跳过 // 和 /* */ 注释，移除尾逗号。
std::string PrepareTolerantJson(const std::string& input)
{
	std::string stripped;
	stripped.reserve(input.size());
	bool inString = false;
	bool escaped = false;
	for (size_t i = 0; i < input.size(); ++i)
	{
		const char ch = input[i];
		if (inString)
		{
			stripped.push_back(ch);
			if (escaped)
			{
				escaped = false;
			}
			else if (ch == '\\')
			{
				escaped = true;
			}
			else if (ch == '"')
			{
				inString = false;
			}
			continue;
		}
		if (ch == '"')
		{
			inString = true;
			stripped.push_back(ch);
			continue;
		}
		if (ch == '/' && i + 1 < input.size() && input[i + 1] == '/')
		{
			i += 2;
			while (i < input.size() && input[i] != '\n') ++i;
			if (i < input.size()) stripped.push_back('\n');
			continue;
		}
		if (ch == '/' && i + 1 < input.size() && input[i + 1] == '*')
		{
			i += 2;
			while (i + 1 < input.size() && !(input[i] == '*' && input[i + 1] == '/')) ++i;
			if (i + 1 < input.size()) i += 1;
			continue;
		}
		stripped.push_back(ch);
	}

	std::string result;
	result.reserve(stripped.size());
	inString = false;
	escaped = false;
	for (size_t i = 0; i < stripped.size(); ++i)
	{
		const char ch = stripped[i];
		if (inString)
		{
			result.push_back(ch);
			if (escaped)
			{
				escaped = false;
			}
			else if (ch == '\\')
			{
				escaped = true;
			}
			else if (ch == '"')
			{
				inString = false;
			}
			continue;
		}
		if (ch == '"')
		{
			inString = true;
			result.push_back(ch);
			continue;
		}
		if (ch == ',')
		{
			size_t j = i + 1;
			while (j < stripped.size() && (stripped[j] == ' ' || stripped[j] == '\t' || stripped[j] == '\r' || stripped[j] == '\n'))
			{
				++j;
			}
			if (j < stripped.size() && (stripped[j] == '}' || stripped[j] == ']'))
			{
				continue;
			}
		}
		result.push_back(ch);
	}
	return result;
}

bool ReadAllTextUtf8(const Contracts::String& filePath, std::string& outText)
{
	outText.clear();
	std::ifstream stream(std::filesystem::path(filePath), std::ios::binary);
	if (!stream)
	{
		return false;
	}
	std::ostringstream buffer;
	buffer << stream.rdbuf();
	outText = buffer.str();
	if (outText.size() >= 3 && static_cast<unsigned char>(outText[0]) == 0xEF &&
		static_cast<unsigned char>(outText[1]) == 0xBB && static_cast<unsigned char>(outText[2]) == 0xBF)
	{
		outText.erase(0, 3);
	}
	return true;
}

bool WriteAllTextUtf8(const Contracts::String& filePath, const std::string& text)
{
	try
	{
		const std::filesystem::path path(filePath);
		if (path.has_parent_path())
		{
			std::error_code ec;
			std::filesystem::create_directories(path.parent_path(), ec);
		}
		std::ofstream stream(path, std::ios::binary | std::ios::trunc);
		if (!stream)
		{
			return false;
		}
		stream.write(text.data(), static_cast<std::streamsize>(text.size()));
		stream.flush();
		return stream.good();
	}
	catch (...)
	{
		return false;
	}
}

} // namespace

Contracts::String WindowsSecretProtector::Protect(const Contracts::String& plainText)
{
	if (plainText.empty())
	{
		return Contracts::String();
	}
	const std::string utf8 = WideToUtf8(plainText);
	DATA_BLOB input = {};
	input.pbData = reinterpret_cast<BYTE*>(const_cast<char*>(utf8.data()));
	input.cbData = static_cast<DWORD>(utf8.size());
	DATA_BLOB output = {};
	if (!::CryptProtectData(&input, L"Tang.AI", nullptr, nullptr, nullptr,
		CRYPTPROTECT_UI_FORBIDDEN, &output))
	{
		return Contracts::String();
	}
	std::vector<std::uint8_t> bytes(output.pbData, output.pbData + output.cbData);
	::LocalFree(output.pbData);
	return Utf8ToWide(Base64Encode(bytes));
}

bool WindowsSecretProtector::Unprotect(const Contracts::String& cipherText, Contracts::String& plainText)
{
	plainText.clear();
	if (cipherText.empty())
	{
		return false;
	}
	const std::vector<std::uint8_t> bytes = Base64Decode(WideToUtf8(cipherText));
	if (bytes.empty())
	{
		return false;
	}
	DATA_BLOB input = {};
	input.pbData = reinterpret_cast<BYTE*>(const_cast<std::uint8_t*>(bytes.data()));
	input.cbData = static_cast<DWORD>(bytes.size());
	DATA_BLOB output = {};
	if (!::CryptUnprotectData(&input, nullptr, nullptr, nullptr, nullptr,
		CRYPTPROTECT_UI_FORBIDDEN, &output))
	{
		return false;
	}
	std::string utf8(reinterpret_cast<const char*>(output.pbData), output.cbData);
	::LocalFree(output.pbData);
	plainText = Utf8ToWide(utf8);
	return true;
}

struct JsonSettingsStore::Impl
{
	explicit Impl(const Contracts::String& path)
		: filePath(path)
	{
		Load();
	}

	void Load()
	{
		root = Json::Value::object();
		std::error_code ec;
		if (!std::filesystem::exists(std::filesystem::path(filePath), ec))
		{
			return;
		}
		std::string content;
		if (!ReadAllTextUtf8(filePath, content))
		{
			return;
		}
		const std::string prepared = PrepareTolerantJson(content);
		std::string error;
		auto parsed = Json::parse(prepared, error);
		if (parsed && parsed->kind() == Json::Value::Object)
		{
			root = std::move(*parsed);
			return;
		}
		// 文件损坏时先备份，避免下次保存直接覆盖用户内容。
		std::error_code copyEc;
		std::filesystem::copy_file(std::filesystem::path(filePath), std::filesystem::path(filePath + L".corrupt"),
			std::filesystem::copy_options::overwrite_existing, copyEc);
		root = Json::Value::object();
	}

	Contracts::String filePath;
	mutable std::mutex mutex;
	Json::Value root;
	std::function<void(const Contracts::String&)> sectionChanged;
};

JsonSettingsStore::JsonSettingsStore(const Contracts::String& filePath)
	: m_impl(new Impl(filePath))
{
}

JsonSettingsStore::~JsonSettingsStore() = default;

Contracts::String JsonSettingsStore::FilePath() const
{
	return m_impl->filePath;
}

Json::Value JsonSettingsStore::GetSection(const Contracts::String& section) const
{
	std::lock_guard<std::mutex> lock(m_impl->mutex);
	if (!m_impl->root.isNull() && m_impl->root.kind() == Json::Value::Object)
	{
		if (const Json::Value* node = m_impl->root.get(WideToUtf8(section)))
		{
			if (node->kind() == Json::Value::Object || node->kind() == Json::Value::Array ||
				node->kind() == Json::Value::String || node->kind() == Json::Value::Number)
			{
				return *node;
			}
		}
	}
	return Json::Value();
}

bool JsonSettingsStore::SaveSection(const Contracts::String& section, const Json::Value& value)
{
	std::function<void(const Contracts::String&)> handler;
	{
		std::lock_guard<std::mutex> lock(m_impl->mutex);
		if (m_impl->root.isNull() || m_impl->root.kind() != Json::Value::Object)
		{
			m_impl->root = Json::Value::object();
		}
		m_impl->root.set(WideToUtf8(section), value);
		const std::string content = Json::serialize(m_impl->root, true);
		const Contracts::String tmpPath = m_impl->filePath + L".tmp";
		if (!WriteAllTextUtf8(tmpPath, content))
		{
			return false;
		}
		if (!::MoveFileExW(std::filesystem::path(tmpPath).c_str(), std::filesystem::path(m_impl->filePath).c_str(),
			MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
		{
			std::error_code ec;
			std::filesystem::remove(std::filesystem::path(tmpPath), ec);
			return false;
		}
		handler = m_impl->sectionChanged;
	}
	if (handler)
	{
		handler(section);
	}
	return true;
}

void JsonSettingsStore::SetSectionChangedHandler(std::function<void(const Contracts::String&)> handler)
{
	std::lock_guard<std::mutex> lock(m_impl->mutex);
	m_impl->sectionChanged = std::move(handler);
}

} } }
