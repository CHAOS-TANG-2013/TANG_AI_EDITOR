#include "pch.h"
#include "CCodeEditTestController.h"
#include <string>

/*文件格式定义
@BEGIN_Function----------10个'-'
Time

Source_begin

Source_end

Log_begin

Log_end
@END----------10个'-'

*/

namespace nsCodeEditTest
{
    CCodeEditTestController::CCodeEditTestController()
    {
        m_pCodeEditTestModel = new CCodeEditTestModel();
        m_strCurOpenedFile = _T("");
        m_thread = std::thread(CCodeEditTestController::ThreadProc);
    }

    CCodeEditTestController::~CCodeEditTestController()
    {
    }

    //==========================================================get、set
    VOID CCodeEditTestController::SetCurrentMode(INT nCurrent)
    {
        m_CurrentMode = (CodeEditTestMode)nCurrent;
    }

    INT CCodeEditTestController::GetCurrentMode()
    {
        return m_CurrentMode;
    }

    VOID CCodeEditTestController::SetSource(CString strSource)
    {
        m_pCodeEditTestModel->SetSource(strSource);
    }

    VOID CCodeEditTestController::SetLog(CString strLog)
    {
        m_pCodeEditTestModel->SetLog(strLog);
    }

    CString& CCodeEditTestController::GetLog()
    {
        return m_pCodeEditTestModel->GetLog();
    }

    VOID CCodeEditTestController::SetTime(CString strTime)
    {
        m_pCodeEditTestModel->SetUsedTime(strTime);
    }

    CString& CCodeEditTestController::GetTime()
    {
        return m_pCodeEditTestModel->GetUsedTime();
    }

    VOID CCodeEditTestController::SetFunction(CString strFunction)
    {
        m_pCodeEditTestModel->SetFunction(strFunction);
    }

    CString& CCodeEditTestController::GetSource()
    {
        return m_pCodeEditTestModel->GetSource();
    }

    CString& CCodeEditTestController::GetFunction()
    {
        return m_pCodeEditTestModel->GetFunction();
    }

    VOID CCodeEditTestController::SetVecContentModel(CCodeEditTestController::VECCONTENTMODEL vecContentModel)
    {
        m_vecContentModel = vecContentModel;
    }

    CCodeEditTestController::VECCONTENTMODEL& CCodeEditTestController::GetVecContentModel()
    {
        return m_vecContentModel;
    }

    VOID CCodeEditTestController::SetCurrentOpenedFile(CString strFileName)
    {
        m_strCurOpenedFile = strFileName;
    }

    CString& CCodeEditTestController::GetCurrentOpenedFile()
    {
        return m_strCurOpenedFile;
    }

    CString& CCodeEditTestController::GetTimeInfo()
    {
        return m_pCodeEditTestModel->GetUsedTime();
    }

    //==========================================================业务函数
    INT CCodeEditTestController::ResetTime()
    {
        CCodeEditTestModel::Time time = { 0 };
        CString strTimeTemp;
        strTimeTemp.Format(_T("%d:%d:%d"), time.hour, time.minue, time.second);
        m_pCodeEditTestModel->SetTime(time);
        m_pCodeEditTestModel->SetUsedTime(strTimeTemp);
        return eStatus_Success;
    }

    INT CCodeEditTestController::UpdateTime()
    {
        CCodeEditTestModel::Time time = m_pCodeEditTestModel->GetTime();

        time.second++;
        if (time.second >= 60)
        {
            time.minue++;
            time.second = 0;

            if (time.minue >= 60)
            {
                time.minue = 0;
                time.hour++;

                if (time.hour >= 24)
                {
                    time.hour = 0;
                    time.minue = 0;
                    time.second = 0;
                }
            }
        }

        // 保存两种格式的时间
        CString strTimeTemp;
        strTimeTemp.Format(_T("%d:%d:%d"), time.hour, time.minue, time.second);
        m_pCodeEditTestModel->SetTime(time);
        m_pCodeEditTestModel->SetUsedTime(strTimeTemp);

        return eStatus_Success;
    }

    ReturnCode CCodeEditTestController::SaveInfo()
    {
        CString strFullPath = GetContentFileFullName();

        return SaveInfo(strFullPath.GetString());
    }

