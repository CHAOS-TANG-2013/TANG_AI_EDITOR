#include "pch.h"
#include "File.h"
#include <tchar.h>

namespace nsCodeEditTest
{
	//==========================================================================
	BOOL PathExist(LPCTSTR szFilePath)
	{
		BOOL bRes = FALSE;
		//c 10 11
		//FILE* file = _tfopen(szFilePath, TEXT("r"));
		//file ? bRes = TRUE : bRes = FALSE;

		//c 6 7 5 8
		//_taccess(szFilePath, 0) != -1 ? bRes = TRUE : bRes = FALSE;

		//c++ 13 17
		//ifstream file(szFilePath);
		//file.good() ? bRes = TRUE : bRes = FALSE;

		//win32 6 9
		//GetFileAttributes(szFilePath) != INVALID_FILE_ATTRIBUTES ? bRes = TRUE : bRes = FALSE;

		//win32 22 20
		//WIN32_FIND_DATA wfd = { 0 };
		//HANDLE hFind = FindFirstFile(szFilePath, &wfd);
		//hFind != INVALID_HANDLE_VALUE ? bRes = TRUE : bRes = FALSE;

		//win32-shlapi 9 9 11 8
		//PathFileExists(szFilePath) ? bRes = TRUE : bRes = FALSE;

		//win32 9 9 8
		//CreateFile(szFilePath, GENERIC_READ, 0, NULL, OPEN_EXISTING, NULL, NULL) != INVALID_HANDLE_VALUE ? bRes = TRUE : bRes = FALSE;

		//static int a = 0;
		//a++;

		//win32 5 6
		//WIN32_FILE_ATTRIBUTE_DATA attrs = { 0 };
		//GetFileAttributesEx(szFilePath, GetFileExInfoStandard, &attrs) !=0 ? bRes = TRUE : bRes = FALSE;

		//win32

		return bRes;
	}

	void SearchFile(LPCTSTR lpNamePath)
	{
		TCHAR szPathName[OFS_MAXPATHNAME] = { 0 };
		LPTSTR pFilePart;

		SearchPath(NULL, lpNamePath, NULL, sizeof(szPathName) / sizeof(szPathName[0]), szPathName, &pFilePart);
	}

	void ReleaseDirFileInfo(DIRFILEINFO* lpDirFileInfo)
	{
		if (!lpDirFileInfo)
			return;

		if (lpDirFileInfo->lpFileFullPath)
			delete[] lpDirFileInfo->lpFileFullPath;

		if (lpDirFileInfo->lpFileName)
			delete[] lpDirFileInfo->lpFileName;
	}

	//==========================================================================
	int CTYPEFILE::Open(FILEINFO& rFileInfo)
	{
		int ret = eFailed;

		if (!rFileInfo.lpFileName)
			return ret;

		if (m_pFile)
			m_pFile = NULL;

		m_pFile = _tfopen(rFileInfo.lpFileName, TEXT("r"));
		m_pFile ? ret = eSuccess : ret = eFailed;

		return ret;
	}

	int CTYPEFILE::Close()
	{
		if (m_pFile)
		{
			fclose(m_pFile);
			return eSuccess;
		}
		return eFailed;
	}

	int CTYPEFILE::Read(FILEINFO& rFileInfo)
	{
		if (!m_pFile)
			return eFailed;

		//ResetFileContent();
		BYTE szStrTemp[MAX_STRING] = { 0 };

		//二进制流读取
		//BYTE* pData = m_lpFileContent;
		//while (fread(szStrTemp, sizeof(BYTE), MAX_STRING, m_pFile) != NULL)
		//{
		//	m_nFileContentLength += MAX_STRING;
		//	while(m_nFileContentLength > m_nFileContentSize)
		//	{
		//		m_nFileContentSize = m_nFileContentSize * 1.5;
		//		m_lpFileContent = (BYTE*)realloc(m_lpFileContent, m_nFileContentSize * sizeof(BYTE));
		//	}	
		//	memcpy(pData, szStrTemp, MAX_STRING);
		//	pData += MAX_STRING;	
		//}

		//字符串读取



		return eSuccess;
	}

	int CTYPEFILE::Write(FILEINFO& rFileInfo, LPCTSTR lpWriteContent, DWORD dwFileContentLength)
	{

		return 0;
	}


	//==========================================================================
	int CPPTYPEFILE::Open(FILEINFO& rFileInfo)
	{
		if (!rFileInfo.lpFileName)
			return eFailed;

		m_ifstream.open(rFileInfo.lpFileName);

		return eSuccess;
	}

