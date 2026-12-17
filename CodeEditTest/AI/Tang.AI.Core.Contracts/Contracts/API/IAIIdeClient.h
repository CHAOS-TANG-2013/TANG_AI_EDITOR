/*@file
*************************************************************************
模块:  AI
文件:  TangAIIdeClient.h
功能:  Tang.AI IDE 上下文与 PB 操作契约接口
作者:  tangweichao, 2026.12.17
************************************************************************/

#pragma once

#include <functional>
#include "../TangAIModels.h"

#ifndef TANG_AI_CONTRACTS_IDE_CLIENT_H
#define TANG_AI_CONTRACTS_IDE_CLIENT_H

namespace Tang { namespace AI { namespace Contracts {

// UI 不直接依赖 PB IDE 扩展实现，通过本接口获取上下文和执行 PB 操作。
class IIdeClient
{
public:
	virtual ~IIdeClient() {}

	// 上下文
	virtual void GetContext(std::function<void(const IdeContextInfo&)> done) = 0;
	virtual void GetSelectedText(std::function<void(bool, const String&)> done) = 0;
	virtual void HasSelection(std::function<void(bool)> done) = 0;
	virtual void GetActiveFunctionEvent(std::function<void(bool, const String&)> done) = 0;
	virtual void GetActiveDataWindow(std::function<void(bool, const String&)> done) = 0;
	virtual void GetCompileErrorText(std::function<void(bool, const String&)> done) = 0;
	virtual void GetOutputString(std::function<void(bool, const String&)> done) = 0;

	// PB 对象浏览
	virtual void GetPBObjects(const String& searchText,
		std::function<void(const std::vector<PbObjectItem>&)> done) = 0;
	virtual void GetDataWindows(const String& searchText,
		std::function<void(const std::vector<DataWindowItem>&)> done) = 0;
	virtual void GetFunctionEvents(const String& searchText,
		std::function<void(const std::vector<FunctionEventItem>&)> done) = 0;
	virtual void GetPBObjectSource(const String& name, std::function<void(bool, const String&)> done) = 0;
	virtual void GetDataWindowSyntax(const String& name, std::function<void(bool, const String&)> done) = 0;

	// 应用代码与输出
	virtual void ApplyCode(const String& code, ApplyTarget target, std::function<void(bool)> done) = 0;
	virtual void ApplyDebugCode(const String& objectName, const String& entryName,
		int startLine, int endLine, const String& code, std::function<void(bool)> done) = 0;
	virtual void WriteOutputString(const String& text, std::function<void(bool)> done) = 0;
};

} } }

#endif // TANG_AI_CONTRACTS_IDE_CLIENT_H
