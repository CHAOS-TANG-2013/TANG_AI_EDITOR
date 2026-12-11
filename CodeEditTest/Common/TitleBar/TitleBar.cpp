#include "pch.h"
#include "..\..\Application\framework.h"
#include "TitleBar.h"

CTitleBar::CTitleBar()
{
	m_clrTb = RGB(36, 36, 36);
	m_clrFrame = RGB(36, 36, 36);
	m_clrTitleText = RGB(255, 255, 255);
	m_bHoverStatus = FALSE;
}

CTitleBar::~CTitleBar()
{
}

void CTitleBar::Creat(CWnd* hwnd)
{
    m_hOwnerWnd = hwnd;

	// 获取窗口区域(转化为窗口坐标系)
	RECT rcWindow = { 0 };
	::GetWindowRect(m_hOwnerWnd->GetSafeHwnd(), &rcWindow);
	::OffsetRect(&rcWindow, -rcWindow.left, -rcWindow.top);

	// 取得标题栏的位置
	m_rcTitle.left = 0;
	m_rcTitle.top = 0;
	m_rcTitle.right = rcWindow.right;
	m_rcTitle.bottom = ::GetSystemMetrics(SM_CYCAPTION) + m_lFrameWidth;

	// 设置窗口区域
	HRGN hRgn = ::CreateRoundRectRgn(0, 0, rcWindow.right - rcWindow.left, rcWindow.bottom - rcWindow.top, 0, 0);
	::SetWindowRgn(m_hOwnerWnd->GetSafeHwnd(), hRgn, TRUE);
	::DeleteObject(hRgn);

	// 初始化关闭按钮
	m_nWidthCloseButton = m_rcTitle.Height();
	m_ptCloseButton.x = m_rcTitle.Width() - m_nWidthCloseButton;
	m_ptCloseButton.y = 0;
	m_rcCloseButton.left = m_ptCloseButton.x;
	m_rcCloseButton.top = m_ptCloseButton.y;
	m_rcCloseButton.right = m_rcCloseButton.left + m_nWidthCloseButton;
	m_rcCloseButton.bottom = m_rcCloseButton.top + m_nWidthCloseButton;
	
	// 设置窗口标题
	m_hOwnerWnd->GetWindowText(m_strTitle);

	// 设置窗口样式
	SetWindowLong(m_hOwnerWnd->GetSafeHwnd(), GWL_STYLE, GetWindowLong(m_hOwnerWnd->GetSafeHwnd(), GWL_STYLE) | WS_THICKFRAME);

	RestoreButtonState();
}

