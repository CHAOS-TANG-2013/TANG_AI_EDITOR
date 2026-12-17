/*@file
*************************************************************************
模块:  AI
文件:  TangPromptTemplates.cpp
功能:  Prompt Template 配置读写服务实现
作者:  tangweichao, 2026.12.17
************************************************************************/

#include "TangPromptTemplates.h"
#include "Common/TangConfigurationFile.h"
#include "TangAIConstants.h"
#include "TangAIEncoding.h"
#include "TangAIJsonConvert.h"

namespace Tang { namespace AI { namespace Configuration {

PromptTemplateService::PromptTemplateService(const Contracts::String& workspacePath)
	: m_workspacePath(workspacePath)
{
}

Contracts::String PromptTemplateService::GetFilePath() const
{
	return Detail::JoinPath(m_workspacePath,
		Contracts::String(Common::GlobalConstants::PromptTemplateFolderName) + L"\\" +
		Contracts::String(Common::GlobalConstants::PromptTemplateFileName));
}

std::vector<Contracts::PromptTemplate> PromptTemplateService::GetTemplates(const Contracts::String& key) const
{
	std::lock_guard<std::mutex> lock(m_mutex);
	std::vector<Contracts::PromptTemplate> result;
	Json::Value root;
	if (Detail::LoadJsonObject(GetFilePath(), root))
	{
		if (const Json::Value* templates = Common::JsonGetMember(root, Common::WideToUtf8(key).c_str()))
		{
			Common::FromJson(*templates, result);
		}
	}
	return result;
}

bool PromptTemplateService::SaveTemplates(const Contracts::String& key, const std::vector<Contracts::PromptTemplate>& templates)
{
	std::lock_guard<std::mutex> lock(m_mutex);
	const Contracts::String path = GetFilePath();
	Json::Value root;
	if (!Detail::LoadJsonObject(path, root)) root = Json::Value::object();
	root.set(Common::WideToUtf8(key), Common::ToJson(templates));
	return Detail::SaveJsonObject(path, root);
}

} } }
