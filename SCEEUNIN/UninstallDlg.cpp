// UninstallDlg.cpp : the uninstall dialog and the question dialog

#include "stdafx.h"
#include <shellapi.h>
#include "SceeUnin.h"
#include "UninstallDlg.h"

CUninstallDlg::CUninstallDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CUninstallDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CUninstallDlg)
	//}}AFX_DATA_INIT
	m_str168 = "";
}

CUninstallDlg::CUninstallDlg(CSceeUninApp* pApp, CWnd* pParent)
	: CDialog(CUninstallDlg::IDD, pParent)
{
	CUninstallDlg((CWnd*)NULL);
	m_pApp = pApp;
}

void CUninstallDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CUninstallDlg)
	DDX_Control(pDX, 1006, m_Progress);
	DDX_Control(pDX, 1007, m_Button1);
	DDX_Control(pDX, 1004, m_Static);
	DDX_Control(pDX, 1005, m_Button2);
	DDX_Text(pDX, 1004, m_str168);
	DDV_MaxChars(pDX, m_str168, 256);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CUninstallDlg, CDialog)
	//{{AFX_MSG_MAP(CUninstallDlg)
	ON_BN_CLICKED(1005, OnButton1005)
	ON_WM_SHOWWINDOW()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

// STAND-IN (fold order 1): not recovered code, never called, dropped by LINK. It only has the size (11 bytes, 0 relocations)
// and the place of an unknown dropped function, which decide the copy LINK keeps of identical functions.
int FoldOrderStandIn1(int a) { return a * 0x31 + 0x32; }

// STAND-IN (fold order 2): not recovered code, never called, dropped by LINK. It only has the size (20 bytes, 0 relocations)
// and the place of an unknown dropped function, which decide the copy LINK keeps of identical functions.
int FoldOrderStandIn2(int a) { return ((((a * 0x31) ^ 0x32) * 0x33) ^ 0x34) * 0x35; }

BOOL CUninstallDlg::Step4()
{
	CString strPath = m_pApp->m_str318;
	CString strA;
	CString strB;
	CString strShortcuts = "Shortcuts";
	if (strPath != "")
	{
		m_pApp->GetString(31, m_str168);
		SetStatus(TRUE);
		m_pApp->SetItem(strShortcuts, "Items", strA);
		int n = atoi(strA);
		int i = 0;
		if (n > 0)
		{
			int nStep = 20 / n;
			do
			{
				{
				m_Progress.OffsetPos(nStep);
				strB = "        ";
				itoa(i, strB.GetBuffer(0), 10);
				strA = "Item" + strB;
				m_pApp->SetItem(strShortcuts, strA, strB);
				CString strName;
				strName = strB.Left(strB.Find('@'));
				CString strDir = strPath;
				CString* pKey = m_pApp->MakeKey(strName);
				m_pApp->AddSlashRef(strDir, *pKey);
				delete pKey;
				strDir += ".lnk";
				char szPath[0x106];
				memset(szPath, 0, 0x106);
				strcpy(szPath, strDir.GetBuffer(0));
				SHFILEOPSTRUCT op;
				op.hwnd = m_hWnd;
				op.wFunc = FO_DELETE;
				op.pFrom = szPath;
				op.pTo = NULL;
				op.fFlags = FOF_SILENT | FOF_NOCONFIRMATION;
				op.hNameMappings = NULL;
				op.lpszProgressTitle = NULL;
				SHFileOperation(&op);
				}
				i++;
			} while (i < n);
		}
		m_pApp->TrimPath(strPath);
	}
	else
		OutputDebugString("No shortcut folder\n");
	Sleep(500);
	if (!DeleteFile(m_pApp->m_str30c.GetBuffer(0)))
		m_pApp->RenameLater(m_pApp->m_str30c);
	CString strMsg;
	m_pApp->GetString(30, strMsg);
	m_str168.Format(strMsg, (LPCTSTR)m_pApp->m_strProduct);
	m_Progress.SetPos(100);
	SetStatus(TRUE);
	m_Button2.ShowWindow(SW_SHOW);
	m_pApp->SetDlgText(&m_Button2, 6);
	return TRUE;
}

