// SceeUnin.h : the application class
#include "resource.h"
#include "SetupApp.h"

class CSceeUninApp : public CSetupApp
{
public:
	CSceeUninApp();

	//{{AFX_VIRTUAL(CSceeUninApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

	//{{AFX_MSG(CSceeUninApp)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

	// 0x324: the exe's theApp is 0x338 bytes (its .bss puts the next object 20 bytes later); no code here reads these
	int m_anUnknown324[5];
};
