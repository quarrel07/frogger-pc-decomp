// SetupApp.cpp : the base class of the uninstaller's application

#include "stdafx.h"
#include <objbase.h>
#include "SetupApp.h"
#include "VidApp.h"

CStrTable::CStrTable()
{
	m_apTable[1] = g_aszTableB;
	m_apTable[2] = g_aszTableC;
	m_apTable[3] = g_aszTableD;
	m_apTable[0] = g_aszTableA;
	m_apTable[4] = g_aszTableE;
	m_apTable[5] = g_aszTableF;
	m_wLang = 0;
	m_ppCurrent = &m_apTable[0];
}

inline void CStrTable::SetLanguage(WORD w)
{
	m_wLang = w;
	m_ppCurrent = &m_apTable[w];
}

CString* CStrTable::GetStr(int n)
{
	const char* psz = (*m_ppCurrent)[n];
	return new CString(psz);
}

WORD GetLanguage()
{
	switch (GetUserDefaultLCID() & 0x3ff)
	{
	case 7:
		OutputDebugString("German\n");
		return 1;
	case 12:
		OutputDebugString("French\n");
		return 2;
	case 16:
		OutputDebugString("Italian\n");
		return 3;
	case 10:
		OutputDebugString("Spanish\n");
		return 4;
	}
	OutputDebugString("English\n");
	return 0;
}

CSetupApp::CSetupApp()
{
	OleInitialize(NULL);
}

CSetupApp::~CSetupApp()
{
	OleUninitialize();
}

// DROPPED: ten functions of this class (this one, SetRegString, IsInstalled to MakeKey, LoadDriverIcon, Trace) aren't called here,
// so LINK leaves them out. Their code is from SETUP.EXE, the game's installer, which shares this class and still has them, in
// this order. Compiled with /Od, as it was, ours is the same there, byte for byte or apart from where locals stand on the stack
// (that follows their names, which are ours). The exe shows this one, SetRegString, LoadDriverIcon and Trace: its imports and its
// library order need them. For the others only the shared class speaks. SCEEUNIN has the same functions (MakeKey is called there).
// SETUP.EXE: 0x404f4d. The import table's order has one more KERNEL32 function here: CreateDirectory fits.
BOOL CSetupApp::MakePath(CString strPath)
{
	CString strDone;
	CString strRest;
	if (strPath.GetAt(1) == ':')
		strRest = strPath.Right(strPath.GetLength() - 3);
	else
		return FALSE;
	strDone = strPath.Left(3);
	while (strDone.GetLength() < strPath.GetLength())
	{
		int n = strRest.FindOneOf("\\/");
		if (n != -1)
		{
			strDone += strRest.Left(n + 1);
			strRest = strRest.Right(strRest.GetLength() - n - 1);
		}
		else
			strDone += strRest;
		CreateDirectory(strDone, NULL);
	}
	return TRUE;
}

void CSetupApp::TrimPath(CString strPath)
{
	CString str = strPath;
	str.MakeReverse();
	int n = str.FindOneOf("\\/");
	str.MakeReverse();
	if (n == 0)
		str = str.Left(str.GetLength() - 1);
	while (RemoveDirectory(str))
	{
		str.MakeReverse();
		n = str.FindOneOf("\\/");
		str.MakeReverse();
		str = str.Right(str.GetLength() - n - 1);
		if (str.GetLength() <= 3)
			break;
	}
}

// SETUP.EXE: 0x40529d. The import names have RegOpenKeyEx, RegSetValueEx and RegCloseKey here, in this order.
void CSetupApp::SetRegString(CString strKey, CString strName, CString strValue)
{
	HKEY hKey;
	if (RegOpenKeyEx(HKEY_LOCAL_MACHINE, strKey.GetBuffer(0), 0, KEY_ALL_ACCESS, &hKey) == ERROR_SUCCESS)
	{
		if (RegSetValueEx(hKey, strName, 0, REG_SZ, (BYTE*)strValue.GetBuffer(0), strValue.GetLength()) != ERROR_SUCCESS)
		{
			CString str;
			str.Format("001: RegSetValueEx() failed: Key = %s, Value = %s, Data = %s", strKey, strName, strValue);
			m_log.Write(str, FALSE);
		}
		RegCloseKey(hKey);
	}
}

