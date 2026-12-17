/*@file
*************************************************************************
模块:  AI
文件:  TangAISettingsStore.h
功能:  Tang.AI 用户级 JSON 配置存储与敏感信息保护接口
作者:  tangweichao, 2026.12.17
************************************************************************/

#pragma once

#include <functional>
#include <memory>
#include <string>
#include "TangJson.h"
#include "TangAITypes.h"

#ifndef TANG_AI_COMMON_SETTINGS_STORE_H
#define TANG_AI_COMMON_SETTINGS_STORE_H

namespace Tang { namespace AI { namespace Common {

class ISettingsStore
{
public:
	virtual ~ISettingsStore() {}

	virtual Contracts::String FilePath() const = 0;
	virtual Json::Value GetSection(const Contracts::String& section) const = 0;
	virtual bool SaveSection(const Contracts::String& section, const Json::Value& value) = 0;
	virtual void SetSectionChangedHandler(std::function<void(const Contracts::String&)> handler) = 0;
};

class ISecretProtector
{
public:
	virtual ~ISecretProtector() {}

	virtual Contracts::String Protect(const Contracts::String& plainText) = 0;
	virtual bool Unprotect(const Contracts::String& cipherText, Contracts::String& plainText) = 0;
};

// 基于 Windows DPAPI（CryptProtectData/CryptUnprotectData）的敏感文本保护实现。
class WindowsSecretProtector : public ISecretProtector
{
public:
	Contracts::String Protect(const Contracts::String& plainText) override;
	bool Unprotect(const Contracts::String& cipherText, Contracts::String& plainText) override;
};

// 按 JSON 节读写配置文件，行为对照原 .NET JsonSettingsStore：
// - 读取单节失败回退默认（返回 Null）
// - 文件损坏时备份为 .corrupt 后重新开始
// - 保存使用 .tmp 原子替换，UTF-8 无 BOM、缩进输出
class JsonSettingsStore : public ISettingsStore
{
public:
	explicit JsonSettingsStore(const Contracts::String& filePath);
	~JsonSettingsStore();

	Contracts::String FilePath() const override;
	Json::Value GetSection(const Contracts::String& section) const override;
	bool SaveSection(const Contracts::String& section, const Json::Value& value) override;
	void SetSectionChangedHandler(std::function<void(const Contracts::String&)> handler) override;

private:
	struct Impl;
	std::unique_ptr<Impl> m_impl;
};

} } }

#endif // TANG_AI_COMMON_SETTINGS_STORE_H
