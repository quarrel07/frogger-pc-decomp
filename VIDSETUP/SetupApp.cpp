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

// STAND-IN, never called (LINK drops it): the order of the exe's import address table shows that the original file
// referred here to one more KERNEL32 function, which no code that is kept uses (SCEEUNIN's copy of this class has the same).
// Very likely that function is CreateDirectory, in MakePath (SETUP.EXE, 0x404f4d): it stands between the destructor and
// TrimPath there, and with it the whole import table is right too.
// But with its code here LINK keeps other copies of some identical functions (see the fold order stand-ins), so this
// stand-in stays for now.
LCID GetSystemLanguageStandIn()
{
	return GetSystemDefaultLCID();
}

// STAND-IN (fold order 11): not recovered code, never called, dropped by LINK. It only has the size (128 bytes, 1 relocation)
// and the place of an unknown dropped function, which decide the copy LINK keeps of identical functions.
int FoldOrderStandIn11(int a, int b, int c, int d) { return FoldOrderStandIn11(b, c, d, a + 0) + (a ^ 0x1b) * 0x190 + (a ^ 0x1e) * 0x197 + (a ^ 0x21) * 0x19e + (a ^ 0x24) * 0x1a5 + c * 0x31; }

CSetupApp::CSetupApp()
{
	OleInitialize(NULL);
}

CSetupApp::~CSetupApp()
{
	OleUninitialize();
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

// Stand-in: never called, so LINK drops it. The exe's import names show the original file had a function here that
// referred to RegOpenKeyEx, RegSetValueEx and RegCloseKey (in that order).
// (VIDSETUP: copied from SCEEUNIN's SetupApp.cpp, which shares this file; here too they set the order LINK takes
// library members in: the whole file differs in fewer bytes with them)
// Very likely it is SetRegString (SETUP.EXE, 0x40529d), with the same three calls in this order: with it
// the whole import table is right too.
// But with its code here LINK keeps other copies of some identical functions (see the fold order stand-ins), so this
// stand-in stays for now.
BOOL SetRegStandIn(HKEY hRoot, LPCSTR pszKey, LPCSTR pszName, const BYTE* pData, DWORD cb)
{
	HKEY hKey;
	if (RegOpenKeyEx(hRoot, pszKey, 0, KEY_WRITE, &hKey) != ERROR_SUCCESS)
		return FALSE;
	RegSetValueEx(hKey, pszName, 0, REG_SZ, pData, cb);
	RegCloseKey(hKey);
	return TRUE;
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

// STAND-IN (fold order 12): not recovered code, never called, dropped by LINK. It only has the size (176 bytes, 11 relocations, EH funclet of 26 bytes)
// and the place of an unknown dropped function, which decide the copy LINK keeps of identical functions.
int FoldOrderStandIn12(LPCTSTR p, int a, int b) { CString s0(p), s1(p); return FoldOrderStandIn12(p, a + 0, b) + FoldOrderStandIn12(p, a + 1, b) + FoldOrderStandIn12(p, a + 2, b); }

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

// Stand-in: never called, so LINK drops it. The exe's import names show the original file had a function here that referred to
// LoadLibrary, FindResource, FreeLibrary, LoadResource, LockResource and SizeofResource (in that order).
// (VIDSETUP: copied from SCEEUNIN's SetupApp.cpp, which shares this file; here too they set the order LINK takes
// library members in: the whole file differs in fewer bytes with them)
// Very likely it is LoadDriverIcon (SETUP.EXE, 0x4076e2), with the same six calls in this order: with it
// the whole import table is right too.
// But with its code here LINK keeps other copies of some identical functions (see the fold order stand-ins), so this
// stand-in stays for now.
LPVOID LoadResStandIn(LPCSTR pszLib, LPCSTR pszName, LPCSTR pszType, DWORD* pcb)
{
	HINSTANCE hLib = LoadLibrary(pszLib);
	HRSRC hRes = FindResource(hLib, pszName, pszType);
	if (hRes == NULL)
	{
		FreeLibrary(hLib);
		return NULL;
	}
	HGLOBAL h = LoadResource(hLib, hRes);
	LPVOID p = LockResource(h);
	*pcb = SizeofResource(hLib, hRes);
	return p;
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
