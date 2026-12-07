// PageA.cpp : the first small dialog (code at 0x4027b0-0x402c20)

#include "stdafx.h"
#include <afxtempl.h>
#include "PageDlg.h"

// STAND-IN (unknown class): the exe has an empty message map (base CDialog) just before CPageA's, at 0x426238, that
// nothing refers to: a dialog class the program never uses (its functions are dropped by the linker, the map data
// stays). Its name and members are not known. It is a page (a CBaseDlg) with a constructor before CPageA's: that
// constructor's vtable makes the compiler emit CBaseDlg's inline virtuals before CPageA's constructor, where the exe
// has them (0x402790, 0x4027a0).
class CUnusedDlg : public CBaseDlg
{
public:
	CUnusedDlg(CMainDlg* pMain, CWnd* pParent);
protected:
	DECLARE_MESSAGE_MAP()
};

BEGIN_MESSAGE_MAP(CUnusedDlg, CDialog)
END_MESSAGE_MAP()

CUnusedDlg::CUnusedDlg(CMainDlg* pMain, CWnd* pParent)
	: CBaseDlg(0, pMain, pParent)
{
}

CPageA::CPageA(CMainDlg* pMain, CWnd* pParent)
	: CBaseDlg(162, pMain, pParent)
{
	Create(162, pParent);
	m_nKind = 1;
	CString* pStr = pMain->m_pApp->GetStringPtr(0x23);
	m_strTitle = *pStr;
	delete pStr;
	m_pszTitle = m_strTitle;
}

void CPageA::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, 1014, m_combo);
	DDX_Control(pDX, 1011, m_btn1);
	DDX_Control(pDX, 1009, m_btn2);
}

BEGIN_MESSAGE_MAP(CPageA, CDialog)
	ON_BN_CLICKED(1009, OnId1009Clicked)
	ON_BN_CLICKED(1011, OnId1011Clicked)
	ON_CBN_SELCHANGE(1014, OnId1014SelChange)
	ON_CBN_SETFOCUS(1014, OnId1014Change)
END_MESSAGE_MAP()

void CPageA::OnId1009Clicked()
{
	m_pMain->m_pic.SetTextAndCursor(0x48, 0x96);
	if (::SendMessage(m_btn2.m_hWnd, BM_GETCHECK, 0, 0))
		m_pMain->m_pSettings->m_dwFlags |= 0x4000;
	else
		m_pMain->m_pSettings->m_dwFlags &= ~0x4000;
}

void CPageA::OnId1011Clicked()
{
	m_pMain->m_pic.SetTextAndCursor(0x4a, 0x96);
	if (::SendMessage(m_btn1.m_hWnd, BM_GETCHECK, 0, 0))
		m_pMain->m_pSettings->m_dwFlags |= 0x10000;
	else
		m_pMain->m_pSettings->m_dwFlags &= ~0x10000;
}

void CPageA::OnId1014SelChange()
{
	m_pMain->OnComboSelChange();
}

void CPageA::OnId1014Change()
{
	m_pMain->m_pic.SetTextAndCursor(0x47, 0x96);
}

BOOL CPageA::OnInitDialog()
{
	m_pMain->m_pApp->SetDlgString(this, 0x42d, 0x43);
	m_pMain->m_pApp->SetDlgString(this, 0x3f1, 0x32);
	m_pMain->m_pApp->SetDlgString(this, 0x3f3, 0x33);
	CDialog::OnInitDialog();
	m_tip.Create(this, 0);
	m_tip.Activate(TRUE);
	CString str;
	m_pMain->m_pApp->GetString(0x3f, str);
	m_tip.AddTool(GetDlgItem(0x3f1), str);
	m_pMain->m_pApp->GetString(0x41, str);
	m_tip.AddTool(GetDlgItem(0x3f3), str);
	m_pMain->m_pApp->GetString(0x43, str);
	m_tip.AddTool(GetDlgItem(0x3f6), str);
	return TRUE;
}

BOOL CPageA::PreTranslateMessage(MSG* pMsg)
{
	m_tip.RelayEvent(pMsg);
	return CDialog::PreTranslateMessage(pMsg);
}

BOOL CPageA::OnCommand(WPARAM wParam, LPARAM lParam)
{
	int nID = LOWORD(wParam);
	if (nID > 0 && nID <= IDCANCEL)
		return FALSE;
	return CDialog::OnCommand(wParam, lParam);
}

// STAND-IN (fold order 10): not recovered code, never called, dropped by LINK. It only has the size (256 bytes, 11 relocations, EH funclet of 26 bytes)
// and the place of an unknown dropped function, which decide the copy LINK keeps of identical functions.
int FoldOrderStandIn10(LPCTSTR p, int a, int b) { CString s0(p), s1(p); return FoldOrderStandIn10(p, a + 0, b) + FoldOrderStandIn10(p, a + 1, b) + FoldOrderStandIn10(p, a + 2, b) + (a ^ 0x1a) * 0x183 + (a ^ 0x1d) * 0x18a + (a ^ 0x20) * 0x191 + (a ^ 0x23) * 0x198 + (a ^ 0x26) * 0x19f; }