LRESULT CTitleBar::MessageHandle(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch (message)
	{
		case WM_NCACTIVATE:
		{
			Refresh();
			return TRUE;
		}
		case WM_WINDOWPOSCHANGED:
		{
			if (!m_hOwnerWnd)
			{
				break;
			}
			int nButtonWidth = 46;
			int nButtonHeight = 32;
			BUTTIONTYPE lastButton = eCloseButton;

			// 更新标题栏区域
			RECT rcWindow = { 0 };
			::GetWindowRect(m_hOwnerWnd->GetSafeHwnd(), &rcWindow);
			::OffsetRect(&rcWindow, -rcWindow.left, -rcWindow.top);
			m_rcTitle.left = 0;
			m_rcTitle.top = 0;
			m_rcTitle.right = rcWindow.right;
			m_rcTitle.bottom = ::GetSystemMetrics(SM_CYCAPTION) + m_lFrameWidth;

			// 计算按钮区域
			if (m_bCloseBtn)
			{
				m_rcButton[eCloseButton].left = m_rcTitle.right - nButtonWidth;
				m_rcButton[eCloseButton].top = m_rcTitle.top;
				m_rcButton[eCloseButton].right = m_rcTitle.right;
				m_rcButton[eCloseButton].bottom = m_rcTitle.top + nButtonHeight;
			}

			if (m_bMaxBtn)
			{
				BUTTIONTYPE eButtonType = eMaxButton;
				if (::IsZoomed(m_hOwnerWnd->GetSafeHwnd()))
				{
					eButtonType = eRestoreButton;
				}
				else
				{
					eButtonType = eMaxButton;
				}
				m_rcButton[eButtonType].left = m_rcButton[lastButton].left - nButtonWidth;
				m_rcButton[eButtonType].top = m_rcTitle.top;
				m_rcButton[eButtonType].right = m_rcButton[eButtonType].left + nButtonWidth;
				m_rcButton[eButtonType].bottom = m_rcButton[eButtonType].top + nButtonHeight;

				lastButton = eButtonType;
			}

			if (m_bMinBtn)
			{
				m_rcButton[eMinButton].left = m_rcButton[lastButton].left - nButtonWidth;
				m_rcButton[eMinButton].top = m_rcTitle.top;
				m_rcButton[eMinButton].right = m_rcButton[eMinButton].left + nButtonWidth;
				m_rcButton[eMinButton].bottom = m_rcButton[eMinButton].top + nButtonHeight;

				lastButton = eMinButton;
			}
			break;
		}
		case WM_NCCALCSIZE:
		{
			if (wParam == TRUE)
			{
				NCCALCSIZE_PARAMS* pncsp = reinterpret_cast<NCCALCSIZE_PARAMS*>(lParam);
				pncsp->rgrc[0].left += GetSystemMetrics(SM_CYFRAME)/*4*/ + GetSystemMetrics(SM_CYEDGE)/*2*/ + GetSystemMetrics(SM_CYBORDER)/*1*/ + GetSystemMetrics(SM_CYDLGFRAME);
				pncsp->rgrc[0].top += GetSystemMetrics(SM_CYFRAME)/*4*/ + GetSystemMetrics(SM_CYEDGE)/*2*/ + GetSystemMetrics(SM_CYBORDER)/*1*/ + GetSystemMetrics(SM_CYDLGFRAME) + GetSystemMetrics(SM_CYCAPTION);
				pncsp->rgrc[0].right -= GetSystemMetrics(SM_CYFRAME)/*4*/ + GetSystemMetrics(SM_CYEDGE)/*2*/ + GetSystemMetrics(SM_CYBORDER)/*1*/ + GetSystemMetrics(SM_CYDLGFRAME);
				pncsp->rgrc[0].bottom -= GetSystemMetrics(SM_CYFRAME)/*4*/ + GetSystemMetrics(SM_CYEDGE)/*2*/ + GetSystemMetrics(SM_CYBORDER)/*1*/ + GetSystemMetrics(SM_CYDLGFRAME);
			}
			return TRUE;
		}
		case WM_SIZE:
		{
			// 改变标题栏的宽(LOWORD(lParam)是客户区的宽，不是窗口的宽)
			SetTitleSize(LOWORD(lParam) + 2 * (GetSystemMetrics(SM_CXFRAME) + GetSystemMetrics(SM_CXEDGE) + GetSystemMetrics(SM_CXBORDER) + GetSystemMetrics(SM_CXDLGFRAME)), m_rcTitle.Height());

			// 改变按钮的位置
			ChangeCloseButtonRect();

			// 动态设置窗口的区域
			ChangeParentWndRngSize();

			// 刷新
			Refresh();

			return FALSE;
		}
		case WM_NCPAINT:
		{
			// 绘制标题栏和标签
			DrawBar();
			return TRUE;
		}
		case WM_NCMOUSEMOVE:
		{
			POINT pt = { 0 };
			pt.x = GET_X_LPARAM(lParam);
			pt.y = GET_Y_LPARAM(lParam);
			ConverPointToWindow(pt);
			HandleMouseMove(pt);
			return TRUE;
		}
		case WM_NCLBUTTONUP:
		{
			// 获取当前鼠标所在位置
			RECT rcWindow = { 0 };
			::GetWindowRect(m_hOwnerWnd->GetSafeHwnd(), &rcWindow);
			POINT pt = { (SHORT)(LONG)((lParam)), ((SHORT)((((LONG)(lParam)) >> 16) & 0xFFFF)) };
			pt.x -= rcWindow.left;
			pt.y -= rcWindow.top;

			// 判断鼠标位置所在区域，并触发相应的功能
			if (::PtInRect(&m_rcButton[eCloseButton], pt))
			{
				RestoreButtonState();
				::SendMessage(m_hOwnerWnd->GetSafeHwnd(), WM_SYSCOMMAND, SC_CLOSE, NULL);
			}
			else if (::PtInRect(&m_rcButton[eMinButton], pt))
			{
				RestoreButtonState();
				::SendMessage(m_hOwnerWnd->GetSafeHwnd(), WM_SYSCOMMAND, ::IsIconic(m_hOwnerWnd->GetSafeHwnd()) ? SC_RESTORE : SC_MINIMIZE, NULL);
			}
			else if (::PtInRect(&m_rcButton[::IsZoomed(m_hOwnerWnd->GetSafeHwnd()) ? eRestoreButton : eMaxButton], pt))
			{
				RestoreButtonState();
				::SendMessage(m_hOwnerWnd->GetSafeHwnd(), WM_SYSCOMMAND, ::IsZoomed(m_hOwnerWnd->GetSafeHwnd()) ? SC_RESTORE : SC_MAXIMIZE, NULL);
			}
			break;
		}
		case WM_NCLBUTTONDOWN:
		{
			POINT pt = { 0 };
			pt.x = GET_X_LPARAM(lParam);
			pt.y = GET_Y_LPARAM(lParam);
			ConverPointToWindow(pt);

			// 判断鼠标位置所在区域
			if (::PtInRect(&m_rcButton[eCloseButton], pt) ||
				::PtInRect(&m_rcButton[eMinButton], pt) ||
				::PtInRect(&m_rcButton[::IsZoomed(m_hOwnerWnd->GetSafeHwnd()) ? eRestoreButton : eMaxButton], pt))
			{
				return TRUE;
			}
			break;
		}
		case WM_LBUTTONDBLCLK:
		{
			LONG lHitTest = (LONG)wParam;

			// 如果窗口时最小化，则恢复大小
			if (::IsIconic(m_hOwnerWnd->GetSafeHwnd()))
			{
				::SendMessage(m_hOwnerWnd->GetSafeHwnd(), WM_SYSCOMMAND, SC_RESTORE, 0);
			}
			// 如果是双击标题栏，则最大化
			else if (lHitTest == HTCAPTION)
			{
				RestoreButtonState();
				::SendMessage(m_hOwnerWnd->GetSafeHwnd(), WM_SYSCOMMAND, IsZoomed(m_hOwnerWnd->GetSafeHwnd()) ? SC_RESTORE : SC_MAXIMIZE, NULL);
			}
			break;
		}
		case WM_NCMOUSELEAVE:
		{
			m_szButtonState[eRestoreButton] = eNormalState;
			m_szButtonState[eMaxButton] = eNormalState;
			m_szButtonState[eMinButton] = eNormalState;
			m_szButtonState[eCloseButton] = eNormalState;
			DrawBar();
			break;
		}
	}
	return FALSE;
}

