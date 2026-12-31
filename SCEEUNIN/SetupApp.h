// SetupApp.h : the application base class that reads the uninstall script (code at 0x40145a-0x402a44)

extern const char* const g_aszTableA[];
extern const char* const g_aszTableB[];
extern const char* const g_aszTableC[];
extern const char* const g_aszTableD[];
extern const char* const g_aszTableE[];
extern const char* const g_aszTableF[];

WORD GetLanguage();

// the strings of the six languages; m_ppCurrent points at the one for the user's language
class CStrTable
{
public:
	CStrTable();
	CString* GetStr(int n);
	void SetLanguage(WORD w);

	WORD m_wLang;                   // 0x0
	const char* const* m_apTable[6];    // 0x4
	const char* const* const* m_ppCurrent;  // 0x1c
};

// a log file in the temporary folder
class CTempFile
{
public:
	CTempFile();
	~CTempFile();
	void Open(const CString& strName);
	void Write(CString& str, BOOL bMsg);    // not called in this program

	CFile* m_pFile;                 // 0x0
	int m_n4;                       // 0x4
	char m_szBuf[0x104];            // 0x8
	CString m_str10c;               // 0x10c
	CString m_str110;               // 0x110
	int m_n114;                     // 0x114
};

class CSetupApp : public CWinApp
{
public:
	CSetupApp();
	virtual ~CSetupApp();

	bool ReadScript(CString strScript, BOOL bFlag = TRUE);          // 0x401935: Product, Title, RegistryPath
	void GetString(UINT nID, CString& str);                 // 0x40231d
	void SetDlgString(CWnd* pWnd, int nIDCtl, UINT nID);    // 0x4027ce

	void TrimPath(CString strPath);                         // 0x4016e8
	BOOL GetRegString(CString strKey, CString strName, CString& strValue);   // 0x4017ea
	void AddSlash(CString& strPath, CString strAdd);        // 0x4018b9
	void SetItem(CString strSection, CString strKey, CString& strValue);        // 0x402203
	BOOL IsTrue(CString strSection, CString strKey);                // 0x401d0b
	CString* Expand(CString strSection, CString strKey);            // 0x401dfd
	void Parse(CString& str);                            // 0x401ee8
	CString* GetStringPtr(UINT nID);                        // 0x40228a
	void RenameLater(CString strName);                      // 0x40237b
	BOOL CopyFileBytes(HANDLE hFrom, HANDLE hTo);           // 0x4025a8
	BOOL WriteStr(HANDLE hFile, LPCSTR psz);                // 0x4025f5
	BOOL WriteSection(HANDLE hIn, HANDLE hOut, LPCSTR psz); // 0x40262e
	int CompareChar(HANDLE hIn, HANDLE hOut, char c);       // 0x4026b0
	CString* MakeKey(CString strName);                      // 0x40270a
	void RunProgram(CString strDir, CString strExe, CString strCmd);  // not called in this program
	void RunSetup();                                        // not called in this program
	void SetDlgText(CWnd* pWnd, UINT nID);                  // 0x4027ff
	void Log(LONG nError);
	// not called in this program, from SETUP.EXE (addresses there; SetupApp.cpp). The names are ours
	BOOL MakePath(CString strPath);                         // 0x404f4d
	void SetRegString(CString strKey, CString strName, CString strValue);   // 0x40529d
	BOOL IsInstalled(int n1, int n2);                       // 0x406ea4
	void SetAutoRun(BOOL bRun, BOOL bShowDialog);           // 0x406fff
	void CancelRename(CString strFile);                     // 0x40723c
	BOOL WriteLine(HANDLE hFile, CString& str);             // 0x407520
	BOOL ReadLine(HANDLE hFile, CString& str);              // 0x407544
	HICON LoadDriverIcon(CString& strFile, int nWidth, int nHeight);    // 0x4076e2
	void Trace(int nLevel, LPCSTR pszFormat, ...);          // 0x4078d0
	void AddSlashRef(CString& strPath, const CString& strAdd);

	CStrTable m_strings;            // 0xc0
	CTempFile m_log;                // 0xe0
	CString m_strProduct;           // 0x1f8
	CString m_strRegistry;
	CString m_str200;
	char m_szPath[MAX_PATH];        // 0x204
	CString m_str308;
	CString m_str30c;
	CString m_str310;
	CString m_str314;
	CString m_str318;
	int m_n31c;
	int m_n320;
};
