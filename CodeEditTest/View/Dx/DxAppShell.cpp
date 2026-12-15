/*@file
*************************************************************************
模块:  CodeEditTest
文件:  DxAppShell.cpp
功能:  IAppShell 的 Direct3D 11 实现（无边框主窗口、自定义标题栏、承载编辑界面）
作者:  tangweichao, 2026.12.15
************************************************************************/

#include "pch.h"
#include "DxAppShell.h"
#include "..\..\Application\framework.h"

#include <windowsx.h>
#include <algorithm>
namespace nsCodeEditTest
{
	namespace
	{
		const UINT_PTR kRenderTimerId = 1;
	}

	BEGIN_MESSAGE_MAP(CDxMainWindow, CWnd)
		ON_WM_CREATE()
		ON_WM_DESTROY()
		ON_WM_SIZE()
		ON_WM_PAINT()
		ON_WM_TIMER()
		ON_WM_MOUSEMOVE()
		ON_WM_LBUTTONDOWN()
		ON_WM_LBUTTONUP()
		ON_WM_MOUSELEAVE()
		ON_MESSAGE(WM_SETTITLE, &CDxMainWindow::OnSetTitle)
	END_MESSAGE_MAP()

	CDxMainWindow::CDxMainWindow()
	{
	}

	CDxMainWindow::~CDxMainWindow()
	{
	}

	bool CDxMainWindow::CreateShellWindow(const AppShellOptions& options)
	{
		HICON hIcon = nullptr;
		if (AfxGetApp())
		{
			hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
		}

		LPCTSTR className = AfxRegisterWndClass(
			CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS,
			::LoadCursor(nullptr, IDC_ARROW),
			nullptr,
			hIcon);
		if (!className)
		{
			return false;
		}

		m_strTitle = (options.pszTitle && options.pszTitle[0]) ? options.pszTitle : APP_TITLE;

		const int width = options.nWidth > 0 ? options.nWidth : 1440;
		const int height = options.nHeight > 0 ? options.nHeight : 850;

		RECT workArea = { 0 };
		::SystemParametersInfo(SPI_GETWORKAREA, 0, &workArea, 0);
		int x = workArea.left + ((workArea.right - workArea.left) - width) / 2;
		int y = workArea.top + ((workArea.bottom - workArea.top) - height) / 2;
		if (x < workArea.left)
		{
			x = workArea.left;
		}
		if (y < workArea.top)
		{
			y = workArea.top;
		}

		const DWORD style = WS_POPUP | WS_THICKFRAME | WS_MINIMIZEBOX | WS_MAXIMIZEBOX | WS_SYSMENU | WS_CLIPCHILDREN;
		return CreateEx(WS_EX_APPWINDOW, className, m_strTitle, style, x, y, width, height, nullptr, nullptr) != FALSE;
	}

	void CDxMainWindow::SetShellTitle(const wchar_t* pszTitle)
	{
		if (!pszTitle)
		{
			return;
		}
		CString strTitle(pszTitle);
		SendMessage(WM_SETTITLE, 0, reinterpret_cast<LPARAM>(&strTitle));
	}

	int CDxMainWindow::OnCreate(LPCREATESTRUCT lpCreateStruct)
	{
		if (CWnd::OnCreate(lpCreateStruct) == -1)
		{
			return -1;
		}

		RECT rc = { 0 };
		::GetClientRect(GetSafeHwnd(), &rc);
		int width = rc.right - rc.left;
		int height = rc.bottom - rc.top;
		if (width <= 0 || height <= 0)
		{
			width = lpCreateStruct->cx;
			height = lpCreateStruct->cy;
		}

		if (!m_renderer.Initialize(GetSafeHwnd(), width, height))
		{
			return -1;
		}
		m_renderer.SetTitle(std::wstring(static_cast<LPCWSTR>(m_strTitle)));

		if (!m_dlgChild.Create(IDD_DIALOG_CHILD, this))
		{
			return -1;
		}
		m_dlgChild.ShowWindow(SW_SHOW);

		LayoutContent();
		SetTimer(kRenderTimerId, 16, nullptr);
		return 0;
	}

