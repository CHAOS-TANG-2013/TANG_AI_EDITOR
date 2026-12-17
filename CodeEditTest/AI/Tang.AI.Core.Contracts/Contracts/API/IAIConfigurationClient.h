/*@file
*************************************************************************
模块:  AI
文件:  TangAIConfigurationClient.h
功能:  Tang.AI 配置客户端契约接口（通用设置、Agent、MCP、Skill、提示词模板）
作者:  tangweichao, 2026.12.17
************************************************************************/

#pragma once

#include <functional>
#include <map>
#include "../TangAIModels.h"

#ifndef TANG_AI_CONTRACTS_CONFIGURATION_CLIENT_H
#define TANG_AI_CONTRACTS_CONFIGURATION_CLIENT_H

namespace Tang { namespace AI { namespace Contracts {

class IConfigurationClient
{
public:
	virtual ~IConfigurationClient() {}

	// 通用设置
	virtual void GetRuntimeSettings(std::function<void(const NetworkDataSettings&)> done) = 0;
	virtual void SaveRuntimeSettings(const NetworkDataSettings& settings, std::function<void(bool)> done) = 0;
	virtual void GetChatSettings(std::function<void(const ChatSettings&)> done) = 0;
	virtual void SaveChatSettings(const ChatSettings& settings, std::function<void(bool)> done) = 0;
	virtual void GetPermissionsSettings(std::function<void(const PermissionsSettings&)> done) = 0;
	virtual void SavePermissionsSettings(const PermissionsSettings& settings, std::function<void(bool)> done) = 0;
	virtual void GetCodeCompletionSettings(std::function<void(const CodeCompletionSettings&)> done) = 0;
	virtual void SaveCodeCompletionSettings(const CodeCompletionSettings& settings, std::function<void(bool)> done) = 0;

	// Agent 设置
	virtual void GetAgents(std::function<void(const std::vector<AgentConfigInfo>&)> done) = 0;
	virtual void SaveAgentConfig(const AgentConfigInfo& config, const StringMap& secrets,
		std::function<void(bool)> done) = 0;
	virtual void SetDefaultAgent(const String& agentName, std::function<void(bool)> done) = 0;

	// MCP 服务设置
	virtual void GetMcpServers(std::function<void(const std::map<String, McpServerConfig>&)> done) = 0;
	virtual void AddOrUpdateMcpServer(const String& name, const McpServerConfig& config,
		std::function<void(bool)> done) = 0;
	virtual void RemoveMcpServer(const String& name, std::function<void(bool)> done) = 0;

	// Skill 设置
	virtual void GetSkillConfig(SkillLevel level, std::function<void(const SkillConfig&)> done) = 0;
	virtual void AddSkill(SkillLevel level, const String& name,
		std::function<void(bool, const SkillItem&)> done) = 0;
	virtual void EnableSkill(SkillLevel level, const String& name, bool enable,
		std::function<void(bool)> done) = 0;
	virtual void DeleteSkill(SkillLevel level, const String& name, std::function<void(bool)> done) = 0;

	// 提示词模板
	virtual void GetPromptTemplates(const String& key,
		std::function<void(const std::vector<PromptTemplate>&)> done) = 0;
	virtual void SavePromptTemplates(const String& key, const std::vector<PromptTemplate>& templates,
		std::function<void(bool)> done) = 0;
};

} } }

#endif // TANG_AI_CONTRACTS_CONFIGURATION_CLIENT_H
