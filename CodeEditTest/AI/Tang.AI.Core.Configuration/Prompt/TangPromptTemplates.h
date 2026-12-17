/*@file
*************************************************************************
模块:  AI
文件:  TangPromptTemplates.h
功能:  Prompt Template 配置读写服务（按模式 key 存储）
作者:  tangweichao, 2026.12.17
************************************************************************/

#pragma once

#include <mutex>
#include <vector>
#include "TangAITypes.h"
#include "TangAIModels.h"

#ifndef TANG_AI_CONFIGURATION_PROMPT_TEMPLATES_H
#define TANG_AI_CONFIGURATION_PROMPT_TEMPLATES_H

namespace Tang { namespace AI { namespace Configuration {

class PromptTemplateService
{
public:
	explicit PromptTemplateService(const Contracts::String& workspacePath);

	std::vector<Contracts::PromptTemplate> GetTemplates(const Contracts::String& key) const;
	bool SaveTemplates(const Contracts::String& key, const std::vector<Contracts::PromptTemplate>& templates);

private:
	Contracts::String GetFilePath() const;

	mutable std::mutex m_mutex;
	Contracts::String m_workspacePath;
};

} } }

#endif // TANG_AI_CONFIGURATION_PROMPT_TEMPLATES_H
