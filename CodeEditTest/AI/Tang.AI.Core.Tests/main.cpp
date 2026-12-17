/*@file
*************************************************************************
模块:  AI
文件:  main.cpp
功能:  Tang.AI Stage 2 基础层对照测试（JSON、设置存储、日志、配置、附件）
作者:  tangweichao, 2026.12.17
************************************************************************/

#include "TangAICommon.h"
#include "TangAIConfiguration.h"
#include "IAIConfigurationClient.h"

#include <windows.h>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace Tang::AI;
using namespace Tang::AI::Common;
using namespace Tang::AI::Contracts;
using namespace Tang::AI::Configuration;

namespace {

int g_failed = 0;

void Check(bool condition, const char* name)
{
	if (condition)
	{
		std::cout << "[PASS] " << name << std::endl;
	}
	else
	{
		++g_failed;
		std::cout << "[FAIL] " << name << std::endl;
	}
}

std::string ReadFileRaw(const String& path)
{
	std::ifstream stream(std::filesystem::path(path), std::ios::binary);
	if (!stream) return std::string();
	std::ostringstream buffer;
	buffer << stream.rdbuf();
	return buffer.str();
}

String TestRootDir()
{
	wchar_t tempPath[MAX_PATH] = { 0 };
	::GetTempPathW(MAX_PATH, tempPath);
	const String dir = String(tempPath) + L"TangAICoreTests_" + std::to_wstring(static_cast<unsigned long>(::GetCurrentProcessId()));
	std::error_code ec;
	std::filesystem::remove_all(std::filesystem::path(dir), ec);
	std::filesystem::create_directories(std::filesystem::path(dir), ec);
	return dir;
}

void TestJson()
{
	ChatSettings chat;
	chat.showThinking = false;
	chat.promptTimeoutMinutes = 7;
	Json::Value json = ToJson(chat);
	std::string error;
	auto parsed = Json::parse(Json::serialize(json, true), error);
	Check(parsed && parsed->kind() == Json::Value::Object, "json parse ChatSettings");
	ChatSettings roundTrip;
	Check(FromJson(*parsed, roundTrip) && !roundTrip.showThinking && roundTrip.promptTimeoutMinutes == 7,
		"json roundtrip ChatSettings");

	ChatRequest request;
	request.id = L"req-1";
	request.sessionId = L"sess-1";
	request.mode = ChatMode::Agent;
	request.agentName = L"KiloCode";
	RequestMessage message;
	message.role = MessageRole::User;
	message.content = L"hello";
	message.mode = ChatMode::Agent;
	message.timestampUtcMs = 1790000000000LL;
	request.messages.push_back(message);
	Attachment attachment;
	attachment.fileName = L"a.txt";
	attachment.type = AttachmentType::Code;
	request.attachments.push_back(attachment);
	Json::Value reqJson = ToJson(request);
	auto reqParsed = Json::parse(Json::serialize(reqJson, true), error);
	ChatRequest reqRound;
	Check(reqParsed && FromJson(*reqParsed, reqRound) && reqRound.id == L"req-1" &&
		reqRound.mode == ChatMode::Agent && reqRound.messages.size() == 1 &&
		reqRound.messages[0].content == L"hello" && reqRound.attachments.size() == 1 &&
		reqRound.attachments[0].type == AttachmentType::Code, "json roundtrip ChatRequest");
	Check(ParseIsoTimeUtc(FormatIsoTimeUtc(1790000000123LL)) == 1790000000123LL, "ISO time roundtrip");
}

void TestSettingsStore(const String& root)
{
	const String settingsPath = root + L"\\Tang\\AI\\ai.settings.json";
	JsonSettingsStore store(settingsPath);
	Check(store.GetSection(L"Chat").isNull(), "settings missing section returns Null");

	ChatSettings chat;
	chat.showThinking = false;
	chat.promptTimeoutMinutes = 5;
	Check(store.SaveSection(L"Chat", ToJson(chat)), "settings save section");
	const std::string raw = ReadFileRaw(settingsPath);
	Check(!raw.empty() && raw.find("\"Chat\"") != std::string::npos &&
		raw.find("\"ShowThinking\": false") != std::string::npos, "settings JSON format PascalCase");
	Check(raw.size() < 3 || !(static_cast<unsigned char>(raw[0]) == 0xEF && static_cast<unsigned char>(raw[1]) == 0xBB),
		"settings file UTF-8 without BOM");

	JsonSettingsStore reloaded(settingsPath);
	ChatSettings loaded;
	Check(FromJson(reloaded.GetSection(L"Chat"), loaded) && !loaded.showThinking && loaded.promptTimeoutMinutes == 5,
		"settings reload roundtrip");

	const String corruptPath = root + L"\\corrupt\\ai.settings.json";
	std::filesystem::create_directories(std::filesystem::path(corruptPath).parent_path());
	{
		std::ofstream bad(std::filesystem::path(corruptPath), std::ios::binary);
		bad << "{ bad json";
	}
	JsonSettingsStore corruptStore(corruptPath);
	Check(corruptStore.GetSection(L"Chat").isNull(), "corrupt settings returns Null");
	Check(std::filesystem::exists(std::filesystem::path(corruptPath + L".corrupt")), "corrupt settings backup created");

	const String tolerantPath = root + L"\\tolerant\\ai.settings.json";
	std::filesystem::create_directories(std::filesystem::path(tolerantPath).parent_path());
	{
		std::ofstream file(std::filesystem::path(tolerantPath), std::ios::binary);
		file << "{\n // comment\n \"Chat\": { \"ShowThinking\": false, \"PromptTimeoutMinutes\": 9, },\n}";
	}
	JsonSettingsStore tolerantStore(tolerantPath);
	ChatSettings tolerant;
	Check(FromJson(tolerantStore.GetSection(L"Chat"), tolerant) && !tolerant.showThinking &&
		tolerant.promptTimeoutMinutes == 9, "settings comments/trailing commas tolerated");
}

void TestLogging(const String& root)
{
	const String logDir = root + L"\\logs";
	AppLogOptions options;
	options.directory = logDir;
	options.appName = L"PBAI";
	options.minLevel = LogLevel::Info;
	{
		AppLoggerFactory factory(options);
		auto logger = factory.CreateLogger(L"Tang.AI.UI.MainViewModel");
		{
			LogScope scope = LogContext::BeginScope(L"abc-def-123-456", L"turn-1");
			logger->Debug(L"debug-should-not-write");
			logger->Info(L"hello-log");
			logger->Error(L"boom", L"details-line");
		}
	}
	Check(!LogContext::CurrentLogFilePath().empty(), "log context current log path");
	bool foundLog = false;
	String logContent;
	for (const auto& entry : std::filesystem::directory_iterator(std::filesystem::path(logDir)))
	{
		if (!entry.is_regular_file()) continue;
		const String name = entry.path().filename().wstring();
		if (name.find(L"PBAI-") == 0 && name.find(L".log") != String::npos)
		{
			foundLog = true;
			logContent = Utf8ToWide(ReadFileRaw(entry.path().wstring()));
		}
	}
	Check(foundLog, "log file created");
	Check(logContent.find(L"[Info] [MainViewModel] [sid=abcdef12][turn=turn1] hello-log") != String::npos,
		"log format and context prefix");
	Check(logContent.find(L"debug-should-not-write") == String::npos, "log level filtering");
	Check(logContent.find(L"details-line") != String::npos, "log exception details");
}

void TestConfiguration(const String& root)
{
	ConfigurationOptions options;
	options.settingsFilePath = root + L"\\config\\ai.settings.json";
	options.mcpConfigFilePath = root + L"\\config\\pb.mcp.json";
	options.workspacePath = root + L"\\workspace";
	options.globalConfigRoot = root + L"\\user";
	options.skillAgentType = AgentType::ClaudeCode;
	options.defaultAgent = L"KiloCode";
	std::filesystem::create_directories(std::filesystem::path(options.workspacePath));
	std::filesystem::create_directories(std::filesystem::path(options.globalConfigRoot));

	ConfigurationService service(options);
	ChatSettings chat;
	service.GetChatSettings([&](const ChatSettings& value) { chat = value; });
	Check(chat.showThinking && chat.promptTimeoutMinutes == 3, "config ChatSettings defaults");

	chat.showThinking = false;
	chat.promptTimeoutMinutes = 10;
	bool saved = false;
	service.SaveChatSettings(chat, [&](bool ok) { saved = ok; });
	Check(saved, "config save ChatSettings");
	ChatSettings chatRead;
	service.GetChatSettings([&](const ChatSettings& value) { chatRead = value; });
	Check(!chatRead.showThinking && chatRead.promptTimeoutMinutes == 10, "config ChatSettings roundtrip");

	PermissionsSettings permissions;
	service.GetPermissionsSettings([&](const PermissionsSettings& value) { permissions = value; });
	Check(permissions.tier == AcpApprovalTier::Smart, "config PermissionsSettings default Smart");
	permissions.tier = AcpApprovalTier::FullAuto;
	service.SavePermissionsSettings(permissions, [](bool) {});
	PermissionsSettings permissionsRead;
	service.GetPermissionsSettings([&](const PermissionsSettings& value) { permissionsRead = value; });
	Check(permissionsRead.tier == AcpApprovalTier::FullAuto, "config PermissionsSettings roundtrip");

	AgentConfigInfo agent;
	agent.name = L"KiloCode";
	agent.arguments = L"acp";
	agent.model = L"test-model";
	agent.isDefault = true;
	agent.environmentVariables[L"FOO"] = L"bar";
	agent.runtime.source = RuntimeSource::Existing;
	agent.runtime.hasRuntimeMode = true;
	agent.runtime.runtimeMode = AgentRuntimeMode::Npm;
	agent.runtime.lastVerifiedUtcMs = 1790000000000LL;
	StringMap secrets;
	secrets[L"API_KEY"] = L"secret-value";
	service.SaveAgentConfig(agent, secrets, [](bool) {});
	std::vector<AgentConfigInfo> agents;
	service.GetAgents([&](const std::vector<AgentConfigInfo>& value) { agents = value; });
	Check(agents.size() == 1 && agents[0].name == L"KiloCode" && agents[0].arguments == L"acp" &&
		agents[0].model == L"test-model" && agents[0].isDefault &&
		agents[0].environmentVariables[L"FOO"] == L"bar" &&
		agents[0].secretVariableNames.size() == 1 &&
		agents[0].runtime.runtimeMode == AgentRuntimeMode::Npm, "config Agent roundtrip");
	Check(ReadFileRaw(options.settingsFilePath).find("\"Agents\"") != std::string::npos &&
		ReadFileRaw(options.settingsFilePath).find("\"SecretEnvironmentVariables\"") != std::string::npos,
		"config Agents section format");

	bool defaultSet = false;
	service.SetDefaultAgent(L"ClaudeCode", [&](bool ok) { defaultSet = ok; });
	Check(defaultSet, "config SetDefaultAgent");

	McpServerConfig mcp;
	mcp.type = L"stdio";
	mcp.command = L"C:\\server.exe";
	mcp.args = { L"--pbpid", L"123" };
	mcp.env[L"api_token"] = L"token";
	bool mcpSaved = false;
	service.AddOrUpdateMcpServer(L"myserver", mcp, [&](bool ok) { mcpSaved = ok; });
	Check(mcpSaved, "config MCP save");
	std::map<String, McpServerConfig> servers;
	service.GetMcpServers([&](const std::map<String, McpServerConfig>& value) { servers = value; });
	Check(servers.size() == 1 && servers[L"myserver"].command == L"C:\\server.exe" &&
		servers[L"myserver"].args.size() == 2, "config MCP roundtrip");
	const std::string mcpRaw = ReadFileRaw(options.mcpConfigFilePath);
	Check(mcpRaw.find("\"McpServers\"") != std::string::npos && mcpRaw.find("\"myserver\"") != std::string::npos,
		"config MCP file format");
	bool mcpRemoved = false;
	service.RemoveMcpServer(L"myserver", [&](bool ok) { mcpRemoved = ok; });
	Check(mcpRemoved, "config MCP remove");

	std::vector<PromptTemplate> templates;
	PromptTemplate t1;
	t1.id = L"id1";
	t1.title = L"t";
	t1.content = L"hello template";
	templates.push_back(t1);
	bool tplSaved = false;
	service.SavePromptTemplates(L"Ask", templates, [&](bool ok) { tplSaved = ok; });
	Check(tplSaved, "config PromptTemplates save");
	std::vector<PromptTemplate> templatesRead;
	service.GetPromptTemplates(L"Ask", [&](const std::vector<PromptTemplate>& value) { templatesRead = value; });
	Check(templatesRead.size() == 1 && templatesRead[0].content == L"hello template", "config PromptTemplates roundtrip");

	bool skillAdded = false;
	SkillItem added;
	service.AddSkill(SkillLevel::Global, L"my-skill", [&](bool ok, const SkillItem& item) { skillAdded = ok; added = item; });
	Check(skillAdded && added.name == L"my-skill", "config Skill add");
	SkillConfig skillConfig;
	service.GetSkillConfig(SkillLevel::Global, [&](const SkillConfig& value) { skillConfig = value; });
	Check(skillConfig.skills.size() == 1 && skillConfig.skills[0].enabled, "config Skill list");
	bool skillDisabled = false;
	service.EnableSkill(SkillLevel::Global, L"my-skill", false, [&](bool ok) { skillDisabled = ok; });
	service.GetSkillConfig(SkillLevel::Global, [&](const SkillConfig& value) { skillConfig = value; });
	Check(skillDisabled && !skillConfig.skills[0].enabled, "config Skill disable");
	bool skillDeleted = false;
	service.DeleteSkill(SkillLevel::Global, L"my-skill", [&](bool ok) { skillDeleted = ok; });
	Check(skillDeleted, "config Skill delete");
}

void TestAttachment(const String& root)
{
	Check(AttachUtil::GetMediaType(L"photo.PNG") == L"image/png", "attachment MIME png");
	Check(AttachUtil::GetMediaType(L"unknown.xyz") == L"application/octet-stream", "attachment MIME fallback");
	const String file = root + L"\\sample.txt";
	{
		std::ofstream stream(std::filesystem::path(file), std::ios::binary);
		stream << "hello";
	}
	std::vector<std::uint8_t> bytes;
	Check(AttachUtil::ReadFileBytes(file, bytes) && bytes.size() == 5, "attachment read bytes");
	Attachment code;
	code.type = AttachmentType::Code;
	Check(!AttachUtil::GetFileData(code, bytes) && bytes.empty(), "attachment Code type skipped");
}

void TestProtector()
{
	WindowsSecretProtector protector;
	const String plain = L"hello-secret";
	const String encrypted = protector.Protect(plain);
	String decrypted;
	Check(!encrypted.empty() && encrypted != plain && protector.Unprotect(encrypted, decrypted) && decrypted == plain,
		"DPAPI secret protect roundtrip");
}

} // namespace

int wmain()
{
	const String root = TestRootDir();
	TestJson();
	TestSettingsStore(root);
	TestLogging(root);
	TestConfiguration(root);
	TestAttachment(root);
	TestProtector();
	std::error_code ec;
	std::filesystem::remove_all(std::filesystem::path(root), ec);
	std::cout << "Failed: " << g_failed << std::endl;
	return g_failed == 0 ? 0 : 1;
}