BOOL CSetupApp::GetRegString(CString strKey, CString strName, CString& strValue)
{
	HKEY hKey;
	DWORD cb;
	DWORD type;
	char buf[0x800];
	if (RegOpenKeyEx(HKEY_LOCAL_MACHINE, strKey.GetBuffer(0), 0, KEY_READ, &hKey) == ERROR_SUCCESS)
	{
		cb = 0x800;
		if (RegQueryValueEx(hKey, strName, NULL, &type, (BYTE*)buf, &cb) == ERROR_SUCCESS && type == REG_SZ)
		{
			strValue = buf;
			RegCloseKey(hKey);
			return TRUE;
		}
		RegCloseKey(hKey);
	}
	return FALSE;
}

void CSetupApp::AddSlash(CString& strPath, CString strAdd)
{
	if (strPath.GetAt(strPath.GetLength() - 1) != '\\')
		strPath += "\\";
	strPath += strAdd;
}

void CSetupApp::AddSlashRef(CString& strPath, const CString& strAdd)
{
	if (strPath.GetAt(strPath.GetLength() - 1) != '\\')
		strPath += "\\";
	strPath += strAdd;
}

bool CSetupApp::ReadScript(CString strScript, BOOL bFlag)
{
	CStrTable* pStr = &m_strings;
	pStr->m_wLang = GetLanguage();
	pStr->m_ppCurrent = &pStr->m_apTable[pStr->m_wLang];
	m_str30c = strScript;
	if (bFlag)
	{
		const char* psz = m_str30c;
		if (psz[1] == ':' && psz[2] == '\\')
			memset(m_szPath, 0, MAX_PATH);
		else
			GetCurrentDirectory(MAX_PATH, m_szPath);
	}
	else
	{
		GetModuleFileName(m_hInstance, m_szPath, MAX_PATH);
		char* p = m_szPath;
		char* pLast = p;
		for (; *p; p = CharNext(p))
		{
			if (*p == '\\' || *p == '/')
				pLast = p;
		}
		*pLast = 0;
	}
	CString strFile = m_szPath;
	if (strFile.GetLength() != 0 && strFile.GetAt(strFile.GetLength() - 1) != '\\')
		strFile += "\\";
	strFile += m_str30c;
	CFileStatus status;
	if (!CFile::GetStatus(strFile, status))
		return false;
	CString strSection = "Product";
	SetItem(strSection, "Title", m_strProduct);
	SetItem(strSection, "RegistryPath", m_strRegistry);
	if (bFlag)
	{
		CString strInstalled;
		SetItem(strSection, "InstalledPathString", strInstalled);
		GetRegString(m_strRegistry, strInstalled, m_str308);
		GetRegString(m_strRegistry, "ShortCutPath", m_str318);
	}
	else
		SetItem(strSection, "DefaultDirectory", m_str308);
	m_str200 = m_str308;
	CString strExe;
	SetItem("Tokens", "EXE", strExe);
	AddSlash(m_str200, strExe);
	CString strDirectX;
	m_n31c = IsTrue("DirectX", "Install");
	m_n320 = 0;
	char szDir[MAX_PATH];
	GetWindowsDirectory(szDir, MAX_PATH);
	m_str310 = szDir;
	GetSystemDirectory(szDir, MAX_PATH);
	m_str314 = szDir;
	return true;
}

BOOL CSetupApp::IsTrue(CString strSection, CString strKey)
{
	CString strValue;
	SetItem(strSection, strKey, strValue);
	if (strValue.GetLength() > 0 &&
		(_strcmpi(strValue, "1") == 0 || _strcmpi(strValue, "yes") == 0 || _strcmpi(strValue, "True") == 0))
		return TRUE;
	return FALSE;
}

CString* CSetupApp::Expand(CString strSection, CString strKey)
{
	CString strFile = m_szPath;
	if (strFile.GetLength() != 0 && strFile.GetAt(strFile.GetLength() - 1) != '\\')
		strFile += "\\";
	strFile += m_str30c;
	char szBuf[0x100];
	GetPrivateProfileString(strSection, strKey, "", szBuf, 0x100, strFile);
	CString* p = new CString;
	*p = szBuf;
	Parse(*p);
	return p;
}

