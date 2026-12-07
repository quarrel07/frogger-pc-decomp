// VidApp.cpp : the application class

#include "stdafx.h"
#include "VidApp.h"
#include "DriverDlg.h"
#include "MainDlg.h"

BEGIN_MESSAGE_MAP(CVidApp, CSetupApp)
	ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()

CVidApp::CVidApp()
{
}

CVidApp theApp;

BOOL CVidApp::InitInstance()
{
	HANDLE hSem = CreateSemaphore(NULL, 1, 1, "SCEE_Cambridge_PC_Application");
	if (hSem && GetLastError() != ERROR_ALREADY_EXISTS)
	{
		Enable3dControlsStatic();
		InitCommonControls();
		if (!ReadScript("setup.ini", TRUE))
		{
			CDriverDlg dlg(NULL);
			if (dlg.DoModal() == IDCANCEL)
			{
				CloseHandle(hSem);
				return FALSE;
			}
		}
		else
		{
			SetItem("Glide", "Version", m_str338);
			SetItem("Glide", "Text", m_str33c);
		}
		CMainDlg dlg(NULL);
		m_pMainWnd = &dlg;
		if (dlg.DoModal() == -1)
			ExitWindowsEx(EWX_REBOOT, 0);
		CloseHandle(hSem);
	}
	return FALSE;
}