    ReturnCode CCodeEditTestController::SaveInfo(LPCTSTR lpFullPath)
    {
        ReturnCode res = eStatus_Failed;

        if (!lpFullPath)
            return res;

        // 保存的时候直接把数据写到文件末尾
        CFile<CWINTYPEFILE> pFile;

        // 获取文件fullname
        CString strFullPath = lpFullPath;

        // 打开文件
        if (FILEERRORCODE::eSuccess != pFile.Open(strFullPath.GetString()))
            goto Exit;

        // 验证相关信息


        // 格式化信息
        LPTSTR lpCodeEditTestContent = NULL;
        DWORD dwContentSize = 0;
        if (eStatus_Success != FormateText(lpCodeEditTestContent, dwContentSize))
            goto Exit;

        // 设置文件指针到最后
        if (FILEERRORCODE::eSuccess != pFile.SeekToEnd())
            goto Exit;

        // 写入文件
        if (FILEERRORCODE::eSuccess != pFile.Write(lpCodeEditTestContent, dwContentSize))
            goto Exit;

        // 执行成功
        res = eStatus_Success;

    Exit:
        if (lpCodeEditTestContent)
        {
            free(lpCodeEditTestContent);
            lpCodeEditTestContent = nullptr;
        }

        pFile.Close();

        return res;
    }

    ReturnCode CCodeEditTestController::SaveAllInfo()
    {
        ReturnCode res = eStatus_Failed;

        // 保存的时候直接把数据写到文件末尾
        CFile<CWINTYPEFILE>* pFile = new CFile<CWINTYPEFILE>();

        // 获取文件fullname
        CString strFullPath = GetCurrentContentFileFullName();

        // 判断文件是否存在，如何存在则删除
        if (FILEERRORCODE::eSuccess != pFile->IsExit(strFullPath.GetString()))
        {
            pFile->Delete(strFullPath.GetString());
        }

        // 打开文件
        if (FILEERRORCODE::eSuccess != pFile->Open(strFullPath.GetString()))
            goto Exit;
    
        LPTSTR lpCodeEditTestContent = NULL;
        for (VECCONTENTMODEL::iterator iter = m_vecContentModel.begin(); iter < m_vecContentModel.end(); iter++)
        {
            // 格式化信息
            DWORD dwContentSize = 0;
            if (eStatus_Success != FormateText((*iter), lpCodeEditTestContent, dwContentSize))
                goto Exit;

            // 设置文件指针到最后
            if (FILEERRORCODE::eSuccess != pFile->SeekToEnd())
                goto Exit;

            // 写入文件
            if (FILEERRORCODE::eSuccess != pFile->Write(lpCodeEditTestContent, dwContentSize))
                goto Exit;

            if (lpCodeEditTestContent)
            {
                free(lpCodeEditTestContent);
                lpCodeEditTestContent = nullptr;
            }
        }

        // 执行成功
        res = eStatus_Success;

    Exit:
        if (lpCodeEditTestContent)
        {
            free(lpCodeEditTestContent);
            lpCodeEditTestContent = nullptr;
        }

        if (pFile)
        {
            pFile->Close();
            delete pFile;
            pFile = nullptr;
        }

        return res;
    }

