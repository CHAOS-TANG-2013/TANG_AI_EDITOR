/*@file
*************************************************************************
模块:  AI
文件:  TangAIEncoding.h
功能:  UTF-8 / UTF-16 字符串转换与不区分大小写比较工具
作者:  tangweichao, 2026.12.17
************************************************************************/

#pragma once

#include <string>

#ifndef TANG_AI_COMMON_ENCODING_H
#define TANG_AI_COMMON_ENCODING_H

namespace Tang { namespace AI { namespace Common {

std::wstring Utf8ToWide(const std::string& text);
std::string WideToUtf8(const std::wstring& text);
std::string ToLowerAscii(std::string text);
std::wstring ToLowerAscii(std::wstring text);
bool EqualsIgnoreCase(const std::wstring& left, const std::wstring& right);
bool StartsWithIgnoreCase(const std::wstring& text, const std::wstring& prefix);

} } }

#endif // TANG_AI_COMMON_ENCODING_H
