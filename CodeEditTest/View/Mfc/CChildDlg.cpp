#include "pch.h"
#include "CChildDlg.h"

namespace nsCodeEditTest
{
	CChildDlg::CChildDlg(CWnd* pParent)
		: CDialog(CChildDlg::IDD, pParent)
	{
		m_bIsTiming = FALSE;
		m_bSuppressEditorChange = FALSE;
	}

	CChildDlg::~CChildDlg()
	{

	}

	void CChildDlg::DoDataExchange(CDataExchange* pDX)
	{
		CDialog::DoDataExchange(pDX);

		DDX_Control(pDX, IDC_EDIT_SOURCE, m_EdSource);
		DDX_Control(pDX, IDC_EDIT_LOG, m_EdLog);
		DDX_Control(pDX, IDC_RADIO_EDIT, m_RbEditMode);
		DDX_Control(pDX, IDC_RADIO_PREVIEW, m_RbPreviewMode);
		DDX_Control(pDX, IDC_BUTTON_ADD, m_BtnAdd);
		DDX_Control(pDX, IDC_BUTTON_DELETE, m_BtnDelete);
		DDX_Control(pDX, IDC_BUTTON_RESETTIME, m_BtnResetTime);
		DDX_Control(pDX, IDC_BUTTON_COMPLETE, m_BtnComplete);
		DDX_Control(pDX, IDC_COMBO_FUNCTIONS, m_CbFunction);
		DDX_Control(pDX, IDC_STATIC_TIME, m_StTime);
		DDX_Control(pDX, IDC_STATIC_USEDTIME2, m_StUsedTime2);
		DDX_Control(pDX, IDC_TREE_FILE, m_TcFiles);
	}

	BOOL CChildDlg::PreTranslateMessage(MSG* pMsg)
	{
		//if (pMsg->message == WM_KEYDOWN)  // 判断是否有按键按下
		//{
		//	switch (pMsg->wParam)
		//	{
		//	case VK_TAB:
		//		break;
		//	default:
		//		break;
		//	}
		//}

		return FALSE;
	}

	BEGIN_MESSAGE_MAP(CChildDlg, CDialog)
		ON_BN_CLICKED(IDC_BUTTON_RESETTIME, &CChildDlg::OnBnClickedButtonResettime)
		ON_BN_CLICKED(IDC_RADIO_EDIT, &CChildDlg::OnRadioEditModeClick)
		ON_BN_CLICKED(IDC_RADIO_PREVIEW, &CChildDlg::OnRadioPreviewModeClick)
		ON_BN_CLICKED(IDC_BUTTON_PREVIEW, &CChildDlg::OnBnClickedButtonPreview)
		//ON_EN_CHANGE(IDC_EDIT_SOURCE, &CChildDlg::OnEditSouceChanged)
		ON_EN_CHANGE(IDC_EDIT_SOURCE, &CChildDlg::OnEditSouceChanged)
		ON_BN_CLICKED(IDC_BUTTON_COMPLETE, &CChildDlg::OnBnClickedButtonComplete)
		ON_BN_CLICKED(IDC_BUTTON_ADD, &CChildDlg::OnBnClickedButtonAdd)
		ON_MESSAGE(WM_UPDATETIME, &CChildDlg::OnUpdateTime)
		ON_CBN_SELCHANGE(IDC_COMBO_FUNCTIONS, &CChildDlg::OnCbnSelchangeComboFunctions)
		ON_BN_CLICKED(IDC_BUTTON_DELETE, &CChildDlg::OnBnClickedButtonDelete)
		ON_NOTIFY(NM_DBLCLK, IDC_TREE_FILE, &CChildDlg::OnDoubleClickFiles)
		ON_WM_SIZE(&CChildDlg::OnSize)
		ON_WM_PAINT(&CChildDlg::OnPaint)
		ON_WM_CTLCOLOR() //OnCtlColor

	END_MESSAGE_MAP()

