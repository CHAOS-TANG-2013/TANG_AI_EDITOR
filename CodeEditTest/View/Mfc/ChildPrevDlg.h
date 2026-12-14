#pragma once
#include <afxwin.h>
#include "..\..\resource.h"
#include "..\..\Controller\CCodeEditTestController.h"

namespace nsCodeEditTest
{
	class CChlidPrevDlg : public CDialog
	{
	public:
		CChlidPrevDlg(CWnd* pParent = NULL);

		// 1.绑定资源id
		enum {IDD = IDD_DIALOG_PREVIEW};

	protected:
		// 2.数据交换
		virtual void DoDataExchange(CDataExchange* pDX);

	public:
		// 3.消息映射
		DECLARE_MESSAGE_MAP()

	public:
		void UpdateUI(CCodeEditTestController* pCodeEditTestController);

	private:
		CEdit m_EdSource;
		CEdit m_EdLog;
		CStatic m_StTime;
	};
}