void CSetupApp::Parse(CString& str)
{
	CString strOut;
	CString strName;
	CString strValue;
	CString strRest = str;
	int n;
	while ((n = strRest.FindOneOf("$%")) != -1)
	{
		char ch = strRest[n];
		strOut += strRest.Left(n);
		strRest = strRest.Right(strRest.GetLength() - n - 1);
		if (strRest.GetLength() == 0)
			break;
		if (strRest[0] != ch)
		{
			int m = strRest.Find(ch);
			strName = strRest.Left(m);
			strRest = strRest.Right(strRest.GetLength() - m - 1);
			switch (ch)
			{
			case '$':
				SetItem("Tokens", strName, strValue);
				break;
			case '%':
				switch (m_strings.m_wLang)
				{
				case 1:
					SetItem("German", strName, strValue);
					break;
				case 2:
					SetItem("French", strName, strValue);
					break;
				case 3:
					SetItem("Italian", strName, strValue);
					break;
				case 4:
					SetItem("Spanish", strName, strValue);
					break;
				default:
					SetItem("English", strName, strValue);
					break;
				}
				break;
			}
			strOut += strValue;
		}
		else
		{
			strOut += strRest.Left(1);
			strRest = strRest.Right(strRest.GetLength() - 1);
		}
	}
	if (strOut.GetLength() != 0)
	{
		strOut += strRest;
		str = strOut;
	}
}

void CSetupApp::SetItem(CString strSection, CString strKey, CString& strValue)
{
	CString* p = Expand(strSection, strKey);
	strValue = *p;
	delete p;
}

CString* CSetupApp::GetStringPtr(UINT nID)
{
	static char szBuf[0x400];
	CString* pStr = new CString;
	if (LoadString(m_hInstance, nID, szBuf, 0x400))
		*pStr = szBuf;
	else
	{
		CString* p = m_strings.GetStr(nID);
		*pStr = *p;
		delete p;
	}
	return pStr;
}

void CSetupApp::GetString(UINT nID, CString& str)
{
	static char szBuf[0x400];
	if (LoadString(m_hInstance, nID, szBuf, 0x400))
		str = szBuf;
	else
	{
		CString* p = m_strings.GetStr(nID);
		str = *p;
		delete p;
	}
}

void CSetupApp::RenameLater(CString strFile)
{
	char szRename[] = "rename";
	char szNul[] = "NUL";
	char szEmpty[] = "";
	char szWinInit[] = "WinInit.ini";
	char szTemp[] = "Temporary SCEE File.ini";
	OSVERSIONINFO vi;
	vi.dwOSVersionInfoSize = sizeof(vi);
	GetVersionEx(&vi);
	if (vi.dwPlatformId == VER_PLATFORM_WIN32_NT)
	{
		MoveFileEx(strFile, NULL, MOVEFILE_DELAY_UNTIL_REBOOT);
		return;
	}
	char szBuf[MAX_PATH];
	if (!GetPrivateProfileString(szRename, szNul, szEmpty, szBuf, MAX_PATH, szWinInit))
	{
		WritePrivateProfileString(szRename, szNul, strFile, szWinInit);
		return;
	}
	char szWinDir[MAX_PATH];
	GetWindowsDirectory(szWinDir, MAX_PATH);
	strcat(szWinDir, "\\");
	char szIniPath[MAX_PATH];
	strcpy(szIniPath, szWinDir);
	strcat(szIniPath, szWinInit);
	HANDLE hIn = CreateFile(szIniPath, GENERIC_READ, 0, NULL, OPEN_EXISTING, 0, NULL);
	char szTempPath[MAX_PATH];
	strcpy(szTempPath, szWinDir);
	strcat(szTempPath, szTemp);
	HANDLE hOut = CreateFile(szTempPath, GENERIC_WRITE, FILE_SHARE_READ, NULL, CREATE_ALWAYS,
		FILE_ATTRIBUTE_NORMAL | FILE_FLAG_WRITE_THROUGH, NULL);
	WriteSection(hIn, hOut, szRename);
	WriteStr(hOut, "\r\n");
	strcpy(szBuf, szNul);
	strcat(szBuf, "=");
	strcat(szBuf, strFile);
	strcat(szBuf, "\r\n");
	WriteStr(hOut, szBuf);
	CopyFileBytes(hIn, hOut);
	CloseHandle(hIn);
	CloseHandle(hOut);
	DeleteFile(szIniPath);
	MoveFile(szTempPath, szIniPath);
}

