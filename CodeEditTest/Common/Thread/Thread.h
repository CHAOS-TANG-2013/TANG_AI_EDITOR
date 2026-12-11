#pragma once

//行为定义
//1.该线程在创建之初或者执行完任务之后会挂起，需要stop退出线程


//问题
//1.线程被实践阻塞和被挂起有什么区别？


//经验总结
//1.如果主线程要判断子线程的状态，一定要在主线程中设置状态。因为在子线程中设置，主线程需要时可能子线程来没来得及改变该状态。


//用户行为
//DWORD WINAPI Callback(LPVOID lpParam);
//CThread thread;
//thread.SetCallBack(Callback, NULL);
//thread.Run();
//thread.Stop();
//===========================================================================

class CThread
{
public:
	typedef enum tagThreadReturnCode
	{
		eSuccess = 0,
		eFailed

	}ReturnCode;

	typedef enum tagStatus
	{
		eStatus_New,
		eStatus_Read,
		eStatus_Running,
		eStatus_Blocked,
		eStatus_Terminated

	}STATUS;

	typedef DWORD(WINAPI* PFNCALLBACK)(LPVOID lpParam);

public:
	CThread();
	CThread(PFNCALLBACK pfnCallBack, LPVOID lpParam);
	~CThread();

public:
	// 开始线程
	INT Start();

	// 挂起线程
	INT Suspend();

	// 恢复线程
	INT Resume();

	// 结束进程
	INT End();

public:
	BOOL IsRunning();

	BOOL IsBlocked();

	BOOL IsTerminated();

public:
	VOID SetCallBack(PFNCALLBACK pfnCallBack, LPVOID lpParam);

private:
	static DWORD WINAPI ThreadProc(LPVOID lpParam);

private:
	INT Init();

private:
	HANDLE m_hThread;			// 线程句柄
	PFNCALLBACK m_pfnCallback;  // 调用外面的函数
	LPVOID m_lpParam;			// 参数
	STATUS m_Status;			// 线程状态
};

