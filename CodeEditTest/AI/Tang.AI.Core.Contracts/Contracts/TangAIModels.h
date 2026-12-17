/*@file
*************************************************************************
模块:  AI
文件:  TangAIModels.h
功能:  Tang.AI 核心契约层纯数据结构（DTO）定义
作者:  tangweichao, 2026.12.17
************************************************************************/

#pragma once

#include "TangAITypes.h"

#ifndef TANG_AI_CONTRACTS_MODELS_H
#define TANG_AI_CONTRACTS_MODELS_H

namespace Tang { namespace AI { namespace Contracts {

// -----------------------------------------------------------------------------
// 基础会话与消息
// -----------------------------------------------------------------------------

struct Attachment
{
	String id;
	String fileName;
	String filePath;
	AttachmentType type = AttachmentType::File;
	String mediaType;
	std::int64_t fileSize = 0;
	bool isProcessed = false;
	String fileId;
	String localStoragePath;
	std::int64_t createdAtUtcMs = 0;
	String content;
	bool enableCompression = true;
	int maxDimension = 1568;
};

struct DebugContext
{
	String objectName;
	String entryName;
	int startLine = 0;
	int endLine = 0;

	bool HasTarget() const
	{
		return !objectName.empty() || !entryName.empty();
	}
};

struct RequestMessage
{
	String id;
	String requestId;
	MessageRole role = MessageRole::User;
	String content;
	std::int64_t timestampUtcMs = 0;
	ChatMode mode = ChatMode::Ask;
	std::vector<Attachment> attachments;
};

struct SessionInfo
{
	String id;
	std::int64_t createdAtUtcMs = 0;
	String name;
	std::vector<RequestMessage> messages;
	ChatMode mode = ChatMode::Ask;
	bool isPinned = false;
	String acpSessionId;
	String acpAgentName;
	String workspace;
	int lastPid = 0;
	String lastLogFile;
};

struct ModelInfo
{
	String id;
	String displayName;
	String type;
	std::int64_t createdAtUtcMs = 0;
	std::int64_t maxTokens = 0;
	std::int64_t maxInputTokens = 0;
	String provider;
};

// -----------------------------------------------------------------------------
// 聊天请求与响应
// -----------------------------------------------------------------------------

struct ChatRequest
{
	String id;
	String sessionId;
	std::vector<RequestMessage> messages;
	double temperature = 0.7;
	std::vector<Attachment> attachments;
	StringMap metadata;
	RequestFromType requestFrom = RequestFromType::UI;
	RequestRightMenuType requestFromSubType = RequestRightMenuType::Explain;
	bool enableTool = true;
	StringList toolCategories;
	ChatMode mode = ChatMode::Ask;
	String currentMessage;
	CacheControl cacheControl = CacheControl::Ttl5m;
	ModelInfo modelInfo;
	String agentModelId;
	String agentSessionId;
	String agentName;
	bool hasDebugContext = false;
	DebugContext debugContext;
};

struct Usage
{
	std::int64_t inputTokens = 0;
	std::int64_t outputTokens = 0;
	std::int64_t cacheCreationInputTokens = 0;
	std::int64_t cacheReadInputTokens = 0;
	std::int64_t contextTokens = 0;
	std::int64_t contextWindowSize = 0;
	bool hasCost = false;
	double cost = 0.0;
	String costCurrency;

