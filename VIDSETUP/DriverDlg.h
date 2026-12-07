// DriverDlg.h : the display driver entry and its dialog (vtable 0x426160, code at 0x401ed0-0x4025e0)
#pragma once

#include "PageDlg.h"

// one entry of the dialog's list: a string and the two parts it splits into at the first ';'
class CDriverInfo
{
public:
	CDriverInfo(const CString& strFull, const CString& strName);
	~CDriverInfo();

	CDriverInfo* m_pNext;           // 0x0
	HICON m_hIcon;                  // 0x4
	int m_nImage;                   // 0x8
	CString m_strFull;              // 0xc
	CString m_strRest;              // 0x10
	CString m_strName;              // 0x14
};

typedef CListCtrl CPlainList;

class CDriverDlg : public CDialog
{
public:
	CDriverDlg(CWnd* pParent = NULL);
	virtual ~CDriverDlg();

	int ReadDrivers();                              // 0x402390
	void AddIcon(CDriverInfo* pInfo);               // 0x4025b0
	void FillList();                                // 0x4025e0
	HICON GetDriverIcon(CDriverInfo* pInfo);        // 0x402660

	enum { IDD = 158 };
	CPlainBtn m_btnOK;             // 0x5c
	CPlainList m_list;             // 0x98
	CVidApp* m_pApp;                // 0xd4
	HKEY m_hKey;                    // 0xd8
	int m_nDrivers;                 // 0xdc
	CDriverInfo* m_pFirst;          // 0xe0
	CDriverInfo* m_pLast;           // 0xe4
	CImageList m_il;                // 0xe8

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();
	afx_msg void OnOKClicked();
	afx_msg void OnList2Notify(NMHDR* pNMHDR, LRESULT* pResult);
	DECLARE_MESSAGE_MAP()
};
