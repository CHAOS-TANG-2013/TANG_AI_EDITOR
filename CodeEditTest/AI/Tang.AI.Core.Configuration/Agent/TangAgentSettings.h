/*@file
*************************************************************************
模块:  AI
文件:  TangAgentSettings.h
功能:  Agent 配置服务（默认 Agent、用户配置、加密环境变量、Runtime 状态）
作者:  tangweichao, 2026.12.17
************************************************************************/

#pragma once

#include <mutex>
#include <vector>
#include "TangAISettingsStore.h"
#include "TangAIModels.h"

#ifndef TANG_AI_CONFIGURATION_AGENT_SETTINGS_H
#define TANG_AI_CONFIGURATION_AGENT_SETTINGS_H

namespace Tang { namespace AI { namespace Configuration {

class AgentSettingsService
{
public:
	AgentSettingsService(Common::JsonSettingsStore& store, const Contracts::String& defaultAgent);

	std::vector<Contracts::AgentConfigInfo> GetAgents() const;
	bool SaveAgentConfig(const Contracts::AgentConfigInfo& config, const Contracts::StringMap& secrets);
	bool SetDefaultAgent(const Contracts::String& agentName);

private:
	Json::Value LoadAgentsSection() const;

	mutable std::mutex m_mutex;
	Common::JsonSettingsStore& m_store;
	Common::WindowsSecretProtector m_protector;
	Contracts::String m_defaultAgent;
};

} } }

#endif // TANG_AI_CONFIGURATION_AGENT_SETTINGS_H
