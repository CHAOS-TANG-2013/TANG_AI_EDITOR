#pragma once

class CCodeEditTestModel
{
public:
	typedef struct tagTime
	{
		int hour;
		int minue;
		int second;

	}Time;

public:
	void Release();

public:
	CString& GetSource();
	
	CString& GetUsedTime();
	
	CString& GetLog();
	
	CString& GetFunction();
	
	CString& GetDate();
	
	Time& GetTime();

public:
	void SetSource(CString strSource);

	void SetUsedTime(CString strUsedTime);

	void SetLog(CString strLog);

	void SetFunction(CString str);

	void SetDate(CString strDate);

	void SetTime(Time time);

private:
	Time m_Time;
	CString m_strSource;	// 源码
	CString m_strUsedTime;  // 用时
	CString m_strLog;		// 日志
	CString m_strDate;		// 日期
	CString m_strFunction;  // 功能点
};

