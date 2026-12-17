/*@file
*************************************************************************
模块:  AI
文件:  TangAITools.h
功能:  Tang.AI 工具分类常量定义
作者:  tangweichao, 2026.12.17
************************************************************************/

#pragma once

#ifndef TANG_AI_COMMON_TOOLS_H
#define TANG_AI_COMMON_TOOLS_H

namespace Tang { namespace AI { namespace Common {

struct ToolCategory
{
	static inline const wchar_t* const Weather = L"weather";
	static inline const wchar_t* const Calculation = L"calculation";
	static inline const wchar_t* const Database = L"database";
	static inline const wchar_t* const All = L"all";
	static inline const wchar_t* const PBDatawindow = L"PBDatawindow";
	static inline const wchar_t* const PBObject = L"PBObject";
};

} } }

#endif // TANG_AI_COMMON_TOOLS_H