	//==========================================================初始化
	BOOL CChildDlg::OnInitDialog()
	{
		CDialog::OnInitDialog();

		// 创建代码编辑框
		// Standard Win32 EDIT control is used as the source editor
		LOGFONT lf = { 0 };
		lf.lfHeight = -14;
		lf.lfWeight = FW_NORMAL;
		lf.lfCharSet = DEFAULT_CHARSET;
		lstrcpyn(lf.lfFaceName, _T("Consolas"), LF_FACESIZE);
		m_FontEditor.CreateFontIndirect(&lf);
		m_EdSource.SetFont(&m_FontEditor);

		// Four-character tab stops, no practical text limit
		m_EdSource.SetTabStops(16);
		m_EdSource.SetLimitText(0x7FFFFFFE);

		// Initial position and size
		m_EdSource.MoveWindow(255, 10, 605, 770);

		// 默认选择编辑模式
		CheckRadioButton(IDC_RADIO_EDIT, IDC_RADIO_PREVIEW, IDC_RADIO_EDIT);

		// 初始化树控件
		InitFileTreeView();

		// 初始化组合框
		InitFuncComboBox(); 


		if (IsDlgButtonChecked(IDC_RADIO_EDIT))
		{
			InitEditMode();
		}
		else
		{
			InitPreviewMode();
		}

		return 0;
	}

	void CChildDlg::InitEditMode()
	{
		m_CodeEditControl.SetCurrentMode(CCodeEditTestController::eEditMode);
		ExchangeMode();
	}

	void CChildDlg::InitPreviewMode()
	{
		m_CodeEditControl.SetCurrentMode(CCodeEditTestController::ePreviewMode);
		ExchangeMode();
	}

	void CChildDlg::InitFuncComboBox()
	{
		// 清空组合框
		m_CbFunction.ResetContent();

		// 添加子项
		int nCountOfFunc = m_CodeEditControl.GetVecContentModel().size();
		for (int nIndex = 0; nIndex < nCountOfFunc; nIndex++)
		{
			CString strFuncName = m_CodeEditControl.GetVecContentModel()[nIndex]->GetFunction();
			m_CbFunction.AddString(strFuncName);
		}
	}

	void CChildDlg::InitFileTreeView()
	{
		// 遍历添加文件文件
		CString strRoot = m_CodeEditControl.GetTFileDir().lpFileName;
		CString strRootPath = m_CodeEditControl.GetTFileDir().lpFileFullPath;
		InsertTreeItem(NULL, strRoot, strRootPath);
	}

	void CChildDlg::InitUI()
	{
		// 清空两个编辑框
		CString strEmpty = _T("");
		SetEditorText(strEmpty);
		m_EdLog.SetWindowTextW(_T(""));

		// 重置计时器 
		m_CodeEditControl.ResetTime();
		m_timer.Stop();
		m_bIsTiming = FALSE;

		UpdateTimeUI();
	}

	//==========================================================事件
	void CChildDlg::OnBnClickedButtonResettime()
	{
		m_CodeEditControl.ResetTime();
		m_timer.Stop();
		m_bIsTiming = FALSE;
		UpdateTimeUI();
	} 

	void CChildDlg::OnEditSouceChanged()
	{
		// Ignore programmatic updates and start timing only once
		if (m_bSuppressEditorChange || m_bIsTiming)
		{
			return;
		}

		m_bIsTiming = TRUE;
		m_timer.Init(1, 1000, 0, CChildDlg::ExecuteProc, this);
		m_timer.Start();
	}

	void CChildDlg::SetEditorText(const CString& strText)
	{
		m_bSuppressEditorChange = TRUE;
		m_EdSource.SetWindowText(strText);
		m_bSuppressEditorChange = FALSE;
	}

	void CChildDlg::OnBnClickedButtonAdd()
	{
		// 从UI获取相关信息保存到Model
		if (eStatus_Success != UIToModel())
			return;

		// 将Model的信息保存到文件或者数据库
		if (eStatus_Success != SaveInfo())
			return;
	}

