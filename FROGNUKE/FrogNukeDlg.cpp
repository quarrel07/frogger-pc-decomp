// FrogNukeDlg.cpp : the dialog with the three check boxes

#include "stdafx.h"
#include "FrogNuke.h"
#include "FrogNukeDlg.h"

CFrogNukeDlg::CFrogNukeDlg(CFrogNukeApp* pApp, CWnd* pParent /*=NULL*/)
	: CDialog(CFrogNukeDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CFrogNukeDlg)
	//}}AFX_DATA_INIT
	m_pApp = pApp;
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CFrogNukeDlg::DoDataExchange(CDataExchange* pDX)
{
	//{{AFX_DATA_MAP(CFrogNukeDlg)
	DDX_Control(pDX, IDC_ERASEKEYBOARDSETTINGS, m_EraseKeyboardSettings);
	DDX_Control(pDX, IDC_ERASELEVELPROGRESS, m_EraseLevelProgress);
	DDX_Control(pDX, IDC_CLEARHIGHSCORES, m_ClearHighScores);
	DDX_Control(pDX, IDOK, m_OK);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CFrogNukeDlg, CDialog)
	//{{AFX_MSG_MAP(CFrogNukeDlg)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_CLEARHIGHSCORES, OnClearhighscores)
	ON_BN_CLICKED(IDC_ERASELEVELPROGRESS, OnEraselevelprogress)
	ON_BN_CLICKED(IDC_ERASEKEYBOARDSETTINGS, OnErasekeyboardsettings)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

BOOL CFrogNukeDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	SetIcon(m_hIcon, TRUE);
	SetIcon(m_hIcon, FALSE);

	CBitmap bitmap;
	BITMAP bm;
	bitmap.Attach(::LoadBitmap(AfxGetResourceHandle(), MAKEINTRESOURCE(IDB_OK)));
	bitmap.GetObject(sizeof(BITMAP), &bm);
	m_OK.SetBitmap((HBITMAP)::LoadImage(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDB_OK), IMAGE_BITMAP,
		bm.bmWidth, bm.bmHeight, LR_LOADMAP3DCOLORS | LR_LOADTRANSPARENT | LR_CREATEDIBSECTION));

	switch (PRIMARYLANGID(GetUserDefaultLCID()))
	{
	case LANG_GERMAN:
		SetDlgItemText(IDC_CLEARHIGHSCORES, "Rekorde l\xf6schen");
		SetDlgItemText(IDC_ERASEKEYBOARDSETTINGS, "Tastaturbelegung l\xf6schen");
		SetDlgItemText(IDC_ERASELEVELPROGRESS, "Spielstand l\xf6schen");
		break;
	case LANG_SPANISH:
		SetDlgItemText(IDC_CLEARHIGHSCORES, "Borrar puntuaciones m\xe1ximas");
		SetDlgItemText(IDC_ERASEKEYBOARDSETTINGS, "Borrar configuraciones del teclado");
		SetDlgItemText(IDC_ERASELEVELPROGRESS, "Borrar el progreso de niveles");
		break;
	case LANG_FRENCH:
		SetDlgItemText(IDC_CLEARHIGHSCORES, "Effacer les meilleurs scores");
		SetDlgItemText(IDC_ERASEKEYBOARDSETTINGS, "Effacer les param\xe8tres du clavier");
		SetDlgItemText(IDC_ERASELEVELPROGRESS, "Effacer la progression dans les niveaux");
		break;
	case LANG_ITALIAN:
		SetDlgItemText(IDC_CLEARHIGHSCORES, "Elimina i punteggi migliori");
		SetDlgItemText(IDC_ERASEKEYBOARDSETTINGS, "Cancella le impostazioni della tastiera");
		SetDlgItemText(IDC_ERASELEVELPROGRESS, "Cancella l\x92" "avanzamento del livello");
		break;
	default:
		SetDlgItemText(IDC_CLEARHIGHSCORES, "Clear high scores");
		SetDlgItemText(IDC_ERASEKEYBOARDSETTINGS, "Erase keyboard settings");
		SetDlgItemText(IDC_ERASELEVELPROGRESS, "Erase level progress");
		break;
	}

	return TRUE;
}

void CFrogNukeDlg::OnPaint()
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

HCURSOR CFrogNukeDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

void CFrogNukeDlg::OnClearhighscores()
{
	m_pApp->m_bClearHighScores = m_ClearHighScores.GetState() & 0x0003;
}

void CFrogNukeDlg::OnEraselevelprogress()
{
	m_pApp->m_bEraseLevelProgress = m_EraseLevelProgress.GetState() & 0x0003;
}

void CFrogNukeDlg::OnErasekeyboardsettings()
{
	m_pApp->m_bEraseKeyboardSettings = m_EraseKeyboardSettings.GetState() & 0x0003;
}
