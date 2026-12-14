//https://blog.csdn.net/youyudexiaowangzi/article/details/85237075?ops_request_misc=%257B%2522request%255Fid%2522%253A%2522168433587116800222838969%2522%252C%2522scm%2522%253A%252220140713.130102334.pc%255Fall.%2522%257D&request_id=168433587116800222838969&biz_id=0&utm_medium=distribute.pc_search_result.none-task-blog-2~all~first_rank_ecpm_v1~rank_v31_ecpm-3-85237075-null-null.142^v87^insert_down1,239^v2^insert_chatgpt&utm_term=MFC%E5%8F%96%E6%B6%88%E6%A0%87%E9%A2%98%E6%A0%8F%E5%92%8C%E8%BE%B9%E6%A1%86&spm=1018.2226.3001.4187

// MainFrm.cpp: CMainFrame 类的实现
//

#include "pch.h"
#include "..\..\Application\framework.h"
#include "..\..\CodeEditTest.h"

#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CMainFrame
namespace nsCodeEditTest
{
	IMPLEMENT_DYNAMIC(CMainFrame, CFrameWnd)

	BEGIN_MESSAGE_MAP(CMainFrame, CFrameWnd)
		ON_WM_CREATE()
		ON_WM_SETFOCUS()
		ON_WM_SIZE(&CMainFrame::OnSize)
		ON_WM_NCACTIVATE()
		ON_WM_PAINT(&CMainFrame::OnPaint)
		ON_MESSAGE(WM_SETTITLE, &CMainFrame::OnSetTitle)
	END_MESSAGE_MAP()

	CMainFrame::CMainFrame() noexcept
		:m_dlgChild(this)
	{

	}

	CMainFrame::~CMainFrame()
	{
	}

	int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
	{
		if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
		{
			return -1;
		}

		// 窗口居中
		CenterWindow();

		// 创建子对话框
		if (m_dlgChild.Create(IDD_DIALOG_CHILD, this))
		{
			m_dlgChild.ShowWindow(SW_SHOW);
			m_dlgChild.UpdateWindow();
		}

		// 创建标题栏
		m_titleBar.Creat(this);

		EnableDocking(CBRS_ALIGN_ANY);

		return 0;
	}

	BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs)
	{
		if (!CFrameWnd::PreCreateWindow(cs))
			return FALSE;

		cs.style = WS_OVERLAPPED;		// 这种标题栏不带按钮
		//cs.style = WS_OVERLAPPEDWINDOW; // 这种标题栏带按钮
		//cs.style = WS_POPUP;
		//cs.style = WS_CHILD;
		//cs.style |= WS_THICKFRAME;
		//cs.style &= ~WS_CAPTION;
		//cs.style &= ~WS_THICKFRAME;
		//cs.style &= ~WS_DLGFRAME;
		//cs.style &= ~WS_BORDER;
		

		//cs.dwExStyle &= ~WS_EX_CLIENTEDGE;
		//cs.dwExStyle &= ~WS_EX_DLGMODALFRAME;
		//cs.dwExStyle &= ~WS_EX_WINDOWEDGE;

		cs.x = 0;
		cs.y = 0;
		cs.cx = 1440;
		cs.cy = 850;

		cs.hMenu = NULL;

		cs.lpszClass = AfxRegisterWndClass(0);

		return TRUE;
	}

#ifdef _DEBUG
	void CMainFrame::AssertValid() const
	{
		CFrameWnd::AssertValid();
	}

	void CMainFrame::Dump(CDumpContext& dc) const
	{
		CFrameWnd::Dump(dc);
	}

#endif //_DEBUG

	void CMainFrame::OnSetFocus(CWnd* /*pOldWnd*/)
	{
		// 将焦点前移到视图窗口
		//m_wndView.SetFocus();
	}

	void CMainFrame::OnSize(UINT nType, int cx, int cy)
	{
		CRect rcMain = { 0 };
		GetClientRect(&rcMain);
		m_dlgChild.MoveWindow(rcMain.left, rcMain.top, rcMain.right - rcMain.left, rcMain.bottom - rcMain.top);
	}

	BOOL CMainFrame::OnCmdMsg(UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo)
	{
		// 让视图第一次尝试该命令
		//if (m_wndView.OnCmdMsg(nID, nCode, pExtra, pHandlerInfo))
			//return TRUE;

		// 否则，执行默认处理
		return CFrameWnd::OnCmdMsg(nID, nCode, pExtra, pHandlerInfo);
	}

	void CMainFrame::OnPaint()
	{
		// 获取客户区大小
		CRect rcClient;
		GetClientRect(&rcClient);

		// 获取窗口大小
		CRect rcWindow;
		GetWindowRect(&rcWindow);
		ScreenToClient(&rcWindow);

		CPaintDC dc(this);
		CBrush b(RGB(50,50,50));
		dc.FillRect(&rcClient, &b);
	}

	LRESULT CMainFrame::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
	{
		int a = GetSystemMetrics(SM_CYFRAME);
		int a1 = GetSystemMetrics(SM_CYDLGFRAME);
		int a3 = GetSystemMetrics(SM_CYEDGE);
		int a2 = GetSystemMetrics(SM_CYBORDER);

		LRESULT lRet = m_titleBar.MessageHandle(message, wParam, lParam);
		if (lRet == 1)
		{
			return lRet;
		}

		return CFrameWnd::WindowProc(message, wParam, lParam);
	}

	LRESULT CMainFrame::OnSetTitle(WPARAM wParam, LPARAM lParam)
	{
		CString strTitle = *(CString*)lParam;
		m_titleBar.SetTitleText(strTitle);
		return TRUE;
	}
}