    ReturnCode CCodeEditTestController::FormateText(LPTSTR& lpCodeEditTestContent, DWORD& dwContentRealSize)
    {
        CString strFunction = GetFunction();
        CString strTime = GetTime();
        CString strSource = GetSource();
        CString strLog = GetLog();
        
        DWORD dwContentLen = 0;
        dwContentLen += strFunction.GetLength();
        dwContentLen += strTime.GetLength();
        dwContentLen += strSource.GetLength();
        dwContentLen += strSource.GetLength();
        dwContentLen += _tcslen(STRING_BEGIN_FUNCTION);
        dwContentLen += _tcslen(STRING_HYPHEN);
        dwContentLen += _tcslen(STRING_END);
        dwContentLen += _tcslen(STRING_SOURCE_BEGIN);
        dwContentLen += _tcslen(STRING_SOURCE_END);
        dwContentLen += _tcslen(STRING_LOG_BEGIN);
        dwContentLen += _tcslen(STRING_LOG_END);

        // 分配内存
        LPTSTR lpContentText = (LPTSTR)malloc(sizeof(TCHAR) * dwContentLen * 2);
        ZeroMemory(lpContentText, sizeof(TCHAR) * dwContentLen * 2);

        // 拷贝
        _tcscat(lpContentText, STRING_BEGIN_FUNCTION);
        _tcscat(lpContentText, strFunction.GetString());
        _tcscat(lpContentText, STRING_HYPHEN);
        _tcscat(lpContentText, _T("\r\n"));
        _tcscat(lpContentText, _T("("));
        _tcscat(lpContentText, strTime.GetString());
        _tcscat(lpContentText, _T(")"));
        _tcscat(lpContentText, _T("\r\n"));
        _tcscat(lpContentText, STRING_SOURCE_BEGIN);
        _tcscat(lpContentText, _T("\r\n"));
        _tcscat(lpContentText, strSource.GetString());
        _tcscat(lpContentText, _T("\r\n"));
        _tcscat(lpContentText, STRING_SOURCE_END);
        _tcscat(lpContentText, _T("\r\n"));
        _tcscat(lpContentText, STRING_LOG_BEGIN);
        _tcscat(lpContentText, _T("\r\n"));
        _tcscat(lpContentText, strLog.GetString());
        _tcscat(lpContentText, _T("\r\n"));
        _tcscat(lpContentText, STRING_LOG_END);
        _tcscat(lpContentText, _T("\r\n"));
        _tcscat(lpContentText, STRING_END);
        _tcscat(lpContentText, _T("\r\n"));

        lpCodeEditTestContent = lpContentText;
        dwContentRealSize = _tcslen(lpContentText);

        return eStatus_Success;
    }

    ReturnCode CCodeEditTestController::FormateText(CCodeEditTestModel* pSrc, LPTSTR& lpCodeEditTestContent, DWORD& dwContentRealSize)
    {
        if (!pSrc)
            return eStatus_Failed;

        CString strFunction = pSrc->GetFunction();
        CString strTime = pSrc->GetUsedTime();
        CString strSource = pSrc->GetSource();
        CString strLog = pSrc->GetLog();

        DWORD dwContentLen = 0;
        dwContentLen += strFunction.GetLength();
        dwContentLen += strTime.GetLength();
        dwContentLen += strSource.GetLength();
        dwContentLen += strSource.GetLength();
        dwContentLen += _tcslen(STRING_BEGIN_FUNCTION);
        dwContentLen += _tcslen(STRING_HYPHEN);
        dwContentLen += _tcslen(STRING_END);
        dwContentLen += _tcslen(STRING_SOURCE_BEGIN);
        dwContentLen += _tcslen(STRING_SOURCE_END);
        dwContentLen += _tcslen(STRING_LOG_BEGIN);
        dwContentLen += _tcslen(STRING_LOG_END);

        // 分配内存
        LPTSTR lpContentText = (LPTSTR)malloc(sizeof(TCHAR) * dwContentLen * 2);
        ZeroMemory(lpContentText, sizeof(TCHAR) * dwContentLen * 2);

        // 拷贝
        _tcscat(lpContentText, STRING_BEGIN_FUNCTION);
        _tcscat(lpContentText, strFunction.GetString());
        _tcscat(lpContentText, STRING_HYPHEN);
        _tcscat(lpContentText, _T("\r\n"));
        _tcscat(lpContentText, _T("("));
        _tcscat(lpContentText, strTime.GetString());
        _tcscat(lpContentText, _T(")"));
        _tcscat(lpContentText, _T("\r\n"));
        _tcscat(lpContentText, STRING_SOURCE_BEGIN);
        _tcscat(lpContentText, _T("\r\n"));
        _tcscat(lpContentText, strSource.GetString());
        _tcscat(lpContentText, _T("\r\n"));
        _tcscat(lpContentText, STRING_SOURCE_END);
        _tcscat(lpContentText, _T("\r\n"));
        _tcscat(lpContentText, STRING_LOG_BEGIN);
        _tcscat(lpContentText, _T("\r\n"));
        _tcscat(lpContentText, strLog.GetString());
        _tcscat(lpContentText, _T("\r\n"));
        _tcscat(lpContentText, STRING_LOG_END);
        _tcscat(lpContentText, _T("\r\n"));
        _tcscat(lpContentText, STRING_END);
        _tcscat(lpContentText, _T("\r\n"));

        lpCodeEditTestContent = lpContentText;
        dwContentRealSize = _tcslen(lpContentText);

        return eStatus_Success;
    }