	void CDxMainWindow::OnDestroy()
	{
		KillTimer(kRenderTimerId);

		if (::IsWindow(m_dlgChild.GetSafeHwnd()))
		{
			m_dlgChild.DestroyWindow();
		}

		m_renderer.Shutdown();
		CWnd::OnDestroy();
		::PostQuitMessage(0);
	}

	void CDxMainWindow::OnSize(UINT nType, int cx, int cy)
	{
		if (nType == SIZE_MINIMIZED)
		{
			return;
		}

		if (m_renderer.IsReady() && cx > 0 && cy > 0)
		{
			m_renderer.Resize(cx, cy);
		}

		LayoutContent();

		if (m_renderer.IsReady())
		{
			Invalidate(FALSE);
		}
	}

	void CDxMainWindow::LayoutContent()
	{
		if (!::IsWindow(m_dlgChild.GetSafeHwnd()))
		{
			return;
		}

		RECT rc = { 0 };
		::GetClientRect(GetSafeHwnd(), &rc);
		const int clientW = rc.right - rc.left;
		const int clientH = rc.bottom - rc.top;

		const int contentW = (std::max)(0, clientW - 2);
		const int contentH = (std::max)(0, clientH - DxLayout::TitleBarHeight - 1);
		m_dlgChild.MoveWindow(1, DxLayout::TitleBarHeight, contentW, contentH);

		const int titleMaxWidth = (std::max)(0, clientW - DxLayout::TitleLeft - DxLayout::ButtonWidth * 3 - 12);
		m_renderer.SetTitleMaxWidth(titleMaxWidth);
	}

	void CDxMainWindow::OnPaint()
	{
		CPaintDC dc(this);
		if (m_renderer.IsReady())
		{
			m_renderer.Render(m_hoverButton, m_pressedButton, IsZoomed() != FALSE);
		}
	}

	void CDxMainWindow::OnTimer(UINT_PTR nIDEvent)
	{
		if (nIDEvent == kRenderTimerId && ::IsWindowVisible(GetSafeHwnd()) && !IsIconic())
		{
			Invalidate(FALSE);
		}
		CWnd::OnTimer(nIDEvent);
	}

	int CDxMainWindow::HitButton(const CPoint& pt) const
	{
		RECT rc = { 0 };
		::GetClientRect(GetSafeHwnd(), &rc);
		if (pt.y < 0 || pt.y >= DxLayout::TitleBarHeight || pt.x < 0 || pt.x >= rc.right)
		{
			return 0;
		}

		const int fromRight = rc.right - pt.x;
		const int bw = DxLayout::ButtonWidth;
		if (fromRight <= bw)
		{
			return 3;
		}
		if (fromRight <= bw * 2)
		{
			return 2;
		}
		if (fromRight <= bw * 3)
		{
			return 1;
		}
		return 0;
	}

	DxTitleButton CDxMainWindow::ToButton(int hit)
	{
		switch (hit)
		{
		case 1:
			return DxTitleButton::Minimize;
		case 2:
			return DxTitleButton::Maximize;
		case 3:
			return DxTitleButton::Close;
		default:
			return DxTitleButton::None;
		}
	}

	void CDxMainWindow::OnButtonClicked(DxTitleButton button)
	{
		switch (button)
		{
		case DxTitleButton::Minimize:
			ShowWindow(SW_MINIMIZE);
			break;

		case DxTitleButton::Maximize:
			ShowWindow(IsZoomed() ? SW_RESTORE : SW_MAXIMIZE);
			break;

		case DxTitleButton::Close:
			PostMessage(WM_CLOSE);
			break;

		default:
			break;
		}
	}

