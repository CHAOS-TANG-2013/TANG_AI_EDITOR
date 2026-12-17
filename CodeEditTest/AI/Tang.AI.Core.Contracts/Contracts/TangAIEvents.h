/*@file
*************************************************************************
模块:  AI
文件:  TangAIEvents.h
功能:  Tang.AI 契约层事件类型与事件数据结构定义
作者:  tangweichao, 2026.12.17
************************************************************************/

#pragma once

#include "TangAIModels.h"

#ifndef TANG_AI_CONTRACTS_EVENTS_H
#define TANG_AI_CONTRACTS_EVENTS_H

namespace Tang { namespace AI { namespace Contracts {

enum class CoreEventType
{
	None = 0,
	MessageChunk,
	ThoughtChunk,
	ToolStep,
	ToolStepStarted,
	AgentError,
	PermissionRequested,
	ElicitationRequested,
	ChatProgress,
	SessionChanged,
	ChatInfoChanged,
	AgentAvailabilityChanged,
};

// 核心层向 UI 推送的统一事件。
// 不同事件类型只填充对应字段，其余字段保持默认值。
struct CoreEvent
{
	CoreEventType type = CoreEventType::None;
	String sessionId;

	// MessageChunk / ThoughtChunk / AgentError
	String content;
	String errorMessage;

	// ChatProgress
	ChatProgress progress;

	// ToolStep / ToolStepStarted
	AgentToolStep toolStep;
	AgentToolStepStarted toolStepStarted;

	// PermissionRequested / ElicitationRequested
	AgentPermissionRequest permissionRequest;
	AgentElicitationRequest elicitationRequest;

	// SessionChanged
	SessionInfo session;

	// ChatInfoChanged / AgentAvailabilityChanged
	AgentChatInfo chatInfo;
	AgentAvailability availability;
};

} } }

#endif // TANG_AI_CONTRACTS_EVENTS_H