BOOL CUninstallDlg::RemoveFiles(CString strSection, CString strBase)
{
	CString strCount;
	m_pApp->SetItem(strSection, "FileCount", strCount);
	int n = atoi(strCount.GetBuffer(0));
	CString strPath;
	int nRet;
	if (m_n5c == 1 && m_str60 != "*")
		nRet = RegCount(m_str60, 0);
	for (int i = 0; i < n; i++)
	{
		CString strKey = "File";
		char szNum[12];
		itoa(i, szNum, 10);
		strKey += szNum;
		m_pApp->SetItem(strSection, strKey, strCount);
		strPath = strBase;
		if (strCount[0] == '~')
		{
			m_pApp->AddSlash(strPath, strCount.Mid(strCount.Find('@') + 1));
			strPath += ".lnk";
		}
		else
		{
			CString strTmp;
			if (strCount[0] == '!' || strCount[0] == '^')
				strTmp = strCount.Mid(1);
			else
				strTmp = strCount;
			int nAt = strTmp.Find('@');
			if (nAt != -1)
				strTmp = strTmp.Mid(nAt + 1);
			m_pApp->AddSlash(strPath, strTmp);
		}
		if (m_n5c == 1)
		{
			if (m_str60 == "*")
				nRet = RegCount(strPath, &strCount);
			if (nRet == -1)
				continue;
		}
		if (m_n5c != 1 || nRet == 0)
		{
			CFileStatus status;
			if (CFile::GetStatus(strPath, status) == 1 && !DeleteFile(strPath.GetBuffer(0)))
				m_pApp->RenameLater(strPath);
		}
	}
	return TRUE;
}

int CUninstallDlg::RegCount(CString strName, CString* pstrData)
{
	LONG nResult;
	switch (m_n68)
	{
	case 1:
		nResult = RegOpenKey(HKEY_CLASSES_ROOT, m_str64, (PHKEY)&m_n6c);
		break;
	case 2:
		nResult = RegOpenKey(HKEY_CURRENT_USER, m_str64, (PHKEY)&m_n6c);
		break;
	case 3:
		nResult = RegOpenKey(HKEY_USERS, m_str64, (PHKEY)&m_n6c);
		break;
	default:
		nResult = RegOpenKey(HKEY_LOCAL_MACHINE, m_str64, (PHKEY)&m_n6c);
		break;
	}
	if (nResult != 0)
		m_pApp->Log(nResult);
	DWORD type = 4;
	DWORD cb = 4;
	int nValue = 0;
	nResult = RegQueryValueEx((HKEY)m_n6c, strName, NULL, &type, (BYTE*)&nValue, &cb);
	if (nResult == ERROR_SUCCESS)
		nValue--;
	else
		m_pApp->Log(nResult);
	if (nValue != 0)
		RegSetValueEx((HKEY)m_n6c, strName, 0, 4, (BYTE*)&nValue, 4);
	else if (pstrData != NULL && m_str60 == "*" && m_n70 == 0)
	{
		if ((*pstrData)[0] == '!')
		{
			CMessageDlg dlg(m_pApp, strName);
			switch (dlg.DoModal())
			{
			case 1:
				RegDeleteValue((HKEY)m_n6c, strName);
				break;
			case 2:
				m_n70 = 1;
				RegDeleteValue((HKEY)m_n6c, strName);
				break;
			default:
				RegSetValueEx((HKEY)m_n6c, strName, 0, 4, (BYTE*)&nValue, 4);
				nValue = -1;
				break;
			}
		}
	}
	else
		RegDeleteValue((HKEY)m_n6c, strName);
	RegCloseKey((HKEY)m_n6c);
	return nValue;
}

