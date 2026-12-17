/*@file
*************************************************************************
模块:  AI
文件:  TangAIEncoding.cpp
功能:  UTF-8 / UTF-16 字符串转换与不区分大小写比较工具实现
作者:  tangweichao, 2026.12.17
************************************************************************/

#include "TangAIEncoding.h"

#include <windows.h>

namespace Tang { namespace AI { namespace Common {

std::wstring Utf8ToWide(const std::string& text)
{
	if (text.empty())
	{
		return std::wstring();
	}

	const int length = ::MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0);
	if (length <= 0)
	{
		return std::wstring();
	}

	std::wstring result(static_cast<size_t>(length), L'\0');
	::MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), &result[0], length);
	return result;
}

std::string WideToUtf8(const std::wstring& text)
{
	if (text.empty())
	{
		return std::string();
	}

	const int length = ::WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0, nullptr, nullptr);
	if (length <= 0)
	{
		return std::string();
	}

	std::string result(static_cast<size_t>(length), '\0');
	::WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), &result[0], length, nullptr, nullptr);
	return result;
}

std::string ToLowerAscii(std::string text)
{
	for (size_t i = 0; i < text.size(); ++i)
	{
		if (text[i] >= 'A' && text[i] <= 'Z')
		{
			text[i] = static_cast<char>(text[i] - 'A' + 'a');
		}
	}
	return text;
}

std::wstring ToLowerAscii(std::wstring text)
{
	for (size_t i = 0; i < text.size(); ++i)
	{
		if (text[i] >= L'A' && text[i] <= L'Z')
		{
			text[i] = static_cast<wchar_t>(text[i] - L'A' + L'a');
		}
	}
	return text;
}

bool EqualsIgnoreCase(const std::wstring& left, const std::wstring& right)
{
	if (left.size() != right.size())
	{
		return false;
	}
	for (size_t i = 0; i < left.size(); ++i)
	{
		wchar_t a = left[i];
		wchar_t b = right[i];
		if (a >= L'A' && a <= L'Z') a = static_cast<wchar_t>(a - L'A' + L'a');
		if (b >= L'A' && b <= L'Z') b = static_cast<wchar_t>(b - L'A' + L'a');
		if (a != b)
		{
			return false;
		}
	}
	return true;
}

bool StartsWithIgnoreCase(const std::wstring& text, const std::wstring& prefix)
{
	if (prefix.size() > text.size())
	{
		return false;
	}
	return EqualsIgnoreCase(text.substr(0, prefix.size()), prefix);
}

} } }