	void CDxMainWindow::OnMouseMove(UINT nFlags, CPoint point)
	{
		if (!m_bMouseTracking)
		{
			TRACKMOUSEEVENT tme = { sizeof(tme) };
			tme.dwFlags = TME_LEAVE;
			tme.hwndTrack = GetSafeHwnd();
			if (::TrackMouseEvent(&tme))
			{
				m_bMouseTracking = true;
			}
		}

		DxTitleButton hover = ToButton(HitButton(point));
		if (m_pressedButton != DxTitleButton::None)
		{
			hover = m_pressedButton;
		}
		if (hover != m_hoverButton)
		{
			m_hoverButton = hover;
			Invalidate(FALSE);
		}

		CWnd::OnMouseMove(nFlags, point);
	}

	void CDxMainWindow::OnMouseLeave()
	{
		m_bMouseTracking = false;
		if (m_hoverButton != DxTitleButton::None)
		{
			m_hoverButton = DxTitleButton::None;
			Invalidate(FALSE);
		}
		CWnd::OnMouseLeave();
	}

	void CDxMainWindow::OnLButtonDown(UINT nFlags, CPoint point)
	{
		const DxTitleButton button = ToButton(HitButton(point));
		if (button != DxTitleButton::None)
		{
			m_pressedButton = button;
			m_hoverButton = button;
			SetCapture();
			Invalidate(FALSE);
			return;
		}
		CWnd::OnLButtonDown(nFlags, point);
	}

	void CDxMainWindow::OnLButtonUp(UINT nFlags, CPoint point)
	{
		if (m_pressedButton != DxTitleButton::None)
		{
			const DxTitleButton pressed = m_pressedButton;
			const DxTitleButton up = ToButton(HitButton(point));
			m_pressedButton = DxTitleButton::None;
			if (::GetCapture() == GetSafeHwnd())
			{
				::ReleaseCapture();
			}
			m_hoverButton = up;
			if (up == pressed)
			{
				OnButtonClicked(pressed);
			}
			Invalidate(FALSE);
			return;
		}
		CWnd::OnLButtonUp(nFlags, point);
	}

	LRESULT CDxMainWindow::OnSetTitle(WPARAM wParam, LPARAM lParam)
	{
		UNREFERENCED_PARAMETER(wParam);
		if (!lParam)
		{
			return FALSE;
		}

		const CString* pTitle = reinterpret_cast<const CString*>(lParam);
		if (!pTitle)
		{
			return FALSE;
		}

		m_strTitle = *pTitle;
		::SetWindowTextW(GetSafeHwnd(), m_strTitle);
		if (m_renderer.IsReady())
		{
			m_renderer.SetTitle(std::wstring(static_cast<LPCWSTR>(m_strTitle)));
			Invalidate(FALSE);
		}
		return TRUE;
	}

	LRESULT CDxMainWindow::OnHitTest(LPARAM lParam)
	{
		POINT pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
		ScreenToClient(&pt);

		RECT rc = { 0 };
		::GetClientRect(GetSafeHwnd(), &rc);

		if (!IsZoomed())
		{
			const int border = static_cast<int>(DxLayout::ResizeBorder);
			const bool left = pt.x >= 0 && pt.x < border;
			const bool right = pt.x >= rc.right - border && pt.x < rc.right;
			const bool top = pt.y >= 0 && pt.y < border;
			const bool bottom = pt.y >= rc.bottom - border && pt.y < rc.bottom;

			if (top && left) return HTTOPLEFT;
			if (top && right) return HTTOPRIGHT;
			if (bottom && left) return HTBOTTOMLEFT;
			if (bottom && right) return HTBOTTOMRIGHT;
			if (left) return HTLEFT;
			if (right) return HTRIGHT;
			if (top) return HTTOP;
			if (bottom) return HTBOTTOM;
		}

		if (pt.y >= 0 && pt.y < DxLayout::TitleBarHeight)
		{
			if (HitButton(CPoint(pt.x, pt.y)) != 0)
			{
				return HTCLIENT;
			}
			return HTCAPTION;
		}

		return HTCLIENT;
	}

