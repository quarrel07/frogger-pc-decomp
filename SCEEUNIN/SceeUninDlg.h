// SceeUninDlg.h : the first dialog

class CSceeUninDlg : public CDialog
{
public:
	CSceeUninDlg(CWnd* pParent = NULL);

	CSceeUninApp* m_pApp;           // 0x5c
	//{{AFX_DATA(CSceeUninDlg)
	enum { IDD = IDD_SCEEUNIN_DIALOG };
	//}}AFX_DATA

	//{{AFX_VIRTUAL(CSceeUninDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	//}}AFX_VIRTUAL

protected:
	HICON m_hIcon;                  // 0x60

	//{{AFX_MSG(CSceeUninDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
