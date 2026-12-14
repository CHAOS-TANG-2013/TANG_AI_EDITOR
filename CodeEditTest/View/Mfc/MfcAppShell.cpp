#include "pch.h"
#include "MfcAppShell.h"
#include "MainFrm.h"
#include "..\..\Application\framework.h"

namespace nsCodeEditTest
{
	CMfcAppShell::CMfcAppShell()
		: m_pFrame(nullptr)
	{
	}

	CMfcAppShell::~CMfcAppShell()
	{
		Destroy();
	}

	bool CMfcAppShell::Create(const AppShellOptions& options)
	{
		UNREFERENCED_PARAMETER(options);

		if (m_pFrame)
		{
			return true;
		}

		m_pFrame = new CMainFrame();
		if (!m_pFrame)
		{
			return false;
		}

		if (!m_pFrame->LoadFrame(IDR_MAINFRAME, WS_OVERLAPPEDWINDOW | FWS_ADDTOTITLE, nullptr, nullptr))
		{
			delete m_pFrame;
			m_pFrame = nullptr;
			return false;
		}

		AfxGetApp()->m_pMainWnd = m_pFrame;
		return true;
	}

	void CMfcAppShell::Destroy()
	{
		if (!m_pFrame)
		{
			return;
		}

		// CFrameWnd 在 PostNcDestroy 中自删除，这里不要 delete
		if (::IsWindow(m_pFrame->GetSafeHwnd()))
		{
			m_pFrame->DestroyWindow();
		}

		m_pFrame = nullptr;
	}

	HWND CMfcAppShell::GetHwnd() const
	{
		return m_pFrame ? m_pFrame->GetSafeHwnd() : nullptr;
	}

	void CMfcAppShell::Show(int nCmdShow)
	{
		if (!m_pFrame)
		{
			return;
		}

		m_pFrame->ShowWindow(nCmdShow);
		m_pFrame->UpdateWindow();
	}

	void CMfcAppShell::SetTitle(const wchar_t* pszTitle)
	{
		if (!m_pFrame || !pszTitle)
		{
			return;
		}

		CString strTitle(pszTitle);
		m_pFrame->SendMessage(WM_SETTITLE, 0, (LPARAM)&strTitle);
	}

	void CMfcAppShell::Resize(int cx, int cy)
	{
		if (!m_pFrame)
		{
			return;
		}

		m_pFrame->SetWindowPos(nullptr, 0, 0, cx, cy, SWP_NOMOVE | SWP_NOZORDER);
	}

	IAppShell* CreateAppShell(AppShellKind kind)
	{
		switch (kind)
		{
		case AppShellKind::Mfc:
			return new CMfcAppShell();

		case AppShellKind::DirectX:
			// DirectX 外壳尚未实现
			return nullptr;

		default:
			return nullptr;
		}
	}
}