void CTitleBar::RestoreButtonState()
{
	m_szButtonState[eRestoreButton] = eNormalState;
	m_szButtonState[eMaxButton] = eNormalState;
	m_szButtonState[eMinButton] = eNormalState;
	m_szButtonState[eCloseButton] = eNormalState;
}

void CTitleBar::SetTitleText(CString strTitleText)
{
    m_strTitle = strTitleText;
	Refresh();
}

void CTitleBar::DrawBar()
{
	CDC* pDC = m_hOwnerWnd->GetWindowDC();

    // 绘制边框
    DrawFrame(pDC);

	// 绘制背景色
	DrawTitleBar(pDC);

	// 绘制文字
	DrawTitleText(pDC);

	// 绘制按钮
	//DrawCloseButton(pDC);
	DrawButton(pDC);

	m_hOwnerWnd->ReleaseDC(pDC);
}

void CTitleBar::DrawButton(CDC* pDC)
{
	if (m_bMinBtn)
	{
		// 加载位图
		HBITMAP hBitmap = ::LoadBitmap(::GetModuleHandle(nullptr), MAKEINTRESOURCE((m_szButtonState[eMinButton] == eNormalState) ? IDB_MIN_NORMAL : IDB_MIN_HOVER));

		// 绘制位图
		HDC hdc = pDC->GetSafeHdc();
		HDC hdcMem = ::CreateCompatibleDC(hdc);
		HBITMAP hOldBitmap = (HBITMAP)::SelectObject(hdcMem, hBitmap);

		BITMAP bm;
		::GetObject(hBitmap, sizeof(bm), &bm);

		::BitBlt(hdc, m_rcButton[eMinButton].left, m_rcButton[eMinButton].top, bm.bmWidth, bm.bmHeight, hdcMem, 0, 0, SRCCOPY);

		// 清理资源
		::SelectObject(hdcMem, hOldBitmap); 
		::DeleteDC(hdcMem);                         
		::DeleteObject(hBitmap);           
	}

	if (m_bMaxBtn)
	{
		DWORD dwID = IDB_MAX_NORMAL;
		BUTTIONTYPE eButtonType = eMaxButton;
		if (::IsZoomed(m_hOwnerWnd->GetSafeHwnd()))
		{
			eButtonType = eRestoreButton;
			if ((m_szButtonState[eMaxButton] == eNormalState))
			{
				dwID = IDB_RESTORE_NORMAL;
			}
			else
			{
				dwID = IDB_RESTORE_HOVER;
			}
		}
		else
		{
			eButtonType = eMaxButton;
			if ((m_szButtonState[eMaxButton] == eNormalState))
			{
				dwID = IDB_MAX_NORMAL;
			}
			else
			{
				dwID = IDB_MAX_HOVER;
			}
		}

		// 加载位图
		HBITMAP hBitmap = ::LoadBitmap(::GetModuleHandle(nullptr), MAKEINTRESOURCE(dwID));

		// 绘制位图
		HDC hdc = pDC->GetSafeHdc();
		HDC hdcMem = ::CreateCompatibleDC(hdc);
		HBITMAP hOldBitmap = (HBITMAP)::SelectObject(hdcMem, hBitmap);

		BITMAP bm;
		::GetObject(hBitmap, sizeof(bm), &bm);

		::BitBlt(hdc, m_rcButton[eButtonType].left, m_rcButton[eButtonType].top, bm.bmWidth, bm.bmHeight, hdcMem, 0, 0, SRCCOPY);

		// 清理资源
		::SelectObject(hdcMem, hOldBitmap);
		::DeleteDC(hdcMem);
		::DeleteObject(hBitmap);
	}

	if (m_bCloseBtn)
	{
		// 加载位图
		HBITMAP hBitmap = ::LoadBitmap(::GetModuleHandle(nullptr), MAKEINTRESOURCE((m_szButtonState[eCloseButton] == eNormalState) ? IDB_CLOSE_NORMAL : IDB_CLOSE_HOVER));

		// 绘制位图
		HDC hdc = pDC->GetSafeHdc();
		HDC hdcMem = ::CreateCompatibleDC(hdc);
		HBITMAP hOldBitmap = (HBITMAP)::SelectObject(hdcMem, hBitmap);

		BITMAP bm;
		::GetObject(hBitmap, sizeof(bm), &bm);

		::BitBlt(hdc, m_rcButton[eCloseButton].left, m_rcButton[eCloseButton].top, bm.bmWidth, bm.bmHeight, hdcMem, 0, 0, SRCCOPY);

		// 清理资源
		::SelectObject(hdcMem, hOldBitmap);
		::DeleteDC(hdcMem);
		::DeleteObject(hBitmap);
	}
}

