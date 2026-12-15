/*@file
*************************************************************************
模块:  CodeEditTest
文件:  DxAppShell.h
功能:  IAppShell 的 Direct3D 11 实现，使用 Win32 创建无边框主窗口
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
	功能:  Direct3D 11 主窗口，使用纯 Win32 创建并处理窗口消息
	备注:  标题栏和窗口边框由 D3D11 渲染；内容区仍承载 MFC 子对话框
	作者:  tangweichao, 2026.12.15
	******************************************************************/
	class CDxMainWindow
	{
	public:
		CDxMainWindow();
		~CDxMainWindow();

	public:
		// 创建无边框主窗口
		bool CreateShellWindow(const AppShellOptions& options);

		// 设置窗口标题
		void SetShellTitle(const wchar_t* pszTitle);

		// 获取主窗口句柄
		HWND GetHwnd() const { return m_hwnd; }

		// 渲染一帧，返回是否实际执行了渲染
		bool RenderFrame();

	private:
		// 静态窗口过程，转发到对象成员函数
		static LRESULT CALLBACK StaticWndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);

		// 成员窗口过程
		LRESULT HandleMessage(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);

		// 初始化渲染器并创建内容子对话框
		bool InitializeWindow();

		// 销毁窗口相关资源
		void OnDestroy();

		// 布局内容区子对话框
		void LayoutContent();

		// 命中标题栏按钮，返回 0=无 1=最小化 2=最大化 3=关闭
		int HitButton(int x, int y) const;

		// 把命中编号转换为按钮枚举
		static DxTitleButton ToButton(int hit);

		// 执行标题栏按钮命令
		void OnButtonClicked(DxTitleButton button);

		// 处理非客户区命中测试
		LRESULT OnHitTest(LPARAM lParam);

		// 处理窗口最小/最大尺寸约束
		void OnGetMinMaxInfo(MINMAXINFO* pmmi);

		// 鼠标移动
		void OnMouseMove(int x, int y);

		// 鼠标左键按下
		void OnLButtonDown(int x, int y);

		// 鼠标左键抬起
		void OnLButtonUp(int x, int y);

		// 鼠标离开窗口
		void OnMouseLeave();

		// 处理自定义标题消息
		LRESULT OnSetTitle(LPARAM lParam);

	private:
		HWND			m_hwnd = nullptr;
		HINSTANCE		m_hInstance = nullptr;
		CDxRenderer		m_renderer;
		CChildDlg		m_dlgChild;
		CWnd			m_hostWrapper;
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

		// 是否由应用层驱动实时渲染帧循环
		virtual bool UsesFrameLoop() const;

		// 渲染一帧
		virtual bool RenderFrame();

	private:
		CDxMainWindow*		m_pWindow;
	};
}
