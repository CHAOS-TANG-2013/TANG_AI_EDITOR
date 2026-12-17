/*@file
*************************************************************************
模块:  AI
文件:  TangAIConfiguration.h
功能:  Tang.AI 配置服务（通用设置、Agent、MCP、Skill、提示词模板）
作者:  tangweichao, 2026.12.17
************************************************************************/

#pragma once

#include <memory>
#include <mutex>
#include <string>
#include "IAIConfigurationClient.h"
#include "TangAISettingsStore.h"

#ifndef TANG_AI_CONFIGURATION_H
#define TANG_AI_CONFIGURATION_H

namespace Tang { namespace AI { namespace Configuration {

struct ConfigurationOptions
{
	// 用户级 ai.settings.json 路径。
	Contracts::String settingsFilePath;
	// 用户级 pb.mcp.json 路径。
	Contracts::String mcpConfigFilePath;
	// 当前工作区/解决方案目录，用于解决方案级 Skill 与 Custom Prompt。
	Contracts::String workspacePath;
	// 用户主目录，用于全局 Skill（<globalConfigRoot>\.claude 或 .kilo）。
	Contracts::String globalConfigRoot;
	Contracts::AgentType skillAgentType = Contracts::AgentType::ClaudeCode;
	Contracts::String defaultAgent = L"ClaudeCode";
};

ConfigurationOptions MakeDefaultOptions(const Contracts::String& appDataRoot, const Contracts::String& workspacePath);

// 实现 IConfigurationClient 的本地配置服务，回调在当前调用线程同步触发。
class ConfigurationService : public Contracts::IConfigurationClient
{
public:
	explicit ConfigurationService(const ConfigurationOptions& options);
	~ConfigurationService() override;

	const ConfigurationOptions& Options() const { return m_options; }

	// 通用设置
	void GetRuntimeSettings(std::function<void(const Contracts::NetworkDataSettings&)> done) override;
	void SaveRuntimeSettings(const Contracts::NetworkDataSettings& settings, std::function<void(bool)> done) override;
	void GetChatSettings(std::function<void(const Contracts::ChatSettings&)> done) override;
	void SaveChatSettings(const Contracts::ChatSettings& settings, std::function<void(bool)> done) override;
	void GetPermissionsSettings(std::function<void(const Contracts::PermissionsSettings&)> done) override;
	void SavePermissionsSettings(const Contracts::PermissionsSettings& settings, std::function<void(bool)> done) override;
	void GetCodeCompletionSettings(std::function<void(const Contracts::CodeCompletionSettings&)> done) override;
	void SaveCodeCompletionSettings(const Contracts::CodeCompletionSettings& settings, std::function<void(bool)> done) override;

	// Agent 设置
	void GetAgents(std::function<void(const std::vector<Contracts::AgentConfigInfo>&)> done) override;
	void SaveAgentConfig(const Contracts::AgentConfigInfo& config, const Contracts::StringMap& secrets,
		std::function<void(bool)> done) override;
	void SetDefaultAgent(const Contracts::String& agentName, std::function<void(bool)> done) override;

	// MCP 服务设置
	void GetMcpServers(std::function<void(const std::map<Contracts::String, Contracts::McpServerConfig>&)> done) override;
	void AddOrUpdateMcpServer(const Contracts::String& name, const Contracts::McpServerConfig& config,
		std::function<void(bool)> done) override;
	void RemoveMcpServer(const Contracts::String& name, std::function<void(bool)> done) override;

	// Skill 设置
	void GetSkillConfig(Contracts::SkillLevel level, std::function<void(const Contracts::SkillConfig&)> done) override;
	void AddSkill(Contracts::SkillLevel level, const Contracts::String& name,
		std::function<void(bool, const Contracts::SkillItem&)> done) override;
	void EnableSkill(Contracts::SkillLevel level, const Contracts::String& name, bool enable,
		std::function<void(bool)> done) override;
	void DeleteSkill(Contracts::SkillLevel level, const Contracts::String& name,
		std::function<void(bool)> done) override;

	// 提示词模板
	void GetPromptTemplates(const Contracts::String& key,
		std::function<void(const std::vector<Contracts::PromptTemplate>&)> done) override;
	void SavePromptTemplates(const Contracts::String& key, const std::vector<Contracts::PromptTemplate>& templates,
		std::function<void(bool)> done) override;

private:
	struct Impl;
	std::unique_ptr<Impl> m_impl;
	ConfigurationOptions m_options;
};

} } }

#endif // TANG_AI_CONFIGURATION_H
