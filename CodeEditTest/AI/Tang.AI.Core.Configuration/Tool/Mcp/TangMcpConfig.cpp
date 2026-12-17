/*@file
*************************************************************************
模块:  AI
文件:  TangMcpConfig.cpp
功能:  MCP Server 配置读写服务实现
作者:  tangweichao, 2026.12.17
************************************************************************/

#include "TangMcpConfig.h"
#include "Common/TangConfigurationFile.h"
#include "TangAIEncoding.h"
#include "TangAIJsonConvert.h"

namespace Tang { namespace AI { namespace Configuration {

McpConfigService::McpConfigService(const Contracts::String& configFilePath)
	: m_configFilePath(configFilePath)
{
}

std::map<Contracts::String, Contracts::McpServerConfig> McpConfigService::GetServers() const
{
	std::lock_guard<std::mutex> lock(m_mutex);
	std::map<Contracts::String, Contracts::McpServerConfig> result;
	Json::Value root;
	if (Detail::LoadJsonObject(m_configFilePath, root))
	{
		if (const Json::Value* servers = Common::JsonGetMember(root, "McpServers"))
		{
			if (servers->kind() == Json::Value::Object)
			{
				const auto& keys = servers->keys();
				const auto& values = servers->values();
				for (size_t i = 0; i < keys.size() && i < values.size(); ++i)
				{
					Contracts::McpServerConfig config;
					if (Common::FromJson(values[i], config))
					{
						config.name = Common::Utf8ToWide(keys[i]);
						result[config.name] = config;
					}
				}
			}
		}
	}
	return result;
}

bool McpConfigService::AddOrUpdateServer(const Contracts::String& name, const Contracts::McpServerConfig& config)
{
	if (name.empty())
	{
		return false;
	}
	std::lock_guard<std::mutex> lock(m_mutex);
	Json::Value root;
	if (!Detail::LoadJsonObject(m_configFilePath, root))
	{
		root = Json::Value::object();
		root.set("ChatMode", Json::Value(0));
		root.set("McpServers", Json::Value::object());
	}
	Json::Value* servers = root.get("McpServers");
	if (!servers || servers->kind() != Json::Value::Object)
	{
		root.set("McpServers", Json::Value::object());
		servers = root.get("McpServers");
	}
	const std::string key = Common::WideToUtf8(name);
	if (const Json::Value* existing = servers->get(key))
	{
		if (Common::JsonGetBool(*existing, "IsBuiltIn", false))
		{
			return false;
		}
	}
	Json::Value persisted = Json::Value::object();
	if (!config.type.empty()) persisted.set("Type", Common::JsonFromString(config.type));
	if (!config.command.empty()) persisted.set("Command", Common::JsonFromString(config.command));
	if (!config.url.empty()) persisted.set("Url", Common::JsonFromString(config.url));
	if (!config.args.empty()) persisted.set("Args", Common::JsonFromStringList(config.args));
	if (!config.env.empty()) persisted.set("Env", Common::JsonFromStringMap(config.env));
	if (!config.disabledTools.empty()) persisted.set("DisabledTools", Common::JsonFromStringList(config.disabledTools));
	servers->set(key, persisted);
	return Detail::SaveJsonObject(m_configFilePath, root);
}

bool McpConfigService::RemoveServer(const Contracts::String& name)
{
	std::lock_guard<std::mutex> lock(m_mutex);
	Json::Value root;
	if (!Detail::LoadJsonObject(m_configFilePath, root))
	{
		return false;
	}
	Json::Value* servers = root.get("McpServers");
	if (!servers || servers->kind() != Json::Value::Object)
	{
		return false;
	}
	Json::Value updated = Json::Value::object();
	const auto& keys = servers->keys();
	const auto& values = servers->values();
	bool found = false;
	for (size_t i = 0; i < keys.size() && i < values.size(); ++i)
	{
		if (Common::EqualsIgnoreCase(Common::Utf8ToWide(keys[i]), name))
		{
			found = true;
			continue;
		}
		updated.set(keys[i], values[i]);
	}
	if (!found)
	{
		return false;
	}
	root.set("McpServers", updated);
	return Detail::SaveJsonObject(m_configFilePath, root);
}

} } }
