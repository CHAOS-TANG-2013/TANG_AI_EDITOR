/*@file
*************************************************************************
模块:  AI
文件:  TangSkillManager.cpp
功能:  Skill 配置管理实现
作者:  tangweichao, 2026.12.17
************************************************************************/

#include "TangSkillManager.h"
#include "Common/TangConfigurationFile.h"
#include "TangAIEncoding.h"
#include "TangAIJsonConvert.h"

#include <algorithm>
#include <filesystem>
#include <fstream>

namespace Tang { namespace AI { namespace Configuration {

namespace {

bool IsSkillDenied(const Json::Value& settings, const Contracts::String& skillName)
{
	const Contracts::String target = L"skill(" + skillName + L")";
	if (const Json::Value* permissions = Common::JsonGetMember(settings, "permissions"))
	{
		if (const Json::Value* deny = Common::JsonGetMember(*permissions, "deny"))
		{
			if (const auto* array = deny->getAsArray())
			{
				for (const auto& item : *array)
				{
					if (const std::string* text = item.getAsString())
					{
						if (Common::EqualsIgnoreCase(Common::Utf8ToWide(*text), target))
						{
							return true;
						}
					}
				}
			}
		}
	}
	return false;
}

bool SkillExistsInConfigDir(const Contracts::String& configDir, const Contracts::String& skillName)
{
	const std::filesystem::path skillDir = std::filesystem::path(Detail::JoinPath(Detail::JoinPath(configDir, L"skills"), skillName));
	std::error_code ec;
	return std::filesystem::exists(skillDir, ec) && std::filesystem::is_directory(skillDir, ec);
}

} // namespace

SkillManager::SkillManager(const Contracts::String& globalConfigRoot, const Contracts::String& workspacePath,
	Contracts::AgentType agentType)
	: m_globalConfigRoot(globalConfigRoot)
	, m_workspacePath(workspacePath)
	, m_agentType(agentType)
{
}

Contracts::String SkillManager::GetConfigDir(Contracts::SkillLevel level) const
{
	const Contracts::String root = level == Contracts::SkillLevel::Global ? m_globalConfigRoot : m_workspacePath;
	const Contracts::String agentDir = m_agentType == Contracts::AgentType::KiloCode ? L".kilo" : L".claude";
	return Detail::JoinPath(root, agentDir);
}

Contracts::SkillConfig SkillManager::GetSkillConfig(Contracts::SkillLevel level) const
{
	std::lock_guard<std::mutex> lock(m_mutex);
	Contracts::SkillConfig config;
	const Contracts::String configDir = GetConfigDir(level);
	const Contracts::String skillDir = Detail::JoinPath(configDir, L"skills");
	std::error_code ec;
	std::filesystem::create_directories(std::filesystem::path(skillDir), ec);
	config.directory = skillDir;

	Json::Value settings;
	Detail::LoadJsonObject(Detail::JoinPath(configDir, L"settings.json"), settings);

	if (std::filesystem::exists(std::filesystem::path(skillDir), ec))
	{
		for (const auto& entry : std::filesystem::directory_iterator(std::filesystem::path(skillDir), ec))
		{
			if (ec) break;
			if (!entry.is_directory(ec)) continue;
			const std::filesystem::path skillFile = entry.path() / L"SKILL.md";
			if (!std::filesystem::exists(skillFile, ec)) continue;
			Contracts::SkillItem item;
			item.name = entry.path().filename().wstring();
			item.directory = entry.path().wstring();
			item.skillFile = skillFile.wstring();
			item.enabled = !IsSkillDenied(settings, item.name);
			config.skills.push_back(item);
		}
		std::sort(config.skills.begin(), config.skills.end(), [](const Contracts::SkillItem& a, const Contracts::SkillItem& b)
		{
			return Common::ToLowerAscii(a.name) < Common::ToLowerAscii(b.name);
		});
	}
	return config;
}

bool SkillManager::AddSkill(Contracts::SkillLevel level, const Contracts::String& name, Contracts::SkillItem& outItem)
{
	outItem = Contracts::SkillItem();
	if (name.empty() || name.find(L'\\') != Contracts::String::npos || name.find(L'/') != Contracts::String::npos)
	{
		return false;
	}
	std::lock_guard<std::mutex> lock(m_mutex);
	const Contracts::String globalDir = GetConfigDir(Contracts::SkillLevel::Global);
	const Contracts::String solutionDir = GetConfigDir(Contracts::SkillLevel::Solution);
	if (SkillExistsInConfigDir(globalDir, name) || SkillExistsInConfigDir(solutionDir, name))
	{
		return false;
	}
	const Contracts::String configDir = GetConfigDir(level);
	const std::filesystem::path dir = std::filesystem::path(Detail::JoinPath(Detail::JoinPath(configDir, L"skills"), name));
	std::error_code ec;
	std::filesystem::create_directories(dir, ec);
	const std::filesystem::path file = dir / L"SKILL.md";
	{
		std::ofstream stream(file, std::ios::binary | std::ios::trunc);
		const std::string content = "# " + Common::WideToUtf8(name) + "\r\n";
		stream.write(content.data(), static_cast<std::streamsize>(content.size()));
	}
	outItem.name = name;
	outItem.directory = dir.wstring();
	outItem.skillFile = file.wstring();
	outItem.enabled = true;
	return std::filesystem::exists(file, ec);
}

bool SkillManager::EnableSkill(Contracts::SkillLevel level, const Contracts::String& name, bool enable)
{
	std::lock_guard<std::mutex> lock(m_mutex);
	const Contracts::String configDir = GetConfigDir(level);
	const Contracts::String settingsPath = Detail::JoinPath(configDir, L"settings.json");
	Json::Value root;
	const bool hadFile = Detail::LoadJsonObject(settingsPath, root);
	if (!hadFile) root = Json::Value::object();
	Json::Value* permissionsPtr = root.get("permissions");
	if (!permissionsPtr || permissionsPtr->kind() != Json::Value::Object)
	{
		root.set("permissions", Json::Value::object());
		permissionsPtr = root.get("permissions");
	}
	Json::Value denyArray = Json::Value::array();
	if (const Json::Value* existingDeny = permissionsPtr->get("deny"))
	{
		if (existingDeny->kind() == Json::Value::Array) denyArray = *existingDeny;
	}
	const Contracts::String target = L"skill(" + name + L")";
	Json::Value updated = Json::Value::array();
	bool found = false;
	if (const auto* array = denyArray.getAsArray())
	{
		for (const auto& entry : *array)
		{
			bool matches = false;
			if (const std::string* text = entry.getAsString())
			{
				matches = Common::EqualsIgnoreCase(Common::Utf8ToWide(*text), target);
			}
			if (matches)
			{
				found = true;
				if (enable) continue;
			}
			updated.push_back(entry);
		}
	}
	if (!enable && !found)
	{
		updated.push_back(Common::JsonFromString(target));
		found = true;
	}
	permissionsPtr->set("deny", updated);
	if (!hadFile && enable)
	{
		return false;
	}
	return Detail::SaveJsonObject(settingsPath, root);
}

bool SkillManager::DeleteSkill(Contracts::SkillLevel level, const Contracts::String& name)
{
	std::lock_guard<std::mutex> lock(m_mutex);
	const Contracts::String configDir = GetConfigDir(level);
	const std::filesystem::path dir = std::filesystem::path(Detail::JoinPath(Detail::JoinPath(configDir, L"skills"), name));
	std::error_code ec;
	if (!std::filesystem::exists(dir, ec) || !std::filesystem::is_directory(dir, ec))
	{
		return false;
	}
	std::filesystem::remove_all(dir, ec);
	return !ec;
}

} } }