    ReturnCode CCodeEditTestController::ReadInfo()
    {
        // 获取文件FullName
        CString strFullPath = GetContentFileFullName();

        return ReadInfo(strFullPath.GetString());
    }

    ReturnCode CCodeEditTestController::ReadInfo(LPCTSTR lpDestFilePath)
    {
        ReturnCode res = eStatus_Failed;

        CFile<CWINTYPEFILE> pFile;

        // 打开文件
        if (FILEERRORCODE::eSuccess != pFile.Open(lpDestFilePath))
            goto Exit;

        // 读取文件全部内容
        LPTSTR lpContentText = nullptr;
        if (FILEERRORCODE::eSuccess != pFile.Read(lpContentText))
            goto Exit;

        // 解析文本
        if (eStatus_Success != ParseText(lpContentText))
            goto Exit;

        res = eStatus_Success;

    Exit:
        pFile.Close();

        return res;
    }

    ReturnCode CCodeEditTestController::TraversFiles(LPCTSTR lpDesPath)
    {
        if (!lpDesPath)
            return eStatus_Failed;

        ClearDirFileInfoMap();

        CFileFind ff;
        CString strDesPath = lpDesPath;
        CString strFilePath;
        if (strDesPath.Right(1) != _T("\\"))
        {
            strDesPath += _T("\\");
        }
        strDesPath += _T("*.*");
        BOOL res = ff.FindFile(strDesPath);
        while (res)
        {
            // 寻找下一个
            res = ff.FindNextFile();

            if (ff.IsDots())
                continue;

            DIRFILEINFO* pDirFileInfo = new DIRFILEINFO();
            memset(pDirFileInfo, 0, sizeof(DIRFILEINFO));
            
            TCHAR* lpFilePath = new TCHAR[MAX_PATH];
            memset(lpFilePath, 0, sizeof(TCHAR) * MAX_PATH);

            TCHAR* lpFileName = new TCHAR[MAX_PATH];
            TCHAR* lpFileNameKey = new TCHAR[MAX_PATH];
            memset(lpFileName, 0, sizeof(TCHAR) * MAX_PATH);
            memset(lpFileNameKey, 0, sizeof(TCHAR) * MAX_PATH);

            pDirFileInfo->bIsDir = (ff.IsDirectory() && !ff.IsDots());
            pDirFileInfo->lpFileFullPath = lpFilePath;
            pDirFileInfo->lpFileName = lpFileName;
                
            _tcscpy(lpFilePath, ff.GetFilePath());
            _tcscpy(lpFileName, ff.GetFileName());
            _tcscpy(lpFileNameKey, ff.GetFileName());

            m_mapDirFileInfo[lpFileNameKey] = pDirFileInfo;
        }

        AppendMapDirFineInfo();

        return eStatus_Success;
    }

    ReturnCode CCodeEditTestController::FindDirFileInfo(LPCTSTR lpFileName, DIRFILEINFO*& rDirFileInfo)
    {
        if (!lpFileName)
            return eStatus_Failed;

        if (m_mapAllDirFileInfo.end() != m_mapAllDirFileInfo.find(lpFileName))
        {
            rDirFileInfo = m_mapAllDirFileInfo[lpFileName];
            return eStatus_Success;
        }

        return eStatus_Failed;
    }