BOOL CSetupApp::CopyFileBytes(HANDLE hFrom, HANDLE hTo)
{
	DWORD n = 0;
	char c;
	do
	{
		if (!ReadFile(hFrom, &c, 1, &n, NULL) || n != 1)
			return FALSE;
	} while (WriteFile(hTo, &c, 1, &n, NULL) && n != 0);
	return FALSE;
}

BOOL CSetupApp::WriteStr(HANDLE hFile, LPCSTR psz)
{
	DWORD n = 0;
	if (WriteFile(hFile, psz, strlen(psz), &n, NULL) && n != 0)
		return TRUE;
	return FALSE;
}

BOOL CSetupApp::WriteSection(HANDLE hIn, HANDLE hOut, LPCSTR psz)
{
	char buf[0x104];
	int i = 0;
	strcpy(buf, "[");
	strcat(buf, psz);
	strcat(buf, "]");
	do
	{
		switch (CompareChar(hIn, hOut, buf[i]))
		{
		case 0:
			return FALSE;
		case 1:
			i++;
			break;
		case 2:
			i = 0;
			break;
		}
	} while (buf[i] != 0);
	return TRUE;
}

int CSetupApp::CompareChar(HANDLE hIn, HANDLE hOut, char c)
{
	DWORD n = 0;
	if (ReadFile(hIn, &hIn, 1, &n, NULL) && n == 1 && WriteFile(hOut, &hIn, 1, &n, NULL) && n != 0)
		return (*(char*)&hIn != c) + 1;
	return 0;
}

void CSetupApp::RunProgram(CString strDir, CString strExe, CString strCmd)
{
	STARTUPINFO si;
	PROCESS_INFORMATION pi;
	si.dwFlags = STARTF_USESHOWWINDOW;
	si.wShowWindow = SW_SHOWNORMAL;
	si.cb = sizeof(si);
	si.lpReserved = NULL;
	si.lpDesktop = NULL;
	si.lpTitle = NULL;
	si.cbReserved2 = 0;
	si.lpReserved2 = NULL;
	CString str(strExe);
	BOOL bOK;
	bOK = CreateProcess(str, strCmd.GetBuffer(0), NULL, NULL, FALSE, 0, NULL, strDir, &si, &pi);
	if (!bOK)
	{
		if (_strcmpi(strDir, strExe.Left(strDir.GetLength())))
		{
			str = strDir;
			AddSlash(str, strExe);
		}
		bOK = CreateProcess(str, strCmd.GetBuffer(0), NULL, NULL, FALSE, 0, NULL, strDir, &si, &pi);
		if (!bOK)
		{
			str = strExe;
			SHELLEXECUTEINFO sei;
			memset(&sei, 0, sizeof(sei));
			sei.cbSize = sizeof(sei);
			sei.hwnd = NULL;
			sei.nShow = SW_SHOW;
			sei.lpFile = str;
			sei.lpDirectory = strDir;
			if (!ShellExecuteEx(&sei))
			{
				CString strMsg;
				strMsg.Format("002: ShellExecuteEx() failed: Exe = %s, Dir = %s", (LPCSTR)str, (LPCSTR)strDir);
				m_log.Write(strMsg, FALSE);
			}
		}
	}
	CloseHandle(pi.hThread);
	CloseHandle(pi.hProcess);
}

void CSetupApp::RunSetup()
{
	CString str(m_str200);
	LPSTR p = str.GetBuffer(0);
	LPSTR pLast = p;
	while (*p)
	{
		if (*p == '\\' || *p == '/')
			pLast = p;
		p = CharNext(p);
	}
	*pLast = 0;
	RunProgram(str, m_str200, "");
	str.ReleaseBuffer(0);
}

HICON CVidApp::LoadDriverIcon(const CString* pstrFile, int nWidth, int nHeight)
{
	HMODULE hMod = LoadLibrary(*pstrFile);
	if (!hMod)
		return ::LoadIcon(NULL, IDI_APPLICATION);
	HRSRC hGroup;
	int i = 1;
	do
	{
		hGroup = FindResource(hMod, MAKEINTRESOURCE(i), RT_GROUP_ICON);
		i++;
	} while (i <= 0x7fff && !hGroup);
	if (!hGroup)
	{
		FreeLibrary(hMod);
		return ::LoadIcon(NULL, IDI_APPLICATION);
	}
	void* pGroup = LockResource(LoadResource(hMod, hGroup));
	int nID = LookupIconIdFromDirectoryEx((PBYTE)pGroup, TRUE, 0, 0, 0);
	HRSRC hIcon = FindResource(hMod, MAKEINTRESOURCE(nID), RT_ICON);
	void* pBits = LockResource(LoadResource(hMod, hIcon));
	HICON hResult = CreateIconFromResourceEx((PBYTE)pBits, SizeofResource(hMod, hIcon), TRUE, 0x30000, nWidth, nHeight, 0);
	FreeLibrary(hMod);
	return hResult;
}

