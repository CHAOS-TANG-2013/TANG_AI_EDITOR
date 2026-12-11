#pragma once


class CTimer
{
public:
	typedef LRESULT (WINAPI *PFNEXECUTEPROC)(PVOID pParam);

	typedef struct tagTimerInfo
	{
		DWORD dwTimerID;					// TimerID
		DWORD dwInterval;					// 定时器间隔
		DWORD dwCurrentTick;				// 当前Tick
		DWORD dwTimes;						// 执行次数
		PFNEXECUTEPROC lpfnExecuteProc;		// 执行函数
		PVOID pParam;						// 调用参数

	}TimerInfo;

public:
	CTimer();
	~CTimer();

public:
	// 初始化
	BOOL Init(DWORD dwTimerID, DWORD dwInterval, DWORD dwTimes, PFNEXECUTEPROC pfnProc, PVOID pParam);

	// 启动定时器
	BOOL Start();

	// 停止定时器
	BOOL Stop();

	// 暂停定时器
	BOOL Pause();
	
public:
	TimerInfo& GetTimerInfo();

private:
	static DWORD WINAPI ExecuteThreadProc(LPVOID lpThreadParameter);

private:
	TimerInfo m_timeInfo;
	HANDLE m_pExecuteThread;
};


//#include <Windows.h>
//#include <map>
//#include <queue>
//
//class ITimerEngineCallBack;
//typedef ITimerEngineCallBack* ITimerEngineCallBackPtr;
//class TimerEngine
//{
//public:
//
//	TimerEngine();
//
//	virtual ~TimerEngine();
//
//	//启动定时器引擎
//	bool StartEngine();
//
//	//停止定时器引擎
//	bool StopEngine();
//
//	//添加定时器( 不同的回调里面不用考虑TimerID重复的问题 )
//	bool AddTimer(ITimerEngineCallBackPtr pCallBack, DWORD TimerID, DWORD Interval = 1000, DWORD Times = 1, DWORD Param = 0);
//
//	//删除定时器
//	bool KillTimer(ITimerEngineCallBackPtr pCallBack, DWORD TimerID);
//
//private:
//
//	//添加一个回调
//	bool AddCallBack(ITimerEngineCallBackPtr pCallBack, DWORD TimerID, DWORD Param);
//
//	//引擎线程（这个线程保存回调函数）
//	static UINT WINAPI EngineThread(LPVOID P);
//
//	//回调线程（这个线程调用回调函数）
//	static UINT WINAPI CallBackThread(LPVOID P);
//
//private:
//
//	//定时器数据
//	struct TimerDetail
//	{
//		DWORD mTimerID;
//		DWORD mInterval; // 定时器间隔
//		DWORD mTimes;	 // 执行的次数
//		DWORD mParam;
//		DWORD mTick;	 // 当前时间
//	};
//
//	//执行数组
//	typedef std::multimap< ITimerEngineCallBackPtr, TimerDetail > TimerDetails;
//	typedef TimerDetails::iterator TimerDetailsIterator;
//	TimerDetails mTimerDetails;
//
//	//回调数据
//	struct TimerCallBack
//	{
//		ITimerEngineCallBackPtr mpCallBack;
//		DWORD mTimerID;
//		DWORD mParam;
//	};
//	
//	CRITICAL_SECTION mTimerDetailsLock;				//执行锁
//	HANDLE mStopEvent;								//停止事件
//	HANDLE mCallBackEvent;							//回调事件
//	std::queue< TimerCallBack > mTimerCallBacks;	//回调队列
//	CRITICAL_SECTION mTimerCallBacksLock;			//回调锁
//	LPHANDLE mpThread;								//线程指针
//};
//
//
////回调接口
//class ITimerEngineCallBack
//{
//public:
//	virtual bool OnTimerEngineCallBack(DWORD TimerID, DWORD Param) = 0;
//};
//
//class XXXSink :public ITimerEngineCallBack
//{
//public:
//	virtual bool OnTimerEngineCallBack(DWORD TimerID, DWORD Param)
//	{
//		::MessageBox(0, 0, 0, 0);
//		return true;
//	}
//};

