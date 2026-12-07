// FrogNukeDlg.h : the dialog

class CFrogNukeDlg : public CDialog
{
public:
	CFrogNukeDlg(CFrogNukeApp* pApp, CWnd* pParent = NULL);

	CFrogNukeApp* m_pApp;           // 0x5c
	//{{AFX_DATA(CFrogNukeDlg)
	enum { IDD = IDD_FROGNUKE_DIALOG };
	CButton m_EraseKeyboardSettings;    // 0x60
	CButton m_EraseLevelProgress;       // 0x9c
	CButton m_ClearHighScores;          // 0xd8
	CButton m_OK;                       // 0x114
	//}}AFX_DATA

	//{{AFX_VIRTUAL(CFrogNukeDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	//}}AFX_VIRTUAL

protected:
	HICON m_hIcon;                  // 0x150

	//{{AFX_MSG(CFrogNukeDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnClearhighscores();
	afx_msg void OnEraselevelprogress();
	afx_msg void OnErasekeyboardsettings();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
