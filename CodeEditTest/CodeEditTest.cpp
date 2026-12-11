#include "pch.h"
#include ".\Application\framework.h"
#include "afxwinappex.h"
#include "afxdialogex.h"
#include "CodeEditTest.h"
#include ".\View\MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

using namespace nsCodeEditTest;

BEGIN_MESSAGE_MAP(CCodeEditTestApp, CWinApp)
	ON_COMMAND(ID_APP_ABOUT, &CCodeEditTestApp::OnAppAbout)
END_MESSAGE_MAP()
 
CCodeEditTestApp theApp;

CCodeEditTestApp::CCodeEditTestApp() noexcept
{

	// TODO: 将以下应用程序 ID 字符串替换为唯一的 ID 字符串；建议的字符串格式
	//为 CompanyName.ProductName.SubProduct.VersionInformation
	SetAppID(_T("CodeEditTest.AppID.NoVersion"));

	// TODO:  在此处添加构造代码，
	// 将所有重要的初始化放置在 InitInstance 中
}

BOOL CCodeEditTestApp::InitInstance()
{
	CWinApp::InitInstance();
	EnableTaskbarInteraction(FALSE);
	SetRegistryKey(_T("应用程序向导生成的本地应用程序"));
	CFrameWnd* pFrame = new CMainFrame;
	if (!pFrame)
	{
		return FALSE;
	}
	m_pMainWnd = pFrame;
	pFrame->LoadFrame(IDR_MAINFRAME, WS_OVERLAPPEDWINDOW | FWS_ADDTOTITLE, nullptr, nullptr);
	pFrame->ShowWindow(SW_SHOW);
	pFrame->UpdateWindow();
	return TRUE;
}

int CCodeEditTestApp::ExitInstance()
{
	//TODO: 处理可能已添加的附加资源
	return CWinApp::ExitInstance();
}

void CCodeEditTestApp::OnAppAbout()
{
	CAboutDlg aboutDlg;
	aboutDlg.DoModal();
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()

CAboutDlg::CAboutDlg() noexcept : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}