// SETUP.EXE: 0x406ea4
BOOL CSetupApp::IsInstalled(int n1, int n2)
{
	CString strSection("Product");
	CString strKey;
	CString strName;
	SetItem(strSection, "RegistryPath", strKey);
	SetItem(strSection, "InstalledPathString", strName);
	CString str;
	return GetRegString(strKey, strName, str);
}

// SETUP.EXE: 0x406fff
void CSetupApp::SetAutoRun(BOOL bRun, BOOL bShowDialog)
{
	CString strSection("Product");
	CString strKey;
	CString strName;
	SetItem(strSection, "RegistryPath", strKey);
	SetItem(strSection, "AutoRunString", strName);
	SetRegString(strKey, strName, bRun ? "1" : "0");
	SetItem(strSection, "AutoRunShowDialogString", strName);
	SetRegString(strKey, strName, bShowDialog ? "1" : "0");
}

// SETUP.EXE: 0x40723c
void CSetupApp::CancelRename(CString strFile)
{
	char szSection[] = "rename";
	char szKey[] = "NUL";
	char szIni[] = "WinInit.ini";
	char szTemp[] = "Temporary SCEE File.ini";
	char szDefault[] = "";
	OSVERSIONINFO osvi;
	osvi.dwOSVersionInfoSize = sizeof(osvi);
	GetVersionEx(&osvi);
	if (osvi.dwPlatformId == VER_PLATFORM_WIN32_NT)
		return;
	char szDir[MAX_PATH];
	char szIniPath[MAX_PATH];
	char szTempPath[MAX_PATH];
	GetWindowsDirectory(szDir, MAX_PATH);
	strcat(szDir, "\\");
	strcpy(szIniPath, szDir);
	strcat(szIniPath, szIni);
	HANDLE hIn = CreateFile(szIniPath, GENERIC_READ, 0, NULL, OPEN_EXISTING, 0, NULL);
	if (hIn == INVALID_HANDLE_VALUE)
		return;
	strcpy(szTempPath, szDir);
	strcat(szTempPath, szTemp);
	HANDLE hOut = CreateFile(szTempPath, GENERIC_WRITE, FILE_SHARE_READ, NULL, CREATE_ALWAYS, FILE_FLAG_WRITE_THROUGH | FILE_ATTRIBUTE_NORMAL, NULL);
	CString strFind = "NUL=" + strFile;
	CString strLine;
	int nLen = strFind.GetLength();
	BOOL bMore;
	do
	{
		bMore = ReadLine(hIn, strLine);
		CString strStart = strLine.Left(nLen);
		if (strStart.CompareNoCase(strFind))
			WriteLine(hOut, strLine);
	} while (bMore);
	CloseHandle(hIn);
	CloseHandle(hOut);
	DeleteFile(szIniPath);
	MoveFile(szTempPath, szIniPath);
}

// SETUP.EXE: 0x407520
BOOL CSetupApp::WriteLine(HANDLE hFile, CString& str)
{
	return WriteStr(hFile, str.GetBuffer(0));
}

// SETUP.EXE: 0x407544
BOOL CSetupApp::ReadLine(HANDLE hFile, CString& str)
{
	char c;
	BOOL bOK = FALSE;
	DWORD n;
	str.Empty();
	do
	{
		bOK = ReadFile(hFile, &c, 1, &n, NULL);
		if (!bOK || n == 0)
		{
			str.Empty();
			return FALSE;
		}
		str += c;
		if (c == 0)
			return FALSE;
	} while (c != '\n');
	return TRUE;
}

// SETUP.EXE: 0x4075b9
CString* CSetupApp::MakeKey(CString strName)
{
	CString* pRet = new CString(strName);
	CString str(*pRet);
	int pos = -1;
	int n;
	while ((n = str.FindOneOf("\\/:\"?<>|*")) != -1)
	{
		n++;
		pos += n;
		str = str.Mid(n);
		pRet->SetAt(pos, '_');
	}
	return pRet;
}

