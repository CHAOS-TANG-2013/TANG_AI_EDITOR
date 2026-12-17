/*@file
*************************************************************************
模块:  AI
文件:  TangConfigurationFile.cpp
功能:  配置层文件路径、JSON 读写与原子写入辅助工具实现
作者:  tangweichao, 2026.12.17
************************************************************************/

#include "TangConfigurationFile.h"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <windows.h>

namespace Tang { namespace AI { namespace Configuration { namespace Detail {

Contracts::String JoinPath(const Contracts::String& base, const Contracts::String& child)
{
	if (base.empty()) return child;
	if (child.empty()) return base;
	const wchar_t last = base.back();
	if (last == L'\\' || last == L'/')
	{
		return base + child;
	}
	return base + L"\\" + child;
}

bool ReadFileText(const Contracts::String& path, std::string& outUtf8)
{
	outUtf8.clear();
	std::ifstream stream(std::filesystem::path(path), std::ios::binary);
	if (!stream)
	{
		return false;
	}
	std::ostringstream buffer;
	buffer << stream.rdbuf();
	outUtf8 = buffer.str();
	if (outUtf8.size() >= 3 && static_cast<unsigned char>(outUtf8[0]) == 0xEF &&
		static_cast<unsigned char>(outUtf8[1]) == 0xBB && static_cast<unsigned char>(outUtf8[2]) == 0xBF)
	{
		outUtf8.erase(0, 3);
	}
	return true;
}

bool WriteFileAtomic(const Contracts::String& path, const std::string& utf8Text)
{
	try
	{
		const std::filesystem::path target(path);
		if (target.has_parent_path())
		{
			std::error_code ec;
			std::filesystem::create_directories(target.parent_path(), ec);
		}
		const Contracts::String tmpPath = path + L".tmp";
		{
			std::ofstream stream(std::filesystem::path(tmpPath), std::ios::binary | std::ios::trunc);
			if (!stream) return false;
			stream.write(utf8Text.data(), static_cast<std::streamsize>(utf8Text.size()));
			stream.flush();
			if (!stream.good()) return false;
		}
		if (!::MoveFileExW(std::filesystem::path(tmpPath).c_str(), target.c_str(),
			MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
		{
			std::error_code ec;
			std::filesystem::remove(std::filesystem::path(tmpPath), ec);
			return false;
		}
		return true;
	}
	catch (...)
	{
		return false;
	}
}

bool LoadJsonObject(const Contracts::String& path, Json::Value& out)
{
	out = Json::Value::object();
	std::string content;
	if (!ReadFileText(path, content))
	{
		return false;
	}
	std::string error;
	auto parsed = Json::parse(content, error);
	if (!parsed || parsed->kind() != Json::Value::Object)
	{
		return false;
	}
	out = std::move(*parsed);
	return true;
}

bool SaveJsonObject(const Contracts::String& path, const Json::Value& root)
{
	return WriteFileAtomic(path, Json::serialize(root, true));
}

} } } }
