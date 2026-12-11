// pch.h: 这是预编译标头文件。
// 下方列出的文件仅编译一次，提高了将来生成的生成性能。
// 这还将影响 IntelliSense 性能，包括代码完成和许多代码浏览功能。
// 但是，如果此处列出的文件中的任何一个在生成之间有更新，它们全部都将被重新编译。
// 请勿在此处添加要频繁更新的文件，这将使得性能优势无效。

#ifndef PCH_H
#define PCH_H

// 系统头
#include <vector>
#include <map>

// 添加要在此处预编译的标头
#include ".\framework.h"
#include "..\resource.h"

// 基础结构
typedef enum EnumReturnCode
{
	eStatus_Success = 0,
	eStatus_Failed = 1

}ReturnCode;

// 自定义消息
#define WM_UPDATETIME WM_USER + 1

// 宏
#define MAX_STRING 4096
#define BLOCK_OF_STIRNG 4096

#define APP_TITLE _T("CodeEditTest")
#define CONTENT_FILENAME _T("CodeEditTest.t")
#define CONTENT_FILE_SUFFIX _T(".t")
#define CONTENT_FILE_DIR _T("tFile")
#define STRING_BEGIN_FUNCTION _T("@BEGIN_")
#define STRING_HYPHEN _T("----------")
#define STRING_END _T("@END----------")
#define STRING_SOURCE_BEGIN _T("Source_begin")
#define STRING_SOURCE_END _T("Source_end")
#define STRING_LOG_BEGIN _T("Log_begin")
#define STRING_LOG_END _T("Log_end")

// 自定义消息
#define WM_SETTITLE (WM_USER + 1)
#endif //PCH_H