    ReturnCode CCodeEditTestController::CopyMapDirFineInfo(MAPDIRFILEINFO* pSrcDirFileInfo, MAPDIRFILEINFO*& pDesDirFileInfo)
    {
        if (!pSrcDirFileInfo)
            return eStatus_Failed;

        pDesDirFileInfo = new MAPDIRFILEINFO();

        MAPDIRFILEINFO::iterator iter;
        for (iter = pSrcDirFileInfo->begin(); iter != pSrcDirFileInfo->end(); iter++)
        {
            DIRFILEINFO* pDirFileInfo = new DIRFILEINFO();
            memset(pDirFileInfo, 0, sizeof(DIRFILEINFO));

            CString strSrcFileNameKey = (*iter).first;
            if (strSrcFileNameKey)
            {
                DIRFILEINFO* pSrcDirFileInfo = (*iter).second;
                if (pSrcDirFileInfo)
                {
                    TCHAR* lpFilePath = new TCHAR[MAX_PATH];
                    memset(lpFilePath, 0, sizeof(TCHAR) * MAX_PATH);

                    TCHAR* lpFileName = new TCHAR[MAX_PATH];
                    memset(lpFileName, 0, sizeof(TCHAR) * MAX_PATH);

                    pDirFileInfo->lpFileFullPath = lpFilePath;
                    pDirFileInfo->lpFileName = lpFileName;

                    pDirFileInfo->bIsDir = pSrcDirFileInfo->bIsDir;
                    _tcscpy(pDirFileInfo->lpFileFullPath, pSrcDirFileInfo->lpFileFullPath);
                    _tcscpy(pDirFileInfo->lpFileName, pSrcDirFileInfo->lpFileName);

                    pDesDirFileInfo->insert(std::pair<LPCTSTR, DIRFILEINFO*>(strSrcFileNameKey, pDirFileInfo));
                }
            }
        }

        return ReturnCode();
    }

    DIRFILEINFO CCodeEditTestController::GetTFileDir()
    {
         DIRFILEINFO tagDirFileInfo = { 0 };

        // 获取当前exe目录
        TCHAR szModuleFileName[MAX_PATH] = { 0 };
        DWORD dwNameSize = MAX_PATH;
        if (!::GetModuleFileName(NULL, szModuleFileName, dwNameSize))
            return tagDirFileInfo;

        // 拼接CodeEditFile.t文件fullpath，fullpath默认为exe当前目录
        LPTSTR lpTempPath = NULL;
        TCHAR* szFullPath = new TCHAR[MAX_PATH];
        memset(szFullPath, 0, sizeof(TCHAR) * MAX_PATH);
        if (szModuleFileName[0] != _T('\0') && (lpTempPath = _tcsrchr(szModuleFileName, _T('\\'))))
        {
            size_t dwFullPathLength = lpTempPath - szModuleFileName;
            _tcsncpy(szFullPath, szModuleFileName, dwFullPathLength);
            _tcscat(szFullPath, _T("\\"));
            _tcscat(szFullPath, CONTENT_FILE_DIR);
        }

        tagDirFileInfo.bIsDir = TRUE;
        tagDirFileInfo.lpFileName = CONTENT_FILE_DIR;
        tagDirFileInfo.lpFileFullPath = szFullPath;

        return tagDirFileInfo;
    }

    CCodeEditTestController::MAPDIRFILEINFO* CCodeEditTestController::GetMapDirFileInfoes()
    {
        return &m_mapDirFileInfo;
    }

