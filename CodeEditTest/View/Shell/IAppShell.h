/*@file
*************************************************************************
模块:  CodeEditTest
文件:  IAppShell.h
功能:  UI 外壳抽象，隔离具体实现（当前 MFC，后续可换 DirectX）
作者:  tangweichao, 2026.12.14
************************************************************************/

#pragma once
#include <windows.h>

namespace nsCodeEditTest
{
	// 创建外壳时使用的参数
	struct AppShellOptions
	{
		HINSTANCE		hInstance = nullptr;
		int				nWidth    = 1440;
		int				nHeight   = 850;
		const wchar_t*	pszTitle  = L"CodeEditTest";
	};

	/*@class
	*******************************************************************
	类名:  IAppShell
	功能:  顶层窗口外壳的最小契约：创建、销毁、显示、设标题、调整大小
	备注:  上层只依赖本接口，不直接引用 CMainFrame
	作者:  tangweichao, 2026.12.14
	******************************************************************/
	class IAppShell
	{
	public:
		virtual ~IAppShell() {}

	public:
		// 创建外壳窗口，失败返回 false
		virtual bool Create(const AppShellOptions& options) = 0;

		// 销毁外壳窗口并释放资源
		virtual void Destroy() = 0;

		// 获取顶层窗口句柄，未创建时返回 nullptr
		virtual HWND GetHwnd() const = 0;

		// 以指定 SW_* 命令显示窗口
		virtual void Show(int nCmdShow) = 0;

		// 设置窗口标题
		virtual void SetTitle(const wchar_t* pszTitle) = 0;

		// 调整窗口客户区大小
		virtual void Resize(int cx, int cy) = 0;

		// 是否由应用层驱动实时渲染帧循环
		virtual bool UsesFrameLoop() const { return false; }

		// 渲染一帧，返回是否实际渲染
		virtual bool RenderFrame() { return false; }
	};

	// 可用的外壳实现
	enum class AppShellKind
	{
		Mfc = 0,
		DirectX,
	};

	// 工厂：调用方负责 Destroy 并 delete
	IAppShell* CreateAppShell(AppShellKind kind);
}
