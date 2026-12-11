#pragma once


class CTitleBar
{
public:
	enum EnumControlState
	{
		eNormalState,		// "Normal" 状态
		eHoverState,		// "Hover" 状态
		ePressState,		// "Press" 状态
		eFocusState,		// "Focus" 状态
		eDefaultState,		// "Default" 状态
		eDisableState,		// "Disable" 状态
		eInvalidState,		// 无效状态, 用于初始化
		eSelectedState,		// "Selected" 状态
		eReadOnlyState		// "ReadOnly" 状态
	};

	typedef enum buttonType
	{
		eMinButton,
		eMaxButton,
		eRestoreButton,
		eCloseButton,
		eButtonCount

	}BUTTIONTYPE;

public:
	CTitleBar();
	~CTitleBar();

public:
	// 创建标题栏
	void Creat(CWnd* hwnd);

	// 消息响应
	LRESULT MessageHandle(UINT message, WPARAM wParam, LPARAM lParam);

	// 刷新标题栏
	void Refresh();

	// 设置标题栏大小
	void SetTitleSize(int nWidth, int nHeight);

	// 改变窗口区域大小
	void ChangeParentWndRngSize();

	// 改变关闭按钮的区域大小
	void ChangeCloseButtonRect();


public:
	// 设置标题栏文字
	void SetTitleText(CString lpTitleText);

private:
	// 绘制标题栏
	void DrawBar();

	// 绘制标题栏
	void DrawTitleBar(CDC* pDC);

	// 绘制边框
	void DrawFrame(CDC* pDC);

	// 绘制文字
	void DrawTitleText(CDC* pDC);

	// 绘制关闭按钮
	void DrawCloseButton(CDC* pDC);

	void DrawButton(CDC* pDC);

private:
	void HandleMouseMove(POINT pt);

	BOOL HandleMouseDownUp(POINT pt);

	void TestButtonState(POINT pt, BOOL& bNeedFresh);

	BOOL ChangeButtonState(RECT& rcButton, POINT pt, EnumControlState& nButtonState);

	void RestoreButtonState();

private:
	BOOL ConverPointToWindow(POINT& pt);

private:
	CWnd*				m_hOwnerWnd = nullptr;							// 所有者窗口
	CString				m_strTitle;								// 标题栏文字
	COLORREF			m_clrTb;								// 标题栏背景色
	COLORREF			m_clrFrame;								// 边框颜色
	COLORREF			m_clrTitleText;							// 标题栏字体颜色

	CRect				m_rcTitle;								// 标题栏区域(客户区坐标系)
	CRect				m_rcCloseButton;						// 关闭按钮的区域
	BOOL				m_bHoverStatus;							// 关闭按钮状态
	INT					m_nWidthCloseButton;					// 按钮的宽度
	POINT				m_ptCloseButton;						// 关闭按钮的左上角坐标

	BOOL				m_bMinBtn = TRUE;						// 是否有最小化按钮
	BOOL				m_bMaxBtn = TRUE;						// 是否有最大化按钮
	BOOL				m_bCloseBtn = TRUE;
	int					m_lFrameWidth = 8;
	RECT				m_rcButton[eButtonCount];				// 所有按钮的区域
	EnumControlState	m_szButtonState[eButtonCount];			// 所有按钮的状态
};

