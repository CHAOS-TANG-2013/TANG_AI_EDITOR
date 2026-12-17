/*@file
*************************************************************************
模块:  AI
文件:  TangGeneralSettings.h
功能:  通用设置服务（Chat/Runtime/Permissions/CodeCompletion）
作者:  tangweichao, 2026.12.17
************************************************************************/

#pragma once

#include "TangAISettingsStore.h"
#include "TangAIModels.h"

#ifndef TANG_AI_CONFIGURATION_GENERAL_SETTINGS_H
#define TANG_AI_CONFIGURATION_GENERAL_SETTINGS_H

namespace Tang { namespace AI { namespace Configuration {

class GeneralSettingsService
{
public:
	explicit GeneralSettingsService(Common::JsonSettingsStore& store);

	Contracts::NetworkDataSettings GetRuntimeSettings() const;
	bool SaveRuntimeSettings(const Contracts::NetworkDataSettings& settings);

	Contracts::ChatSettings GetChatSettings() const;
	bool SaveChatSettings(const Contracts::ChatSettings& settings);

	Contracts::PermissionsSettings GetPermissionsSettings() const;
	bool SavePermissionsSettings(const Contracts::PermissionsSettings& settings);

	Contracts::CodeCompletionSettings GetCodeCompletionSettings() const;
	bool SaveCodeCompletionSettings(const Contracts::CodeCompletionSettings& settings);

private:
	Common::JsonSettingsStore& m_store;
};

} } }

#endif // TANG_AI_CONFIGURATION_GENERAL_SETTINGS_H
