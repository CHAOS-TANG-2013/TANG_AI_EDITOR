/*@file
*************************************************************************
模块:  AI
文件:  TangAIJsonConvert.cpp
功能:  Tang.AI 公共模型与配置结构的 JSON 序列化/反序列化实现
作者:  tangweichao, 2026.12.17
************************************************************************/

#include "TangAIJsonConvert.h"
#include "TangAIEncoding.h"

#include <cmath>
#include <cstdio>
#include <ctime>

namespace Tang { namespace AI { namespace Common {

namespace {

const char* EnumName(Contracts::ChatMode value)
{
	switch (value)
	{
	case Contracts::ChatMode::Ask: return "Ask";
	case Contracts::ChatMode::Agent: return "Agent";
	case Contracts::ChatMode::Debug: return "Debug";
	case Contracts::ChatMode::Plan: return "Plan";
	case Contracts::ChatMode::CodeCompletion: return "CodeCompletion";
	default: return "Unknown";
	}
}

bool EnumFromName(const std::wstring& text, Contracts::ChatMode& value)
{
	const std::wstring lower = ToLowerAscii(text);
	if (lower == L"ask") { value = Contracts::ChatMode::Ask; return true; }
	if (lower == L"agent") { value = Contracts::ChatMode::Agent; return true; }
	if (lower == L"debug" || lower == L"debugger") { value = Contracts::ChatMode::Debug; return true; }
	if (lower == L"plan") { value = Contracts::ChatMode::Plan; return true; }
	if (lower == L"codecompletion") { value = Contracts::ChatMode::CodeCompletion; return true; }
	if (lower == L"unknown") { value = Contracts::ChatMode::Unknown; return true; }
	return false;
}

void SetString(Json::Value& object, const char* key, const Contracts::String& value)
{
	object.set(key, JsonFromString(value));
}

void SetBool(Json::Value& object, const char* key, bool value)
{
	object.set(key, Json::Value(value));
}

void SetInt(Json::Value& object, const char* key, std::int64_t value)
{
	object.set(key, Json::Value(value));
}

void SetDouble(Json::Value& object, const char* key, double value)
{
	object.set(key, Json::Value(value));
}

void SetEnum(Json::Value& object, const char* key, const char* value)
{
	object.set(key, Json::Value(std::string(value)));
}

bool IsObject(const Json::Value& value)
{
	return value.kind() == Json::Value::Object;
}

} // namespace

const Json::Value* JsonGetMember(const Json::Value& object, const char* key)
{
	if (!IsObject(object) || !key)
	{
		return nullptr;
	}
	if (const Json::Value* exact = object.get(key))
	{
		return exact;
	}
	const std::string lowerKey = ToLowerAscii(std::string(key));
	const auto& keys = object.keys();
	const auto& values = object.values();
	for (size_t i = 0; i < keys.size() && i < values.size(); ++i)
	{
		if (ToLowerAscii(keys[i]) == lowerKey)
		{
			return &values[i];
		}
	}
	return nullptr;
}

Contracts::String JsonGetString(const Json::Value& object, const char* key, const Contracts::String& defaultValue)
{
	const Json::Value* value = JsonGetMember(object, key);
	if (!value)
	{
		return defaultValue;
	}
	if (const std::string* text = value->getAsString())
	{
		return Utf8ToWide(*text);
	}
	return defaultValue;
}

bool JsonGetBool(const Json::Value& object, const char* key, bool defaultValue)
{
	const Json::Value* value = JsonGetMember(object, key);
	if (!value)
	{
		return defaultValue;
	}
	if (std::optional<bool> result = value->getAsBoolean())
	{
		return *result;
	}
	return defaultValue;
}

std::int64_t JsonGetInt64(const Json::Value& object, const char* key, std::int64_t defaultValue)
{
	const Json::Value* value = JsonGetMember(object, key);
	if (!value)
	{
		return defaultValue;
	}
	if (std::optional<double> number = value->getAsNumber())
	{
		return static_cast<std::int64_t>(*number);
	}
	return defaultValue;
}

double JsonGetDouble(const Json::Value& object, const char* key, double defaultValue)
{
	const Json::Value* value = JsonGetMember(object, key);
	if (!value)
	{
		return defaultValue;
	}
	if (std::optional<double> number = value->getAsNumber())
	{
		return *number;
	}
	return defaultValue;
}

Json::Value JsonFromString(const Contracts::String& value)
{
	return Json::Value(WideToUtf8(value));
}

Contracts::String JsonToStringValue(const Json::Value& value, const Contracts::String& defaultValue)
{
	if (const std::string* text = value.getAsString())
	{
		return Utf8ToWide(*text);
	}
	return defaultValue;
}

Json::Value JsonFromStringList(const Contracts::StringList& values)
{
	Json::Value array = Json::Value::array();
	for (const auto& value : values)
	{
		array.push_back(JsonFromString(value));
	}
	return array;
}

Contracts::StringList JsonToStringList(const Json::Value& value)
{
	Contracts::StringList result;
	const auto* array = value.getAsArray();
	if (!array)
	{
		return result;
	}
	for (const auto& item : *array)
	{
		if (const std::string* text = item.getAsString())
		{
			result.push_back(Utf8ToWide(*text));
		}
	}
	return result;
}

Json::Value JsonFromStringMap(const Contracts::StringMap& values)
{
	Json::Value object = Json::Value::object();
	for (const auto& kv : values)
	{
		object.set(WideToUtf8(kv.first), JsonFromString(kv.second));
	}
	return object;
}

Contracts::StringMap JsonToStringMap(const Json::Value& value)
{
	Contracts::StringMap result;
	if (!IsObject(value))
	{
		return result;
	}
	const auto& keys = value.keys();
	const auto& values = value.values();
	for (size_t i = 0; i < keys.size() && i < values.size(); ++i)
	{
		if (const std::string* text = values[i].getAsString())
		{
			result[Utf8ToWide(keys[i])] = Utf8ToWide(*text);
		}
	}
	return result;
}

std::string FormatIsoTimeUtc(std::int64_t epochMs)
{
	if (epochMs <= 0)
	{
		return std::string();
	}
	time_t seconds = static_cast<time_t>(epochMs / 1000);
	int millis = static_cast<int>(epochMs % 1000);
	if (millis < 0)
	{
		millis += 1000;
		seconds -= 1;
	}
	tm utc = {};
	if (gmtime_s(&utc, &seconds) != 0)
	{
		return std::string();
	}
	char buffer[64] = { 0 };
	sprintf_s(buffer, sizeof(buffer), "%04d-%02d-%02dT%02d:%02d:%02d.%03dZ",
		utc.tm_year + 1900, utc.tm_mon + 1, utc.tm_mday,
		utc.tm_hour, utc.tm_min, utc.tm_sec, millis);
	return std::string(buffer);
}

std::int64_t ParseIsoTimeUtc(const std::string& text)
{
	if (text.empty())
	{
		return 0;
	}
	int year = 0, month = 0, day = 0, hour = 0, minute = 0, second = 0;
	if (sscanf_s(text.c_str(), "%4d-%2d-%2dT%2d:%2d:%2d",
		&year, &month, &day, &hour, &minute, &second) != 6)
	{
		return 0;
	}
	int millis = 0;
	const size_t dot = text.find('.');
	if (dot != std::string::npos)
	{
		int fraction = 0;
		int digits = 0;
		for (size_t i = dot + 1; i < text.size() && digits < 3; ++i)
		{
			if (text[i] < '0' || text[i] > '9')
			{
				break;
			}
			fraction = fraction * 10 + (text[i] - '0');
			++digits;
		}
		while (digits < 3)
		{
			fraction *= 10;
			++digits;
		}
		millis = fraction;
	}
	tm utc = {};
	utc.tm_year = year - 1900;
	utc.tm_mon = month - 1;
	utc.tm_mday = day;
	utc.tm_hour = hour;
	utc.tm_min = minute;
	utc.tm_sec = second;
	const __time64_t seconds = _mkgmtime64(&utc);
	if (seconds < 0)
	{
		return 0;
	}
	return static_cast<std::int64_t>(seconds) * 1000 + millis;
}

std::wstring ToString(Contracts::ChatMode value) { return Utf8ToWide(EnumName(value)); }
bool FromString(const std::wstring& text, Contracts::ChatMode& value) { return EnumFromName(text, value); }
std::wstring ToString(Contracts::MessageRole value)
{
	switch (value)
	{
	case Contracts::MessageRole::System: return L"System";
	case Contracts::MessageRole::User: return L"User";
	default: return L"Assistant";
	}
}
bool FromString(const std::wstring& text, Contracts::MessageRole& value)
{
	const std::wstring lower = ToLowerAscii(text);
	if (lower == L"system") { value = Contracts::MessageRole::System; return true; }
	if (lower == L"user") { value = Contracts::MessageRole::User; return true; }
	if (lower == L"assistant") { value = Contracts::MessageRole::Assistant; return true; }
	return false;
}
std::wstring ToString(Contracts::AttachmentType value)
{
	switch (value)
	{
	case Contracts::AttachmentType::Image: return L"Image";
	case Contracts::AttachmentType::File: return L"File";
	case Contracts::AttachmentType::Code: return L"Code";
	default: return L"Document";
	}
}
bool FromString(const std::wstring& text, Contracts::AttachmentType& value)
{
	const std::wstring lower = ToLowerAscii(text);
	if (lower == L"image") { value = Contracts::AttachmentType::Image; return true; }
	if (lower == L"file") { value = Contracts::AttachmentType::File; return true; }
	if (lower == L"code") { value = Contracts::AttachmentType::Code; return true; }
	if (lower == L"document") { value = Contracts::AttachmentType::Document; return true; }
	return false;
}
std::wstring ToString(Contracts::AcpApprovalTier value)
{
	switch (value)
	{
	case Contracts::AcpApprovalTier::Manual: return L"Manual";
	case Contracts::AcpApprovalTier::Smart: return L"Smart";
	case Contracts::AcpApprovalTier::SessionAuto: return L"SessionAuto";
	default: return L"FullAuto";
	}
}
bool FromString(const std::wstring& text, Contracts::AcpApprovalTier& value)
{
	const std::wstring lower = ToLowerAscii(text);
	if (lower == L"manual") { value = Contracts::AcpApprovalTier::Manual; return true; }
	if (lower == L"smart") { value = Contracts::AcpApprovalTier::Smart; return true; }
	if (lower == L"sessionauto") { value = Contracts::AcpApprovalTier::SessionAuto; return true; }
	if (lower == L"fullauto") { value = Contracts::AcpApprovalTier::FullAuto; return true; }
	return false;
}
std::wstring ToString(Contracts::RuntimeSource value)
{
	return value == Contracts::RuntimeSource::Managed ? L"Managed" : L"Existing";
}
bool FromString(const std::wstring& text, Contracts::RuntimeSource& value)
{
	const std::wstring lower = ToLowerAscii(text);
	if (lower == L"managed") { value = Contracts::RuntimeSource::Managed; return true; }
	if (lower == L"existing") { value = Contracts::RuntimeSource::Existing; return true; }
	return false;
}
std::wstring ToString(Contracts::AgentRuntimeMode value)
{
	return value == Contracts::AgentRuntimeMode::Npm ? L"Npm" : L"Executable";
}
bool FromString(const std::wstring& text, Contracts::AgentRuntimeMode& value)
{
	const std::wstring lower = ToLowerAscii(text);
	if (lower == L"npm") { value = Contracts::AgentRuntimeMode::Npm; return true; }
	if (lower == L"executable") { value = Contracts::AgentRuntimeMode::Executable; return true; }
	return false;
}
std::wstring ToString(Contracts::SuggestionType value)
{
	switch (value)
	{
	case Contracts::SuggestionType::Agent: return L"Agent";
	case Contracts::SuggestionType::Document: return L"Document";
	case Contracts::SuggestionType::Command: return L"Command";
	case Contracts::SuggestionType::File: return L"File";
	case Contracts::SuggestionType::PbObject: return L"PBObject";
	case Contracts::SuggestionType::DataWindow: return L"DataWindow";
	case Contracts::SuggestionType::FunctionEvent: return L"FunctionEvent";
	default: return L"Code";
	}
}
bool FromString(const std::wstring& text, Contracts::SuggestionType& value)
{
	const std::wstring lower = ToLowerAscii(text);
	if (lower == L"agent") { value = Contracts::SuggestionType::Agent; return true; }
	if (lower == L"document") { value = Contracts::SuggestionType::Document; return true; }
	if (lower == L"command") { value = Contracts::SuggestionType::Command; return true; }
	if (lower == L"file") { value = Contracts::SuggestionType::File; return true; }
	if (lower == L"pbobject") { value = Contracts::SuggestionType::PbObject; return true; }
	if (lower == L"datawindow") { value = Contracts::SuggestionType::DataWindow; return true; }
	if (lower == L"functionevent") { value = Contracts::SuggestionType::FunctionEvent; return true; }
	if (lower == L"code") { value = Contracts::SuggestionType::Code; return true; }
	return false;
}
std::wstring ToString(Contracts::RequestFromType value)
{
	switch (value)
	{
	case Contracts::RequestFromType::API: return L"API";
	case Contracts::RequestFromType::UI: return L"UI";
	default: return L"RightMenu";
	}
}
bool FromString(const std::wstring& text, Contracts::RequestFromType& value)
{
	const std::wstring lower = ToLowerAscii(text);
	if (lower == L"api") { value = Contracts::RequestFromType::API; return true; }
	if (lower == L"ui") { value = Contracts::RequestFromType::UI; return true; }
	if (lower == L"rightmenu") { value = Contracts::RequestFromType::RightMenu; return true; }
	return false;
}
std::wstring ToString(Contracts::RequestRightMenuType value)
{
	switch (value)
	{
	case Contracts::RequestRightMenuType::SecurityCheck: return L"SecurityCheck";
	case Contracts::RequestRightMenuType::Explain: return L"Explain";
	case Contracts::RequestRightMenuType::GenerateDoc: return L"GenerateDoc";
	case Contracts::RequestRightMenuType::OptimizeCode: return L"OptimizeCode";
	default: return L"Debug";
	}
}
bool FromString(const std::wstring& text, Contracts::RequestRightMenuType& value)
{
	const std::wstring lower = ToLowerAscii(text);
	if (lower == L"securitycheck") { value = Contracts::RequestRightMenuType::SecurityCheck; return true; }
	if (lower == L"explain") { value = Contracts::RequestRightMenuType::Explain; return true; }
	if (lower == L"generatedoc") { value = Contracts::RequestRightMenuType::GenerateDoc; return true; }
	if (lower == L"optimizecode") { value = Contracts::RequestRightMenuType::OptimizeCode; return true; }
	if (lower == L"debug") { value = Contracts::RequestRightMenuType::Debug; return true; }
	return false;
}
std::wstring ToString(Contracts::CacheControl value)
{
	return value == Contracts::CacheControl::Ttl5m ? L"Ttl5m" : L"Ttl1h";
}
bool FromString(const std::wstring& text, Contracts::CacheControl& value)
{
	const std::wstring lower = ToLowerAscii(text);
	if (lower == L"ttl5m") { value = Contracts::CacheControl::Ttl5m; return true; }
	if (lower == L"ttl1h") { value = Contracts::CacheControl::Ttl1h; return true; }
	return false;
}

Json::Value ToJson(const Contracts::Attachment& value)
{
	Json::Value json = Json::Value::object();
	SetString(json, "Id", value.id);
	SetString(json, "FileName", value.fileName);
	SetString(json, "FilePath", value.filePath);
	SetString(json, "Type", ToString(value.type));
	SetString(json, "MediaType", value.mediaType);
	SetInt(json, "FileSize", value.fileSize);
	SetBool(json, "IsProcessed", value.isProcessed);
	SetString(json, "FileId", value.fileId);
	SetString(json, "LocalStoragePath", value.localStoragePath);
	SetString(json, "CreatedAt", Utf8ToWide(FormatIsoTimeUtc(value.createdAtUtcMs)));
	SetString(json, "Content", value.content);
	SetBool(json, "EnableCompression", value.enableCompression);
	SetInt(json, "MaxDimension", value.maxDimension);
	return json;
}

bool FromJson(const Json::Value& json, Contracts::Attachment& value)
{
	if (!IsObject(json)) return false;
	value.id = JsonGetString(json, "Id", value.id);
	value.fileName = JsonGetString(json, "FileName", value.fileName);
	value.filePath = JsonGetString(json, "FilePath", value.filePath);
	FromString(JsonGetString(json, "Type", ToString(value.type)), value.type);
	value.mediaType = JsonGetString(json, "MediaType", value.mediaType);
	value.fileSize = JsonGetInt64(json, "FileSize", value.fileSize);
	value.isProcessed = JsonGetBool(json, "IsProcessed", value.isProcessed);
	value.fileId = JsonGetString(json, "FileId", value.fileId);
	value.localStoragePath = JsonGetString(json, "LocalStoragePath", value.localStoragePath);
	value.createdAtUtcMs = ParseIsoTimeUtc(WideToUtf8(JsonGetString(json, "CreatedAt", Contracts::String())));
	value.content = JsonGetString(json, "Content", value.content);
	value.enableCompression = JsonGetBool(json, "EnableCompression", value.enableCompression);
	value.maxDimension = static_cast<int>(JsonGetInt64(json, "MaxDimension", value.maxDimension));
	return true;
}

Json::Value ToJson(const Contracts::DebugContext& value)
{
	Json::Value json = Json::Value::object();
	SetString(json, "ObjectName", value.objectName);
	SetString(json, "EntryName", value.entryName);
	SetInt(json, "StartLine", value.startLine);
	SetInt(json, "EndLine", value.endLine);
	return json;
}

bool FromJson(const Json::Value& json, Contracts::DebugContext& value)
{
	if (!IsObject(json)) return false;
	value.objectName = JsonGetString(json, "ObjectName", value.objectName);
	value.entryName = JsonGetString(json, "EntryName", value.entryName);
	value.startLine = static_cast<int>(JsonGetInt64(json, "StartLine", value.startLine));
	value.endLine = static_cast<int>(JsonGetInt64(json, "EndLine", value.endLine));
	return true;
}

Json::Value ToJson(const Contracts::RequestMessage& value)
{
	Json::Value json = Json::Value::object();
	SetString(json, "Id", value.id);
	SetString(json, "RequestId", value.requestId);
	SetString(json, "Role", ToString(value.role));
	SetString(json, "Content", value.content);
	SetString(json, "Timestamp", Utf8ToWide(FormatIsoTimeUtc(value.timestampUtcMs)));
	SetString(json, "RequestMode", ToString(value.mode));
	Json::Value attachments = Json::Value::array();
	for (const auto& item : value.attachments) attachments.push_back(ToJson(item));
	json.set("Attachments", attachments);
	return json;
}

bool FromJson(const Json::Value& json, Contracts::RequestMessage& value)
{
	if (!IsObject(json)) return false;
	value.id = JsonGetString(json, "Id", value.id);
	value.requestId = JsonGetString(json, "RequestId", value.requestId);
	FromString(JsonGetString(json, "Role", ToString(value.role)), value.role);
	value.content = JsonGetString(json, "Content", value.content);
	value.timestampUtcMs = ParseIsoTimeUtc(WideToUtf8(JsonGetString(json, "Timestamp", Contracts::String())));
	const Contracts::String mode = JsonGetString(json, "RequestMode", ToString(value.mode));
	if (!FromString(mode, value.mode)) { Contracts::ChatMode temp = value.mode; if (FromString(mode, temp)) value.mode = temp; }
	value.attachments.clear();
	if (const Json::Value* attachments = JsonGetMember(json, "Attachments"))
	{
		if (const auto* array = attachments->getAsArray())
		{
			for (const auto& item : *array)
			{
				Contracts::Attachment attachment;
				if (FromJson(item, attachment)) value.attachments.push_back(attachment);
			}
		}
	}
	return true;
}

Json::Value ToJson(const Contracts::SessionInfo& value)
{
	Json::Value json = Json::Value::object();
	SetString(json, "Id", value.id);
	SetString(json, "CreatedAt", Utf8ToWide(FormatIsoTimeUtc(value.createdAtUtcMs)));
	SetString(json, "Name", value.name);
	Json::Value messages = Json::Value::array();
	for (const auto& item : value.messages) messages.push_back(ToJson(item));
	json.set("Messages", messages);
	SetString(json, "RequestMode", ToString(value.mode));
	SetBool(json, "IsPinned", value.isPinned);
	SetString(json, "AcpSessionId", value.acpSessionId);
	SetString(json, "AcpAgentName", value.acpAgentName);
	SetString(json, "Workspace", value.workspace);
	SetInt(json, "LastPid", value.lastPid);
	SetString(json, "LastLogFile", value.lastLogFile);
	return json;
}

bool FromJson(const Json::Value& json, Contracts::SessionInfo& value)
{
	if (!IsObject(json)) return false;
	value.id = JsonGetString(json, "Id", value.id);
	value.createdAtUtcMs = ParseIsoTimeUtc(WideToUtf8(JsonGetString(json, "CreatedAt", Contracts::String())));
	value.name = JsonGetString(json, "Name", value.name);
	if (const Json::Value* messages = JsonGetMember(json, "Messages"))
	{
		if (const auto* array = messages->getAsArray())
		{
			value.messages.clear();
			for (const auto& item : *array)
			{
				Contracts::RequestMessage message;
				if (FromJson(item, message)) value.messages.push_back(message);
			}
		}
	}
	const Contracts::String mode = JsonGetString(json, "RequestMode", ToString(value.mode));
	if (!FromString(mode, value.mode)) { Contracts::ChatMode temp = value.mode; if (FromString(mode, temp)) value.mode = temp; }
	value.isPinned = JsonGetBool(json, "IsPinned", value.isPinned);
	value.acpSessionId = JsonGetString(json, "AcpSessionId", value.acpSessionId);
	value.acpAgentName = JsonGetString(json, "AcpAgentName", value.acpAgentName);
	value.workspace = JsonGetString(json, "Workspace", value.workspace);
	value.lastPid = static_cast<int>(JsonGetInt64(json, "LastPid", value.lastPid));
	value.lastLogFile = JsonGetString(json, "LastLogFile", value.lastLogFile);
	return true;
}

Json::Value ToJson(const Contracts::ModelInfo& value)
{
	Json::Value json = Json::Value::object();
	SetString(json, "Id", value.id);
	SetString(json, "DisplayName", value.displayName);
	SetString(json, "Type", value.type);
	SetString(json, "CreatedAt", Utf8ToWide(FormatIsoTimeUtc(value.createdAtUtcMs)));
	SetInt(json, "MaxTokens", value.maxTokens);
	SetInt(json, "MaxInputTokens", value.maxInputTokens);
	SetString(json, "Provider", value.provider);
	return json;
}

bool FromJson(const Json::Value& json, Contracts::ModelInfo& value)
{
	if (!IsObject(json)) return false;
	value.id = JsonGetString(json, "Id", value.id);
	value.displayName = JsonGetString(json, "DisplayName", value.displayName);
	value.type = JsonGetString(json, "Type", value.type);
	value.createdAtUtcMs = ParseIsoTimeUtc(WideToUtf8(JsonGetString(json, "CreatedAt", Contracts::String())));
	value.maxTokens = JsonGetInt64(json, "MaxTokens", value.maxTokens);
	value.maxInputTokens = JsonGetInt64(json, "MaxInputTokens", value.maxInputTokens);
	value.provider = JsonGetString(json, "Provider", value.provider);
	return true;
}

Json::Value ToJson(const Contracts::Usage& value)
{
	Json::Value json = Json::Value::object();
	SetInt(json, "InputTokens", value.inputTokens);
	SetInt(json, "OutputTokens", value.outputTokens);
	SetInt(json, "CacheCreationInputTokens", value.cacheCreationInputTokens);
	SetInt(json, "CacheReadInputTokens", value.cacheReadInputTokens);
	SetInt(json, "ContextTokens", value.contextTokens);
	SetInt(json, "ContextWindowSize", value.contextWindowSize);
	if (value.hasCost) SetDouble(json, "Cost", value.cost);
	SetString(json, "CostCurrency", value.costCurrency);
	return json;
}

bool FromJson(const Json::Value& json, Contracts::Usage& value)
{
	if (!IsObject(json)) return false;
	value.inputTokens = JsonGetInt64(json, "InputTokens", value.inputTokens);
	value.outputTokens = JsonGetInt64(json, "OutputTokens", value.outputTokens);
	value.cacheCreationInputTokens = JsonGetInt64(json, "CacheCreationInputTokens", value.cacheCreationInputTokens);
	value.cacheReadInputTokens = JsonGetInt64(json, "CacheReadInputTokens", value.cacheReadInputTokens);
	value.contextTokens = JsonGetInt64(json, "ContextTokens", value.contextTokens);
	value.contextWindowSize = JsonGetInt64(json, "ContextWindowSize", value.contextWindowSize);
	if (JsonGetMember(json, "Cost"))
	{
		value.hasCost = true;
		value.cost = JsonGetDouble(json, "Cost", value.cost);
	}
	value.costCurrency = JsonGetString(json, "CostCurrency", value.costCurrency);
	return true;
}

Json::Value ToJson(const Contracts::ToolCallRecord& value)
{
	Json::Value json = Json::Value::object();
	SetString(json, "Id", value.id);
	SetString(json, "Name", value.name);
	SetString(json, "Arguments", value.arguments);
	SetString(json, "Result", value.result);
	SetBool(json, "Succeeded", value.succeeded);
	return json;
}

bool FromJson(const Json::Value& json, Contracts::ToolCallRecord& value)
{
	if (!IsObject(json)) return false;
	value.id = JsonGetString(json, "Id", value.id);
	value.name = JsonGetString(json, "Name", value.name);
	value.arguments = JsonGetString(json, "Arguments", value.arguments);
	value.result = JsonGetString(json, "Result", value.result);
	value.succeeded = JsonGetBool(json, "Succeeded", value.succeeded);
	return true;
}

Json::Value ToJson(const Contracts::ChatRequest& value)
{
	Json::Value json = Json::Value::object();
	SetString(json, "Id", value.id);
	SetString(json, "SessionId", value.sessionId);
	Json::Value messages = Json::Value::array();
	for (const auto& item : value.messages) messages.push_back(ToJson(item));
	json.set("Messages", messages);
	SetDouble(json, "Temperature", value.temperature);
	Json::Value attachments = Json::Value::array();
	for (const auto& item : value.attachments) attachments.push_back(ToJson(item));
	json.set("Attachments", attachments);
	json.set("Metadata", JsonFromStringMap(value.metadata));
	SetString(json, "RequestFrom", ToString(value.requestFrom));
	SetString(json, "RequestFromSubType", ToString(value.requestFromSubType));
	SetBool(json, "EnableTool", value.enableTool);
	json.set("ToolCategories", JsonFromStringList(value.toolCategories));
	SetString(json, "RequestMode", ToString(value.mode));
	SetString(json, "CurrentMessage", value.currentMessage);
	SetString(json, "CacheControl", ToString(value.cacheControl));
	json.set("ModelInfo", ToJson(value.modelInfo));
	SetString(json, "AgentModelId", value.agentModelId);
	SetString(json, "AgentSessionId", value.agentSessionId);
	SetString(json, "AgentName", value.agentName);
	if (value.hasDebugContext) json.set("DebugContext", ToJson(value.debugContext));
	return json;
}

bool FromJson(const Json::Value& json, Contracts::ChatRequest& value)
{
	if (!IsObject(json)) return false;
	value.id = JsonGetString(json, "Id", value.id);
	value.sessionId = JsonGetString(json, "SessionId", value.sessionId);
	if (const Json::Value* messages = JsonGetMember(json, "Messages"))
	{
		if (const auto* array = messages->getAsArray())
		{
			value.messages.clear();
			for (const auto& item : *array)
			{
				Contracts::RequestMessage message;
				if (FromJson(item, message)) value.messages.push_back(message);
			}
		}
	}
	value.temperature = JsonGetDouble(json, "Temperature", value.temperature);
	if (const Json::Value* attachments = JsonGetMember(json, "Attachments"))
	{
		if (const auto* array = attachments->getAsArray())
		{
			value.attachments.clear();
			for (const auto& item : *array)
			{
				Contracts::Attachment attachment;
				if (FromJson(item, attachment)) value.attachments.push_back(attachment);
			}
		}
	}
	if (const Json::Value* metadata = JsonGetMember(json, "Metadata")) value.metadata = JsonToStringMap(*metadata);
	FromString(JsonGetString(json, "RequestFrom", ToString(value.requestFrom)), value.requestFrom);
	FromString(JsonGetString(json, "RequestFromSubType", ToString(value.requestFromSubType)), value.requestFromSubType);
	value.enableTool = JsonGetBool(json, "EnableTool", value.enableTool);
	if (const Json::Value* tools = JsonGetMember(json, "ToolCategories")) value.toolCategories = JsonToStringList(*tools);
	const Contracts::String mode = JsonGetString(json, "RequestMode", ToString(value.mode));
	if (!FromString(mode, value.mode)) { Contracts::ChatMode temp = value.mode; if (FromString(mode, temp)) value.mode = temp; }
	value.currentMessage = JsonGetString(json, "CurrentMessage", value.currentMessage);
	FromString(JsonGetString(json, "CacheControl", ToString(value.cacheControl)), value.cacheControl);
	if (const Json::Value* modelInfo = JsonGetMember(json, "ModelInfo")) FromJson(*modelInfo, value.modelInfo);
	value.agentModelId = JsonGetString(json, "AgentModelId", value.agentModelId);
	value.agentSessionId = JsonGetString(json, "AgentSessionId", value.agentSessionId);
	value.agentName = JsonGetString(json, "AgentName", value.agentName);
	if (const Json::Value* debugContext = JsonGetMember(json, "DebugContext"))
	{
		value.hasDebugContext = true;
		FromJson(*debugContext, value.debugContext);
	}
	return true;
}

Json::Value ToJson(const Contracts::ChatResponse& value)
{
	Json::Value json = Json::Value::object();
	SetBool(json, "Success", value.success);
	SetString(json, "Content", value.content);
	SetString(json, "ErrorMessage", value.errorMessage);
	json.set("Usage", ToJson(value.usage));
	SetString(json, "RequestId", value.requestId);
	SetString(json, "ModelUsed", value.modelUsed);
	SetInt(json, "ProcessingTimeMs", value.processingTimeMs);
	Json::Value toolCalls = Json::Value::array();
	for (const auto& item : value.toolCalls) toolCalls.push_back(ToJson(item));
	json.set("ToolCalls", toolCalls);
	SetBool(json, "IsStreaming", value.isStreaming);
	SetString(json, "StopReason", value.stopReason);
	return json;
}

bool FromJson(const Json::Value& json, Contracts::ChatResponse& value)
{
	if (!IsObject(json)) return false;
	value.success = JsonGetBool(json, "Success", value.success);
	value.content = JsonGetString(json, "Content", value.content);
	value.errorMessage = JsonGetString(json, "ErrorMessage", value.errorMessage);
	if (const Json::Value* usage = JsonGetMember(json, "Usage")) FromJson(*usage, value.usage);
	value.requestId = JsonGetString(json, "RequestId", value.requestId);
	value.modelUsed = JsonGetString(json, "ModelUsed", value.modelUsed);
	value.processingTimeMs = JsonGetInt64(json, "ProcessingTimeMs", value.processingTimeMs);
	if (const Json::Value* toolCalls = JsonGetMember(json, "ToolCalls"))
	{
		if (const auto* array = toolCalls->getAsArray())
		{
			value.toolCalls.clear();
			for (const auto& item : *array)
			{
				Contracts::ToolCallRecord record;
				if (FromJson(item, record)) value.toolCalls.push_back(record);
			}
		}
	}
	value.isStreaming = JsonGetBool(json, "IsStreaming", value.isStreaming);
	value.stopReason = JsonGetString(json, "StopReason", value.stopReason);
	return true;
}

Json::Value ToJson(const Contracts::SuggestionItem& value)
{
	Json::Value json = Json::Value::object();
	SetString(json, "Id", value.id);
	SetString(json, "DisplayText", value.displayText);
	SetString(json, "Description", value.description);
	SetString(json, "Icon", value.icon);
	SetString(json, "InsertText", value.insertText);
	SetString(json, "Type", ToString(value.type));
	SetString(json, "ObjectType", value.objectType);
	SetInt(json, "Priority", value.priority);
	SetString(json, "Group", value.group);
	return json;
}

bool FromJson(const Json::Value& json, Contracts::SuggestionItem& value)
{
	if (!IsObject(json)) return false;
	value.id = JsonGetString(json, "Id", value.id);
	value.displayText = JsonGetString(json, "DisplayText", value.displayText);
	value.description = JsonGetString(json, "Description", value.description);
	value.icon = JsonGetString(json, "Icon", value.icon);
	value.insertText = JsonGetString(json, "InsertText", value.insertText);
	FromString(JsonGetString(json, "Type", ToString(value.type)), value.type);
	value.objectType = JsonGetString(json, "ObjectType", value.objectType);
	value.priority = static_cast<int>(JsonGetInt64(json, "Priority", value.priority));
	value.group = JsonGetString(json, "Group", value.group);
	return true;
}

Json::Value ToJson(const Contracts::ToolParameter& value)
{
	Json::Value json = Json::Value::object();
	SetString(json, "Name", value.name);
	SetString(json, "Type", value.type);
	SetString(json, "Description", value.description);
	SetBool(json, "IsRequired", value.isRequired);
	json.set("EnumValues", JsonFromStringList(value.enumValues));
	if (value.hasDefaultValue) SetString(json, "DefaultValue", value.defaultValue);
	if (value.hasMinimum) SetDouble(json, "Minimum", value.minimum);
	if (value.hasMaximum) SetDouble(json, "Maximum", value.maximum);
	if (value.hasMinLength) SetInt(json, "MinLength", value.minLength);
	if (value.hasMaxLength) SetInt(json, "MaxLength", value.maxLength);
	SetString(json, "Pattern", value.pattern);
	SetString(json, "ItemsType", value.itemsType);
	Json::Value properties = Json::Value::object();
	for (const auto& item : value.properties) properties.set(WideToUtf8(item.name), ToJson(item));
	json.set("Properties", properties);
	json.set("RequiredProperties", JsonFromStringList(value.requiredProperties));
	return json;
}

bool FromJson(const Json::Value& json, Contracts::ToolParameter& value)
{
	if (!IsObject(json)) return false;
	value.name = JsonGetString(json, "Name", value.name);
	value.type = JsonGetString(json, "Type", value.type);
	value.description = JsonGetString(json, "Description", value.description);
	value.isRequired = JsonGetBool(json, "IsRequired", value.isRequired);
	if (const Json::Value* enums = JsonGetMember(json, "EnumValues")) value.enumValues = JsonToStringList(*enums);
	if (JsonGetMember(json, "DefaultValue")) { value.hasDefaultValue = true; value.defaultValue = JsonGetString(json, "DefaultValue", Contracts::String()); }
	if (JsonGetMember(json, "Minimum")) { value.hasMinimum = true; value.minimum = JsonGetDouble(json, "Minimum", 0.0); }
	if (JsonGetMember(json, "Maximum")) { value.hasMaximum = true; value.maximum = JsonGetDouble(json, "Maximum", 0.0); }
	if (JsonGetMember(json, "MinLength")) { value.hasMinLength = true; value.minLength = static_cast<int>(JsonGetInt64(json, "MinLength", 0)); }
	if (JsonGetMember(json, "MaxLength")) { value.hasMaxLength = true; value.maxLength = static_cast<int>(JsonGetInt64(json, "MaxLength", 0)); }
	value.pattern = JsonGetString(json, "Pattern", value.pattern);
	value.itemsType = JsonGetString(json, "ItemsType", value.itemsType);
	if (const Json::Value* properties = JsonGetMember(json, "Properties"))
	{
		if (IsObject(*properties))
		{
			value.properties.clear();
			const auto& keys = properties->keys();
			const auto& vals = properties->values();
			for (size_t i = 0; i < keys.size() && i < vals.size(); ++i)
			{
				Contracts::ToolParameter item;
				if (FromJson(vals[i], item))
				{
					if (item.name.empty()) item.name = Utf8ToWide(keys[i]);
					value.properties.push_back(item);
				}
			}
		}
	}
	if (const Json::Value* required = JsonGetMember(json, "RequiredProperties")) value.requiredProperties = JsonToStringList(*required);
	return true;
}

Json::Value ToJson(const Contracts::ToolParameterSchema& value)
{
	Json::Value json = Json::Value::object();
	SetString(json, "Type", value.type);
	json.set("Required", JsonFromStringList(value.required));
	Json::Value properties = Json::Value::object();
	for (const auto& item : value.properties) properties.set(WideToUtf8(item.name), ToJson(item));
	json.set("Properties", properties);
	return json;
}

bool FromJson(const Json::Value& json, Contracts::ToolParameterSchema& value)
{
	if (!IsObject(json)) return false;
	value.type = JsonGetString(json, "Type", value.type);
	if (const Json::Value* required = JsonGetMember(json, "Required")) value.required = JsonToStringList(*required);
	if (const Json::Value* properties = JsonGetMember(json, "Properties"))
	{
		if (IsObject(*properties))
		{
			value.properties.clear();
			const auto& keys = properties->keys();
			const auto& vals = properties->values();
			for (size_t i = 0; i < keys.size() && i < vals.size(); ++i)
			{
				Contracts::ToolParameter item;
				if (FromJson(vals[i], item))
				{
					if (item.name.empty()) item.name = Utf8ToWide(keys[i]);
					value.properties.push_back(item);
				}
			}
		}
	}
	return true;
}

Json::Value ToJson(const Contracts::ChatSettings& value)
{
	Json::Value json = Json::Value::object();
	SetBool(json, "ShowThinking", value.showThinking);
	SetInt(json, "PromptTimeoutMinutes", value.promptTimeoutMinutes);
	return json;
}

bool FromJson(const Json::Value& json, Contracts::ChatSettings& value)
{
	if (!IsObject(json)) return false;
	value.showThinking = JsonGetBool(json, "ShowThinking", value.showThinking);
	value.promptTimeoutMinutes = static_cast<int>(JsonGetInt64(json, "PromptTimeoutMinutes", value.promptTimeoutMinutes));
	return true;
}

Json::Value ToJson(const Contracts::CodeCompletionSettings& value)
{
	Json::Value json = Json::Value::object();
	SetBool(json, "Enabled", value.enabled);
	SetBool(json, "AutoTriggerEnabled", value.autoTriggerEnabled);
	SetString(json, "Model", value.model);
	SetBool(json, "DisableThinking", value.disableThinking);
	SetBool(json, "PreferFastModel", value.preferFastModel);
	return json;
}

bool FromJson(const Json::Value& json, Contracts::CodeCompletionSettings& value)
{
	if (!IsObject(json)) return false;
	value.enabled = JsonGetBool(json, "Enabled", value.enabled);
	value.autoTriggerEnabled = JsonGetBool(json, "AutoTriggerEnabled", value.autoTriggerEnabled);
	value.model = JsonGetString(json, "Model", value.model);
	value.disableThinking = JsonGetBool(json, "DisableThinking", value.disableThinking);
	value.preferFastModel = JsonGetBool(json, "PreferFastModel", value.preferFastModel);
	return true;
}

Json::Value ToJson(const Contracts::NetworkDataSettings& value)
{
	Json::Value json = Json::Value::object();
	SetString(json, "Proxy", value.proxy);
	SetString(json, "NpmRegistry", value.npmRegistry);
	SetString(json, "NodeMirror", value.nodeMirror);
	return json;
}

bool FromJson(const Json::Value& json, Contracts::NetworkDataSettings& value)
{
	if (!IsObject(json)) return false;
	value.proxy = JsonGetString(json, "Proxy", value.proxy);
	value.npmRegistry = JsonGetString(json, "NpmRegistry", value.npmRegistry);
	value.nodeMirror = JsonGetString(json, "NodeMirror", value.nodeMirror);
	return true;
}

Json::Value ToJson(const Contracts::PermissionsSettings& value)
{
	Json::Value json = Json::Value::object();
	SetString(json, "Tier", ToString(value.tier));
	return json;
}

bool FromJson(const Json::Value& json, Contracts::PermissionsSettings& value)
{
	if (!IsObject(json)) return false;
	FromString(JsonGetString(json, "Tier", ToString(value.tier)), value.tier);
	return true;
}

Json::Value ToJson(const Contracts::AgentRuntimeState& value)
{
	Json::Value json = Json::Value::object();
	SetString(json, "Source", ToString(value.source));
	SetString(json, "NodePath", value.nodePath);
	SetString(json, "NodeVersion", value.nodeVersion);
	SetString(json, "NodeStamp", value.nodeStamp);
	SetString(json, "EntryPath", value.entryPath);
	SetString(json, "PackageVersion", value.packageVersion);
	SetString(json, "ExecutablePath", value.executablePath);
	if (value.hasRuntimeMode) SetString(json, "RuntimeMode", ToString(value.runtimeMode));
	SetString(json, "LastVerifiedUtc", Utf8ToWide(FormatIsoTimeUtc(value.lastVerifiedUtcMs)));
	SetString(json, "NpmLastVerifiedUtc", Utf8ToWide(FormatIsoTimeUtc(value.npmLastVerifiedUtcMs)));
	SetString(json, "ExecutableLastVerifiedUtc", Utf8ToWide(FormatIsoTimeUtc(value.executableLastVerifiedUtcMs)));
	return json;
}

bool FromJson(const Json::Value& json, Contracts::AgentRuntimeState& value)
{
	if (!IsObject(json)) return false;
	FromString(JsonGetString(json, "Source", ToString(value.source)), value.source);
	value.nodePath = JsonGetString(json, "NodePath", value.nodePath);
	value.nodeVersion = JsonGetString(json, "NodeVersion", value.nodeVersion);
	value.nodeStamp = JsonGetString(json, "NodeStamp", value.nodeStamp);
	value.entryPath = JsonGetString(json, "EntryPath", value.entryPath);
	value.packageVersion = JsonGetString(json, "PackageVersion", value.packageVersion);
	value.executablePath = JsonGetString(json, "ExecutablePath", value.executablePath);
	const Contracts::String mode = JsonGetString(json, "RuntimeMode", Contracts::String());
	if (!mode.empty()) { value.hasRuntimeMode = FromString(mode, value.runtimeMode); }
	value.lastVerifiedUtcMs = ParseIsoTimeUtc(WideToUtf8(JsonGetString(json, "LastVerifiedUtc", Contracts::String())));
	value.npmLastVerifiedUtcMs = ParseIsoTimeUtc(WideToUtf8(JsonGetString(json, "NpmLastVerifiedUtc", Contracts::String())));
	value.executableLastVerifiedUtcMs = ParseIsoTimeUtc(WideToUtf8(JsonGetString(json, "ExecutableLastVerifiedUtc", Contracts::String())));
	return true;
}

Json::Value ToJson(const Contracts::AgentConfigInfo& value)
{
	Json::Value json = Json::Value::object();
	SetString(json, "Name", value.name);
	SetBool(json, "IsDefault", value.isDefault);
	SetString(json, "FileName", value.fileName);
	SetString(json, "Arguments", value.arguments);
	SetString(json, "Model", value.model);
	SetString(json, "ExecutablePath", value.executablePath);
	json.set("EnvironmentVariables", JsonFromStringMap(value.environmentVariables));
	json.set("SecretVariableNames", JsonFromStringList(value.secretVariableNames));
	json.set("Runtime", ToJson(value.runtime));
	return json;
}

bool FromJson(const Json::Value& json, Contracts::AgentConfigInfo& value)
{
	if (!IsObject(json)) return false;
	value.name = JsonGetString(json, "Name", value.name);
	value.isDefault = JsonGetBool(json, "IsDefault", value.isDefault);
	value.fileName = JsonGetString(json, "FileName", value.fileName);
	value.arguments = JsonGetString(json, "Arguments", value.arguments);
	value.model = JsonGetString(json, "Model", value.model);
	value.executablePath = JsonGetString(json, "ExecutablePath", value.executablePath);
	if (const Json::Value* env = JsonGetMember(json, "EnvironmentVariables")) value.environmentVariables = JsonToStringMap(*env);
	if (const Json::Value* secretNames = JsonGetMember(json, "SecretVariableNames")) value.secretVariableNames = JsonToStringList(*secretNames);
	if (const Json::Value* runtime = JsonGetMember(json, "Runtime")) FromJson(*runtime, value.runtime);
	return true;
}

Json::Value ToJson(const Contracts::McpServerConfig& value)
{
	Json::Value json = Json::Value::object();
	SetString(json, "Name", value.name);
	SetBool(json, "IsBuiltIn", value.isBuiltIn);
	SetString(json, "Type", value.type);
	SetString(json, "Command", value.command);
	SetString(json, "Url", value.url);
	json.set("Args", JsonFromStringList(value.args));
	json.set("Env", JsonFromStringMap(value.env));
	json.set("DisabledTools", JsonFromStringList(value.disabledTools));
	return json;
}

bool FromJson(const Json::Value& json, Contracts::McpServerConfig& value)
{
	if (!IsObject(json)) return false;
	value.name = JsonGetString(json, "Name", value.name);
	value.isBuiltIn = JsonGetBool(json, "IsBuiltIn", value.isBuiltIn);
	value.type = JsonGetString(json, "Type", value.type);
	value.command = JsonGetString(json, "Command", value.command);
	value.url = JsonGetString(json, "Url", value.url);
	if (const Json::Value* args = JsonGetMember(json, "Args")) value.args = JsonToStringList(*args);
	if (const Json::Value* env = JsonGetMember(json, "Env")) value.env = JsonToStringMap(*env);
	if (const Json::Value* disabled = JsonGetMember(json, "DisabledTools")) value.disabledTools = JsonToStringList(*disabled);
	return true;
}

Json::Value ToJson(const Contracts::SkillItem& value)
{
	Json::Value json = Json::Value::object();
	SetString(json, "Name", value.name);
	SetBool(json, "Enabled", value.enabled);
	SetString(json, "Directory", value.directory);
	SetString(json, "SkillFile", value.skillFile);
	return json;
}

bool FromJson(const Json::Value& json, Contracts::SkillItem& value)
{
	if (!IsObject(json)) return false;
	value.name = JsonGetString(json, "Name", value.name);
	value.enabled = JsonGetBool(json, "Enabled", value.enabled);
	value.directory = JsonGetString(json, "Directory", value.directory);
	value.skillFile = JsonGetString(json, "SkillFile", value.skillFile);
	return true;
}

Json::Value ToJson(const Contracts::SkillConfig& value)
{
	Json::Value json = Json::Value::object();
	SetString(json, "Directory", value.directory);
	SetString(json, "Description", value.description);
	Json::Value skills = Json::Value::array();
	for (const auto& item : value.skills) skills.push_back(ToJson(item));
	json.set("Skills", skills);
	return json;
}

bool FromJson(const Json::Value& json, Contracts::SkillConfig& value)
{
	if (!IsObject(json)) return false;
	value.directory = JsonGetString(json, "Directory", value.directory);
	value.description = JsonGetString(json, "Description", value.description);
	value.skills.clear();
	if (const Json::Value* skills = JsonGetMember(json, "Skills"))
	{
		if (const auto* array = skills->getAsArray())
		{
			for (const auto& item : *array)
			{
				Contracts::SkillItem skill;
				if (FromJson(item, skill)) value.skills.push_back(skill);
			}
		}
	}
	return true;
}

Json::Value ToJson(const Contracts::PromptTemplate& value)
{
	Json::Value json = Json::Value::object();
	SetString(json, "Id", value.id);
	SetString(json, "Title", value.title);
	SetString(json, "Content", value.content);
	return json;
}

bool FromJson(const Json::Value& json, Contracts::PromptTemplate& value)
{
	if (!IsObject(json)) return false;
	value.id = JsonGetString(json, "Id", value.id);
	value.title = JsonGetString(json, "Title", value.title);
	value.content = JsonGetString(json, "Content", value.content);
	return true;
}

Json::Value ToJson(const std::vector<Contracts::PromptTemplate>& values)
{
	Json::Value array = Json::Value::array();
	for (const auto& item : values) array.push_back(ToJson(item));
	return array;
}

bool FromJson(const Json::Value& json, std::vector<Contracts::PromptTemplate>& values)
{
	values.clear();
	const auto* array = json.getAsArray();
	if (!array) return false;
	for (const auto& item : *array)
	{
		Contracts::PromptTemplate value;
		if (FromJson(item, value)) values.push_back(value);
	}
	return true;
}

} } }
