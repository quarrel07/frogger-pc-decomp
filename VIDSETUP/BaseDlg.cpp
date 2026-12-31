// BaseDlg.cpp : the base class of the small dialogs (code at 0x404590-0x4046c0). A file of its own: its vtable
// (0x426468) comes before CPageB's message map, and a file's message maps come before the vtables it emits.

#include "stdafx.h"
#include <afxtempl.h>
#include "PageDlg.h"

CBaseDlg::CBaseDlg(UINT nID, CMainDlg* pMain, CWnd* pParent)
	: CDialog(nID, pParent)
{
	memset(&m_nKind, 0, 7 * sizeof(int));
	m_pMain = pMain;
}

// STAND-IN (fold order 6): not recovered code, never called, dropped by LINK. It only has the size (128 bytes, 8 relocations, EH funclet of 18 bytes)
// and the place of an unknown dropped function, which decide the copy LINK keeps of identical functions.
int FoldOrderStandIn6(LPCTSTR p, int a, int b) { CString s0(p); return FoldOrderStandIn6(p, a + 0, b) + FoldOrderStandIn6(p, a + 1, b); }

CBaseDlg::~CBaseDlg()
{
}

BOOL CBaseDlg::PreTranslateMessage(MSG* pMsg)
{
	return CDialog::PreTranslateMessage(pMsg);
}

BOOL CBaseDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	return TRUE;
}
