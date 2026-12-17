/*@file
*************************************************************************
模块:  AI
文件:  TangAIAttachUtil.h
功能:  附件读取与媒体类型识别工具
作者:  tangweichao, 2026.12.17
************************************************************************/

#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include "TangAIModels.h"

#ifndef TANG_AI_COMMON_ATTACHUTIL_H
#define TANG_AI_COMMON_ATTACHUTIL_H

namespace Tang { namespace AI { namespace Common {

class AttachUtil
{
public:
	// 读取整个文件字节内容，成功返回 true。
	static bool ReadFileBytes(const Contracts::String& filePath, std::vector<std::uint8_t>& outBytes,
		Contracts::String* outError = nullptr);

	// 按附件类型读取字节；Code 类型不读取文件，返回 false 且 outBytes 为空。
	static bool GetFileData(const Contracts::Attachment& attachment, std::vector<std::uint8_t>& outBytes,
		Contracts::String* outError = nullptr);

	// 按文件名扩展名返回 MIME 类型。
	static Contracts::String GetMediaType(const Contracts::String& fileName);
};

} } }

#endif // TANG_AI_COMMON_ATTACHUTIL_H
