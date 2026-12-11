#include "pch.h"
#include "Thread.h"

CThread::CThread() :
	m_pfnCallback(NULL),
	m_hThread(NULL),
	m_lpParam(NULL), 		// 参数
	m_Status(eStatus_New)	// 线程状态
{
	Init();
}

CThread::CThread(PFNCALLBACK pfnCallBack, LPVOID lpParam)
{
	m_pfnCallback = pfnCallBack;
}

CThread::~CThread()
{

}

INT CThread::Start()
{
	BOOL bRes = eFailed;

	if (m_hThread)
	{
		if (IsBlocked() &&  eSuccess == Resume())
		{
			m_Status = eStatus_Running;
			bRes = eSuccess;
		}
		else
		{
			bRes = eFailed;
		}	
	}

	return bRes;
}

INT CThread::Suspend()
{
	if(m_hThread)
		::SuspendThread(m_hThread);

	m_Status = eStatus_Blocked;

	return eSuccess;
}

INT CThread::Resume()
{
	DWORD dwResult = 0;

	while (TRUE)
	{
		dwResult = ::ResumeThread(m_hThread);
		if (dwResult == 1)
		{
			break;
		}
		else if (dwResult == -1)
		{
			return eFailed;
		}
	}
	return eSuccess;
}

INT CThread::End()
{
	if (m_hThread)
	{
		m_Status = eStatus_Terminated;
		Resume();
		::CloseHandle(m_hThread);
	}
	return eSuccess;
}

BOOL CThread::IsRunning()
{
	return m_Status == eStatus_Running;
}

BOOL CThread::IsBlocked()
{
	return m_Status == eStatus_Blocked;
}

BOOL CThread::IsTerminated()
{
	return m_Status == eStatus_Terminated;
}

VOID CThread::SetCallBack(PFNCALLBACK pfnCallBack, LPVOID lpParam)
{
	m_pfnCallback = pfnCallBack;
	m_lpParam = lpParam;
}

DWORD __stdcall CThread::ThreadProc(LPVOID lpParam)
{
	CThread* pThread = (CThread*)lpParam;

	if (!pThread)
		return 0;

	while (TRUE)
	{
		//在创建线程开始执行的时候挂起线程等待执行（不在主线程中挂起子线程是因为不能保证在挂起之前执行完线程函数）
		pThread->Suspend();

		//退出进程
		if (pThread->IsTerminated()) 
			return 0;

		//执行外部回调函数
		if (pThread->m_pfnCallback)
		{
			pThread->m_pfnCallback(pThread->m_lpParam);
		}
	}

	return 0;
}

INT CThread::Init()
{
	if (m_hThread == NULL)
	{
		//创建线程
		m_hThread = ::CreateThread(NULL, 0, CThread::ThreadProc, this, 0, NULL);
		if (!m_hThread) 
			return eFailed;	

		m_Status = eStatus_Read;
	}
	return eSuccess;
}