	void CDxMainWindow::OnGetMinMaxInfo(MINMAXINFO* pmmi)
	{
		if (!pmmi)
		{
			return;
		}

		HMONITOR hMonitor = ::MonitorFromWindow(GetSafeHwnd(), MONITOR_DEFAULTTONEAREST);
		MONITORINFO mi = { sizeof(mi) };
		if (hMonitor && ::GetMonitorInfo(hMonitor, &mi))
		{
			pmmi->ptMaxPosition.x = mi.rcWork.left - mi.rcMonitor.left;
			pmmi->ptMaxPosition.y = mi.rcWork.top - mi.rcMonitor.top;
			pmmi->ptMaxSize.x = mi.rcWork.right - mi.rcWork.left;
			pmmi->ptMaxSize.y = mi.rcWork.bottom - mi.rcWork.top;
		}
		pmmi->ptMinTrackSize.x = 900;
		pmmi->ptMinTrackSize.y = 600;
	}

	LRESULT CDxMainWindow::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
	{
		switch (message)
		{
		case WM_NCCALCSIZE:
			if (wParam)
			{
				NCCALCSIZE_PARAMS* pParams = reinterpret_cast<NCCALCSIZE_PARAMS*>(lParam);
				if (IsZoomed())
				{
					MONITORINFO mi = { sizeof(mi) };
					HMONITOR hMonitor = ::MonitorFromWindow(GetSafeHwnd(), MONITOR_DEFAULTTONEAREST);
					if (hMonitor && ::GetMonitorInfo(hMonitor, &mi))
					{
						pParams->rgrc[0] = mi.rcWork;
					}
				}
			}
			return 0;

		case WM_NCHITTEST:
			return OnHitTest(lParam);

		case WM_GETMINMAXINFO:
			OnGetMinMaxInfo(reinterpret_cast<MINMAXINFO*>(lParam));
			return 0;

		case WM_ERASEBKGND:
			return 1;

		default:
			break;
		}
		return CWnd::WindowProc(message, wParam, lParam);
	}

	CDxAppShell::CDxAppShell()
		: m_pWindow(nullptr)
	{
	}

	CDxAppShell::~CDxAppShell()
	{
		Destroy();
	}

	bool CDxAppShell::Create(const AppShellOptions& options)
	{
		if (m_pWindow)
		{
			return true;
		}

		m_pWindow = new CDxMainWindow();
		if (!m_pWindow)
		{
			return false;
		}

		if (!m_pWindow->CreateShellWindow(options))
		{
			delete m_pWindow;
			m_pWindow = nullptr;
			return false;
		}

		if (AfxGetApp())
		{
			AfxGetApp()->m_pMainWnd = m_pWindow;
		}
		return true;
	}

	void CDxAppShell::Destroy()
	{
		if (!m_pWindow)
		{
			return;
		}

		CDxMainWindow* pWindow = m_pWindow;
		m_pWindow = nullptr;

		if (AfxGetApp() && AfxGetApp()->m_pMainWnd == pWindow)
		{
			AfxGetApp()->m_pMainWnd = nullptr;
		}

		// CWnd::PostNcDestroy 会自动 delete this，这里不要再 delete
		if (::IsWindow(pWindow->GetSafeHwnd()))
		{
			pWindow->DestroyWindow();
		}
	}

	HWND CDxAppShell::GetHwnd() const
	{
		return m_pWindow ? m_pWindow->GetSafeHwnd() : nullptr;
	}

	void CDxAppShell::Show(int nCmdShow)
	{
		if (!m_pWindow)
		{
			return;
		}
		m_pWindow->ShowWindow(nCmdShow);
		m_pWindow->UpdateWindow();
	}

	void CDxAppShell::SetTitle(const wchar_t* pszTitle)
	{
		if (m_pWindow && pszTitle)
		{
			m_pWindow->SetShellTitle(pszTitle);
		}
	}

	void CDxAppShell::Resize(int cx, int cy)
	{
		if (!m_pWindow)
		{
			return;
		}
		m_pWindow->SetWindowPos(nullptr, 0, 0, cx, cy, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
	}
}
