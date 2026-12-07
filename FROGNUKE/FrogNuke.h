// FrogNuke.h : the application class
#include "resource.h"

class CFrogNukeApp : public CWinApp
{
public:
	CFrogNukeApp();

	BOOL m_bClearHighScores;        // 0xc0
	BOOL m_bEraseLevelProgress;     // 0xc4
	BOOL m_bEraseKeyboardSettings;  // 0xc8

	//{{AFX_VIRTUAL(CFrogNukeApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

	//{{AFX_MSG(CFrogNukeApp)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