    ReturnCode CCodeEditTestController::ParseText(const LPTSTR lpCodeEditTestContent)
    {
        LPTSTR lpCurrent = lpCodeEditTestContent;

        while (lpCurrent && _tcslen(lpCurrent) > 0)
        {
            LPTSTR lpFunctionBegin = _tcsstr(lpCurrent, STRING_BEGIN_FUNCTION);
            if (lpFunctionBegin)
            {
                // 分配一个model空间
                CCodeEditTestModel* pCodeEditTestModel = new CCodeEditTestModel();

                // 解析FuntioName
                LPTSTR lpFunctionName = nullptr;
                lpCurrent = lpFunctionBegin + _tcslen(STRING_BEGIN_FUNCTION);
                lpFunctionName = lpCurrent;
                while ((*lpCurrent) != _T('-') && (*lpCurrent) != _T('\r') && (*lpCurrent) != _T('\n'))
                    lpCurrent++;
                int nFunctionNameLen = lpCurrent - lpFunctionName;
                CString strFunctionName(lpFunctionName, nFunctionNameLen);
                pCodeEditTestModel->SetFunction(strFunctionName);

                // 解析时间
                LPTSTR lpTimeBegin = _tcsstr(lpCurrent, _T("("));
                if (lpTimeBegin)
                {
                    lpCurrent = lpTimeBegin + _tcslen(_T("("));
                    LPTSTR lpTimeEnd = _tcsstr(lpCurrent, _T(")"));

                    if (lpTimeEnd)
                    {
                        int nTimeLen = lpTimeEnd - lpCurrent;
                        CString strTime(lpCurrent, nTimeLen);
                        pCodeEditTestModel->SetUsedTime(strTime);
                        lpCurrent = lpTimeEnd;
                    }
                }

                // 解析源码
                LPTSTR lpSourceBegin = _tcsstr(lpCurrent, STRING_SOURCE_BEGIN);
                if (lpSourceBegin)
                {
                    lpCurrent = lpSourceBegin + _tcslen(STRING_SOURCE_BEGIN);
                    // 跳过回车
                    while ((*lpCurrent) == _T('\r') || (*lpCurrent) == _T('\n'))
                        lpCurrent++;

                    LPTSTR lpSourceEnd = _tcsstr(lpCurrent, STRING_SOURCE_END);
                    
                    if (lpSourceEnd)
                    {
                        int nSourceLen = lpSourceEnd - lpCurrent;
                        CString strSource(lpCurrent, nSourceLen);
                        pCodeEditTestModel->SetSource(strSource);
                        lpCurrent = lpSourceEnd;
                    }
                }

                // 解析日志
                LPTSTR lpLogBegin = _tcsstr(lpCurrent, STRING_LOG_BEGIN);
                if (lpLogBegin)
                {
                    lpCurrent = lpLogBegin + _tcslen(STRING_LOG_BEGIN);
                    // 跳过回车
                    while ((*lpCurrent) == _T('\r') || (*lpCurrent) == _T('\n'))
                        lpCurrent++;

                    LPTSTR lpLogEnd = _tcsstr(lpCurrent, STRING_LOG_END);

                    if (lpLogEnd)
                    {
                        int nLogLen = lpLogEnd - lpCurrent;
                        CString strLog(lpCurrent, nLogLen);
                        pCodeEditTestModel->SetLog(strLog);
                        lpCurrent = lpLogEnd;
                    }
                }

                // 添加到容器
                m_vecContentModel.push_back(pCodeEditTestModel);
            }
            else
            {
                lpCurrent++;
            }
        }

        return eStatus_Success;
    }

    ReturnCode CCodeEditTestController::FindInfo(LPCTSTR lpFunctionName)
    {
        for (int nIndex = 0; nIndex < m_vecContentModel.size(); nIndex++)
        {
            if (m_vecContentModel[nIndex]->GetFunction() == lpFunctionName)
            {
                // 更新model信息
                CopyModel(m_vecContentModel[nIndex], m_pCodeEditTestModel);
                return eStatus_Success;
            }
        }

        return eStatus_Failed;
    }

    ReturnCode CCodeEditTestController::CopyModel(CCodeEditTestModel* pSrc, CCodeEditTestModel* pDest)
    {
        if (!pSrc || !pDest)
            return eStatus_Failed;

        pDest->SetFunction(pSrc->GetFunction());
        pDest->SetUsedTime(pSrc->GetUsedTime());
        pDest->SetSource(pSrc->GetSource());
        pDest->SetLog(pSrc->GetLog());

        return eStatus_Success;
    }

    ReturnCode CCodeEditTestController::DeleteModelFromVec(LPCTSTR lpFunctionName)
    {
        if (!lpFunctionName)
            return eStatus_Failed;

        for (VECCONTENTMODEL::iterator iter = m_vecContentModel.begin(); iter < m_vecContentModel.end(); iter++)
        {
            if ((*iter)->GetFunction() == lpFunctionName)
            {
                delete (*iter);
                m_vecContentModel.erase(iter);
                break;
            }
        }

        return ReturnCode();
    }

    void CCodeEditTestController::pfnTimer(HWND hwnd, UINT uMsg, UINT_PTR idEvent, DWORD dwTime)
    {
        // 通知窗口更新
        SendMessage(hwnd, WM_UPDATETIME, NULL, NULL);
    }

    BOOL CCodeEditTestController::IsEditMode()
    {
        return m_CurrentMode == CodeEditTestMode::eEditMode;
    }

    BOOL CCodeEditTestController::IsPreviewMode()
    {
        return m_CurrentMode == CodeEditTestMode::ePreviewMode;
    }

