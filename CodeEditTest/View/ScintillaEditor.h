#pragma once
#include "..\..\..\1.notepad++\notepad-plus-plus-master\scintilla\include\Scintilla.h"
#include "..\..\..\1.notepad++\notepad-plus-plus-master\lexilla\include\SciLexer.h"

class CScintillaEditor
{
public:
	typedef sptr_t(*SCINTILLA_FUNC) (void*, unsigned int, uptr_t, sptr_t);
	typedef void* SCINTILLA_PTR;

public:
	CScintillaEditor() = delete;
	CScintillaEditor(HINSTANCE hInstance, HWND hParentWnd = nullptr, LONG lControlID = 0);
	~CScintillaEditor();

public:
	// 创建编辑框
	void Create(HWND hParentWnd);

	// 初始化
	void Init();

	// 释放资源
	void Release();

public:
	// 设置文本
	void SetWindowText(CString& strText);

	// 获取窗口句柄
	HWND GetSafeHwnd();

	// 获取窗口区域
	void GetWindowRect(LPRECT lpRect);

	// 获取编辑框文本
	void GetWindowText(CString& strText);

	// 执行命令
	LRESULT Execute(UINT Msg, WPARAM wParam = 0, LPARAM lParam = 0) const;

	// 改变窗口大小
	void ResizeTo(RECT& rect);

	// 重绘
	void Redraw(BOOL bForceUpdate = FALSE);

private:
	// 作为CScintillaEditor的窗口处理函数入口(就是用这个替换Scintilla编辑框默认注册的窗口处理函数)
	static LRESULT CALLBACK scintillaStatic_Proc(HWND hwnd, UINT Message, WPARAM wParam, LPARAM lParam);

private:
	// CScintillaEditor真正的窗口处理函数
	LRESULT scintillaNew_Proc(HWND hwnd, UINT Message, WPARAM wParam, LPARAM lParam);

private:
	static WNDPROC sm_scintillaDefaultProc;
	static const int _SC_MARGE_LINENUMBER;
	static const int _SC_MARGE_SYMBOL;
	static const int _SC_MARGE_FOLDER;
	static const int _SC_MARGE_CHANGEHISTORY;

private:
	SCINTILLA_FUNC m_pScintillaFunc = nullptr; 
	SCINTILLA_PTR m_pScintillaPtr = nullptr; 
	HINSTANCE m_hInstance = nullptr;
	HWND m_hParentwnd = nullptr;
	HWND m_hSelf = nullptr;
	LONG m_lControlID = 0L;
	CString m_strSource;
};

