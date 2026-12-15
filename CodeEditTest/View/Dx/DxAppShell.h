/*@file
*************************************************************************
模块:  CodeEditTest
文件:  DxAppShell.h
功能:  IAppShell 的 Direct3D 11 实现，创建无边框主窗口并承载现有编辑界面
作者:  tangweichao, 2026.12.15
************************************************************************/

#pragma once

#include "..\Shell\IAppShell.h"
#include "DxRenderer.h"
#include "..\Mfc\CChildDlg.h"

namespace nsCodeEditTest
{
	/*@class
	*******************************************************************
	类名:  CDxMainWindow
	功能:  Direct3D 11 主窗口，负责窗口消息、标题栏交互与子界面布局
	备注:  标题栏和窗口边框由 D3D11 绘制，内容区继续承载 CChildDlg
	作者:  tangweichao, 2026.12.15
	******************************************************************/
	class CDxMainWindow : public CWnd
	{
	public:
		CDxMainWindow();
		virtual ~CDxMainWindow();

	public:
		// 创建无边框主窗口
		bool CreateShellWindow(const AppShellOptions& options);

		// 设置窗口标题
		void SetShellTitle(const wchar_t* pszTitle);

	protected:
		DECLARE_MESSAGE_MAP()

		afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
		afx_msg void OnDestroy();
		afx_msg void OnSize(UINT nType, int cx, int cy);
		afx_msg void OnPaint();
		afx_msg void OnTimer(UINT_PTR nIDEvent);
		afx_msg void OnMouseMove(UINT nFlags, CPoint point);
		afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
		afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
		afx_msg void OnMouseLeave();
		afx_msg LRESULT OnSetTitle(WPARAM wParam, LPARAM lParam);

		virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

	private:
		// 布局内容区子对话框
		void LayoutContent();

		// 命中标题栏按钮，返回 0=无 1=最小化 2=最大化 3=关闭
		int HitButton(const CPoint& pt) const;

		// 把命中编号转换为按钮枚举
		static DxTitleButton ToButton(int hit);

		// 执行标题栏按钮命令
		void OnButtonClicked(DxTitleButton button);

		// 处理非客户区命中测试
		LRESULT OnHitTest(LPARAM lParam);

		// 处理窗口最小/最大尺寸约束
		void OnGetMinMaxInfo(MINMAXINFO* pmmi);

	private:
		CDxRenderer		m_renderer;
		CChildDlg		m_dlgChild;
		CString			m_strTitle;
		DxTitleButton	m_hoverButton = DxTitleButton::None;
		DxTitleButton	m_pressedButton = DxTitleButton::None;
		bool			m_bMouseTracking = false;
	};

	/*@class
	*******************************************************************
	类名:  CDxAppShell
	功能:  IAppShell 的 Direct3D 11 实现
	备注:  内部封装 CDxMainWindow
	作者:  tangweichao, 2026.12.15
	******************************************************************/
	class CDxAppShell : public IAppShell
	{
	public:
		CDxAppShell();
		virtual ~CDxAppShell();

	public:
		// 创建 Direct3D 11 主窗口
		virtual bool Create(const AppShellOptions& options);

		// 销毁主窗口并释放资源
		virtual void Destroy();

		// 获取主窗口句柄
		virtual HWND GetHwnd() const;

		// 显示主窗口
		virtual void Show(int nCmdShow);

		// 设置窗口标题
		virtual void SetTitle(const wchar_t* pszTitle);

		// 调整主窗口大小
		virtual void Resize(int cx, int cy);

	private:
		CDxMainWindow*		m_pWindow;
	};
}