BOOL CUninstallDlg::Step2()
{
	m_pApp->GetString(27, m_str168);
	SetStatus(TRUE);
	CString strCount;
	m_n70 = 0;
	CString strCopying = "Copying";
	m_pApp->SetItem(strCopying, "Groups", strCount);
	int n = atoi(strCount.GetBuffer(0));
	int i = 0;
	if (n > 0)
	{
		int nStep = 20 / n;
		do
		{
			{
			m_Progress.OffsetPos(nStep);
			CString strKey = "Group";
			char szNum[12];
			itoa(i, szNum, 10);
			strKey += szNum;
			CString strVal;
			CString strTo;
			m_pApp->SetItem(strCopying, strKey, strVal);
			m_pApp->SetItem(strVal, "To", strTo);
			int nEnd = strTo.Find('@');
			m_n5c = 0;
			if (nEnd > 0)
			{
				CString strRest = strTo.Mid(nEnd + 1);
				nEnd = strRest.Find('@');
				if (nEnd != -1)
				{
					m_str64 = strRest.Left(nEnd);
					nEnd++;
					m_str60 = strRest.Mid(nEnd);
					m_n5c = 1;
					nEnd = m_str64.Find('\\');
					CString strRoot = m_str64.Left(nEnd);
					nEnd++;
					m_str64 = m_str64.Mid(nEnd);
					strRoot.MakeUpper();
					if (strRoot == "HKEY_LOCAL_MACHINE")
						m_n68 = 0;
					else if (strRoot == "HKEY_CLASSES_ROOT")
						m_n68 = 1;
					else if (strRoot == "HKEY_CURRENT_USER")
						m_n68 = 2;
					else if (strRoot == "HKEY_USERS")
						m_n68 = 3;
					else
					{
						OutputDebugString("Syntax incorrect in ini file\n");
						m_n5c = 0;
					}
				}
				else
					OutputDebugString("Syntax incorrect in ini file\n");
			}
			switch (strTo[0])
			{
			case '2':
				strTo = m_pApp->m_str310;
				break;
			case '3':
				strTo = m_pApp->m_str308;
				break;
			case '4':
				strTo = m_pApp->m_str314;
				break;
			}
			RemoveFiles(strVal, strTo);
			m_n5c = 0;
			}
			i++;
		} while (i < n);
	}
	Sleep(500);
	m_pApp->GetString(28, m_str168);
	SetStatus(TRUE);
	m_pApp->TrimPath(m_pApp->m_str308);
	Sleep(500);
	return TRUE;
}

