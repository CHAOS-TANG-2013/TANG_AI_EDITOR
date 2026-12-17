/*@file
*************************************************************************
模块:  AI
文件:  TangAIConstants.h
功能:  Tang.AI 公共常量定义（模式名、路径、默认值、提示词基础常量）
作者:  tangweichao, 2026.12.17
************************************************************************/

#pragma once

#ifndef TANG_AI_COMMON_CONSTANTS_H
#define TANG_AI_COMMON_CONSTANTS_H

namespace Tang { namespace AI { namespace Common {

struct GlobalConstants
{
	static inline const wchar_t* const BaseUrl = L"https://api.anthropic.com";
	static inline const wchar_t* const DefaultSessionName = L"Default Conversation";

	static inline const wchar_t* const RequestMode_Ask = L"Ask";
	static inline const wchar_t* const RequestMode_Debugger = L"Debug";
	static inline const wchar_t* const RequestMode_Agent = L"Agent";
	static inline const wchar_t* const RequestMode_Plan = L"Plan";

	static inline const wchar_t* const TangSubFolder = L"Tang";
	static inline const wchar_t* const AISubFolder = L"AI";
	static inline const wchar_t* const PBSubFolder = L"PowerBuilder 25.0";
	static inline const wchar_t* const SettingsFileName = L"ai.settings.json";
	static inline const wchar_t* const McpConfigFileName = L"pb.mcp.json";
	static inline const wchar_t* const PromptTemplateFolderName = L"Custom Prompt";
	static inline const wchar_t* const PromptTemplateFileName = L"prompt_templates.json";

	static inline const wchar_t* const TANG_PB_AI_API_KEY = L"TANG_PB_AI_API_KEY";
	static inline const wchar_t* const Template_AI_Agent_Output =
		L"[{0}] Request {3}, Mode: {1}, Model: {2}, Context Tokens: {4}, Context Window Size: {5}, Cost: {6}.";

	static inline const wchar_t* const CompletionSystemPrompt =
		L"You are serving code-completion requests from the PowerBuilder IDE. "
		L"Reply with the requested result only, without explanations or Markdown fences unless asked. "
		L"Do not use tools; answer from the text in the request.";
};

} } }

#endif // TANG_AI_COMMON_CONSTANTS_H
