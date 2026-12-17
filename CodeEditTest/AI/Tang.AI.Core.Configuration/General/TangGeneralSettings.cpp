/*@file
*************************************************************************
模块:  AI
文件:  TangGeneralSettings.cpp
功能:  通用设置服务实现（Chat/Runtime/Permissions/CodeCompletion）
作者:  tangweichao, 2026.12.17
************************************************************************/

#include "TangGeneralSettings.h"
#include "TangAIJsonConvert.h"

namespace Tang { namespace AI { namespace Configuration {

GeneralSettingsService::GeneralSettingsService(Common::JsonSettingsStore& store)
	: m_store(store)
{
}

Contracts::NetworkDataSettings GeneralSettingsService::GetRuntimeSettings() const
{
	Contracts::NetworkDataSettings settings;
	const Json::Value section = m_store.GetSection(L"Runtime");
	if (section.kind() == Json::Value::Object) Common::FromJson(section, settings);
	return settings;
}

bool GeneralSettingsService::SaveRuntimeSettings(const Contracts::NetworkDataSettings& settings)
{
	return m_store.SaveSection(L"Runtime", Common::ToJson(settings));
}

Contracts::ChatSettings GeneralSettingsService::GetChatSettings() const
{
	Contracts::ChatSettings settings;
	const Json::Value section = m_store.GetSection(L"Chat");
	if (section.kind() == Json::Value::Object) Common::FromJson(section, settings);
	return settings;
}

bool GeneralSettingsService::SaveChatSettings(const Contracts::ChatSettings& settings)
{
	return m_store.SaveSection(L"Chat", Common::ToJson(settings));
}

Contracts::PermissionsSettings GeneralSettingsService::GetPermissionsSettings() const
{
	Contracts::PermissionsSettings settings;
	const Json::Value section = m_store.GetSection(L"PermissionApproval");
	if (section.kind() == Json::Value::Object) Common::FromJson(section, settings);
	return settings;
}

bool GeneralSettingsService::SavePermissionsSettings(const Contracts::PermissionsSettings& settings)
{
	return m_store.SaveSection(L"PermissionApproval", Common::ToJson(settings));
}

Contracts::CodeCompletionSettings GeneralSettingsService::GetCodeCompletionSettings() const
{
	Contracts::CodeCompletionSettings settings;
	const Json::Value section = m_store.GetSection(L"CodeCompletion");
	if (section.kind() == Json::Value::Object) Common::FromJson(section, settings);
	return settings;
}

bool GeneralSettingsService::SaveCodeCompletionSettings(const Contracts::CodeCompletionSettings& settings)
{
	return m_store.SaveSection(L"CodeCompletion", Common::ToJson(settings));
}

} } }