void CTitleBar::DrawTitleBar(CDC* pDC)
{
	CBrush b(m_clrTb);
	pDC->FillRect(&m_rcTitle, &b);
}

void CTitleBar::DrawFrame(CDC* pDC)
{
	CRect rtWnd;
	m_hOwnerWnd->GetWindowRect(&rtWnd);

	CBrush Brush(m_clrFrame);
	CBrush* pOldBrush = pDC->SelectObject(&Brush);

	//填充顶部框架
	CPoint point;
	point.x = rtWnd.Width();
	point.y = GetSystemMetrics(SM_CYFRAME)/*4*/ + GetSystemMetrics(SM_CYEDGE)/*2*/ + GetSystemMetrics(SM_CYBORDER)/*1*/ + GetSystemMetrics(SM_CYDLGFRAME)/*3*/; // 这些是固定的值，只有在100dpi的时候才一致，如果dpi调高，边框会变宽，但是这几个值不会变。
	pDC->PatBlt(0, m_rcTitle.Height(), point.x, point.y, PATCOPY);

	//填充左侧框架
	point.x = GetSystemMetrics(SM_CXFRAME) + GetSystemMetrics(SM_CXEDGE) + GetSystemMetrics(SM_CXBORDER) + GetSystemMetrics(SM_CXDLGFRAME);
	point.y = rtWnd.Height();
	pDC->PatBlt(0, m_rcTitle.Height(), point.x, point.y, PATCOPY);

	//填充底部框架
	point.x = rtWnd.Width();
	point.y = GetSystemMetrics(SM_CYFRAME) + GetSystemMetrics(SM_CYEDGE) + GetSystemMetrics(SM_CYBORDER) + GetSystemMetrics(SM_CYDLGFRAME);
	pDC->PatBlt(0, rtWnd.Height() - point.y, point.x, point.y, PATCOPY);

	//填充右侧框架
	point.x = GetSystemMetrics(SM_CXFRAME) + GetSystemMetrics(SM_CXEDGE) + GetSystemMetrics(SM_CXBORDER) + GetSystemMetrics(SM_CXDLGFRAME);
	point.y = rtWnd.Height();
	pDC->PatBlt(rtWnd.Width() - point.x, m_rcTitle.Height(), point.x, point.y, PATCOPY);

	pDC->SelectObject(pOldBrush);
}

