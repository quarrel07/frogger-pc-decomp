// FrogNuke.cpp : clears Frogger's saved high scores, level progress and keyboard settings

#include "stdafx.h"
#include "FrogNuke.h"
#include "FrogNukeDlg.h"

BEGIN_MESSAGE_MAP(CFrogNukeApp, CWinApp)
	//{{AFX_MSG_MAP(CFrogNukeApp)
	//}}AFX_MSG
	ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()

CFrogNukeApp::CFrogNukeApp()
{
	m_bEraseLevelProgress = FALSE;
	m_bClearHighScores = FALSE;
	m_bEraseKeyboardSettings = FALSE;
}

CFrogNukeApp theApp;

BOOL CFrogNukeApp::InitInstance()
{
	Enable3dControlsStatic();

	CFrogNukeDlg dlg(this);
	m_pMainWnd = &dlg;
	int nResponse = dlg.DoModal();
	if (nResponse == IDOK)
	{
		CString key("SOFTWARE\\Hasbro Interactive\\Frogger\\Save");
		HKEY hKey;
		if (RegOpenKey(HKEY_LOCAL_MACHINE, key, &hKey) == ERROR_SUCCESS)
		{
			if (m_bEraseLevelProgress)
			{
				RegDeleteValue(hKey, "Selectable Levels");
				RegDeleteValue(hKey, "Number Of Golden Frogs");
			}
			if (m_bClearHighScores)
			{
				RegDeleteValue(hKey, "Level high scores");
				RegDeleteValue(hKey, "Game high scores");
			}
			if (m_bEraseKeyboardSettings)
			{
				RegDeleteValue(hKey, "keyboard 0");
				RegDeleteValue(hKey, "keyboard 1");
				RegDeleteValue(hKey, "keyboard 2");
				RegDeleteValue(hKey, "keyboard 3");
			}
			RegCloseKey(hKey);
		}
	}
	else if (nResponse == IDCANCEL)
	{
	}

	return FALSE;
}
