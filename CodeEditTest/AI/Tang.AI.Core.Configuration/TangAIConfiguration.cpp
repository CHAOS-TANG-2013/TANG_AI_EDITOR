/*@file
*************************************************************************
模块:  AI
文件:  TangAIConfiguration.cpp
功能:  Tang.AI 配置服务门面实现，委托各配置子服务
作者:  tangweichao, 2026.12.17
************************************************************************/

#include "TangAIConfiguration.h"
#include "Common/TangConfigurationFile.h"
#include "General/TangGeneralSettings.h"
#include "Agent/TangAgentSettings.h"
#include "Tool/Mcp/TangMcpConfig.h"
#include "Tool/Skill/TangSkillManager.h"
#include "Prompt/TangPromptTemplates.h"
#include "TangAIConstants.h"
#include "TangAIEncoding.h"

#include <string>
#include <windows.h>

namespace Tang { namespace AI { namespace Configuration {

namespace {

Contracts::String GetEnvString(const wchar_t* name, const Contracts::String& defaultValue)
{
	wchar_t buffer[1024] = { 0 };
	const DWORD length = ::GetEnvironmentVariableW(name, buffer, static_cast<DWORD>(_countof(buffer)));
	if (length == 0 || length >= _countof(buffer))
	{
		return defaultValue;
	}
	return Contracts::String(buffer, length);
}

} // namespace

ConfigurationOptions MakeDefaultOptions(const Contracts::String& appDataRoot, const Contracts::String& workspacePath)
{
	ConfigurationOptions options;
	options.settingsFilePath = Detail::JoinPath(appDataRoot,
		L"Tang\\AI\\" + Contracts::String(Common::GlobalConstants::SettingsFileName));
	options.mcpConfigFilePath = Detail::JoinPath(appDataRoot,
		L"Tang\\" + Contracts::String(Common::GlobalConstants::PBSubFolder) + L"\\" +
		Contracts::String(Common::GlobalConstants::McpConfigFileName));
	options.workspacePath = workspacePath;
	options.globalConfigRoot = GetEnvString(L"USERPROFILE", Contracts::String());
	if (options.globalConfigRoot.empty())
	{
		options.globalConfigRoot = GetEnvString(L"HOME", Contracts::String());
	}
	options.skillAgentType = Contracts::AgentType::ClaudeCode;
	options.defaultAgent = L"ClaudeCode";
	return options;
}

struct ConfigurationService::Impl
{
	explicit Impl(const ConfigurationOptions& configurationOptions)
		: options(configurationOptions)
		, store(configurationOptions.settingsFilePath)
		, general(store)
		, agents(store, configurationOptions.defaultAgent)
		, mcp(configurationOptions.mcpConfigFilePath)
		, skills(configurationOptions.globalConfigRoot, configurationOptions.workspacePath, configurationOptions.skillAgentType)
		, promptTemplates(configurationOptions.workspacePath)
	{
	}

