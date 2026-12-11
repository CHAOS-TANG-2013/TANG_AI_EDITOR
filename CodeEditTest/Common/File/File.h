#pragma once
#include <stdio.h>
#include <Shlwapi.h>
#include <io.h>
#include <fstream>

#pragma comment(lib, "Shlwapi.lib")

namespace nsCodeEditTest
{
	typedef enum __file_error_code
	{
		eSuccess = 0,
		eFailed

	}FILEERRORCODE;

	typedef enum __file_oper_type
	{
		eCType = 0,
		eCPPType,
		eWin32Type

	}FILEOPERTYPEFLAG;

	typedef struct _tagFileInfo
	{
		LPTSTR lpFileName;				//文件名称
		BYTE*	lpFileContent;			//文件的二进制内容
		LPTSTR	lpFileTextContent;		//文件字符串内容
		DWORD	nFileContentBufferSize;	//文件内容容量
		DWORD	nFileContentLength;		//文件内容长度

	}FILEINFO;

	typedef struct _tagDirAndFileInfo
	{
		BOOL bIsDir;
		LPTSTR lpFileName;
		LPTSTR lpFileFullPath;

	}DIRFILEINFO;

	template <typename FILETYPE = CWINTYPEFILE>
	class CFile
	{
	public:
		CFile<FILETYPE>();
		~CFile<FILETYPE>();

		void ResetFileContent()
		{
			m_FileInfo.nFileContentBufferSize = BLOCK_OF_STIRNG * sizeof(TCHAR);
			m_FileInfo.nFileContentLength = 0;

			if (m_FileInfo.lpFileContent)
			{
				ZeroMemory(m_FileInfo.lpFileContent, BLOCK_OF_STIRNG * sizeof(BYTE));
			}

			if (m_FileInfo.lpFileTextContent)
			{
				ZeroMemory(m_FileInfo.lpFileTextContent, BLOCK_OF_STIRNG * sizeof(TCHAR));
			}

			if (m_FileInfo.lpFileName)
			{
				delete[] m_FileInfo.lpFileName;
				m_FileInfo.lpFileName = NULL;
			}			
		}

	public:
		virtual int Open(LPCTSTR lpFileName) 
		{
			if (!lpFileName)
				return eFailed;

			ResetFileContent();

			int nFileNameLength = _tcslen(lpFileName);
			m_FileInfo.lpFileName = new TCHAR[nFileNameLength + 1];
			ZeroMemory(m_FileInfo.lpFileName, (nFileNameLength + 1) * sizeof(TCHAR));

			 _tcscpy(m_FileInfo.lpFileName, lpFileName);

			return m_FileObject.Open(m_FileInfo);
		}

		virtual int Close() { return m_FileObject.Close(); }

		virtual int Read(LPTSTR& lpFileContent) 
		{ 		
			int nRes = m_FileObject.Read(m_FileInfo);
			lpFileContent = m_FileInfo.lpFileTextContent;
			return nRes;
		}

		virtual int Write(LPCTSTR lpWriteContent, DWORD dwFileContentLength)
		{ 
			int nRes = m_FileObject.Write(m_FileInfo, lpWriteContent, dwFileContentLength);
			if (nRes == eSuccess)
			{
				// 如果写入成功，重新读取文件以更新对象相关信息

			}
			return nRes;
		}

		virtual int SeekToEnd()
		{
			int nRes = m_FileObject.SeekToEnd();
			if (nRes == eSuccess)
			{
				// 如果写入成功，重新读取文件以更新对象相关信息

			}
			return nRes;
		}

	public:
		virtual BOOL IsExit(LPCTSTR lpFileName)
		{
			return m_FileObject.IsExit(lpFileName);
		}

		virtual int Delete(LPCTSTR lpFileName)
		{
			int nRes = m_FileObject.Delete(lpFileName);
			if (nRes == eSuccess)
			{
				// 如果写入成功，重新读取文件以更新对象相关信息

			}
			return nRes;
		}

	private:
		FILEINFO m_FileInfo;
		FILETYPE m_FileObject;
	};

	//c类型文件操作
	class CTYPEFILE
	{
	public:
		virtual int Open(FILEINFO& rFileInfo);
		virtual int Close();
		virtual int Read(FILEINFO& rFileInfo);
		virtual int Write(FILEINFO& rFileInfo, LPCTSTR lpWriteContent, DWORD dwFileContentLength);

	private:
		FILE* m_pFile;
	};

	//c++类型文件操作
	class CPPTYPEFILE
	{
	public:
		virtual int Open(FILEINFO& rFileInfo);
		virtual int Close();
		virtual int Read(FILEINFO& rFileInfo);
		virtual int Write(FILEINFO& rFileInfo, LPCTSTR lpWriteContent, DWORD dwFileContentLength);

	private:
		std::ifstream m_ifstream;
		std::ofstream m_ofstream;
	};

	//win32类型文件操作
	class CWINTYPEFILE
	{
	public:
		CWINTYPEFILE() { m_hFile = INVALID_HANDLE_VALUE; }
		virtual ~CWINTYPEFILE() {}

	public:
		virtual int Open(FILEINFO& rFileInfo);
		virtual int Close();
		virtual int Read(FILEINFO& rFileInfo);
		virtual int Write(FILEINFO& rFileInfo, LPCTSTR lpWriteContent, DWORD dwFileContentLength);
		virtual int SeekToEnd();
		virtual BOOL IsExit(LPCTSTR lpFileName);
		virtual int Delete(LPCTSTR lpFileName);

	private:
		HANDLE m_hFile;
	};

	template<typename FILETYPE>
	CFile<FILETYPE>::CFile()
	{
		m_FileInfo.lpFileName = NULL;
		m_FileInfo.nFileContentBufferSize = BLOCK_OF_STIRNG * sizeof(TCHAR);
		m_FileInfo.nFileContentLength = 0;
		m_FileInfo.lpFileContent = (BYTE*)malloc(BLOCK_OF_STIRNG * sizeof(BYTE));
		ZeroMemory(m_FileInfo.lpFileContent, BLOCK_OF_STIRNG * sizeof(BYTE));
		m_FileInfo.lpFileTextContent = (TCHAR*)malloc(BLOCK_OF_STIRNG * sizeof(TCHAR));
		ZeroMemory(m_FileInfo.lpFileTextContent, BLOCK_OF_STIRNG * sizeof(TCHAR));
	}

	template<typename FILETYPE>
	CFile<FILETYPE>::~CFile()
	{
		if (m_FileInfo.lpFileContent)
		{
			free(m_FileInfo.lpFileContent);
			m_FileInfo.lpFileContent = NULL;
		}

		if (m_FileInfo.lpFileTextContent)
		{
			free(m_FileInfo.lpFileTextContent);
			m_FileInfo.lpFileTextContent = NULL;
		}

		if (m_FileInfo.lpFileName)
		{
			free(m_FileInfo.lpFileName);
			m_FileInfo.lpFileName = NULL;
		}
	}

	BOOL PathExist(LPCTSTR szFilePath);
	void SearchFile(LPCTSTR lpNamePath);
	void ReleaseDirFileInfo(DIRFILEINFO* lpDirFileInfo);
}