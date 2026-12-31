// PageDlg.cpp : the second small dialog (CPageB)

#include "stdafx.h"
#include <afxtempl.h>
#include "PageDlg.h"

CPageB::CPageB(CMainDlg* pMain, CWnd* pParent)
	: CBaseDlg(163, pMain, pParent)
{
	m_nKind = 1;
	CString* pStr = pMain->m_pApp->GetStringPtr(0x24);
	m_strTitle = *pStr;
	delete pStr;
	m_pszTitle = m_strTitle;
	for (int i = 0; i < 4; i++)
	{
		m_pstrA[i] = NULL;
		m_pstrB[i] = NULL;
	}
	Create(163, pParent);
}

CPageB::~CPageB()
{
	for (int i = 0; i < 4; i++)
	{
		if (m_pstrA[i])
			delete m_pstrA[i];
		if (m_pstrB[i])
			delete m_pstrB[i];
	}
}

void CPageB::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, 0x422, m_btn0);
	DDX_Control(pDX, 0x424, m_btn1);
	DDX_Control(pDX, 0x423, m_btn2);
	DDX_Control(pDX, 0x426, m_btn3);
}

BEGIN_MESSAGE_MAP(CPageB, CDialog)
	ON_BN_CLICKED(0x422, OnUser0Clicked)
	ON_BN_CLICKED(0x424, OnUser1Clicked)
	ON_BN_CLICKED(0x423, OnUser2Clicked)
	ON_BN_CLICKED(0x426, OnUser3Clicked)
END_MESSAGE_MAP()

BOOL CPageB::OnInitDialog()
{
	CDialog::OnInitDialog();
	ReadValues();
	return TRUE;
}

int CPageB::ReadValues()
{
	CString strKey(m_pMain->m_pApp->m_strRegistry.GetBuffer(0));
	strKey += "\\Custom";
	HKEY hKey;
	DWORD cValues;
	if (RegCreateKeyEx(HKEY_LOCAL_MACHINE, strKey, 0, NULL, 0, KEY_READ, NULL, &hKey, &cValues))
		return 0;
	DWORD cbMaxName, cbMaxData;
	RegQueryInfoKey(hKey, NULL, NULL, NULL, NULL, NULL, NULL, &cValues, &cbMaxName, &cbMaxData, NULL, NULL);
	if (cValues > 4)
		cValues = 4;
	int nCount = cValues;
	CString strName, strData;
	DWORD cbName, cbData;
	while (cValues)
	{
		cbName = cbMaxName + 1;
		cbData = cbMaxData + 1;
		strName.GetBufferSetLength(cbName);
		strData.GetBufferSetLength(cbMaxData + 1);
		LPSTR pName = strName.GetBuffer(0);
		LPSTR pData = strData.GetBuffer(0);
		RegEnumValue(hKey, cValues - 1, pName, &cbName, NULL, NULL, (LPBYTE)pData, &cbData);
		strName.ReleaseBuffer();
		strData.ReleaseBuffer();
		AddEntry(nCount - cValues, strName, strData);
		cValues--;
	}
	RegCloseKey(hKey);
	m_nCount = nCount;
	return nCount;
}

int CPageB::AddEntry(int n, CString& strName, CString& strData)
{
	CWnd* apBtn[4] = { &m_btn0, &m_btn1, &m_btn2, &m_btn3 };
	apBtn[n]->SetWindowText(strName);
	apBtn[n]->ShowWindow(SW_SHOW);
	CString strRest;
	int nPos = strData.Find('@');
	m_pstrA[n] = new CString(strData.Left(nPos));
	strRest = strData.Mid(nPos + 1);
	nPos = strRest.Find('@');
	m_adwFlags[n] = atoi(strRest.Left(nPos));
	CString strHelp = strRest.Mid(nPos + 1);
	m_pstrB[n] = new CString(strHelp);
	return 0;
}

