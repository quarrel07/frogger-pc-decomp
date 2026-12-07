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