	LRESULT CChildDlg::OnUpdateTime(WPARAM wParam, LPARAM lParam)
	{
		// 更新时间（秒数加一）
		m_CodeEditControl.UpdateTime();

		// 更新界面信息
		UpdateTimeUI();

		return eStatus_Success;
	}

	void CChildDlg::OnBnClickedButtonComplete()
	{
		m_timer.Stop();
	}

	void CChildDlg::OnRadioEditModeClick()
	{
		// 清空全部内容
		m_CodeEditControl.SetCurrentMode(CCodeEditTestController::eEditMode);
		ExchangeMode();
	}

	void CChildDlg::OnRadioPreviewModeClick()
	{
		m_CodeEditControl.SetCurrentMode(CCodeEditTestController::ePreviewMode);
		ExchangeMode();
	}

	void CChildDlg::OnCbnSelchangeComboFunctions()
	{
		// 获取相关信息
		int nIndex = m_CbFunction.GetCurSel();
		if (nIndex >= 0)
		{
			CString strCurrentString;
			m_CbFunction.GetLBText(nIndex, strCurrentString);

			// 从容器中查找model
			m_CodeEditControl.FindInfo(strCurrentString.GetString());
		}

		// 更新到界面
		if(m_CodeEditControl.IsPreviewMode())
			UpdateUI();
	}

