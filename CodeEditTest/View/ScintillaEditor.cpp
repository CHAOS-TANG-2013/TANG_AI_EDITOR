#include "pch.h"
#include "ScintillaEditor.h"


WNDPROC CScintillaEditor::sm_scintillaDefaultProc = nullptr;
const int CScintillaEditor::_SC_MARGE_LINENUMBER = 0;
const int CScintillaEditor::_SC_MARGE_SYMBOL = 1;
const int CScintillaEditor::_SC_MARGE_CHANGEHISTORY = 2;
const int CScintillaEditor::_SC_MARGE_FOLDER = 3;

const int MARK_BOOKMARK = 20;
const int MARK_HIDELINESBEGIN = 19;
const int MARK_HIDELINESEND = 18;
const int MARK_HIDELINESUNDERLINE = 17;

CScintillaEditor::CScintillaEditor(HINSTANCE hInstance, HWND hParentWnd, LONG lControlID)
{
	// 注册窗口类
	if (!Scintilla_RegisterClasses(hInstance))
	{

	}
	m_hInstance = hInstance;
	m_hParentwnd = hParentWnd;
	m_lControlID = lControlID;
}

CScintillaEditor::~CScintillaEditor()
{
	Scintilla_ReleaseResources();
}

void CScintillaEditor::Create(HWND hParentWnd)
{
	// 创建Scintilla编辑框
	m_hSelf = ::CreateWindowEx(0, TEXT("Scintilla"), TEXT("Tang_Editor"), WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN | WS_EX_RTLREADING | WS_VSCROLL | WS_HSCROLL,
		0, 0, 100, 100,
		hParentWnd, (HMENU)m_lControlID, m_hInstance, NULL);

	m_hParentwnd = hParentWnd;

	// 修改Scintilla编辑框的回调函数
	::SetWindowLongPtr(m_hSelf, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(this));
	sm_scintillaDefaultProc = reinterpret_cast<WNDPROC>(::SetWindowLongPtr(m_hSelf, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(scintillaStatic_Proc)));

	// 给Scintilla发送消息获取回调函数
	m_pScintillaFunc = (SCINTILLA_FUNC)::SendMessage(m_hSelf, SCI_GETDIRECTFUNCTION, 0, 0);
	m_pScintillaPtr = (SCINTILLA_PTR)::SendMessage(m_hSelf, SCI_GETDIRECTPOINTER, 0, 0);

	// 初始化编辑框
	Init();
}

LRESULT CALLBACK CScintillaEditor::scintillaStatic_Proc(HWND hwnd, UINT Message, WPARAM wParam, LPARAM lParam)
{
	CScintillaEditor* pScint = (CScintillaEditor*)(::GetWindowLongPtr(hwnd, GWLP_USERDATA));
	if (pScint)
		return (pScint->scintillaNew_Proc(hwnd, Message, wParam, lParam));
	else
		return ::DefWindowProc(hwnd, Message, wParam, lParam);
}

LRESULT CScintillaEditor::Execute(UINT Msg, WPARAM wParam, LPARAM lParam) const
{
	try
	{
		return (m_pScintillaFunc) ? m_pScintillaFunc(m_pScintillaPtr, Msg, wParam, lParam) : -1;
	}
	catch (...)
	{
		return -1;
	}
};

void CScintillaEditor::ResizeTo(RECT& rect)
{
	::MoveWindow(m_hSelf, rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top, TRUE);
	Redraw();
}

void CScintillaEditor::Redraw(BOOL bForceUpdate)
{
	::InvalidateRect(m_hSelf, nullptr, TRUE);
	if (bForceUpdate)
		::UpdateWindow(m_hSelf);
}

LRESULT CScintillaEditor::scintillaNew_Proc(HWND hwnd, UINT Message, WPARAM wParam, LPARAM lParam)
{
	return ::CallWindowProc(sm_scintillaDefaultProc, hwnd, Message, wParam, lParam);
}

void CScintillaEditor::Init()
{
	// 总共可以显示5个边距，0号用来显示行号，一定要设置边距宽度才会显示行号
	//Execute(SCI_SETMARGINTYPEN, 0, SC_MARGIN_NUMBER);
	//Execute(SCI_SETMARGINWIDTHN, 0, 30);
	//Execute(SCI_MARKERSETFORE, 0, 0x0000FF);
	//Execute(SCI_SETMARGINTYPEN, 1, SC_MARGIN_SYMBOL);
	//Execute(SCI_SETMARGINWIDTHN, 1, 10);
	//Execute(SCI_SETMARGINMASKN, 1, 0x06);

	Execute(SCI_SETMARGINTYPEN, 0, SC_MARGIN_NUMBER);
	Execute(SCI_SETMARGINWIDTHN, 0, 30);
	Execute(SCI_MARKERSETBACK, 0, 0x000000);
	Execute(SCI_SETCHANGEHISTORY, SC_CHANGE_HISTORY_ENABLED | SC_MARKNUM_HISTORY_MODIFIED, 1);
}

void CScintillaEditor::Release()
{
	delete this;
}

void CScintillaEditor::SetWindowText(CString& strText)
{
	int len = WideCharToMultiByte(CP_UTF8, 0, (LPCWCH)strText, -1, NULL, 0, NULL, NULL);
	char* destination = new char[len + 1];
	::ZeroMemory(destination, len + 1);
	WideCharToMultiByte(CP_UTF8, 0, (LPCWCH)strText, -1, destination, len, NULL, NULL);
	destination[len] = '\0';
	Execute(SCI_SETTEXT, 0, reinterpret_cast<LPARAM>(destination));
}

HWND CScintillaEditor::GetSafeHwnd()
{
	return m_hSelf;
}

void CScintillaEditor::GetWindowRect(LPRECT lpRect)
{
	::GetWindowRect(m_hSelf, lpRect);
}

void CScintillaEditor::GetWindowText(CString& strText)
{
	int length = 0;
	length = Execute(SCI_GETTEXTLENGTH, 0, 0);
	m_strSource.Empty();

	if (length)
	{
		char* buffer = new char[length + 1];
		Execute(SCI_GETTEXT, length + 1, (LPARAM)buffer);
		buffer[length] = '\0';
		int len = MultiByteToWideChar(CP_UTF8, 0, (const char*)buffer, length, NULL, 0);
		wchar_t* destination = new wchar_t[len + 1];
		::ZeroMemory(destination, len + 1);
		MultiByteToWideChar(CP_UTF8, 0, (const char*)buffer, length, destination, len);
		destination[len] = _T('\0');
		m_strSource = destination;
		strText = m_strSource;
		delete[] buffer;
	}
}
