// MessageDlg.cpp : the question dialog

#include "stdafx.h"
#include "SceeUnin.h"
#include "UninstallDlg.h"

CMessageDlg::CMessageDlg(CSceeUninApp* pApp, CString strText, CWnd* pParent /*=NULL*/)
	: CDialog(CMessageDlg::IDD, pParent)
{
	m_pApp = pApp;
	m_strText = strText;
}

void CMessageDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1014, m_Text);
	DDX_Control(pDX, 1011, m_Button1);
	DDX_Control(pDX, 1010, m_Button2);
	DDX_Control(pDX, 1012, m_Button3);
	DDX_Control(pDX, 1013, m_Icon);
}

BEGIN_MESSAGE_MAP(CMessageDlg, CDialog)
	ON_BN_CLICKED(1012, OnId1012Clicked)
	ON_BN_CLICKED(1010, OnId1010Clicked)
	ON_BN_CLICKED(1011, OnId1011Clicked)
END_MESSAGE_MAP()

void CMessageDlg::OnId1012Clicked()
{
	EndDialog(0);
}

void CMessageDlg::OnId1010Clicked()
{
	EndDialog(1);
}

void CMessageDlg::OnId1011Clicked()
{
	EndDialog(2);
}

BOOL CMessageDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	CString str;
	m_pApp->GetString(34, str);
	CString strText;
	m_strText.MakeLower();
	strText.Format(str, (LPCTSTR)m_strText);
	m_Text.SetWindowText(strText);
	CString* p = m_pApp->GetStringPtr(91);
	SetWindowText(*p);
	delete p;
	p = m_pApp->GetStringPtr(3);
	m_Button3.SetWindowText(*p);
	delete p;
	p = m_pApp->GetStringPtr(2);
	m_Button2.SetWindowText(*p);
	delete p;
	p = m_pApp->GetStringPtr(4);
	m_Button1.SetWindowText(*p);
	delete p;
	m_Icon.SetIcon(LoadIcon(NULL, IDI_EXCLAMATION));
	SetWindowPos(&wndTopMost, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
	return TRUE;
}

// STAND-IN (fold order 9): not recovered code, never called, dropped by LINK. It only has the size (4 bytes, 0 relocations)
// and the place of an unknown dropped function, which decide the copy LINK keeps of identical functions.
int __fastcall FoldOrderStandIn9(int a) { return a + 0x49; }

// Stand-in: never called, so LINK drops it. The exe's import names show the original referred to WideCharToMultiByte and
// then MultiByteToWideChar after UninstallDlg.cpp's references and before MFC's; which file and what code is not known.
// SETUP.EXE, the game's installer, has two small functions with one call each (0x40d625, 0x40d65b), but in that order they give
// the two imports the wrong way around, so they aren't the answer as they stand.
int ConvertStandIn(LPCWSTR pwsz, LPSTR psz, int cb, LPWSTR pwszOut)
{
	int n = WideCharToMultiByte(CP_ACP, 0, pwsz, -1, psz, cb, NULL, NULL);
	return n + MultiByteToWideChar(CP_ACP, 0, psz, -1, pwszOut, cb);
}