void CTitleBar::DrawTitleText(CDC* pDC)
{
	//重写标题文字
	int nOldMode = pDC->SetBkMode(TRANSPARENT);
	COLORREF clOldText = pDC->SetTextColor(m_clrTitleText);
	pDC->SelectStockObject(SYSTEM_FIXED_FONT);

	pDC->DrawText(m_strTitle, &m_rcTitle, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	pDC->SetBkMode(nOldMode);
	pDC->SetTextColor(clOldText);
}

void CTitleBar::DrawCloseButton(CDC* pDC)
{
	//1.绘制
	if (m_bHoverStatus)
	{
		pDC->SetDCPenColor(RGB(0, 0, 0));
		pDC->SelectObject(GetStockObject(DC_PEN));
	}
	else
	{
		pDC->SetDCPenColor(RGB(0, 0, 0));
		pDC->SelectObject(GetStockObject(DC_PEN));
	}

	//pDC->Rectangle(&m_rcCloseButton);
	if (m_bHoverStatus)
	{
		CBrush b(RGB(200, 10, 10));
		pDC->FillRect(&m_rcCloseButton, &b);
	}
	else
	{
		CBrush b(RGB(150, 10, 10));
		pDC->FillRect(&m_rcCloseButton, &b);
	}

	POINT pt;
	pt.x = (m_rcCloseButton.left + 5);
	pt.y = m_rcCloseButton.top + 5;
	pDC->MoveTo(pt);
	pDC->LineTo(m_rcCloseButton.right - 5, m_rcCloseButton.bottom - 5);

	pt.x = (m_rcCloseButton.right - 5);
	pt.y = m_rcCloseButton.top + 5;
	pDC->MoveTo(pt);
	pDC->LineTo(m_rcCloseButton.left + 5, m_rcCloseButton.bottom - 5);
}

void CTitleBar::HandleMouseMove(POINT pt)
{
	// 判断是否在按钮区域
	BOOL bNeedFresh = FALSE;
	TestButtonState(pt, bNeedFresh);
	if (bNeedFresh)
	{
		Refresh();
		bNeedFresh = FALSE;
	}

	// 跟踪鼠标离开事件
	TRACKMOUSEEVENT tme = { 0 };
	tme.cbSize = sizeof(TRACKMOUSEEVENT);
	tme.dwFlags = TME_LEAVE | TME_NONCLIENT;
	tme.hwndTrack = m_hOwnerWnd->GetSafeHwnd();
	::TrackMouseEvent(&tme);
}

void CTitleBar::TestButtonState(POINT pt, BOOL& bNeedFresh)
{
	for (int nIndex = eMinButton; nIndex < eButtonCount; nIndex++)
	{
		bNeedFresh = ChangeButtonState(m_rcButton[nIndex], pt, m_szButtonState[nIndex]);
		if (bNeedFresh)
		{
			break;
		}
	}
}

BOOL CTitleBar::ChangeButtonState(RECT& rcButton, POINT pt, EnumControlState& nButtonState)
{
	BOOL bNeedFresh = FALSE;

	// 如果鼠标位置在按钮区域内，则设置Hover状态
	if (::PtInRect(&rcButton, pt))
	{
		if (nButtonState != eHoverState)
		{
			nButtonState = eHoverState;
			bNeedFresh = TRUE;
		}
	}
	else if (nButtonState != eNormalState)
	{
		nButtonState = eNormalState;
		bNeedFresh = TRUE;
	}

	return bNeedFresh;
}

BOOL CTitleBar::HandleMouseDownUp(POINT pt)
{
	if ((m_rcCloseButton.PtInRect(pt)))
	{
		// 退出程序
		PostQuitMessage(0);
		return TRUE;
	}
	return FALSE;
}

BOOL CTitleBar::ConverPointToWindow(POINT& pt)
{
	RECT rcWindow = { 0 };
	::GetWindowRect(m_hOwnerWnd->GetSafeHwnd(), &rcWindow);
	pt.x -= rcWindow.left;
	pt.y -= rcWindow.top;
	return TRUE;
}

void CTitleBar::Refresh()
{
    DrawBar();
}

void CTitleBar::SetTitleSize(int nWidth, int nHeight)
{
	m_rcTitle.right = m_rcTitle.left + nWidth;
	m_rcTitle.bottom = m_rcTitle.top + nHeight;
}

void CTitleBar::ChangeParentWndRngSize()
{
	// 动态设置窗口区域，否则拉到最大的时候就拉不大了
	CRect rcWindow;
	m_hOwnerWnd->GetWindowRect(&rcWindow);
	m_hOwnerWnd->ScreenToClient(&rcWindow);
	HRGN hRgn = ::CreateRoundRectRgn(0, 0, rcWindow.Width(), rcWindow.Height(), 0, 0);
	::SetWindowRgn(m_hOwnerWnd->GetSafeHwnd(), hRgn, TRUE);
	::DeleteObject(hRgn);
}

void CTitleBar::ChangeCloseButtonRect()
{
	// m_rcTitle是动态改变的
	m_ptCloseButton.x = m_rcTitle.Width() - m_nWidthCloseButton;
	m_rcCloseButton.left = m_ptCloseButton.x;
	m_rcCloseButton.right = m_rcCloseButton.left + m_nWidthCloseButton;
}
