#pragma once

#ifndef __AFXWIN_H__
	#error "在包含此文件之前包含 'pch.h' 以生成 PCH"
#endif

#include "resource.h"       // 主符号
#include ".\View\Shell\IAppShell.h"

class CAboutDlg;
class CCodeEditTestApp : public CWinApp
{
public:
	CCodeEditTestApp() noexcept;

public:
	virtual BOOL InitInstance();
	
	virtual int ExitInstance();

	virtual int Run();

public:
	DECLARE_MESSAGE_MAP()
	
	afx_msg void OnAppAbout();

public:
	// UI 外壳，当前为 MFC 实现，后续可切换
	nsCodeEditTest::IAppShell*	m_pAppShell = nullptr;
};

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg() noexcept;

#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

protected:
	DECLARE_MESSAGE_MAP()
};

extern CCodeEditTestApp theApp;
