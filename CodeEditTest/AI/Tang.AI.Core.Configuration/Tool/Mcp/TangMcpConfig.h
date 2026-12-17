/*@file
*************************************************************************
模块:  AI
文件:  TangMcpConfig.h
功能:  MCP Server 配置读写服务
作者:  tangweichao, 2026.12.17
************************************************************************/

#pragma once

#include <map>
#include <mutex>
#include "TangAITypes.h"
#include "TangAIModels.h"

#ifndef TANG_AI_CONFIGURATION_MCP_CONFIG_H
#define TANG_AI_CONFIGURATION_MCP_CONFIG_H

namespace Tang { namespace AI { namespace Configuration {

class McpConfigService
{
public:
	explicit McpConfigService(const Contracts::String& configFilePath);

	std::map<Contracts::String, Contracts::McpServerConfig> GetServers() const;
	bool AddOrUpdateServer(const Contracts::String& name, const Contracts::McpServerConfig& config);
	bool RemoveServer(const Contracts::String& name);

private:
	mutable std::mutex m_mutex;
	Contracts::String m_configFilePath;
};

} } }

#endif // TANG_AI_CONFIGURATION_MCP_CONFIG_H
