/*@file
*************************************************************************
模块:  CodeEditTest
文件:  MfcAppShell.h
功能:  IAppShell 的 MFC 实现，内部封装 CMainFrame 及其子对话框
作者:  tangweichao, 2026.12.14
************************************************************************/

#pragma once
#include "..\Shell\IAppShell.h"

namespace nsCodeEditTest
{
	class CMainFrame;

	/*@class
	*******************************************************************
	类名:  CMfcAppShell
	功能:  用 MFC 框架窗口实现 IAppShell，当前默认实现
	备注:  后续可新增 CDxAppShell 等实现并在工厂中切换
	作者:  tangweichao, 2026.12.14
	******************************************************************/
	class CMfcAppShell : public IAppShell
	{
	public:
		CMfcAppShell();
		virtual ~CMfcAppShell();

	public:
		// 创建 MFC 框架窗口
		virtual bool Create(const AppShellOptions& options);

		// 销毁框架窗口
		virtual void Destroy();

		// 获取框架窗口句柄
		virtual HWND GetHwnd() const;

		// 显示框架窗口
		virtual void Show(int nCmdShow);

		// 设置标题（走自绘标题栏）
		virtual void SetTitle(const wchar_t* pszTitle);

		// 调整框架窗口大小
		virtual void Resize(int cx, int cy);

	private:
		CMainFrame*		m_pFrame;
	};
}
