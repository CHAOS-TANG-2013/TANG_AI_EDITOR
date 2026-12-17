/*@file
*************************************************************************
模块:  AI
文件:  TangSkillManager.h
功能:  Skill 配置管理（全局/解决方案级 Skill 枚举、启用禁用、增删）
作者:  tangweichao, 2026.12.17
************************************************************************/

#pragma once

#include <mutex>
#include "TangAITypes.h"
#include "TangAIModels.h"

#ifndef TANG_AI_CONFIGURATION_SKILL_MANAGER_H
#define TANG_AI_CONFIGURATION_SKILL_MANAGER_H

namespace Tang { namespace AI { namespace Configuration {

class SkillManager
{
public:
	SkillManager(const Contracts::String& globalConfigRoot, const Contracts::String& workspacePath,
		Contracts::AgentType agentType);

	Contracts::SkillConfig GetSkillConfig(Contracts::SkillLevel level) const;
	bool AddSkill(Contracts::SkillLevel level, const Contracts::String& name, Contracts::SkillItem& outItem);
	bool EnableSkill(Contracts::SkillLevel level, const Contracts::String& name, bool enable);
	bool DeleteSkill(Contracts::SkillLevel level, const Contracts::String& name);

private:
	Contracts::String GetConfigDir(Contracts::SkillLevel level) const;

	mutable std::mutex m_mutex;
	Contracts::String m_globalConfigRoot;
	Contracts::String m_workspacePath;
	Contracts::AgentType m_agentType;
};

} } }

#endif // TANG_AI_CONFIGURATION_SKILL_MANAGER_H
