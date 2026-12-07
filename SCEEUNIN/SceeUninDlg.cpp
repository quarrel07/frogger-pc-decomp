// SceeUninDlg.cpp : the first dialog (asks whether to uninstall)

#include "stdafx.h"
#include "SceeUnin.h"
#include "SceeUninDlg.h"

CSceeUninDlg::CSceeUninDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSceeUninDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSceeUninDlg)
	//}}AFX_DATA_INIT
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CSetupApp::Log(LONG nError)
{
}

void CSceeUninDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSceeUninDlg)
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CSceeUninDlg, CDialog)
	//{{AFX_MSG_MAP(CSceeUninDlg)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

BOOL CSceeUninDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	SetIcon(m_hIcon, TRUE);
	SetIcon(m_hIcon, FALSE);

	CString str;
	m_pApp->GetString(25, str);
	CString text = m_pApp->m_strProduct + " " + str;
	SetWindowText(text);
	m_pApp->GetString(24, str);
	text.Format(str, (LPCTSTR)m_pApp->m_strProduct);
	SetDlgItemText(1000, text);
	m_pApp->SetDlgString(this, IDOK, 0);
	m_pApp->SetDlgString(this, IDCANCEL, 1);

	return TRUE;
}

void CSceeUninDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this);

		SendMessage(WM_ICONERASEBKGND, (WPARAM) dc.GetSafeHdc(), 0);

		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
}

HCURSOR CSceeUninDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}
