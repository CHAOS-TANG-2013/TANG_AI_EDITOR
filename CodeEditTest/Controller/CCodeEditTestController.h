#pragma once
#include "..\Model\CCodeEditTestModel.h"
#include "..\Common\File\File.h"

namespace nsCodeEditTest
{
	class CCodeEditTestController
	{
	public:
		typedef enum EnumCodeEditTestMode
		{
			eEditMode = 0,
			ePreviewMode = 1

		}CodeEditTestMode;

		typedef std::vector<CCodeEditTestModel*> VECCONTENTMODEL;
		typedef std::map<CString, DIRFILEINFO*> MAPDIRFILEINFO;

	public:
		CCodeEditTestController();
		~CCodeEditTestController();

	public:
		// 重置时间
		INT ResetTime();

		// 更新时间
		INT UpdateTime();

		// 获取时间信息
		CString& GetTimeInfo();

		// 保存信息到文件
		ReturnCode SaveInfo();

		// 保存信息到文件
		ReturnCode SaveInfo(LPCTSTR strFullPath);

		// 保存容器中全部信息
		ReturnCode SaveAllInfo();

		// 把model信息格式化
		ReturnCode FormateText(LPTSTR& lpCodeEditTestContent, DWORD& dwContentRealSize);
		
		// 把model信息格式化
		ReturnCode FormateText(CCodeEditTestModel* pSrc, LPTSTR& lpCodeEditTestContent, DWORD& dwContentRealSize);
		
		// 读取信息
		ReturnCode ReadInfo();
		
		// 用于读取选中的文件的信息
		ReturnCode ReadInfo(LPCTSTR lpDestFilePath);
		
		// 解析文本到容器
		ReturnCode ParseText(const LPTSTR lpCodeEditTestContent);
		
		// 查找信息
		ReturnCode FindInfo(LPCTSTR lpFunctionName);
		
		// 拷贝model
		ReturnCode CopyModel(CCodeEditTestModel* pSrc, CCodeEditTestModel* pDest);
		
		// 从容器删除model
		ReturnCode DeleteModelFromVec(LPCTSTR lpFunctionName);
		
		// 遍历制定目录的文件，用于在树控件显示
		ReturnCode TraversFiles(LPCTSTR lpDesPath);

		// 查找目录文件信息
		ReturnCode FindDirFileInfo(LPCTSTR lpFileName, DIRFILEINFO*& rDirFileInfo);
		
		// 深拷贝一个map
		ReturnCode CopyMapDirFineInfo(MAPDIRFILEINFO* pSrcDirFileInfo, MAPDIRFILEINFO*& pDesDirFileInfo);
		
		// 释放制定的map
		void ReleaseDirFileInfoMap(MAPDIRFILEINFO* pMapDirFileInfo);

		// 释放当前model容器的数据
		void ReleaseCurrentVecContentModel();

	public:
		// 获取当前模式
		INT GetCurrentMode();

		// 获取源码
		CString& GetSource();

		// 获取日志
		CString& GetLog();

		// 获取时间
		CString& GetTime();

		// 获取功能
		CString& GetFunction();

		// 获取Model
		VECCONTENTMODEL& GetVecContentModel();

		// 获取当前打开的文件
		CString& GetCurrentOpenedFile();

		// 获取tfile目录
		DIRFILEINFO GetTFileDir();

		// 返回当前目录的子文件列表
		MAPDIRFILEINFO* GetMapDirFileInfoes();

	public:
		// 设置当前模式
		VOID SetCurrentMode(INT nCurrent);

		// 设置源码
		VOID SetSource(CString strSource);

		// 设置日志
		VOID SetLog(CString strLog);

		// 设置时间
		VOID SetTime(CString strTime);

		// 设置函数名字
		VOID SetFunction(CString strTime);

		// 设置model容器
		VOID SetVecContentModel(VECCONTENTMODEL vecContentModel);

		// 设置当前打开的文件
		VOID SetCurrentOpenedFile(CString strFileName);

	public:
		// 是否是编辑模式
		BOOL IsEditMode();

		// 是否是预览模式
		BOOL IsPreviewMode();

	private:
		// 追加文件信息到map
		ReturnCode AppendMapDirFineInfo();

		// 获取文件全路径
		CString GetContentFileFullName();

		// 获取当前文件全路径
		CString GetCurrentContentFileFullName();

		// 清理文件目录信息
		void ClearDirFileInfoMap();

		// 清理文件目录信息
		void ClearDirFileInfoMap(MAPDIRFILEINFO* pMapDirFileInfo);

	private:
		static void ThreadProc();

	private:
		// 通知窗口更新
		static void CALLBACK pfnTimer(HWND hwnd, UINT uMsg, UINT_PTR idEvent, DWORD dwTime);

	private:
		CCodeEditTestModel*		m_pCodeEditTestModel;
		VECCONTENTMODEL			m_vecContentModel;				// 当前model
		CodeEditTestMode		m_CurrentMode;
		MAPDIRFILEINFO			m_mapDirFileInfo;				// 这个用于树的遍历
		MAPDIRFILEINFO			m_mapAllDirFileInfo;			// 这个用于点击查找
		CString					m_strCurOpenedFile;
		std::thread				m_thread;
	};
}

