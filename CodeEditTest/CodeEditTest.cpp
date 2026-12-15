#include "pch.h"
#include ".\Application\framework.h"
#include "afxwinappex.h"
#include "afxdialogex.h"
#include "CodeEditTest.h"
#include ".\View\Shell\IAppShell.h"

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
	AppShellOptions options;
	options.hInstance = AfxGetInstanceHandle();
	options.pszTitle = APP_TITLE;

	// 通过工厂创建外壳，后续可切换为 DirectX 实现
	m_pAppShell = CreateAppShell(AppShellKind::DirectX);
	//m_pAppShell = CreateAppShell(AppShellKind::Mfc);
	if (!m_pAppShell || !m_pAppShell->Create(options))
	{
		return FALSE;
	}

	m_pAppShell->Show(SW_SHOW);
	return TRUE;
}

int CCodeEditTestApp::ExitInstance()
{
	//TODO: 处理可能已添加的附加资源
	if (m_pAppShell)
	{
		m_pAppShell->Destroy();
		delete m_pAppShell;
		m_pAppShell = nullptr;
	}

	return CWinApp::ExitInstance();
}
int CCodeEditTestApp::Run()
{
	if (!m_pAppShell || !m_pAppShell->UsesFrameLoop())
	{
		return CWinApp::Run();
	}

	MSG msg = {};
	bool bQuit = false;
	while (!bQuit)
	{
		while (::PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
		{
			if (msg.message == WM_QUIT)
			{
				bQuit = true;
				break;
			}
			if (!PreTranslateMessage(&msg))
			{
				::TranslateMessage(&msg);
				::DispatchMessage(&msg);
			}
		}

		if (bQuit)
		{
			break;
		}

		if (!m_pAppShell->RenderFrame())
		{
			// 窗口最小化或不可见时阻塞等待消息，避免空转
			::WaitMessage();
		}
	}

	return static_cast<int>(msg.wParam);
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



