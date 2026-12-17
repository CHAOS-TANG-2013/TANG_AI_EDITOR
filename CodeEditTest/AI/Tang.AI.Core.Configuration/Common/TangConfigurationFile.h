/*@file
*************************************************************************
模块:  AI
文件:  TangConfigurationFile.h
功能:  配置层文件路径、JSON 读写与原子写入辅助工具
作者:  tangweichao, 2026.12.17
************************************************************************/

#pragma once

#include <string>
#include "TangJson.h"
#include "TangAITypes.h"

#ifndef TANG_AI_CONFIGURATION_FILE_H
#define TANG_AI_CONFIGURATION_FILE_H

namespace Tang { namespace AI { namespace Configuration { namespace Detail {

Contracts::String JoinPath(const Contracts::String& base, const Contracts::String& child);
bool ReadFileText(const Contracts::String& path, std::string& outUtf8);
bool WriteFileAtomic(const Contracts::String& path, const std::string& utf8Text);
bool LoadJsonObject(const Contracts::String& path, Json::Value& out);
bool SaveJsonObject(const Contracts::String& path, const Json::Value& root);

} } } }

#endif // TANG_AI_CONFIGURATION_FILE_H
