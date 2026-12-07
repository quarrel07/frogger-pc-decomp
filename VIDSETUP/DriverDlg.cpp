// DriverDlg.cpp : the driver list dialog

#include "stdafx.h"
#include "resource.h"
#include "DriverDlg.h"

CDriverInfo::CDriverInfo(const CString& strFull, const CString& strName)
{
	m_strFull = "";
	m_strRest = "";
	m_strName = "";
	m_pNext = NULL;
	int n = strName.Find(';');
	if (n != -1)
	{
		m_strFull = strFull;
		m_strName = strName.Left(n);
		m_strRest = strName.Mid(n + 1);
	}
}

CDriverInfo::~CDriverInfo()
{
}

// STAND-IN (fold order 7): not recovered code, never called, dropped by LINK. It only has the size (176 bytes, 11 relocations, EH funclet of 34 bytes)
// and the place of an unknown dropped function, which decide the copy LINK keeps of identical functions.
int FoldOrderStandIn7(LPCTSTR p, int a, int b) { CString s0(p), s1(p), s2(p); return FoldOrderStandIn7(p, a + 0, b); }

CDriverDlg::CDriverDlg(CWnd* pParent)
	: CDialog(IDD, pParent)
{
	m_pFirst = NULL;
	m_pLast = NULL;
	m_pApp = (CVidApp*)AfxGetApp();
	m_il.Create(32, 32, ILC_MASK, 0, 1);
	ImageList_SetBkColor(m_il.m_hImageList, CLR_NONE);
	m_nDrivers = ReadDrivers();
}

CDriverDlg::~CDriverDlg()
{
	CDriverInfo* p = m_pFirst;
	while (p)
	{
		CDriverInfo* pDel = p;
		p = p->m_pNext;
		delete pDel;
	}
}

// STAND-IN (fold order 6): not recovered code, never called, dropped by LINK. It only has the size (112 bytes, 7 relocations, EH funclet of 18 bytes)
// and the place of an unknown dropped function, which decide the copy LINK keeps of identical functions.
int FoldOrderStandIn6(LPCTSTR p, int a, int b) { CString s0(p); return FoldOrderStandIn6(p, a + 0, b); }

void CDriverDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, 0x418, m_list);
}

// STAND-IN (fold order 9): not recovered code, never called, dropped by LINK. It only has the size (64 bytes, 2 relocations)
// and the place of an unknown dropped function, which decide the copy LINK keeps of identical functions.
int FoldOrderStandIn9(int a, int b, int c, int d) { return FoldOrderStandIn9(b, c, d, a + 0) + FoldOrderStandIn9(b, c, d, a + 1); }

BEGIN_MESSAGE_MAP(CDriverDlg, CDialog)
	ON_BN_CLICKED(IDOK, OnOKClicked)
	ON_NOTIFY(LVN_ITEMCHANGED, 0x418, OnList2Notify)
END_MESSAGE_MAP()

BOOL CDriverDlg::OnInitDialog()
{
	switch (m_nDrivers)
	{
	case 0:
		EndDialog(2);
		return FALSE;
	case 1:
		m_pApp->m_strProduct = (LPCTSTR)m_pFirst->m_strFull;
		m_pApp->m_strRegistry = (LPCTSTR)m_pFirst->m_strRest;
		m_pApp->m_str200 = (LPCTSTR)m_pFirst->m_strName;
		EndDialog(1);
		return FALSE;
	}
	CDialog::OnInitDialog();
	m_btnOK.EnableWindow(FALSE);
	FillList();
	AfxGetApp();
	SendMessage(WM_SETICON, 0, (LPARAM)::LoadIcon(AfxGetResourceHandle(), (LPCSTR)0x90));
	CString* pStr = m_pApp->GetStringPtr(0);
	SetDlgItemText(1, *pStr);
	delete pStr;
	pStr = m_pApp->GetStringPtr(1);
	SetDlgItemText(2, *pStr);
	delete pStr;
	pStr = m_pApp->GetStringPtr(0x2f);
	SetWindowText(*pStr);
	delete pStr;
	return TRUE;
}

