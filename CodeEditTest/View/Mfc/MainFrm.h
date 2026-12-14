
// MainFrm.h: CMainFrame 类的接口
//

#pragma once
#include "ChildView.h"
#include "CChildDlg.h"
#include "..\..\Common\TitleBar\TitleBar.h"

namespace nsCodeEditTest
{
	class CMainFrame : public CFrameWnd
	{
	public:
		CMainFrame() noexcept;
		virtual ~CMainFrame();

	protected:
		DECLARE_DYNAMIC(CMainFrame)

	public:
		void DrawTitleBar(CDC* pDC);

	public:
		virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
		
		virtual BOOL OnCmdMsg(UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo);

	public:
		#ifdef _DEBUG
		virtual void AssertValid() const;
		
		virtual void Dump(CDumpContext& dc) const;
		#endif

	protected:	
		DECLARE_MESSAGE_MAP()

		afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
		
		afx_msg void OnSetFocus(CWnd* pOldWnd);
		
		afx_msg void OnSize(UINT nType, int cx, int cy);
		
		afx_msg void OnPaint();
		
		virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
		
		LRESULT OnSetTitle(WPARAM wParam, LPARAM lParam);
		
	protected:
		CToolBar		m_wndToolBar;
		CChildDlg		m_dlgChild;
		CTitleBar		m_titleBar;
	};
}