    ReturnCode CCodeEditTestController::AppendMapDirFineInfo()
    {
        MAPDIRFILEINFO::iterator iter;
        for (iter = m_mapDirFileInfo.begin(); iter != m_mapDirFileInfo.end(); iter++)
        {
            CString strSrcFileNameKey = (*iter).first;
            if (!strSrcFileNameKey.IsEmpty())
            {
                DIRFILEINFO* pSrcDirFileInfo = (*iter).second;
                if (pSrcDirFileInfo)
                {
                    DIRFILEINFO* pDirFileInfo = new DIRFILEINFO();

                    TCHAR* lpFilePath = new TCHAR[MAX_PATH];
                    memset(lpFilePath, 0, sizeof(TCHAR) * MAX_PATH);

                    TCHAR* lpFileName = new TCHAR[MAX_PATH];
                    memset(lpFileName, 0, sizeof(TCHAR) * MAX_PATH);

                    TCHAR* lpFileNameKey = new TCHAR[MAX_PATH];
                    memset(lpFileNameKey, 0, sizeof(TCHAR) * MAX_PATH);

                    pDirFileInfo->lpFileFullPath = lpFilePath;
                    pDirFileInfo->lpFileName = lpFileName;

                    pDirFileInfo->bIsDir = pSrcDirFileInfo->bIsDir;
                    _tcscpy(pDirFileInfo->lpFileFullPath, pSrcDirFileInfo->lpFileFullPath);
                    _tcscpy(pDirFileInfo->lpFileName, pSrcDirFileInfo->lpFileName);
                  
                    m_mapAllDirFileInfo.insert(std::pair<LPCTSTR, DIRFILEINFO*>(strSrcFileNameKey, pDirFileInfo));
                }
            }
        }

        return ReturnCode();
    }

    CString CCodeEditTestController::GetContentFileFullName()
    {
        // 获取当前exe目录
        TCHAR szModuleFileName[MAX_PATH] = { 0 };
        DWORD dwNameSize = MAX_PATH;
        if (!::GetModuleFileName(NULL, szModuleFileName, dwNameSize))
            return CString();

        // 拼接CodeEditFile.t文件fullpath
        LPTSTR lpTempPath = NULL;
        TCHAR szFullPath[MAX_PATH] = { 0 };
        if (szModuleFileName[0] != _T('\0') && (lpTempPath = _tcsrchr(szModuleFileName, _T('\\'))))
        {
            size_t dwFullPathLength = lpTempPath - szModuleFileName;
            _tcsncpy(szFullPath, szModuleFileName, dwFullPathLength);
            _tcscat(szFullPath, _T("\\..\\..\\2.CodeEditTest\\tFile"));
            _tcscat(szFullPath, _T("\\"));
            _tcscat(szFullPath, CONTENT_FILENAME);
        }

        CString strFullPath = szFullPath;

        return strFullPath;
    }

    CString CCodeEditTestController::GetCurrentContentFileFullName()
    {
        return GetCurrentOpenedFile();
    }

    void CCodeEditTestController::ClearDirFileInfoMap()
    {
        ClearDirFileInfoMap(&m_mapDirFileInfo);
    }

    void CCodeEditTestController::ClearDirFileInfoMap(MAPDIRFILEINFO* pMapDirFileInfo)
    {
        if (!pMapDirFileInfo)
            return;

        MAPDIRFILEINFO::iterator iter;
        for (iter = pMapDirFileInfo->begin(); iter != pMapDirFileInfo->end(); iter++)
        {
            DIRFILEINFO* pDirFileInfo = (*iter).second;
            if (pDirFileInfo)
                ReleaseDirFileInfo(pDirFileInfo);
        }

        pMapDirFileInfo->clear();
    }

    void CCodeEditTestController::ThreadProc()
    {
        //while (::Wait)
        {

        }
    }

    void CCodeEditTestController::ReleaseDirFileInfoMap(MAPDIRFILEINFO* pMapDirFileInfo)
    {
        if (!pMapDirFileInfo)
            return;

        // 清理map
        ClearDirFileInfoMap(pMapDirFileInfo);
    }

    void CCodeEditTestController::ReleaseCurrentVecContentModel()
    {
        while (m_vecContentModel.size() > 0)
        {
            CCodeEditTestModel* pCodeEditTestModel = m_vecContentModel[m_vecContentModel.size() - 1];
            if(pCodeEditTestModel)
                pCodeEditTestModel->Release();

            m_vecContentModel.pop_back();
        }
    }
}