	ConfigurationOptions options;
	Common::JsonSettingsStore store;
	GeneralSettingsService general;
	AgentSettingsService agents;
	McpConfigService mcp;
	SkillManager skills;
	PromptTemplateService promptTemplates;
};

ConfigurationService::ConfigurationService(const ConfigurationOptions& options)
	: m_impl(new Impl(options))
	, m_options(options)
{
}

ConfigurationService::~ConfigurationService() = default;

void ConfigurationService::GetRuntimeSettings(std::function<void(const Contracts::NetworkDataSettings&)> done)
{
	const Contracts::NetworkDataSettings settings = m_impl->general.GetRuntimeSettings();
	if (done) done(settings);
}

void ConfigurationService::SaveRuntimeSettings(const Contracts::NetworkDataSettings& settings, std::function<void(bool)> done)
{
	const bool ok = m_impl->general.SaveRuntimeSettings(settings);
	if (done) done(ok);
}

void ConfigurationService::GetChatSettings(std::function<void(const Contracts::ChatSettings&)> done)
{
	const Contracts::ChatSettings settings = m_impl->general.GetChatSettings();
	if (done) done(settings);
}

void ConfigurationService::SaveChatSettings(const Contracts::ChatSettings& settings, std::function<void(bool)> done)
{
	const bool ok = m_impl->general.SaveChatSettings(settings);
	if (done) done(ok);
}

void ConfigurationService::GetPermissionsSettings(std::function<void(const Contracts::PermissionsSettings&)> done)
{
	const Contracts::PermissionsSettings settings = m_impl->general.GetPermissionsSettings();
	if (done) done(settings);
}

void ConfigurationService::SavePermissionsSettings(const Contracts::PermissionsSettings& settings, std::function<void(bool)> done)
{
	const bool ok = m_impl->general.SavePermissionsSettings(settings);
	if (done) done(ok);
}

void ConfigurationService::GetCodeCompletionSettings(std::function<void(const Contracts::CodeCompletionSettings&)> done)
{
	const Contracts::CodeCompletionSettings settings = m_impl->general.GetCodeCompletionSettings();
	if (done) done(settings);
}

void ConfigurationService::SaveCodeCompletionSettings(const Contracts::CodeCompletionSettings& settings, std::function<void(bool)> done)
{
	const bool ok = m_impl->general.SaveCodeCompletionSettings(settings);
	if (done) done(ok);
}

void ConfigurationService::GetAgents(std::function<void(const std::vector<Contracts::AgentConfigInfo>&)> done)
{
	const std::vector<Contracts::AgentConfigInfo> agents = m_impl->agents.GetAgents();
	if (done) done(agents);
}

void ConfigurationService::SaveAgentConfig(const Contracts::AgentConfigInfo& config, const Contracts::StringMap& secrets,
	std::function<void(bool)> done)
{
	const bool ok = m_impl->agents.SaveAgentConfig(config, secrets);
	if (done) done(ok);
}

void ConfigurationService::SetDefaultAgent(const Contracts::String& agentName, std::function<void(bool)> done)
{
	const bool ok = m_impl->agents.SetDefaultAgent(agentName);
	if (done) done(ok);
}

void ConfigurationService::GetMcpServers(std::function<void(const std::map<Contracts::String, Contracts::McpServerConfig>&)> done)
{
	const std::map<Contracts::String, Contracts::McpServerConfig> servers = m_impl->mcp.GetServers();
	if (done) done(servers);
}

void ConfigurationService::AddOrUpdateMcpServer(const Contracts::String& name, const Contracts::McpServerConfig& config,
	std::function<void(bool)> done)
{
	const bool ok = m_impl->mcp.AddOrUpdateServer(name, config);
	if (done) done(ok);
}

void ConfigurationService::RemoveMcpServer(const Contracts::String& name, std::function<void(bool)> done)
{
	const bool ok = m_impl->mcp.RemoveServer(name);
	if (done) done(ok);
}

void ConfigurationService::GetSkillConfig(Contracts::SkillLevel level, std::function<void(const Contracts::SkillConfig&)> done)
{
	const Contracts::SkillConfig config = m_impl->skills.GetSkillConfig(level);
	if (done) done(config);
}

void ConfigurationService::AddSkill(Contracts::SkillLevel level, const Contracts::String& name,
	std::function<void(bool, const Contracts::SkillItem&)> done)
{
	Contracts::SkillItem item;
	const bool ok = m_impl->skills.AddSkill(level, name, item);
	if (done) done(ok, item);
}

void ConfigurationService::EnableSkill(Contracts::SkillLevel level, const Contracts::String& name, bool enable,
	std::function<void(bool)> done)
{
	const bool ok = m_impl->skills.EnableSkill(level, name, enable);
	if (done) done(ok);
}

void ConfigurationService::DeleteSkill(Contracts::SkillLevel level, const Contracts::String& name,
	std::function<void(bool)> done)
{
	const bool ok = m_impl->skills.DeleteSkill(level, name);
	if (done) done(ok);
}

void ConfigurationService::GetPromptTemplates(const Contracts::String& key,
	std::function<void(const std::vector<Contracts::PromptTemplate>&)> done)
{
	const std::vector<Contracts::PromptTemplate> templates = m_impl->promptTemplates.GetTemplates(key);
	if (done) done(templates);
}

void ConfigurationService::SavePromptTemplates(const Contracts::String& key,
	const std::vector<Contracts::PromptTemplate>& templates, std::function<void(bool)> done)
{
	const bool ok = m_impl->promptTemplates.SaveTemplates(key, templates);
	if (done) done(ok);
}

} } }
