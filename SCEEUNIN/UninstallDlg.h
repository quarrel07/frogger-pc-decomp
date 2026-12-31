// UninstallDlg.h : the dialog that removes the files, shortcuts and registry entries, and the dialog that asks a question

class CUninstallDlg : public CDialog
{
public:
	// not called in this program, from SETUP.EXE (UninstallDlg.cpp)
	int WideToAnsi(LPSTR psz, LPCWSTR pwsz, int cb);
	int AnsiToWide(LPWSTR pwsz, LPCSTR psz, int cch);
	HRESULT GuidFromString(LPCWSTR pwsz, GUID* pGuid);
	void ReadHex(BYTE* pOut, LPSTR* pp, int nBytes, BOOL bReverse);
	int HexDigit(LPSTR p);
	CUninstallDlg(CWnd* pParent = NULL);
	CUninstallDlg(CSceeUninApp* pApp, CWnd* pParent = NULL);

	int m_n5c;                      // 0x5c
	CString m_str60;                // 0x60
	CString m_str64;                // 0x64
	int m_n68;
	int m_n6c;
	int m_n70;
	CString m_str74;                // 0x74
	//{{AFX_DATA(CUninstallDlg)
	enum { IDD = IDD_UNINSTALL };
	CProgressCtrl m_Progress;       // 0x78
	CButton m_Button1;              // 0xb4
	CStatic m_Static;               // 0xf0
	CButton m_Button2;              // 0x12c
	//}}AFX_DATA
	CString m_str168;               // 0x168
	CSceeUninApp* m_pApp;           // 0x16c

	void DeleteRegKey(HKEY hRoot, CString strKey, int nValues);   // 0x403eb1
	int RegCount(CString strName, CString* pstrData);          // 0x40336c
	BOOL RemoveFiles(CString strSection, CString strBase);     // 0x403066
	BOOL Step1();                   // 0x403f6b
	BOOL Step2();                   // 0x40358e
	BOOL Step3();                   // 0x4039b7
	BOOL Step4();                   // 0x402c95
	void Finish();                  // 0x404157
	BOOL SetStatus(BOOL bX);        // 0x404158
	static UINT ThreadProc(LPVOID pParam);

	//{{AFX_VIRTUAL(CUninstallDlg)
protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

protected:
	//{{AFX_MSG(CUninstallDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnButton1005();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

class CMessageDlg : public CDialog
{
public:
	CMessageDlg(CSceeUninApp* pApp, CString strText, CWnd* pParent = NULL);

	CSceeUninApp* m_pApp;           // 0x5c
	CString m_strText;              // 0x60
	//{{AFX_DATA(CMessageDlg)
	enum { IDD = IDD_MESSAGE };
	CStatic m_Text;                 // 0x64
	CButton m_Button1;              // 0xa0
	CButton m_Button2;              // 0xdc
	CButton m_Button3;              // 0x118
	CStatic m_Icon;                 // 0x154
	//}}AFX_DATA

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();
	afx_msg void OnId1012Clicked();
	afx_msg void OnId1010Clicked();
	afx_msg void OnId1011Clicked();
	DECLARE_MESSAGE_MAP()
};
