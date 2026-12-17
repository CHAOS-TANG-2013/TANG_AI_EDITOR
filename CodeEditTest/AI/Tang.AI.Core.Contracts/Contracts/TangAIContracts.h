/*@file
*************************************************************************
模块:  AI
文件:  TangAIContracts.h
功能:  Tang.AI 核心契约层统一入口头文件
作者:  tangweichao, 2026.12.17
************************************************************************/

#pragma once

#include "TangAITypes.h"
#include "TangAIModels.h"
#include "TangAIEvents.h"
#include "API/IAICoreClient.h"
#include "API/IAIConfigurationClient.h"
#include "API/IAIIdeClient.h"
#include "API/IAISuggestionService.h"

namespace Tang { namespace AI { namespace Contracts {

// 返回契约层版本号，同时用于校验所有契约头文件可独立编译。
const wchar_t* GetContractsVersion();

} } }