BOOL CPageB::UpdateControls()
{
	CButton* apBtn[4] = { &m_btn0, &m_btn1, &m_btn2, &m_btn3 };
	CMainDlg* pMain = m_pMain;
	BOOL bEnable = pMain->m_nMode == 3;
	DWORD dwMask = 1 << pMain->m_nMode;
	for (int i = 0; i < 4; i++)
	{
		apBtn[i]->EnableWindow(bEnable);
		::SendMessage(apBtn[i]->m_hWnd, BM_SETCHECK, (dwMask & m_adwFlags[i]) != 0, 0);
	}
	return TRUE;
}

// an empty text in the uninitialized data (0x43a4f0), appended to the first option's help
static char s_szNote[4];

void CPageB::OnUser0Clicked()
{
	CString str = *m_pstrB[0] + s_szNote;
	m_pMain->m_pic.SetTextAndCursor(str, 0x96);
	if (::SendMessage(m_btn0.m_hWnd, BM_GETCHECK, 0, 0))
		m_adwFlags[0] |= 8;
	else
		m_adwFlags[0] &= ~8;
}

void CPageB::OnUser1Clicked()
{
	m_pMain->m_pic.SetTextAndCursor(*m_pstrB[1], 0x96);
	if (::SendMessage(m_btn1.m_hWnd, BM_GETCHECK, 0, 0))
		m_adwFlags[1] |= 8;
	else
		m_adwFlags[1] &= ~8;
}

// STAND-IN (fold order 7): not recovered code, never called, dropped by LINK. It only has the size (304 bytes, 12 relocations, EH funclet of 34 bytes)
// and the place of an unknown dropped function, which decide the copy LINK keeps of identical functions.
int FoldOrderStandIn7(LPCTSTR p, int a, int b) { CString s0(p), s1(p), s2(p); return FoldOrderStandIn7(p, a + 0, b) + FoldOrderStandIn7(p, a + 1, b) + (a ^ 0x1a) * 0x183 + (a ^ 0x1d) * 0x18a + (a ^ 0x20) * 0x191 + (a ^ 0x23) * 0x198 + (a ^ 0x26) * 0x19f + (a ^ 0x29) * 0x1a6; }

void CPageB::OnUser2Clicked()
{
	m_pMain->m_pic.SetTextAndCursor(*m_pstrB[2], 0x96);
	if (::SendMessage(m_btn2.m_hWnd, BM_GETCHECK, 0, 0))
		m_adwFlags[2] |= 8;
	else
		m_adwFlags[2] &= ~8;
}

void CPageB::OnUser3Clicked()
{
	m_pMain->m_pic.SetTextAndCursor(*m_pstrB[3], 0x96);
	if (::SendMessage(m_btn3.m_hWnd, BM_GETCHECK, 0, 0))
		m_adwFlags[3] |= 8;
	else
		m_adwFlags[3] &= ~8;
}

void CPageB::LoadSettings()
{
	for (int i = 0; i < m_nCount; i++)
	{
		DWORD dw;
		DWORD cb = 4;
		if (RegQueryValueEx(m_pMain->m_hKey, m_pstrA[i]->GetBuffer(0), NULL, NULL, (LPBYTE)&dw, &cb) == ERROR_SUCCESS)
			m_adwFlags[i] |= dw << 3;
	}
}

void CPageB::SaveSettings()
{
	CButton* apBtn[4] = { &m_btn0, &m_btn1, &m_btn2, &m_btn3 };
	for (int i = 0; i < m_nCount; i++)
	{
		DWORD dw = ::SendMessage(apBtn[i]->m_hWnd, BM_GETCHECK, 0, 0);
		RegSetValueEx(m_pMain->m_hKey, m_pstrA[i]->GetBuffer(0), 0, REG_DWORD, (LPBYTE)&dw, 4);
	}
}

BOOL CPageB::OnCommand(WPARAM wParam, LPARAM lParam)
{
	int nID = LOWORD(wParam);
	if (nID > 0 && nID <= IDCANCEL)
		return FALSE;
	return CDialog::OnCommand(wParam, lParam);
}
