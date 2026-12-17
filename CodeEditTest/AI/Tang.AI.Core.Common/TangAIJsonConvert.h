/*@file
*************************************************************************
模块:  AI
文件:  TangAIJsonConvert.h
功能:  Tang.AI 公共模型与配置结构的 JSON 序列化/反序列化
作者:  tangweichao, 2026.12.17
************************************************************************/

#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include "TangJson.h"
#include "TangAITypes.h"
#include "TangAIModels.h"

#ifndef TANG_AI_COMMON_JSONCONVERT_H
#define TANG_AI_COMMON_JSONCONVERT_H

namespace Tang { namespace AI { namespace Common {

// JSON 对象属性读取辅助（分别按精确名和大小写不敏感名读取）。
const Json::Value* JsonGetMember(const Json::Value& object, const char* key);
Contracts::String JsonGetString(const Json::Value& object, const char* key,
	const Contracts::String& defaultValue = Contracts::String());
bool JsonGetBool(const Json::Value& object, const char* key, bool defaultValue = false);
std::int64_t JsonGetInt64(const Json::Value& object, const char* key, std::int64_t defaultValue = 0);
double JsonGetDouble(const Json::Value& object, const char* key, double defaultValue = 0.0);

Json::Value JsonFromString(const Contracts::String& value);
Contracts::String JsonToStringValue(const Json::Value& value, const Contracts::String& defaultValue = Contracts::String());
Json::Value JsonFromStringList(const Contracts::StringList& values);
Contracts::StringList JsonToStringList(const Json::Value& value);
Json::Value JsonFromStringMap(const Contracts::StringMap& values);
Contracts::StringMap JsonToStringMap(const Json::Value& value);

// ISO8601 UTC 时间与毫秒时间戳互转。
std::string FormatIsoTimeUtc(std::int64_t epochMs);
std::int64_t ParseIsoTimeUtc(const std::string& text);

// 枚举字符串转换。
std::wstring ToString(Contracts::ChatMode value);
bool FromString(const std::wstring& text, Contracts::ChatMode& value);
std::wstring ToString(Contracts::MessageRole value);
bool FromString(const std::wstring& text, Contracts::MessageRole& value);
std::wstring ToString(Contracts::AttachmentType value);
bool FromString(const std::wstring& text, Contracts::AttachmentType& value);
std::wstring ToString(Contracts::AcpApprovalTier value);
bool FromString(const std::wstring& text, Contracts::AcpApprovalTier& value);
std::wstring ToString(Contracts::RuntimeSource value);
bool FromString(const std::wstring& text, Contracts::RuntimeSource& value);
std::wstring ToString(Contracts::AgentRuntimeMode value);
bool FromString(const std::wstring& text, Contracts::AgentRuntimeMode& value);
std::wstring ToString(Contracts::SuggestionType value);
bool FromString(const std::wstring& text, Contracts::SuggestionType& value);
std::wstring ToString(Contracts::RequestFromType value);
bool FromString(const std::wstring& text, Contracts::RequestFromType& value);
std::wstring ToString(Contracts::RequestRightMenuType value);
bool FromString(const std::wstring& text, Contracts::RequestRightMenuType& value);
std::wstring ToString(Contracts::CacheControl value);
bool FromString(const std::wstring& text, Contracts::CacheControl& value);

// 公共模型 JSON 转换。
Json::Value ToJson(const Contracts::Attachment& value);
bool FromJson(const Json::Value& json, Contracts::Attachment& value);
Json::Value ToJson(const Contracts::DebugContext& value);
bool FromJson(const Json::Value& json, Contracts::DebugContext& value);
Json::Value ToJson(const Contracts::RequestMessage& value);
bool FromJson(const Json::Value& json, Contracts::RequestMessage& value);
Json::Value ToJson(const Contracts::SessionInfo& value);
bool FromJson(const Json::Value& json, Contracts::SessionInfo& value);
Json::Value ToJson(const Contracts::ModelInfo& value);
bool FromJson(const Json::Value& json, Contracts::ModelInfo& value);
Json::Value ToJson(const Contracts::ChatRequest& value);
bool FromJson(const Json::Value& json, Contracts::ChatRequest& value);
Json::Value ToJson(const Contracts::Usage& value);
bool FromJson(const Json::Value& json, Contracts::Usage& value);
Json::Value ToJson(const Contracts::ToolCallRecord& value);
bool FromJson(const Json::Value& json, Contracts::ToolCallRecord& value);
Json::Value ToJson(const Contracts::ChatResponse& value);
bool FromJson(const Json::Value& json, Contracts::ChatResponse& value);
Json::Value ToJson(const Contracts::SuggestionItem& value);
bool FromJson(const Json::Value& json, Contracts::SuggestionItem& value);
Json::Value ToJson(const Contracts::ToolParameter& value);
bool FromJson(const Json::Value& json, Contracts::ToolParameter& value);
Json::Value ToJson(const Contracts::ToolParameterSchema& value);
bool FromJson(const Json::Value& json, Contracts::ToolParameterSchema& value);

// 配置与设置模型 JSON 转换。
Json::Value ToJson(const Contracts::ChatSettings& value);
bool FromJson(const Json::Value& json, Contracts::ChatSettings& value);
Json::Value ToJson(const Contracts::CodeCompletionSettings& value);
bool FromJson(const Json::Value& json, Contracts::CodeCompletionSettings& value);
Json::Value ToJson(const Contracts::NetworkDataSettings& value);
bool FromJson(const Json::Value& json, Contracts::NetworkDataSettings& value);
Json::Value ToJson(const Contracts::PermissionsSettings& value);
bool FromJson(const Json::Value& json, Contracts::PermissionsSettings& value);
Json::Value ToJson(const Contracts::AgentRuntimeState& value);
bool FromJson(const Json::Value& json, Contracts::AgentRuntimeState& value);
Json::Value ToJson(const Contracts::AgentConfigInfo& value);
bool FromJson(const Json::Value& json, Contracts::AgentConfigInfo& value);
Json::Value ToJson(const Contracts::McpServerConfig& value);
bool FromJson(const Json::Value& json, Contracts::McpServerConfig& value);
Json::Value ToJson(const Contracts::SkillItem& value);
bool FromJson(const Json::Value& json, Contracts::SkillItem& value);
Json::Value ToJson(const Contracts::SkillConfig& value);
bool FromJson(const Json::Value& json, Contracts::SkillConfig& value);
Json::Value ToJson(const Contracts::PromptTemplate& value);
bool FromJson(const Json::Value& json, Contracts::PromptTemplate& value);

Json::Value ToJson(const std::vector<Contracts::PromptTemplate>& values);
bool FromJson(const Json::Value& json, std::vector<Contracts::PromptTemplate>& values);

} } }

#endif // TANG_AI_COMMON_JSONCONVERT_H
