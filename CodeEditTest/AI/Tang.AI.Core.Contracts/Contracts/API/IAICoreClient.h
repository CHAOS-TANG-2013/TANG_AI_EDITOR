/*@file
*************************************************************************
模块:  AI
文件:  TangAICoreClient.h
功能:  Tang.AI 核心客户端契约接口（会话、对话、模型、Agent 事件）
作者:  tangweichao, 2026.12.17
************************************************************************/

#pragma once

#include <functional>
#include "../TangAIEvents.h"

#ifndef TANG_AI_CONTRACTS_CORE_CLIENT_H
#define TANG_AI_CONTRACTS_CORE_CLIENT_H

namespace Tang { namespace AI { namespace Contracts {

struct CoreClientOptions
{
	String appDataPath;
	String workspacePath;
	String logDirectory;
	int processId = 0;
	String hostingType = L"pbide";
	String defaultAgent;
};

typedef std::function<void(const CoreEvent&)> CoreEventCallback;

// UI 只依赖本接口访问核心层；具体由本地 .NET 适配器或 C++ 核心实现提供。
class ICoreClient
{
public:
	virtual ~ICoreClient() {}

	// 生命周期与事件
	virtual void Initialize(const CoreClientOptions& options, std::function<void(bool, const String&)> done) = 0;
	virtual void Shutdown() = 0;
	virtual void SetEventListener(CoreEventCallback listener) = 0;

	// 会话
	virtual void GetSessions(std::function<void(const std::vector<SessionInfo>&)> done) = 0;
	virtual void GetSession(const String& sessionId, std::function<void(bool, const SessionInfo&)> done) = 0;
	virtual void CreateSession(const CreateSessionRequest& request,
		std::function<void(bool, const SessionInfo&, const String&)> done) = 0;
	virtual void SaveSession(const SessionInfo& session, std::function<void(bool)> done) = 0;
	virtual void UpdateSession(const SessionInfo& session, std::function<void(bool)> done) = 0;
	virtual void DeleteSession(const String& sessionId, std::function<void(bool)> done) = 0;

	// 对话与 Agent
	virtual void Connect(const String& sessionId, const String& mode, const String& modelId,
		const String& agentName, std::function<void(const AgentConnectResult&)> done) = 0;
	virtual void SendPrompt(const String& sessionId, const String& mode, const ChatRequest& request,
		std::function<void(const ChatResponse&)> done) = 0;
	virtual void Cancel(const String& sessionId) = 0;
	virtual bool IsBusy(const String& sessionId) const = 0;
	virtual void SwitchMode(const String& sessionId, const String& mode, std::function<void(bool)> done) = 0;
	virtual void ReleaseSession(const String& sessionId, std::function<void()> done) = 0;
	virtual void ShutdownAll(std::function<void()> done) = 0;
	virtual AgentChatInfo GetChatInfo(const String& sessionId) const = 0;
	virtual void SetModel(const String& sessionId, const String& modelId, std::function<void(bool)> done) = 0;
	virtual void UndoLastTurn(const String& sessionId, std::function<void(int)> done) = 0;
	virtual void UndoTurn(const String& sessionId, const String& batchId, std::function<void(int)> done) = 0;
	virtual void RevokePermissionGrants(const String& sessionId, std::function<void()> done) = 0;

	// 权限与用户输入决策
	virtual void ResolvePermission(const String& requestId, const String& optionId) = 0;
	virtual void ResolveElicitation(const String& requestId, const String& responseJson) = 0;

	// 附件与模型
	virtual void SaveAttachment(const String& basePath, const String& sessionId, const String& messageId,
		const String& sourcePath, const String& content, const String& fileName,
		std::function<void(const String&)> done) = 0;
	virtual void GetModels(const String& agentName,
		std::function<void(const std::vector<AgentModelInfo>&)> done) = 0;
};

} } }

#endif // TANG_AI_CONTRACTS_CORE_CLIENT_H
