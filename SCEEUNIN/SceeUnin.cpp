// SceeUnin.cpp : uninstalls the game: reads the uninstall script and runs the two dialogs

#include "stdafx.h"
#include "SceeUnin.h"
#include "SceeUninDlg.h"
#include "UninstallDlg.h"

BEGIN_MESSAGE_MAP(CSceeUninApp, CWinApp)
	//{{AFX_MSG_MAP(CSceeUninApp)
	//}}AFX_MSG
	ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()

CSceeUninApp::CSceeUninApp()
{
}

CSceeUninApp theApp;

// STAND-IN (fold order 1): not recovered code, never called, dropped by LINK. It only has the size (11 bytes, 0 relocations)
// and the place of an unknown dropped function, which decide the copy LINK keeps of identical functions.
int FoldOrderStandIn1(int a) { return a * 0x31 + 0x32; }

BOOL CSceeUninApp::InitInstance()
{
	HANDLE hSemaphore = CreateSemaphore(NULL, 1, 1, "SCEEUNIN");
	if (hSemaphore == NULL || GetLastError() == ERROR_ALREADY_EXISTS)
		return FALSE;

	Enable3dControlsStatic();

	CCommandLineInfo cmdInfo;
	ParseCommandLine(cmdInfo);

	if (!cmdInfo.m_strFileName.IsEmpty() && ReadScript(cmdInfo.m_strFileName))
	{
		CSceeUninDlg dlg;
		dlg.m_pApp = this;
		if (dlg.DoModal() == IDOK)
		{
			CUninstallDlg uninstall(this);
			uninstall.DoModal();
		}
	}

	CloseHandle(hSemaphore);
	return FALSE;
}
