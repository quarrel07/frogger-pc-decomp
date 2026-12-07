// VidApp.h : the application class (vtable 0x4266f0, code at 0x405090-0x4053d0); the base class is shared with SCEEUNIN
#pragma once

#include "SetupApp.h"

class CVidApp : public CSetupApp
{
public:
	CVidApp();

	virtual BOOL InitInstance();                    // 0x4051f0
	HICON LoadDriverIcon(const CString* pstrFile, int nIndex, int nSize);   // 0x404140

	char m_pad324[0x338 - 0x324];
	CString m_str338;               // 0x338
	CString m_str33c;               // 0x33c

	DECLARE_MESSAGE_MAP()
};