	std::int64_t TotalTokens() const { return inputTokens + outputTokens; }
};

struct ToolCallRecord
{
	String id;
	String name;
	String arguments;
	String result;
	bool succeeded = true;
};

struct SuggestionItem
{
	String id;
	String displayText;
	String description;
	String icon;
	String insertText;
	SuggestionType type = SuggestionType::File;
	String objectType;
	int priority = 0;
	String group;
};

struct ToolParameter
{
	String name;
	String type;
	String description;
	bool isRequired = false;
	StringList enumValues;
	bool hasDefaultValue = false;
	String defaultValue;
	bool hasMinimum = false;
	double minimum = 0.0;
	bool hasMaximum = false;
	double maximum = 0.0;
	bool hasMinLength = false;
	int minLength = 0;
	bool hasMaxLength = false;
	int maxLength = 0;
	String pattern;
	String itemsType;
	std::vector<ToolParameter> properties;
	StringList requiredProperties;
};

struct ToolParameterSchema
{
	String type;
	StringList required;
	std::vector<ToolParameter> properties;
};

struct ChatResponse
{
	bool success = false;
	String content;
	String errorMessage;
	Usage usage;
	String requestId;
	String modelUsed;
	std::int64_t processingTimeMs = 0;
	std::vector<ToolCallRecord> toolCalls;
	bool isStreaming = false;
	String stopReason;
};

struct ChatProgress
{
	ChatProgressKind kind = ChatProgressKind::Content;
	String sessionId;
	String content;
	String agentSessionId;
	String agentName;
};

struct CreateSessionRequest
{
	String name;
	ChatMode mode = ChatMode::Ask;
};

// -----------------------------------------------------------------------------
// Agent / ACP 相关
// -----------------------------------------------------------------------------

struct AgentAttachment
{
	AgentAttachmentKind kind = AgentAttachmentKind::File;
	String name;
	String filePath;
	String content;
};

struct AgentChatInput
{
	String text;
	std::vector<AgentAttachment> attachments;
};

struct AgentChatOptions
{
	String modelId;
	String systemPromptAppend;
	AgentPermissionPolicy permissionPolicy = AgentPermissionPolicy::Full;
	bool enableTools = true;
	String profileId;
	ChatMode chatMode = ChatMode::Unknown;
	int promptTimeoutMinutes = 0;
};

struct AgentConnectResult
{
	bool success = false;
	AgentFailureKind failureKind = AgentFailureKind::None;
	int httpStatusCode = 0;
	String sessionId;
	String agentName;
	bool resumedFromHistory = false;
	String errorMessage;
};

struct AgentModelInfo
{
	String id;
	String name;
	String description;
};

struct AgentChatInfo
{
	bool isConnected = false;
	String agentName;
	String sessionId;
	String profileId;
	std::vector<AgentModelInfo> models;
	String currentModelId;
	String currentModelName;
	String preferredModelId;
	bool autoApprovalActive = false;
};

struct AgentFileDiff
{
	String path;
	String oldText;
	String newText;
	bool isNewFile = false;
};

struct AgentToolStep
{
	String title;
	String kind = L"other";
	bool failed = false;
	String error;
	StringList paths;
	std::vector<AgentFileDiff> diffs;
};

struct AgentToolStepStarted
{
	String toolCallId;
	String title;
	String kind = L"other";
	StringList paths;
};

struct AgentPermissionRequest
{
	String requestId;
	String toolTitle;
	String rawToolTitle;
	String detail;
	String fullText;
	StringList options;
	StringList optionNames;
	bool isPlanApproval = false;
	String planText;
	String approveAutoOptionId;
	String approveManualOptionId;
	String rejectOptionId;
	String category = L"other";
	bool isWrite = false;
	bool isDelete = false;
	StringList paths;
	bool pathsResolved = false;
	bool outsideWorkDirectory = false;
	bool snapshotCreated = false;
	bool autoApprovedAsReadOnly = false;
};

struct AgentElicitationRequest
{
	String requestId;
	String message;
	String schemaJson;
	String toolCallId;
};

struct AgentTurnResult
{
	String modelName;
	std::uint64_t contextUsed = 0;
	std::uint64_t contextSize = 0;
	bool hasCost = false;
	double cost = 0.0;
	String costCurrency;
	String snapshotBatchId;
};

struct AgentAvailability
{
	String agentName;
	AgentAvailabilityKind kind = AgentAvailabilityKind::Unknown;
	String message;

	bool IsReady() const { return kind == AgentAvailabilityKind::Ready; }
};

// -----------------------------------------------------------------------------
// 配置与设置
// -----------------------------------------------------------------------------

struct ChatSettings
{
	bool showThinking = true;
	int promptTimeoutMinutes = 3;
};

struct CodeCompletionSettings
{
	bool enabled = true;
	bool autoTriggerEnabled = true;
	String model;
	bool disableThinking = true;
	bool preferFastModel = true;
};

struct NetworkDataSettings
{
	String proxy;
	String npmRegistry;
	String nodeMirror;
};

struct PermissionsSettings
{
	AcpApprovalTier tier = AcpApprovalTier::Smart;
};

struct AgentRuntimeState
{
	RuntimeSource source = RuntimeSource::Managed;
	String nodePath;
	String nodeVersion;
	String nodeStamp;
	String entryPath;
	String packageVersion;
	String executablePath;
	bool hasRuntimeMode = false;
	AgentRuntimeMode runtimeMode = AgentRuntimeMode::Npm;
	std::int64_t lastVerifiedUtcMs = 0;
	std::int64_t npmLastVerifiedUtcMs = 0;
	std::int64_t executableLastVerifiedUtcMs = 0;
};

struct AgentConfigInfo
{
	String name;
	bool isDefault = false;
	String fileName;
	String arguments;
	String model;
	String executablePath;
	StringMap environmentVariables;
	StringList secretVariableNames;
	AgentRuntimeState runtime;
};

struct McpServerConfig
{
	String name;
	bool isBuiltIn = false;
	String type;
	String command;
	String url;
	StringList args;
	StringMap env;
	StringList disabledTools;
};

struct SkillItem
{
	String name;
	bool enabled = false;
	String directory;
	String skillFile;
};

struct SkillConfig
{
	String directory;
	String description;
	std::vector<SkillItem> skills;
};

struct PromptTemplate
{
	String id;
	String title;
	String content;
};

struct ModeOptionInfo
{
	String mode;
	String displayName;
	String description;
	String placeholder;
};

struct AgentUserInfo
{
	String agentName;
	String model;
	String provider;
	String displayName;
};

// -----------------------------------------------------------------------------
// IDE 上下文与 PB 操作
// -----------------------------------------------------------------------------

struct IdeContextInfo
{
	String targetPath;
	bool hasActiveWindow = false;
	bool hasActiveEditor = false;
	bool isCodeEditor = false;
	String workspace;
	String objectName;
	String entryName;
	String signature;
	String returnCodes;
	String code;
	int lineCount = 0;
	int lineStart = 0;
	int lineEnd = 0;
	bool dirty = false;
	String hash;
	String compileErrors;
	String selectedText;
	bool hasSelection = false;
	String outputText;
};

struct PbObjectItem
{
	String library;
	String name;
	String type;
};

struct DataWindowItem
{
	String library;
	String name;
};

struct FunctionEventItem
{
	String name;
	String kind;
};

} } }

#endif // TANG_AI_CONTRACTS_MODELS_H