// SETUP.EXE: 0x4076e2. The import names have LoadLibrary, FindResource, FreeLibrary, LoadResource, LockResource and
// SizeofResource here, in this order.
HICON CSetupApp::LoadDriverIcon(CString& strFile, int nWidth, int nHeight)
{
	HMODULE hMod;
	LPCSTR pszFile = strFile;
	hMod = LoadLibrary(pszFile);
	if (!hMod)
		return ::LoadIcon(NULL, IDI_APPLICATION);
	HRSRC hRes;
	int i = 1;
	do
	{
		hRes = FindResource(hMod, MAKEINTRESOURCE(i), RT_GROUP_ICON);
		i++;
	} while (i <= 0x7fff && !hRes);
	if (!hRes)
	{
		FreeLibrary(hMod);
		return ::LoadIcon(NULL, IDI_APPLICATION);
	}
	HGLOBAL hData = LoadResource(hMod, hRes);
	LPVOID pData = LockResource(hData);
	int nID = LookupIconIdFromDirectoryEx((PBYTE)pData, TRUE, 0, 0, 0);
	hRes = FindResource(hMod, MAKEINTRESOURCE(nID), RT_ICON);
	hData = LoadResource(hMod, hRes);
	pData = LockResource(hData);
	HICON hIcon = CreateIconFromResourceEx((PBYTE)pData, SizeofResource(hMod, hRes), TRUE, 0x30000, nWidth, nHeight, 0);
	FreeLibrary(hMod);
	return hIcon;
}

void CSetupApp::SetDlgString(CWnd* pWnd, int nIDCtl, UINT nID)
{
	CString* p = GetStringPtr(nID);
	pWnd->SetDlgItemText(nIDCtl, *p);
	delete p;
}

void CSetupApp::SetDlgText(CWnd* pWnd, UINT nID)
{
	CString* p = GetStringPtr(nID);
	pWnd->SetWindowText(*p);
	delete p;
}

// Never called, so LINK drops it (/O2 implies /Gy). Its reference to vsprintf sets the order LINK takes LIBCMT members in, and the
// exe's layout shows it. DROPPED, from SETUP.EXE: 0x4078d0. That program shares this class, and this function is the same there
// byte for byte (compiled with /Od, as it was).
void CSetupApp::Trace(int nLevel, LPCSTR pszFormat, ...)
{
	char szBuf[256];
	va_list args;
	va_start(args, pszFormat);
	vsprintf(szBuf, pszFormat, args);
	va_end(args);
	OutputDebugString(szBuf);
}

CTempFile::CTempFile()
{
	m_pFile = NULL;
	m_n4 = 0;
	m_n114 = 0;
	char szPath[MAX_PATH];
	char szName[MAX_PATH];
	if (GetTempPath(MAX_PATH, szPath) && GetTempFileName(szPath, "LOG", 0, szName))
	{
		CString str(szName);
		Open(str);
	}
}

CTempFile::~CTempFile()
{
	if (m_pFile != NULL)
	{
		m_pFile->Close();
		if (m_n4 != 0 && m_n114 != 0)
		{
			TRY
			{
				CFile::Rename(m_str10c, m_str110);
			}
			CATCH(CFileException, e)
			{
				CFile::Remove(m_str10c);
			}
			END_CATCH
		}
		else
			CFile::Remove(m_str10c);
		delete m_pFile;
		m_pFile = NULL;
	}
}

void CTempFile::Open(const CString& strName)
{
	m_str10c = strName;
	TRY
	{
		m_pFile = new CFile(strName, CFile::modeCreate | CFile::modeWrite | CFile::shareExclusive);
	}
	CATCH(CFileException, e)
	{
		m_pFile = NULL;
	}
	END_CATCH
}

void CTempFile::Write(CString& str, BOOL bMsg)
{
	str += "\r\n";
	int nLen = str.GetLength();
	memset(m_szBuf, 0, sizeof(m_szBuf));
	strncpy(m_szBuf, str, nLen);
	OutputDebugString(m_szBuf);
	if (m_pFile)
		m_pFile->Write(m_szBuf, nLen);
	if (bMsg)
		AfxMessageBox(str, 0x40030, 0);
	m_n4++;
}

void CSetupApp::Log(LONG nError)
{
}