BOOL CUninstallDlg::Step3()
{
	m_pApp->GetString(26, m_str168);
	SetStatus(TRUE);
	CString strSection;
	CString strRegistry = "Registry";
	CString strA;
	CString strB;
	CString strC;
	m_pApp->SetItem(strRegistry, "ItemsToRegister", strA);
	int n = atoi(strA);
	if (n != 0)
	{
		int nStep = 20 / n;
		do
		{
			int nKeyType = 0;
			m_Progress.OffsetPos(nStep);
			strA = "000000";
			n--;
			SetStatus(TRUE);
			itoa(n, strA.GetBuffer(0), 10);
			strB = "Item" + strA;
			m_pApp->SetItem(strRegistry, strB, strSection);
			int nRoot = 0;
			m_pApp->SetItem(strSection, "Key", strA);
			strA.MakeUpper();
			if (strA[0] == '*')
			{
				nKeyType = 1;
				strA = strA.Mid(1);
			}
			if (strA == "HKEY_LOCAL_MACHINE")
				nRoot = 0;
			if (strA == "HKEY_CLASSES_ROOT")
				nRoot = 1;
			if (strA == "HKEY_CURRENT_USER")
				nRoot = 2;
			if (strA == "HKEY_USERS")
				nRoot = 3;
			m_pApp->SetItem(strSection, "Path", strA);
			strC = strA;
			HKEY hKey;
			switch (nRoot)
			{
			case 1:
				RegOpenKey(HKEY_CLASSES_ROOT, strA, &hKey);
				break;
			case 2:
				RegOpenKey(HKEY_CURRENT_USER, strA, &hKey);
				break;
			case 3:
				RegOpenKey(HKEY_USERS, strA, &hKey);
				break;
			default:
				RegOpenKey(HKEY_LOCAL_MACHINE, strA, &hKey);
				break;
			}
			m_pApp->SetItem(strSection, "ItemsToRegister", strA);
			int nItems = atoi(strA);
			for (int j = 0; j < nItems; j++)
			{
				CString strVal;
				strA = "        ";
				itoa(j, strA.GetBuffer(0), 10);
				strB = "Item" + strA;
				m_pApp->SetItem(strSection, strB, strA);
				int nPos = strA.Find('@');
				strVal = strA.Left(nPos);
				if (strVal.GetLength() != 0)
					RegDeleteValue(hKey, strVal.GetBuffer(0));
			}
			RegCloseKey(hKey);
			switch (nRoot)
			{
			case 1:
				DeleteRegKey(HKEY_CLASSES_ROOT, strC, nKeyType);
				break;
			case 2:
				DeleteRegKey(HKEY_CURRENT_USER, strC, nKeyType);
				break;
			case 3:
				DeleteRegKey(HKEY_USERS, strC, nKeyType);
				break;
			default:
				DeleteRegKey(HKEY_LOCAL_MACHINE, strC, nKeyType);
				break;
			}
		} while (n != 0);
	}
	Sleep(1000);
	return TRUE;
}

void CUninstallDlg::DeleteRegKey(HKEY hRoot, CString strKey, int nValues)
{
	DWORD cbName = 0x400;
	DWORD cbClass = 0x400;
	HKEY hKey;
	char szName[0x400];
	char szClass[0x400];
	FILETIME ft;
	RegOpenKey(hRoot, strKey, &hKey);
	if (nValues)
	{
		RegQueryInfoKey(hKey, NULL, NULL, NULL, NULL, NULL, NULL, (LPDWORD)&nValues, NULL, NULL, NULL, NULL);
		if (nValues)
		{
			RegCloseKey(hKey);
			return;
		}
	}
	LONG nResult = RegEnumKeyEx(hKey, 0, szName, &cbName, NULL, szClass, &cbClass, &ft);
	RegCloseKey(hKey);
	if (nResult != ERROR_SUCCESS)
		RegDeleteKey(hRoot, strKey);
}

BOOL CUninstallDlg::Step1()
{
	m_pApp->GetString(33, m_str168);
	m_Progress.OffsetPos(20);
	SetStatus(FALSE);
	Sleep(2000);
	return TRUE;
}

// DROPPED (likely): five small functions that aren't called here, from SETUP.EXE, where they stand together (0x40d625-0x40d8c0).
// The exe's imports show a use of MultiByteToWideChar and then of WideCharToMultiByte in this program's own code, after this
// file's others: these two functions have them. In SETUP.EXE they stand the other way around. The other three (GuidFromString,
// ReadHex, HexDigit) are here because they belong to the same group there; nothing in this exe shows them directly. The class,
// the place and the names are ours. SETUP.EXE: 0x40d65b
int CUninstallDlg::AnsiToWide(LPWSTR pwsz, LPCSTR psz, int cch)
{
	int n;
	n = MultiByteToWideChar(CP_ACP, 0, psz, -1, pwsz, cch);
	return n;
}

// SETUP.EXE: 0x40d625
int CUninstallDlg::WideToAnsi(LPSTR psz, LPCWSTR pwsz, int cb)
{
	int n;
	BOOL bUsed;
	n = WideCharToMultiByte(CP_ACP, 0, pwsz, -1, psz, cb, "-", &bUsed);
	return n;
}

