#pragma once
#include "..\..\resource.h"
#include "..\..\Model\CCodeEditTestModel.h"
#include "..\..\Controller\CCodeEditTestController.h"
#include "..\..\Common\Timer\CTimer.h"
#include "ChildPrevDlg.h"

namespace nsCodeEditTest
{
	class CChildDlg : public CDialog
	{
	public:
		CChildDlg(CWnd* pParent = NULL);
		virtual ~CChildDlg();

		enum { IDD = IDD_DIALOG_CHILD };

	public:
		DECLARE_MESSAGE_MAP()

		// 初始化
		virtual BOOL OnInitDialog();

		// 树控件的双击事件
		afx_msg void OnDoubleClickFiles(NMHDR* pNMHDR, LRESULT* pLResult);

		// 添加按钮事件
		afx_msg void OnBnClickedButtonAdd();

		// 组合框切换事件
		afx_msg void OnCbnSelchangeComboFunctions();

		// 完成按钮事件
		afx_msg void OnBnClickedButtonComplete();

		// 时间重置按钮
		afx_msg void OnBnClickedButtonResettime();

		// 删除按钮事件
		afx_msg void OnBnClickedButtonDelete();

		// 编辑模式事件
		afx_msg void OnRadioEditModeClick();

		// 预览模式事件
		afx_msg void OnRadioPreviewModeClick();

		// 编辑器内容改变事件
		afx_msg void OnEditSouceChanged();

		// 大小改变事件
		afx_msg void OnSize(UINT nType, int cx, int cy);

		// 更新时间自定义事件
		afx_msg LRESULT OnUpdateTime(WPARAM wParam, LPARAM lParam);

		// 窗口绘制
		afx_msg void OnPaint();

		// 修改控件颜色属性
		afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);

		// 
		afx_msg void OnBnClickedButtonPreview();

	protected:
		virtual void DoDataExchange(CDataExchange* pDX);

		virtual BOOL PreTranslateMessage(MSG* pMsg);

	private:
		// 清空UI信息
		void InitUI();

		// 更新界面信息
		void UpdateTimeUI();

		// 初始化编辑模式
		void InitEditMode();

		// 初始化预览模式
		void InitPreviewMode();

		// 初始化组合框
		void InitFuncComboBox();

		// 初始化树控件
		void InitFileTreeView();

	private:
		// 改变不同模式下按钮状态 
		void ExchangeMode();

		// UI到model
		ReturnCode UIToModel();

		// 保存信息
		ReturnCode SaveInfo();

		// 更新UI
		ReturnCode UpdateUI();

		// 插入树子项
		ReturnCode InsertTreeItem(HTREEITEM hTreeItemParent, CString& strFileName, CString& strFilePath);

		// 设置标题
		ReturnCode SetTitle(LPCTSTR lpTitle);

		// 更新控件
		ReturnCode UpdateCtrl(CWnd* pctlWnd);

		// Set the editor text without triggering the change handler
		void SetEditorText(const CString& strText);

	private:
		// 定时器事件
		static LRESULT WINAPI ExecuteProc(PVOID pParam);

	private:
		CCodeEditTestController		m_CodeEditControl;
		CChlidPrevDlg				m_ChildPrevDlg;
		CFont						m_FontEditor;
		CTimer						m_timer;
		CEdit						m_EdSource;
		CEdit						m_EdLog;
		CStatic						m_StTime;
		CStatic						m_StUsedTime2;
		CComboBox					m_CbFunction;
		CButton						m_RbPreviewMode;
		CButton						m_RbEditMode;
		CButton						m_BtnDelete;
		CButton						m_BtnAdd;
		CButton						m_BtnResetTime;
		CButton						m_BtnComplete;
		CTreeCtrl					m_TcFiles;
		BOOL						m_bIsTiming;


		BOOL						m_bSuppressEditorChange;
	};
}