	int CPPTYPEFILE::Close()
	{
		return 0;
	}

	int CPPTYPEFILE::Read(FILEINFO& rFileInfo)
	{
		//LPTSTR strLine;
		//while (getline(m_ifstream, strLine))
		//{
		//	lpFileContent += strLine;
		//}
		return eSuccess;
	}

	int CPPTYPEFILE::Write(FILEINFO& rFileInfo, LPCTSTR lpWriteContent, DWORD dwFileContentLength)
	{
		if (!rFileInfo.lpFileName)
			return eFailed;

		m_ofstream.open(rFileInfo.lpFileName);
		if (m_ofstream.is_open())
		{
			//m_ofstream << m_lpFileTextContent;
		}
		return eSuccess;
	}

	//==========================================================================
	int CWINTYPEFILE::Open(FILEINFO& rFileInfo)
	{
		int ret = eFailed;

		// 检查输入参数

		// 检查现有成员
		if (m_hFile != INVALID_HANDLE_VALUE)
			return TRUE;

		// 打开文件
		m_hFile = ::CreateFile(rFileInfo.lpFileName, GENERIC_READ | GENERIC_WRITE,
							   0, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);

		// 判断是否打开成功
		ret = (m_hFile == INVALID_HANDLE_VALUE) ? eFailed :eSuccess;

		return ret;
	}

	int CWINTYPEFILE::Close()
	{
		if (m_hFile == INVALID_HANDLE_VALUE)
			return eFailed;

		::CloseHandle(m_hFile);

		m_hFile = nullptr;

		return eSuccess;
	}

	int CWINTYPEFILE::Read(FILEINFO& rFileInfo)
	{
		if (m_hFile == INVALID_HANDLE_VALUE)
			return eFailed;
		 
		// 读取文件全部内容
		DWORD dwRealReadSize = 0;
		// 如果是用字符串数组接收数据，一定要多給一个元素，然后在读取的时候就不读这个元素，这个元素作为字符串的结束符。否则在执行字符串操作的时候百分之百越界。
		TCHAR szDataTemp[BLOCK_OF_STIRNG + 1] = { 0 };
		BOOL bIsSuccess = FALSE;
		while (bIsSuccess = ::ReadFile(m_hFile, szDataTemp, BLOCK_OF_STIRNG * sizeof(TCHAR), &dwRealReadSize, NULL))
		{
			if (dwRealReadSize <= 0)
				break;

			// 如果长度大于缓冲区了，则重新分配内存
			while (rFileInfo.nFileContentLength + dwRealReadSize >= rFileInfo.nFileContentBufferSize)
			{
				rFileInfo.lpFileTextContent = (LPTSTR)realloc(rFileInfo.lpFileTextContent, rFileInfo.nFileContentBufferSize * 2);
				rFileInfo.nFileContentBufferSize = rFileInfo.nFileContentBufferSize * 2;
			}
			
			// 追加字符串，这个函数会自动在字符串末尾加0
			_tcscat(rFileInfo.lpFileTextContent, szDataTemp);
			rFileInfo.nFileContentLength += dwRealReadSize;
			ZeroMemory(szDataTemp, sizeof(szDataTemp));
		}
		
		return eSuccess;
	}

	int CWINTYPEFILE::Write(FILEINFO& rFileInfo, LPCTSTR lpWriteContent, DWORD dwFileContentLength)
	{
		int nRes = eFailed;

		if (!rFileInfo.lpFileName || m_hFile == INVALID_HANDLE_VALUE)
			return nRes;

		// 向文件写入内容
		DWORD dwWrited = 0;
		WriteFile(m_hFile, lpWriteContent, dwFileContentLength * sizeof(TCHAR), &dwWrited, NULL);
		nRes = eSuccess;

		return nRes;
	}

	int CWINTYPEFILE::SeekToEnd()
	{
		::SetFilePointer(m_hFile, 0, NULL, FILE_END);
		return eSuccess;
	}

	BOOL CWINTYPEFILE::IsExit(LPCTSTR lpFileName)
	{
		if (!lpFileName)
			return FALSE;

		DWORD dwAttrib = ::GetFileAttributes(lpFileName);
		
		return (dwAttrib != INVALID_FILE_ATTRIBUTES && !(dwAttrib & FILE_ATTRIBUTE_DIRECTORY));
	}

	int CWINTYPEFILE::Delete(LPCTSTR lpFileName)
	{
		::DeleteFile(lpFileName);
		return eSuccess;
	}
}