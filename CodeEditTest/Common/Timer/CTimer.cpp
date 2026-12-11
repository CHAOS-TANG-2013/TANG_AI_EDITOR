#include "pch.h"
#include "CTimer.h"
#include <process.h>
#include <assert.h>

CTimer::CTimer()
{

}

CTimer::~CTimer()
{

}

BOOL CTimer::Init(DWORD dwTimerID, DWORD dwInterval, DWORD dwTimes, PFNEXECUTEPROC pfnProc, PVOID pParam)
{
	// 初始化定时器信息
	m_timeInfo.dwTimerID = dwTimerID;
	m_timeInfo.dwInterval = dwInterval;
	m_timeInfo.dwCurrentTick = 0;
	m_timeInfo.dwTimes = dwTimes;
	m_timeInfo.lpfnExecuteProc = pfnProc;
	m_timeInfo.pParam = pParam;

	// 创建执行线程
	m_pExecuteThread = ::CreateThread(NULL, 0, CTimer::ExecuteThreadProc, this, 0, NULL);

	// 挂起线程,等待执行
	::SuspendThread(m_pExecuteThread);

	return TRUE;
}

BOOL CTimer::Start()
{
	m_timeInfo.dwCurrentTick = GetTickCount();

	//恢复线程开始计时
	::ResumeThread(m_pExecuteThread);
	return TRUE;
}

BOOL CTimer::Stop()
{
	// 挂起线程
	::SuspendThread(m_pExecuteThread);

	return 0;
}

BOOL CTimer::Pause()
{
	return 0;
}

CTimer::TimerInfo& CTimer::GetTimerInfo()
{
	return m_timeInfo;
}

DWORD __stdcall CTimer::ExecuteThreadProc(LPVOID lpThreadParameter)
{
	CTimer* pTimer = (CTimer*)lpThreadParameter;
	if (!pTimer)
		return 0;

	CTimer::TimerInfo timeInfo = pTimer->GetTimerInfo();

	while(TRUE)
	{
		// 如果还没有达到时间间隔则继续
		if (GetTickCount() - timeInfo.dwCurrentTick < timeInfo.dwInterval)
		{
			continue;
		}

		// 如果达到了则执行任务
		timeInfo.lpfnExecuteProc(timeInfo.pParam);

		// 进入下一次执行阶段
		timeInfo.dwCurrentTick = GetTickCount();

		// 如何是不限次数执行
		if (timeInfo.dwTimes == 0)
		{
			continue;
		}

		// 执行完之后次数减少一次
		--timeInfo.dwTimes;
		if (timeInfo.dwTimes <= 0)
		{
			pTimer->Stop();
		}
	}

	return 0;
}