int CDriverDlg::ReadDrivers()
{
	DWORD cValues;
	if (RegCreateKeyEx(HKEY_LOCAL_MACHINE, "SOFTWARE\\SCEE\\Cambridge\\GAMES", 0, NULL, 0, KEY_READ, NULL, &m_hKey, &cValues))
		return 0;
	DWORD cbMaxData, cbMaxName;
	RegQueryInfoKey(m_hKey, NULL, NULL, NULL, NULL, NULL, NULL, &cValues, &cbMaxName, &cbMaxData, NULL, NULL);
	int nCount = cValues;
	CString strName, strData;
	DWORD cbData, cbName;
	while (cValues)
	{
		cbName = cbMaxName + 1;
		cbData = cbMaxData + 1;
		strName.GetBufferSetLength(cbName);
		strData.GetBufferSetLength(cbMaxData + 1);
		char* pszName = strName.GetBuffer(0);
		char* pszData = strData.GetBuffer(0);
		RegEnumValue(m_hKey, cValues - 1, pszName, &cbName, NULL, NULL, (LPBYTE)pszData, &cbData);
		strName.ReleaseBuffer();
		strData.ReleaseBuffer();
		if (m_pLast)
		{
			m_pLast->m_pNext = new CDriverInfo(strName, strData);
			m_pLast = m_pLast->m_pNext;
		}
		else
		{
			m_pLast = m_pFirst = new CDriverInfo(strName, strData);
		}
		cValues--;
	}
	RegCloseKey(m_hKey);
	m_hKey = NULL;
	return nCount;
}

void CDriverDlg::AddIcon(CDriverInfo* pInfo)
{
	pInfo->m_hIcon = GetDriverIcon(pInfo);
	pInfo->m_nImage = ImageList_ReplaceIcon(m_il.m_hImageList, -1, pInfo->m_hIcon);
}

// STAND-IN (fold order 14): not recovered code, never called, dropped by LINK. It only has the size (112 bytes, 7 relocations, EH funclet of 18 bytes)
// and the place of an unknown dropped function, which decide the copy LINK keeps of identical functions.
int FoldOrderStandIn14(LPCTSTR p, int a, int b) { CString s0(p); return FoldOrderStandIn14(p, a + 0, b); }

void CDriverDlg::FillList()
{
	for (CDriverInfo* p = m_pFirst; p; p = p->m_pNext)
		AddIcon(p);
	m_list.SetImageList(&m_il, LVSIL_NORMAL);
	int i = 0;
	for (CDriverInfo* q = m_pFirst; q; q = q->m_pNext)
	{
		m_list.InsertItem(LVIF_TEXT | LVIF_IMAGE | LVIF_PARAM, i, q->m_strFull, 0, 0, q->m_nImage, (LPARAM)q);
		i++;
	}
}

HICON CDriverDlg::GetDriverIcon(CDriverInfo* pInfo)
{
	return m_pApp->LoadDriverIcon(&pInfo->m_strName, 0, 0);
}

void CDriverDlg::OnOKClicked()
{
	int n = m_list.GetNextItem(-1, LVNI_SELECTED);
	CDriverInfo* p = (CDriverInfo*)m_list.GetItemData(n);
	m_pApp->m_strProduct = (LPCTSTR)p->m_strFull;
	m_pApp->m_strRegistry = (LPCTSTR)p->m_strRest;
	m_pApp->m_str200 = (LPCTSTR)p->m_strName;
	CDialog::OnOK();
}

void CDriverDlg::OnList2Notify(NMHDR* pNMHDR, LRESULT* pResult)
{
	NM_LISTVIEW* pNM = (NM_LISTVIEW*)pNMHDR;
	if (pNM->uNewState)
	{
		m_btnOK.EnableWindow(TRUE);
		SetDlgItemText(0x41c, ((CDriverInfo*)pNM->lParam)->m_strFull);
	}
	else
	{
		m_btnOK.EnableWindow(FALSE);
		SetDlgItemText(0x41c, NULL);
	}
	*pResult = 0;
}
