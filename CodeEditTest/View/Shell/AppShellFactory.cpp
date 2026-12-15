/*@file
*************************************************************************
模块:  CodeEditTest
文件:  AppShellFactory.cpp
功能:  根据 AppShellKind 创建对应的 UI 外壳实现
作者:  tangweichao, 2026.12.15
************************************************************************/

#include "pch.h"
#include "IAppShell.h"
#include "..\Mfc\MfcAppShell.h"
#include "..\Dx\DxAppShell.h"

namespace nsCodeEditTest
{
	IAppShell* CreateAppShell(AppShellKind kind)
	{
		switch (kind)
		{
		case AppShellKind::Mfc:
			return new CMfcAppShell();

		case AppShellKind::DirectX:
			return new CDxAppShell();

		default:
			return nullptr;
		}
	}
}