// SETUP.EXE: 0x40d688
HRESULT CUninstallDlg::GuidFromString(LPCWSTR pwsz, GUID* pGuid)
{
	char szGuid[64];
	LPSTR p = szGuid;
	WideToAnsi(p, pwsz, sizeof(szGuid));
	if (*p != '{')
		return E_FAIL;
	p++;
	BYTE* pOut = (BYTE*)pGuid;
	int nBytes = 4;
	ReadHex(pOut, &p, nBytes, TRUE);
	pOut += nBytes;
	nBytes = 2;
	ReadHex(pOut, &p, nBytes, TRUE);
	pOut += nBytes;
	nBytes = 2;
	ReadHex(pOut, &p, nBytes, TRUE);
	pOut += nBytes;
	nBytes = 8;
	ReadHex(pOut, &p, nBytes, FALSE);
	pOut += nBytes;
	if (*p != '}')
	{
		memset(pGuid, 0, sizeof(GUID));
		return E_FAIL;
	}
	return S_OK;
}

// SETUP.EXE: 0x40d78f
void CUninstallDlg::ReadHex(BYTE* pOut, LPSTR* pp, int nBytes, BOOL bReverse)
{
	for (int i = 0; i < nBytes; i++)
	{
		if (**pp == '-')
			(*pp)++;
		if (bReverse == TRUE)
			*(pOut + nBytes - (i + 1)) = (HexDigit(*pp) << 4) + HexDigit(*pp + 1);
		else
			pOut[i] = (HexDigit(*pp) << 4) + HexDigit(*pp + 1);
		*pp += 2;
	}
}

// SETUP.EXE: 0x40d856
int CUninstallDlg::HexDigit(LPSTR p)
{
	char c = *p;
	if (c >= '0' && c <= '9')
		return c - '0';
	if (c >= 'a' && c <= 'f')
		return c - 'a' + 10;
	if (c >= 'A' && c <= 'F')
		return c - 'A' + 10;
	return 0;
}

BOOL CUninstallDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	CString str;
	m_pApp->GetString(25, str);
	CString strText = m_pApp->m_strProduct + " " + str;
	SetWindowText(strText);
	m_pApp->GetString(24, str);
	strText.Format(str, (LPCTSTR)m_pApp->m_strProduct);
	SetDlgItemText(1000, strText);
	m_Progress.SetPos(0);
	m_Button2.ShowWindow(SW_HIDE);
	m_pApp->SetDlgString(this, 1007, 9);
	if (AfxBeginThread((AFX_THREADPROC)ThreadProc, this, 0, 0, 0, NULL))
		OutputDebugString("CREATED THREAD");
	else
	{
		m_Button2.ShowWindow(SW_SHOW);
		m_pApp->SetDlgText(&m_Button2, 6);
	}
	return TRUE;
}

void CUninstallDlg::OnButton1005()
{
	m_Progress.SetPos(100);
	EndDialog(1);
}

void CUninstallDlg::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialog::OnShowWindow(bShow, nStatus);
}

UINT CUninstallDlg::ThreadProc(LPVOID pParam)
{
	CUninstallDlg* pDlg = (CUninstallDlg*)pParam;
	pDlg->Step1();
	pDlg->Step2();
	pDlg->Step3();
	pDlg->Step4();
	pDlg->Finish();
	AfxEndThread(1, TRUE);
	return TRUE;
}

void CUninstallDlg::Finish()
{
}

BOOL CUninstallDlg::SetStatus(BOOL bX)
{
	SetDlgItemText(1004, m_str168);
	return TRUE;
}

BOOL CUninstallDlg::OnCommand(WPARAM wParam, LPARAM lParam)
{
	int nID = LOWORD(wParam);
	if (nID > 0 && nID <= 2)
		return FALSE;
	return CDialog::OnCommand(wParam, lParam);
}