	void CChildDlg::OnSize(UINT nType, int cx, int cy)
	{
		CDialog::OnSize(nType, cx, cy);

		// 获取客户区大小
		CRect rect;
		GetClientRect(&rect);

		// 调整树控件
		if (IsWindow(m_TcFiles.GetSafeHwnd()))
		{
			CRect tcRect;
			m_TcFiles.GetWindowRect(&tcRect);
			ScreenToClient(&tcRect);
			m_TcFiles.SetWindowPos(this, 0, 0, tcRect.Width(), rect.bottom - 20 - tcRect.top, SWP_NOMOVE | SWP_NOZORDER);
		}

		// 调整编辑框
		int nLineX = 0;
		if (IsWindow(m_EdSource.GetSafeHwnd()))
		{
			CRect edRect;
			m_EdSource.GetWindowRect(&edRect);
			ScreenToClient(&edRect);
			nLineX = edRect.right + 20;
			edRect.bottom = rect.bottom - 20;
			m_EdSource.MoveWindow(edRect.left, edRect.top, edRect.Width(), edRect.Height());
		}

		// 调整完成按钮
		if (IsWindow(m_BtnComplete.GetSafeHwnd()))
		{
			CRect btnRect;
			m_BtnComplete.GetWindowRect(&btnRect);
			ScreenToClient(&btnRect);
			m_BtnComplete.SetWindowPos(this, nLineX, rect.bottom - 20 - btnRect.Height(), 0, 0, SWP_NOSIZE | SWP_NOZORDER);
		}

		// 调整时间重置按钮
		if (IsWindow(m_BtnResetTime.GetSafeHwnd()))
		{
			CRect btnCompleteRect;
			m_BtnComplete.GetWindowRect(&btnCompleteRect);
			ScreenToClient(&btnCompleteRect);

			CRect btnRect;
			m_BtnResetTime.GetWindowRect(&btnRect);
			ScreenToClient(&btnRect);
			m_BtnResetTime.SetWindowPos(this, nLineX, btnCompleteRect.top - 10 - btnRect.Height(), 0, 0, SWP_NOSIZE | SWP_NOZORDER);
		}

		// 调整日期静态框
		if (IsWindow(m_StUsedTime2.GetSafeHwnd()))
		{
			CRect stRect;
			m_StUsedTime2.GetWindowRect(&stRect);
			ScreenToClient(&stRect);
			m_StUsedTime2.SetWindowPos(this, rect.right - 20 - stRect.Width(), rect.bottom - 20 - stRect.Height(), 0, 0, SWP_NOSIZE | SWP_NOZORDER);
		}	

		// 调整下拉框
		if (IsWindow(m_CbFunction.GetSafeHwnd()))
		{
			CRect cbRect;
			m_CbFunction.GetWindowRect(&cbRect);
			ScreenToClient(&cbRect);
			m_CbFunction.SetWindowPos(this, 0, 0, rect.right - 20 - cbRect.left, cbRect.Height(), SWP_NOMOVE | SWP_NOZORDER);
		}

		// 调整下拉框
		if (IsWindow(m_EdLog.GetSafeHwnd()))
		{
			CRect edRect;
			m_EdLog.GetWindowRect(&edRect);
			ScreenToClient(&edRect);
			m_EdLog.SetWindowPos(this, 0, 0, rect.right - 20 - edRect.left, edRect.Height(), SWP_NOMOVE | SWP_NOZORDER);
		}

		// 调整组合框
		if (IsWindow(m_RbEditMode.GetSafeHwnd()))
		{
			CRect rbRect;
			m_RbEditMode.GetWindowRect(&rbRect);
			ScreenToClient(&rbRect);
			m_RbEditMode.SetWindowPos(this, rect.right - 20 - rbRect.Width(), rbRect.top, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
		}

		// 调整组合框
		if (IsWindow(m_RbPreviewMode.GetSafeHwnd()))
		{
			CRect rbRect;
			m_RbPreviewMode.GetWindowRect(&rbRect);
			ScreenToClient(&rbRect);
			m_RbPreviewMode.SetWindowPos(this, rect.right - 20 - rbRect.Width(), rbRect.top, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
		}
	}

	void CChildDlg::OnDoubleClickFiles(NMHDR* pNMHDR, LRESULT* pLResult)
	{
		// 获取当前选中的节点
		HTREEITEM hSelectedItem = m_TcFiles.GetSelectedItem();
		CString strSelectedItemText = m_TcFiles.GetItemText(hSelectedItem);

		// 查找文件相关信息
		DIRFILEINFO* pCurrentDirFileInfo = nullptr;
 		m_CodeEditControl.FindDirFileInfo(strSelectedItemText, pCurrentDirFileInfo);

		// 获取绝对路径
		CString strCurrentFullPath;
		if (pCurrentDirFileInfo)
		{
			strCurrentFullPath = pCurrentDirFileInfo->lpFileFullPath;
		}

		// 清理model数据
 		m_CodeEditControl.ReleaseCurrentVecContentModel();

		// 读取文件信息 
		m_CodeEditControl.ReadInfo(strCurrentFullPath);

		// 设置当前打开的文件
		m_CodeEditControl.SetCurrentOpenedFile(strCurrentFullPath);

		// 设置标题栏
		SetTitle(strCurrentFullPath.GetString()); 

		// 清空编辑框
		InitUI();

		// 初始化组合框
		InitFuncComboBox();
	}

	void CChildDlg::OnBnClickedButtonDelete()
	{
		// 获取当前选项的字符串
		CString strCurFunctionName;
		m_CbFunction.GetWindowTextW(strCurFunctionName);

		// 从容器中删除该model
		m_CodeEditControl.DeleteModelFromVec(strCurFunctionName.GetString());

		// 重新保存容器中的全部model
		m_CodeEditControl.SaveAllInfo();

		// 删除组合框中的选项
		int nIndex = m_CbFunction.GetCurSel();
		if (nIndex > 0)
		{
			m_CbFunction.DeleteString(nIndex);
		}
	}

	LRESULT WINAPI CChildDlg::ExecuteProc(PVOID pParam)
	{
		CChildDlg* pDlg = (CChildDlg*)pParam;
		if (!pParam)
			return 0;

		::SendMessage(pDlg->GetSafeHwnd(), WM_UPDATETIME, NULL, NULL);
	}

	//==========================================================基础函数
	void CChildDlg::UpdateTimeUI()
	{
		// 更新界面信息
		CString strTimeInfo = m_CodeEditControl.GetTimeInfo();
		CWnd* pTimeStatic = GetDlgItem(IDC_STATIC_TIME);
		pTimeStatic->SetWindowTextW(strTimeInfo);

		// 刷新控件
		UpdateCtrl(pTimeStatic);
	}

	void CChildDlg::ExchangeMode()
	{
		// 编辑模式下启用添加按钮、重新计时按钮\和完成按钮
		((CButton*)GetDlgItem(IDC_BUTTON_ADD))->EnableWindow(m_CodeEditControl.IsEditMode() ? TRUE : FALSE);
		((CButton*)GetDlgItem(IDC_BUTTON_RESETTIME))->EnableWindow(m_CodeEditControl.IsEditMode() ? TRUE : FALSE);
		((CButton*)GetDlgItem(IDC_BUTTON_COMPLETE))->EnableWindow(m_CodeEditControl.IsEditMode() ? TRUE : FALSE);
		((CButton*)GetDlgItem(IDC_BUTTON_PREVIEW))->EnableWindow(m_CodeEditControl.IsEditMode() ? TRUE : FALSE);

		// 编辑模式下禁用删除按钮
		((CButton*)GetDlgItem(IDC_BUTTON_DELETE))->EnableWindow(m_CodeEditControl.IsEditMode() ? FALSE : TRUE);

	}

	ReturnCode CChildDlg::UIToModel()
	{
		// 获取源码信息
		CString strSource;
		m_EdSource.GetWindowText(strSource);

		// 获取日志信息
		CString strLog;
		m_EdLog.GetWindowText(strLog);

		// 获取时间信息
		CString strTime;
		m_StTime.GetWindowText(strTime);

		// 获取功能信息
		CString strFunction;
		m_CbFunction.GetWindowText(strFunction);

		// 更新信息到Model
		m_CodeEditControl.SetSource(strSource);
		m_CodeEditControl.SetLog(strLog);
		m_CodeEditControl.SetTime(strTime);
		m_CodeEditControl.SetFunction(strFunction);

		return eStatus_Success;
	}

	ReturnCode CChildDlg::SaveInfo()
	{
		// 获取当前选中的节点
		HTREEITEM hSelectedItem = m_TcFiles.GetSelectedItem();
		CString strSelectedItemText = m_TcFiles.GetItemText(hSelectedItem);

		// 查找文件相关信息
		DIRFILEINFO* pCurrentDirFileInfo = nullptr;
		m_CodeEditControl.FindDirFileInfo(strSelectedItemText, pCurrentDirFileInfo);

		// 获取绝对路径
		CString strCurrentFullPath;
		if (pCurrentDirFileInfo)
		{
			strCurrentFullPath = pCurrentDirFileInfo->lpFileFullPath;
		}

		return m_CodeEditControl.SaveInfo(strCurrentFullPath.GetString());
	}

	ReturnCode CChildDlg::UpdateUI()
	{
		// 更新显示usedtime
		CString strTime = m_CodeEditControl.GetTimeInfo();
		m_StTime.SetWindowText(strTime);
		UpdateCtrl(&m_StTime);

		// 更新显示source
		CString strSource = m_CodeEditControl.GetSource();
		SetEditorText(strSource);

		// 更新显示log
		CString strLog = m_CodeEditControl.GetLog();
		m_EdLog.SetWindowText(strLog);

		return eStatus_Success;
	}

	ReturnCode CChildDlg::InsertTreeItem(HTREEITEM hTreeItemParent, CString& strFileName, CString& strFilePath)
	{
		// 添加根节点
		HTREEITEM hRoot = NULL;
  		if (!hTreeItemParent)
		{
			hTreeItemParent = m_TcFiles.InsertItem(strFileName);
		}

		// 遍历当前文件夹
 		m_CodeEditControl.TraversFiles(strFilePath.GetString());

		// 获取子文件列表
		CCodeEditTestController::MAPDIRFILEINFO* mapDirFileInfo = nullptr;
		m_CodeEditControl.CopyMapDirFineInfo(m_CodeEditControl.GetMapDirFileInfoes(), mapDirFileInfo);

		if (mapDirFileInfo)
		{
			CCodeEditTestController::MAPDIRFILEINFO::iterator iter;
			for (iter = mapDirFileInfo->begin(); iter != mapDirFileInfo->end(); iter++)
			{
				// 如果是目录则继续遍历
				if ((*iter).second->bIsDir)
				{
					CString strFileName = (*iter).second->lpFileName;
					CString strFilePath = (*iter).second->lpFileFullPath;
					HTREEITEM hChildItem = m_TcFiles.InsertItem(strFileName, hTreeItemParent);
					InsertTreeItem(hChildItem, strFileName, strFilePath);
				}
				else
				{
					m_TcFiles.InsertItem((*iter).second->lpFileName, hTreeItemParent);
				}
			}

			m_CodeEditControl.ReleaseDirFileInfoMap(mapDirFileInfo);
		}

		return eStatus_Success;
	}

	ReturnCode CChildDlg::SetTitle(LPCTSTR lpTitle)
	{
		if (!lpTitle)
			return eStatus_Failed;

		CString strTitle = APP_TITLE;
		if(_tcslen(lpTitle) > 0)
			strTitle += _T("-");
		strTitle += lpTitle;

		// 设置到标题栏
		::SendMessage(GetParent()->GetSafeHwnd(), WM_SETTITLE, NULL, (LPARAM)(&strTitle));
		return eStatus_Success;
	}

	ReturnCode CChildDlg::UpdateCtrl(CWnd* pCtlWnd)
	{
		if (pCtlWnd)
		{
			// 由于static设置了透明，所以控件没有背景色来覆盖childDlg这块区域，从而导致重影，所以要刷新控件的父窗口的这片区域
			CRect rcStaticRect;
			pCtlWnd->GetWindowRect(&rcStaticRect);
			ScreenToClient(&rcStaticRect);
			InvalidateRect(rcStaticRect);

			return eStatus_Success;
		}

		return eStatus_Failed;
	}

	void CChildDlg::OnPaint()
	{
		// 获取客户区矩形
		CRect rcClient;
		GetClientRect(&rcClient);

		// 绘制背景色
		CPaintDC dc(this);
		dc.FillSolidRect(rcClient, RGB(30, 30, 30));

		CDialog::OnPaint();
	}

	HBRUSH CChildDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
	{
		HBRUSH hBrush = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

		// 设置static字体颜色
		int nCtrlID = pWnd->GetDlgCtrlID();
		if (nCtrlID == IDC_STATIC_USEDTIME ||
			nCtrlID == IDC_STATIC_USEDTIME2 || 
			nCtrlID == IDC_STATIC_TIME || 
			nCtrlID == IDC_STATIC_FUNC || 
			nCtrlID == IDC_RADIO_EDIT ||
			nCtrlID == IDC_RADIO_PREVIEW ||
			nCtrlID == IDC_STATIC_LOG)
		{
			pDC->SetTextColor(RGB(255,255,255));
		}

		// 设置static背景透明
		if (nCtlColor == CTLCOLOR_STATIC)
		{
			pDC->SetBkMode(TRANSPARENT);
			return (HBRUSH)::GetStockObject(NULL_BRUSH);
		}

		return hBrush;
	}

	void CChildDlg::OnBnClickedButtonPreview()
	{
		// -------------------将信息更新到子对话框
		if (!::IsWindow(m_ChildPrevDlg.GetSafeHwnd()))
		{
			m_ChildPrevDlg.Create(IDD_DIALOG_PREVIEW, this);
		}
		m_ChildPrevDlg.UpdateUI(&m_CodeEditControl);
		m_ChildPrevDlg.ShowWindow(SW_SHOW);
		m_ChildPrevDlg.UpdateWindow();
	}
}





