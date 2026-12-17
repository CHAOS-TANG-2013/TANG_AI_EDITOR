/*@file
*************************************************************************
模块:  AI
文件:  TangAITypes.h
功能:  Tang.AI 核心契约层公共类型、字符串别名与枚举定义
作者:  tangweichao, 2026.12.17
************************************************************************/

#pragma once

#include <cstdint>
#include <map>
#include <string>
#include <vector>

#ifndef TANG_AI_CONTRACTS_TYPES_H
#define TANG_AI_CONTRACTS_TYPES_H

namespace Tang { namespace AI { namespace Contracts {

typedef std::wstring String;
typedef std::vector<String> StringList;
typedef std::map<String, String> StringMap;

// 对话模式，数值与参考 PowerAI 的 ChatMode 保持一致。
enum class ChatMode
{
	Ask = 0,
	Agent = 1,
	Debug = 2,
	Plan = 3,
	CodeCompletion = 4,
	Unknown = 999,
};

enum class MessageRole
{
	System = 0,
	User = 1,
	Assistant = 2,
};

enum class ChatProgressKind
{
	Content = 0,
	Connected = 1,
};

// Agent 权限策略，决定工具调用是否需要用户确认。
enum class AgentPermissionPolicy
{
	Full = 0,
	PlanApproval = 1,
	ReadOnly = 2,
};

// 用户全局审批档位，位于 AgentPermissionPolicy 之上。
enum class AcpApprovalTier
{
	Manual = 0,
	Smart = 1,
	SessionAuto = 2,
	FullAuto = 3,
};

enum class AgentAttachmentKind
{
	Code = 0,
	Image = 1,
	File = 2,
};

// Agent/模型调用失败分类，数值与参考 PowerAI 的 AgentFailureKind 保持一致。
enum class AgentFailureKind
{
	None = 0,
	Unknown = 1,
	Authentication = 2,
	QuotaExceeded = 3,
	PermissionDenied = 4,
	ModelUnavailable = 5,
	Timeout = 6,
	ContextLengthExceeded = 7,
	RateLimited = 8,
	InvalidRequest = 9,
	ServerError = 10,
	NoNetwork = 11,
	NotConfigured = 12,
	Cancelled = 13,
	ConnectionLost = 14,
};

enum class AgentAvailabilityKind
{
	Ready = 0,
	Disabled = 1,
	NotConfigured = 2,
	Missing = 3,
	Outdated = 4,
	NeedsVerification = 5,
	AuthenticationRequired = 6,
	Unknown = 7,
};

enum class RequestFromType
{
	API = 0,
	UI = 1,
	RightMenu = 2,
};

enum class RequestRightMenuType
{
	SecurityCheck = 0,
	Explain = 1,
	GenerateDoc = 2,
	OptimizeCode = 3,
	Debug = 4,
};

enum class CacheControl
{
	Ttl5m = 0,
	Ttl1h = 1,
};

enum class AttachmentType
{
	Image = 0,
	File = 1,
	Code = 2,
	Document = 3,
};

enum class ThemeType
{
	Light = 1,
	Dark = 2,
	Orange = 3,
};

enum class SkillLevel
{
	Global = 0,
	Solution = 1,
};

enum class AgentType
{
	ClaudeCode = 0,
	KiloCode = 1,
};

enum class RuntimeSource
{
	Managed = 0,
	Existing = 1,
};

enum class AgentRuntimeMode
{
	Npm = 0,
	Executable = 1,
};

enum class ApplyTarget
{
	Ask = 0,
	DataWindow = 1,
	Debug = 2,
};

enum class SuggestionType
{
	Agent = 0,
	Document = 1,
	Command = 2,
	File = 3,
	PbObject = 4,
	DataWindow = 5,
	FunctionEvent = 6,
	Code = 7,
};

} } }

#endif // TANG_AI_CONTRACTS_TYPES_H
