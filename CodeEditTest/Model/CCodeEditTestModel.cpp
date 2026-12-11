#include "pch.h"
#include "CCodeEditTestModel.h"

void CCodeEditTestModel::Release()
{
	delete this;
}

void CCodeEditTestModel::SetSource(CString strSource)
{
	m_strSource = strSource;
}

CString& CCodeEditTestModel::GetSource()
{
	return m_strSource;
}

void CCodeEditTestModel::SetUsedTime(CString strUsedTime)
{
	m_strUsedTime = strUsedTime;
}

CString& CCodeEditTestModel::GetUsedTime()
{
	return m_strUsedTime;
}

void CCodeEditTestModel::SetLog(CString strLog)
{
	m_strLog = strLog;
}

CString& CCodeEditTestModel::GetLog()
{
	return m_strLog;
}

void CCodeEditTestModel::SetFunction(CString str)
{
	m_strFunction = str;
}

CString& CCodeEditTestModel::GetFunction()
{
	return m_strFunction;
}

void CCodeEditTestModel::SetDate(CString strDate)
{
	m_strDate = strDate;
}

CString& CCodeEditTestModel::GetDate()
{
	return m_strDate;
}

void CCodeEditTestModel::SetTime(CCodeEditTestModel::Time time)
{
	m_Time.hour = time.hour;
	m_Time.minue = time.minue;
	m_Time.second = time.second;
}

CCodeEditTestModel::Time& CCodeEditTestModel::GetTime()
{
	return m_Time;
}
