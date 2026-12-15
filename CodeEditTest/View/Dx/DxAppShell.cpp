/*@file
*************************************************************************
模块:  CodeEditTest
文件:  DxAppShell.cpp
功能:  IAppShell 的 Direct3D 11 实现（纯 Win32 主窗口、独立渲染帧循环、承载编辑界面）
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
		const wchar_t* kWindowClassName = L"CodeEditTestDxMainWindow";
	}

	CDxMainWindow::CDxMainWindow()
	{
	}

	CDxMainWindow::~CDxMainWindow()
	{
		m_renderer.Shutdown();
		if (m_hostWrapper.GetSafeHwnd() == m_hwnd)
		{
			m_hostWrapper.Detach();
		}
	}

	LRESULT CALLBACK CDxMainWindow::StaticWndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
	{
		if (message == WM_NCCREATE)
		{
			CREATESTRUCTW* pCreate = reinterpret_cast<CREATESTRUCTW*>(lParam);
			CDxMainWindow* pThis = pCreate ? static_cast<CDxMainWindow*>(pCreate->lpCreateParams) : nullptr;
			if (pThis)
			{
				pThis->m_hwnd = hwnd;
				::SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(pThis));
			}
			return ::DefWindowProcW(hwnd, message, wParam, lParam);
		}

		CDxMainWindow* pThis = reinterpret_cast<CDxMainWindow*>(::GetWindowLongPtrW(hwnd, GWLP_USERDATA));
		if (pThis)
		{
			return pThis->HandleMessage(hwnd, message, wParam, lParam);
		}
		return ::DefWindowProcW(hwnd, message, wParam, lParam);
	}

	bool CDxMainWindow::CreateShellWindow(const AppShellOptions& options)
	{
		m_hInstance = options.hInstance ? options.hInstance : ::GetModuleHandleW(nullptr);

		HICON hIcon = nullptr;
		if (m_hInstance)
		{
			hIcon = ::LoadIconW(m_hInstance, MAKEINTRESOURCEW(IDR_MAINFRAME));
		}

		WNDCLASSEXW wc = {};
		wc.cbSize = sizeof(wc);
		wc.style = CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS;
		wc.lpfnWndProc = &CDxMainWindow::StaticWndProc;
		wc.hInstance = m_hInstance;
		wc.hIcon = hIcon;
		wc.hIconSm = hIcon;
		wc.hCursor = ::LoadCursorW(nullptr, IDC_ARROW);
		wc.lpszClassName = kWindowClassName;
		if (!::RegisterClassExW(&wc) && ::GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
		{
			return false;
		}

		m_strTitle = (options.pszTitle && options.pszTitle[0]) ? options.pszTitle : APP_TITLE;

		const int width = options.nWidth > 0 ? options.nWidth : 1440;
		const int height = options.nHeight > 0 ? options.nHeight : 850;

		RECT workArea = { 0 };
		::SystemParametersInfoW(SPI_GETWORKAREA, 0, &workArea, 0);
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
		m_hwnd = ::CreateWindowExW(WS_EX_APPWINDOW, kWindowClassName, m_strTitle, style,
			x, y, width, height, nullptr, nullptr, m_hInstance, this);
		if (!m_hwnd)
		{
			return false;
		}

		if (!InitializeWindow())
		{
			HWND hwnd = m_hwnd;
			::DestroyWindow(hwnd);
			m_hwnd = nullptr;
			return false;
		}

		return true;
	}

	bool CDxMainWindow::InitializeWindow()
	{
		RECT rc = { 0 };
		::GetClientRect(m_hwnd, &rc);
		const int width = rc.right - rc.left;
		const int height = rc.bottom - rc.top;
		if (width <= 0 || height <= 0)
		{
			return false;
		}

		if (!m_renderer.Initialize(m_hwnd, width, height))
		{
			return false;
		}
		m_renderer.SetTitle(std::wstring(static_cast<LPCWSTR>(m_strTitle)));

		// 仅用 CWnd 包装父窗口句柄，供现有 MFC 子对话框作为父窗口使用
		if (!m_hostWrapper.Attach(m_hwnd))
		{
			return false;
		}
		if (AfxGetApp())
		{
			AfxGetApp()->m_pMainWnd = &m_hostWrapper;
		}

		if (!m_dlgChild.Create(IDD_DIALOG_CHILD, &m_hostWrapper))
		{
			return false;
		}
		m_dlgChild.ShowWindow(SW_SHOW);
		LayoutContent();
		return true;
	}

	void CDxMainWindow::OnDestroy()
	{
		if (::IsWindow(m_dlgChild.GetSafeHwnd()))
		{
			m_dlgChild.DestroyWindow();
		}

		if (AfxGetApp() && AfxGetApp()->m_pMainWnd == &m_hostWrapper)
		{
			AfxGetApp()->m_pMainWnd = nullptr;
		}
		if (m_hostWrapper.GetSafeHwnd() == m_hwnd)
		{
			m_hostWrapper.Detach();
		}

		m_renderer.Shutdown();
		::PostQuitMessage(0);
	}

	void CDxMainWindow::LayoutContent()
	{
		if (!m_hwnd || !::IsWindow(m_dlgChild.GetSafeHwnd()))
		{
			return;
		}

		RECT rc = { 0 };
		::GetClientRect(m_hwnd, &rc);
		const int clientW = rc.right - rc.left;
		const int clientH = rc.bottom - rc.top;

		const int contentW = (std::max)(0, clientW - 2);
		const int contentH = (std::max)(0, clientH - DxLayout::TitleBarHeight - 1);
		m_dlgChild.MoveWindow(1, DxLayout::TitleBarHeight, contentW, contentH);

		const int titleMaxWidth = (std::max)(0, clientW - DxLayout::TitleLeft - DxLayout::ButtonWidth * 3 - 12);
		m_renderer.SetTitleMaxWidth(titleMaxWidth);
	}

	int CDxMainWindow::HitButton(int x, int y) const
	{
		RECT rc = { 0 };
		::GetClientRect(m_hwnd, &rc);
		if (y < 0 || y >= DxLayout::TitleBarHeight || x < 0 || x >= rc.right)
		{
			return 0;
		}

		const int fromRight = rc.right - x;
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
			::ShowWindow(m_hwnd, SW_MINIMIZE);
			break;

		case DxTitleButton::Maximize:
			::ShowWindow(m_hwnd, ::IsZoomed(m_hwnd) ? SW_RESTORE : SW_MAXIMIZE);
			break;

		case DxTitleButton::Close:
			::PostMessageW(m_hwnd, WM_CLOSE, 0, 0);
			break;

		default:
			break;
		}
	}

	void CDxMainWindow::OnMouseMove(int x, int y)
	{
		if (!m_bMouseTracking)
		{
			TRACKMOUSEEVENT tme = { sizeof(tme) };
			tme.dwFlags = TME_LEAVE;
			tme.hwndTrack = m_hwnd;
			if (::TrackMouseEvent(&tme))
			{
				m_bMouseTracking = true;
			}
		}

		DxTitleButton hover = ToButton(HitButton(x, y));
		if (m_pressedButton != DxTitleButton::None)
		{
			hover = m_pressedButton;
		}
		m_hoverButton = hover;
	}

	void CDxMainWindow::OnMouseLeave()
	{
		m_bMouseTracking = false;
		m_hoverButton = DxTitleButton::None;
	}

	void CDxMainWindow::OnLButtonDown(int x, int y)
	{
		const DxTitleButton button = ToButton(HitButton(x, y));
		if (button != DxTitleButton::None)
		{
			m_pressedButton = button;
			m_hoverButton = button;
			::SetCapture(m_hwnd);
		}
	}

	void CDxMainWindow::OnLButtonUp(int x, int y)
	{
		if (m_pressedButton != DxTitleButton::None)
		{
			const DxTitleButton pressed = m_pressedButton;
			const DxTitleButton up = ToButton(HitButton(x, y));
			m_pressedButton = DxTitleButton::None;
			if (::GetCapture() == m_hwnd)
			{
				::ReleaseCapture();
			}
			m_hoverButton = up;
			if (up == pressed)
			{
				OnButtonClicked(pressed);
			}
		}
	}

	LRESULT CDxMainWindow::OnSetTitle(LPARAM lParam)
	{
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
		if (m_hwnd)
		{
			::SetWindowTextW(m_hwnd, m_strTitle);
		}
		if (m_renderer.IsReady())
		{
			m_renderer.SetTitle(std::wstring(static_cast<LPCWSTR>(m_strTitle)));
		}
		return TRUE;
	}

	void CDxMainWindow::SetShellTitle(const wchar_t* pszTitle)
	{
		if (!pszTitle)
		{
			return;
		}
		CString strTitle(pszTitle);
		OnSetTitle(reinterpret_cast<LPARAM>(&strTitle));
	}

	LRESULT CDxMainWindow::OnHitTest(LPARAM lParam)
	{
		POINT pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
		::ScreenToClient(m_hwnd, &pt);

		RECT rc = { 0 };
		::GetClientRect(m_hwnd, &rc);

		if (!::IsZoomed(m_hwnd))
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
			if (HitButton(pt.x, pt.y) != 0)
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

		HMONITOR hMonitor = ::MonitorFromWindow(m_hwnd, MONITOR_DEFAULTTONEAREST);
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

	LRESULT CDxMainWindow::HandleMessage(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
	{
		switch (message)
		{
		case WM_NCCALCSIZE:
			if (wParam)
			{
				NCCALCSIZE_PARAMS* pParams = reinterpret_cast<NCCALCSIZE_PARAMS*>(lParam);
				if (::IsZoomed(hwnd))
				{
					MONITORINFO mi = { sizeof(mi) };
					HMONITOR hMonitor = ::MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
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

		case WM_PAINT:
		{
			// 渲染由帧循环负责，这里只验证绘制区域避免 WM_PAINT 堆积
			PAINTSTRUCT ps = {};
			::BeginPaint(hwnd, &ps);
			::EndPaint(hwnd, &ps);
			return 0;
		}

		case WM_SIZE:
		{
			const UINT sizeType = static_cast<UINT>(wParam);
			const int cx = LOWORD(lParam);
			const int cy = HIWORD(lParam);
			if (sizeType != SIZE_MINIMIZED && cx > 0 && cy > 0 && m_renderer.IsReady())
			{
				m_renderer.Resize(cx, cy);
			}
			LayoutContent();
			return 0;
		}

		case WM_MOUSEMOVE:
			OnMouseMove(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
			return 0;

		case WM_LBUTTONDOWN:
			OnLButtonDown(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
			return 0;

		case WM_LBUTTONUP:
			OnLButtonUp(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
			return 0;

		case WM_MOUSELEAVE:
			OnMouseLeave();
			return 0;

		case WM_SETTITLE:
			return OnSetTitle(lParam);

		case WM_DESTROY:
			OnDestroy();
			return 0;

		case WM_NCDESTROY:
			::SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
			return ::DefWindowProcW(hwnd, message, wParam, lParam);

		default:
			break;
		}

		return ::DefWindowProcW(hwnd, message, wParam, lParam);
	}

	bool CDxMainWindow::RenderFrame()
	{
		if (!m_hwnd || !m_renderer.IsReady())
		{
			return false;
		}
		if (!::IsWindowVisible(m_hwnd) || ::IsIconic(m_hwnd))
		{
			return false;
		}
		m_renderer.Render(m_hoverButton, m_pressedButton, ::IsZoomed(m_hwnd) != FALSE);
		return true;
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
		return true;
	}

	void CDxAppShell::Destroy()
	{
		if (!m_pWindow)
		{
			return;
		}

		if (::IsWindow(m_pWindow->GetHwnd()))
		{
			::DestroyWindow(m_pWindow->GetHwnd());
		}
		delete m_pWindow;
		m_pWindow = nullptr;
	}

	HWND CDxAppShell::GetHwnd() const
	{
		return m_pWindow ? m_pWindow->GetHwnd() : nullptr;
	}

	void CDxAppShell::Show(int nCmdShow)
	{
		if (!m_pWindow)
		{
			return;
		}
		const HWND hwnd = m_pWindow->GetHwnd();
		if (hwnd)
		{
			::ShowWindow(hwnd, nCmdShow);
			::UpdateWindow(hwnd);
		}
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
		const HWND hwnd = m_pWindow->GetHwnd();
		if (hwnd)
		{
			::SetWindowPos(hwnd, nullptr, 0, 0, cx, cy, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
		}
	}

	bool CDxAppShell::UsesFrameLoop() const
	{
		return true;
	}

	bool CDxAppShell::RenderFrame()
	{
		return m_pWindow ? m_pWindow->RenderFrame() : false;
	}
}
