/*@file
*************************************************************************
模块:  AI
文件:  TangAgentSettings.cpp
功能:  Agent 配置服务实现
作者:  tangweichao, 2026.12.17
************************************************************************/

#include "TangAgentSettings.h"
#include "TangAIEncoding.h"
#include "TangAIJsonConvert.h"

namespace Tang { namespace AI { namespace Configuration {

namespace {

bool HasRuntimeData(const Contracts::AgentRuntimeState& runtime)
{
	return runtime.source != Contracts::RuntimeSource::Managed || !runtime.nodePath.empty() ||
		!runtime.nodeVersion.empty() || !runtime.nodeStamp.empty() || !runtime.entryPath.empty() ||
		!runtime.packageVersion.empty() || !runtime.executablePath.empty() || runtime.hasRuntimeMode ||
		runtime.lastVerifiedUtcMs != 0 || runtime.npmLastVerifiedUtcMs != 0 || runtime.executableLastVerifiedUtcMs != 0;
}

} // namespace

AgentSettingsService::AgentSettingsService(Common::JsonSettingsStore& store, const Contracts::String& defaultAgent)
	: m_store(store)
	, m_defaultAgent(defaultAgent)
{
}

Json::Value AgentSettingsService::LoadAgentsSection() const
{
	Json::Value section = m_store.GetSection(L"Agents");
	if (section.kind() != Json::Value::Object)
	{
		section = Json::Value::object();
	}
	if (!Common::JsonGetMember(section, "Items"))
	{
		section.set("Items", Json::Value::object());
	}
	return section;
}

std::vector<Contracts::AgentConfigInfo> AgentSettingsService::GetAgents() const
{
	std::lock_guard<std::mutex> lock(m_mutex);
	std::vector<Contracts::AgentConfigInfo> result;
	const Json::Value section = LoadAgentsSection();
	const Contracts::String defaultAgent = Common::JsonGetString(section, "DefaultAgent", m_defaultAgent);
	if (const Json::Value* items = Common::JsonGetMember(section, "Items"))
	{
		if (items->kind() == Json::Value::Object)
		{
			const auto& keys = items->keys();
			const auto& values = items->values();
			for (size_t i = 0; i < keys.size() && i < values.size(); ++i)
			{
				const Json::Value& item = values[i];
				if (item.kind() != Json::Value::Object) continue;
				Contracts::AgentConfigInfo config;
				config.name = Common::Utf8ToWide(keys[i]);
				config.isDefault = Common::EqualsIgnoreCase(config.name, defaultAgent);
				config.fileName = Common::JsonGetString(item, "FileName", Contracts::String());
				config.arguments = Common::JsonGetString(item, "Arguments", Contracts::String());
				config.model = Common::JsonGetString(item, "Model", Contracts::String());
				config.executablePath = Common::JsonGetString(item, "ExecutablePath", Contracts::String());
				if (const Json::Value* env = Common::JsonGetMember(item, "EnvironmentVariables"))
				{
					config.environmentVariables = Common::JsonToStringMap(*env);
				}
				if (const Json::Value* secrets = Common::JsonGetMember(item, "SecretEnvironmentVariables"))
				{
					if (secrets->kind() == Json::Value::Object)
					{
						for (const auto& secretKey : secrets->keys())
						{
							config.secretVariableNames.push_back(Common::Utf8ToWide(secretKey));
						}
					}
				}
				if (const Json::Value* runtime = Common::JsonGetMember(item, "Runtime"))
				{
					Common::FromJson(*runtime, config.runtime);
				}
				result.push_back(config);
			}
		}
	}
	return result;
}

bool AgentSettingsService::SaveAgentConfig(const Contracts::AgentConfigInfo& config, const Contracts::StringMap& secrets)
{
	if (config.name.empty())
	{
		return false;
	}
	std::lock_guard<std::mutex> lock(m_mutex);
	Json::Value section = LoadAgentsSection();
	Json::Value* itemsPtr = section.get("Items");
	if (!itemsPtr || itemsPtr->kind() != Json::Value::Object)
	{
		section.set("Items", Json::Value::object());
		itemsPtr = section.get("Items");
	}
	const std::string itemKey = Common::WideToUtf8(config.name);
	Json::Value item = Json::Value::object();
	if (const Json::Value* existing = itemsPtr->get(itemKey))
	{
		if (existing->kind() == Json::Value::Object) item = *existing;
	}
	if (!config.fileName.empty()) item.set("FileName", Common::JsonFromString(config.fileName));
	if (!config.arguments.empty() || item.get("Arguments") == nullptr)
	{
		item.set("Arguments", Common::JsonFromString(config.arguments));
	}
	if (!config.model.empty()) item.set("Model", Common::JsonFromString(config.model));
	if (!config.executablePath.empty()) item.set("ExecutablePath", Common::JsonFromString(config.executablePath));
	item.set("EnvironmentVariables", Common::JsonFromStringMap(config.environmentVariables));
	if (!secrets.empty())
	{
		Json::Value secretJson = Json::Value::object();
		for (const auto& kv : secrets)
		{
			secretJson.set(Common::WideToUtf8(kv.first), Common::JsonFromString(m_protector.Protect(kv.second)));
		}
		item.set("SecretEnvironmentVariables", secretJson);
	}
	else if (!item.get("SecretEnvironmentVariables"))
	{
		item.set("SecretEnvironmentVariables", Json::Value::object());
	}
	if (HasRuntimeData(config.runtime))
	{
		item.set("Runtime", Common::ToJson(config.runtime));
	}
	itemsPtr->set(itemKey, item);
	if (config.isDefault)
	{
		section.set("DefaultAgent", Common::JsonFromString(config.name));
	}
	return m_store.SaveSection(L"Agents", section);
}

bool AgentSettingsService::SetDefaultAgent(const Contracts::String& agentName)
{
	std::lock_guard<std::mutex> lock(m_mutex);
	Json::Value section = LoadAgentsSection();
	section.set("DefaultAgent", Common::JsonFromString(agentName));
	return m_store.SaveSection(L"Agents", section);
}

} } }
