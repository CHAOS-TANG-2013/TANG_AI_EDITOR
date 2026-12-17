/*@file
*************************************************************************
模块:  AI
文件:  TangAIAttachUtil.cpp
功能:  附件读取与媒体类型识别工具实现
作者:  tangweichao, 2026.12.17
************************************************************************/

#include "TangAIAttachUtil.h"
#include "TangAIEncoding.h"

#include <filesystem>
#include <fstream>

namespace Tang { namespace AI { namespace Common {

bool AttachUtil::ReadFileBytes(const Contracts::String& filePath, std::vector<std::uint8_t>& outBytes,
	Contracts::String* outError)
{
	outBytes.clear();
	try
	{
		std::filesystem::path path(filePath);
		if (!std::filesystem::exists(path))
		{
			if (outError) *outError = L"The file is not exist: " + filePath;
			return false;
		}
		if (!std::filesystem::is_regular_file(path))
		{
			if (outError) *outError = L"Not a regular file: " + filePath;
			return false;
		}

		const auto size = std::filesystem::file_size(path);
		std::ifstream stream(path, std::ios::binary);
		if (!stream)
		{
			if (outError) *outError = L"Failed to open file: " + filePath;
			return false;
		}
		outBytes.resize(static_cast<size_t>(size));
		if (size > 0)
		{
			stream.read(reinterpret_cast<char*>(outBytes.data()), static_cast<std::streamsize>(size));
			if (!stream)
			{
				outBytes.clear();
				if (outError) *outError = L"Failed to read file: " + filePath;
				return false;
			}
		}
		return true;
	}
	catch (const std::exception& ex)
	{
		outBytes.clear();
		if (outError) *outError = Utf8ToWide(ex.what());
		return false;
	}
}

bool AttachUtil::GetFileData(const Contracts::Attachment& attachment, std::vector<std::uint8_t>& outBytes,
	Contracts::String* outError)
{
	outBytes.clear();
	if (attachment.type == Contracts::AttachmentType::Code)
	{
		return false;
	}
	if (!attachment.filePath.empty())
	{
		return ReadFileBytes(attachment.filePath, outBytes, outError);
	}
	if (outError) *outError = L"The file path is empty.";
	return false;
}

Contracts::String AttachUtil::GetMediaType(const Contracts::String& fileName)
{
	if (fileName.empty())
	{
		return L"application/octet-stream";
	}

	const size_t dot = fileName.find_last_of(L'.');
	if (dot == Contracts::String::npos)
	{
		return L"application/octet-stream";
	}

	const Contracts::String ext = ToLowerAscii(fileName.substr(dot));
	if (ext == L".jpg" || ext == L".jpeg") return L"image/jpeg";
	if (ext == L".png") return L"image/png";
	if (ext == L".webp") return L"image/webp";
	if (ext == L".gif") return L"image/gif";
	if (ext == L".bmp") return L"image/bmp";
	if (ext == L".pdf") return L"application/pdf";
	if (ext == L".txt") return L"text/plain";
	if (ext == L".md") return L"text/markdown";
	if (ext == L".doc" || ext == L".docx") return L"application/msword";
	if (ext == L".xls" || ext == L".xlsx") return L"application/vnd.ms-excel";
	if (ext == L".ppt" || ext == L".pptx") return L"application/vnd.ms-powerpoint";
	return L"application/octet-stream";
}

} } }
