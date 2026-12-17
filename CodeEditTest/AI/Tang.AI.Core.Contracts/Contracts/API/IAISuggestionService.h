/*@file
*************************************************************************
模块:  AI
文件:  IAISuggestionService.h
功能:  Tang.AI 输入建议服务契约接口
作者:  tangweichao, 2026.12.17
************************************************************************/

#pragma once

#include <functional>
#include "../TangAIModels.h"

#ifndef TANG_AI_CONTRACTS_SUGGESTION_SERVICE_H
#define TANG_AI_CONTRACTS_SUGGESTION_SERVICE_H

namespace Tang { namespace AI { namespace Contracts {

class ISuggestionService
{
public:
	virtual ~ISuggestionService() {}

	virtual void GetSuggestions(const String& triggerChar, const String& searchText,
		int maxResults, std::function<void(const std::vector<SuggestionItem>&)> done) = 0;
	virtual std::vector<wchar_t> GetTriggerCharacters() = 0;
	virtual void HandleSuggestionSelected(const SuggestionItem& item,
		std::function<void(bool)> done) = 0;
};

} } }

#endif // TANG_AI_CONTRACTS_SUGGESTION_SERVICE_H