//enum eTime
//{
//	ePRECISION = 32,			//定时器精度,越小精度越高当然消耗CPU越高,根据实际情况调整
//	eTHREAD_TIME_OUT = 1024,	//线程超时时间
//};
//
//TimerEngine::TimerEngine()
//{}
//
//TimerEngine::~TimerEngine()
//{}
//
//bool TimerEngine::StartEngine()
//{
//	InitializeCriticalSection(&mTimerDetailsLock);
//	InitializeCriticalSection(&mTimerCallBacksLock);
//
//	mStopEvent = CreateEvent(NULL, FALSE, FALSE, NULL);
//
//	mCallBackEvent = CreateSemaphore(NULL, 0, 0xFFFF, NULL);
//
//	if (NULL == mStopEvent || NULL == mCallBackEvent)
//	{
//		assert(false);
//		return false;
//	}
//
//	mpThread = new HANDLE[2];
//
//	mpThread[0] = reinterpret_cast<HANDLE>(_beginthreadex(NULL, 0, EngineThread, this, 0, NULL));
//
//	mpThread[1] = reinterpret_cast<HANDLE>(_beginthreadex(NULL, 0, CallBackThread, this, 0, NULL));
//
//	if (NULL == mpThread[0] || NULL == mpThread[1])
//	{
//		assert(false);
//		return false;
//	}
//
//	return true;
//}
//
//bool TimerEngine::StopEngine()
//{
//	SetEvent(mStopEvent);
//
//	if (WAIT_TIMEOUT == WaitForMultipleObjects(2, mpThread, TRUE, eTHREAD_TIME_OUT))
//	{
//		TerminateThread(mpThread[0], 0);
//		TerminateThread(mpThread[1], 0);
//	}
//	CloseHandle(mpThread[0]);
//	CloseHandle(mpThread[1]);
//	CloseHandle(mCallBackEvent);
//	CloseHandle(mStopEvent);
//	delete[] mpThread;
//	mpThread = NULL;
//	mTimerDetails.clear();
//	while (false == mTimerCallBacks.empty())
//	{
//		mTimerCallBacks.pop();
//	}
//
//	DeleteCriticalSection(&mTimerDetailsLock);
//	DeleteCriticalSection(&mTimerCallBacksLock);
//	return true;
//}
//
//bool TimerEngine::AddTimer(ITimerEngineCallBackPtr pCallBack, DWORD TimerID, DWORD Interval /*= 1000*/, DWORD Times /*= 1*/, DWORD Param /*= 0 */)
//{
//	if (NULL == pCallBack)
//	{
//		assert(false);
//		return false;
//	}
//
//	TimerDetail Timer;
//	Timer.mTimerID = TimerID;
//	Timer.mInterval = Interval;
//	Timer.mTimes = Times;
//	Timer.mParam = Param;
//	Timer.mTick = GetTickCount();
//
//	// 进入临界区(保护临界区)
//	EnterCriticalSection(&mTimerDetailsLock);
//
//	// mTimerDetails是共享资源，防止线程TimerEngine::EngineThread()在取值的时候
//	std::pair<TimerDetailsIterator, TimerDetailsIterator> Search = mTimerDetails.equal_range(pCallBack);
//
//	bool IsFind = false;
//	for (TimerDetailsIterator i = Search.first; i != Search.second; ++i)
//	{
//		if (i->second.mTimerID == TimerID)
//		{
//			memcpy_s(&i->second, sizeof(i->second), &Timer, sizeof(Timer));
//			IsFind = true;
//			break;
//		}
//	}
//
//	// 如果在数组中没有找到，则插入
//	if (false == IsFind)
//	{
//		mTimerDetails.insert(std::make_pair(pCallBack, Timer));
//	}
//
//	// 离开临界区
//	LeaveCriticalSection(&mTimerDetailsLock);
//	return true;
//}
//
//bool TimerEngine::KillTimer(ITimerEngineCallBackPtr pCallBack, DWORD TimerID)
//{
//	if (NULL == pCallBack)
//	{
//		assert(false);
//		return false;
//	}
//
//	EnterCriticalSection(&mTimerDetailsLock);
//	std::pair< TimerDetailsIterator, TimerDetailsIterator > Search = mTimerDetails.equal_range(pCallBack);
//	for (TimerDetailsIterator i = Search.first; i != Search.second; ++i)
//	{
//		if (i->second.mTimerID == TimerID)
//		{
//			mTimerDetails.erase(i);
//			break;
//		}
//	}
//	LeaveCriticalSection(&mTimerDetailsLock);
//	return true;
//}
//
//bool TimerEngine::AddCallBack(ITimerEngineCallBackPtr pCallBack, DWORD TimerID, DWORD Param)
//{
//	TimerCallBack CallBack = { pCallBack, TimerID, Param };
//	EnterCriticalSection(&mTimerCallBacksLock);
//	mTimerCallBacks.push(CallBack);
//	LeaveCriticalSection(&mTimerCallBacksLock);
//	if (FALSE == ReleaseSemaphore(mCallBackEvent, 1, NULL))
//	{
//		assert(false);
//		return false;
//	}
//	return true;
//}
//
//UINT WINAPI TimerEngine::EngineThread(LPVOID P)
//{
//	TimerEngine* This = static_cast<TimerEngine*>(P);
//
//	HANDLE& WaitObject = This->mStopEvent;
//	TimerDetails& Details = This->mTimerDetails;
//	CRITICAL_SECTION& Lock = This->mTimerDetailsLock;
//
//	while (true)
//	{
//		switch (WaitForSingleObject(WaitObject, ePRECISION))
//		{
//		case WAIT_OBJECT_0:
//		{
//			return 0;
//		}
//		break;
//		case WAIT_TIMEOUT:
//		{
//			EnterCriticalSection(&Lock);
//			for (TimerDetailsIterator i = Details.begin(); i != Details.end(); )
//			{
//				// 判断当前定时器是否到达间隔时间，如果没有达到就下一个
//				if (GetTickCount() - i->second.mTick < i->second.mInterval)
//				{
//					++i;
//					continue;
//				}
//
//				// 如果达到了就添加回调函数
//				This->AddCallBack(i->first, i->second.mTimerID, i->second.mParam);
//
//				// 记下第二次的起点
//				i->second.mTick = GetTickCount();
//
//				// 如果是无限执行就继续
//				if (INFINITE == i->second.mTimes)
//				{
//					++i;
//					continue;
//				}
//
//				// 否则减少一次次数， 如果次数没得了就结束定时器
//				--i->second.mTimes;
//				if (0 == i->second.mTimes)
//				{
//					i = Details.erase(i);
//					continue;
//				}
//				++i;
//			}
//			LeaveCriticalSection(&Lock);
//		}
//		break;
//		default:
//		{
//			assert(false);
//			return 0;
//		}
//		break;
//		}
//	}
//	return 0;
//}
//
//UINT WINAPI TimerEngine::CallBackThread(LPVOID P)
//{
//	TimerEngine* This = static_cast<TimerEngine*>(P);
//
//	HANDLE WaitObjects[] = { This->mStopEvent, This->mCallBackEvent };
//	std::queue< TimerCallBack >& TimerCallBacks = This->mTimerCallBacks;
//	CRITICAL_SECTION& Lock = This->mTimerCallBacksLock;
//
//	TimerCallBack CallBack = {};
//
//	while (true)
//	{
//		switch (WaitForMultipleObjects(2, WaitObjects, FALSE, INFINITE))
//		{
//		case WAIT_OBJECT_0:
//		{
//			return 0;
//		}
//		break;
//		case WAIT_OBJECT_0 + 1:
//		{
//			EnterCriticalSection(&Lock);
//			memcpy_s(&CallBack, sizeof(CallBack), &TimerCallBacks.front(), sizeof(TimerCallBacks.front()));
//			TimerCallBacks.pop();
//			LeaveCriticalSection(&Lock);
//			CallBack.mpCallBack->OnTimerEngineCallBack(CallBack.mTimerID, CallBack.mParam);
//		}
//		break;
//		default:
//		{
//			assert(false);
//			return 0;
//		}
//		break;
//		}
//	}
//	return 0;
//}