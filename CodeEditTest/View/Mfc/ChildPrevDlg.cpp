#include "pch.h"
#include "ChildPrevDlg.h"


namespace nsCodeEditTest
{
	CChlidPrevDlg::CChlidPrevDlg(CWnd* pParent)
		: CDialog(CChlidPrevDlg::IDD, pParent)
	{
		
	}

	void CChlidPrevDlg::DoDataExchange(CDataExchange* pDX)
	{
		CDialog::DoDataExchange(pDX);

		DDX_Control(pDX, IDC_EDIT_PRE_SOURCE, m_EdSource);
		DDX_Control(pDX, IDC_EDIT_PRE_LOG, m_EdLog);
		DDX_Control(pDX, IDC_STATIC_PRE_TIME, m_StTime);
	}

	BEGIN_MESSAGE_MAP(CChlidPrevDlg, CDialog)

	END_MESSAGE_MAP()

	void CChlidPrevDlg::UpdateUI(CCodeEditTestController* pCodeEditTestController)
	{
		if (pCodeEditTestController)
		{
			// 更新显示usedtime
			CString strTime = pCodeEditTestController->GetTimeInfo();
			m_StTime.SetWindowText(strTime);
			//UpdateCtrl(&m_StTime);

			// 更新显示source
			CString strSource = pCodeEditTestController->GetSource();
			m_EdSource.SetWindowText(strSource);

			// 更新显示log
			CString strLog = pCodeEditTestController->GetLog();
			m_EdLog.SetWindowText(strLog);
		}
	}

}
