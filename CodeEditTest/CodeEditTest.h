#pragma once

#ifndef __AFXWIN_H__
	#error "在包含此文件之前包含 'pch.h' 以生成 PCH"
#endif

#include "resource.h"       // 主符号

class CAboutDlg;
class CCodeEditTestApp : public CWinApp
{
public:
	CCodeEditTestApp() noexcept;

public:
	virtual BOOL InitInstance();
	
	virtual int ExitInstance();

public:
	DECLARE_MESSAGE_MAP()
	
	afx_msg void OnAppAbout();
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
