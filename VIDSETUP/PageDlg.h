// PageDlg.h : the base class of the small dialogs and the first of them (vtables 0x426468 and 0x4262d8)
#pragma once

#include "MainDlg.h"

class CBaseDlg : public CDialog
{
public:
	CBaseDlg(UINT nID, CMainDlg* pMain, CWnd* pParent);
	virtual ~CBaseDlg();
	virtual BOOL PreTranslateMessage(MSG* pMsg);   // 0x4046a0
	virtual BOOL UpdateControls() { return TRUE; }     // slot 54
	virtual void SaveSettings() {}                      // slot 55
	virtual void LoadSettings() {}                      // slot 56

	int m_nKind;                    // 0x5c
	int m_n60;                      // 0x60
	int m_n64;                      // 0x64
	LPCTSTR m_pszTitle;             // 0x68
	int m_n6c;                      // 0x6c
	int m_n70;                      // 0x70
	int m_n74;                      // 0x74
	int m_n78;                      // 0x78
	CMainDlg* m_pMain;              // 0x7c
	CString m_strTitle;             // 0x80
	CToolTipCtrl m_tip;             // 0x84

protected:
	virtual BOOL OnInitDialog();
};

class CPageA : public CBaseDlg
{
public:
	CPageA(CMainDlg* pMain, CWnd* pParent);

	CPlainCombo m_combo;            // 0xdc
	CPlainBtn m_btn1;               // 0x118
	CPlainBtn m_btn2;               // 0x154

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnId1009Clicked();
	afx_msg void OnId1011Clicked();
	afx_msg void OnId1014SelChange();
	afx_msg void OnId1014Change();
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);   // 0x405090 (both pages: one folded copy)

	DECLARE_MESSAGE_MAP()
};

class CPageB : public CBaseDlg
{
public:
	CPageB(CMainDlg* pMain, CWnd* pParent);
	virtual ~CPageB();

	int ReadValues();               // 0x404960
	int AddEntry(int n, CString& strName, CString& strData);       // 0x404b60
	virtual BOOL UpdateControls();          // 0x404cf0
	virtual void SaveSettings();            // 0x404ff0
	virtual void LoadSettings();            // 0x404f70

	CPlainBtn m_btn0;               // 0xdc
	CPlainBtn m_btn1;               // 0x118
	CPlainBtn m_btn2;               // 0x154
	CPlainBtn m_btn3;               // 0x190
	int m_nCount;                   // 0x1cc
	DWORD m_adwFlags[4];            // 0x1d0
	CString* m_pstrA[4];            // 0x1e0
	CString* m_pstrB[4];            // 0x1f0

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();
	afx_msg void OnUser0Clicked();
	afx_msg void OnUser1Clicked();
	afx_msg void OnUser2Clicked();
	afx_msg void OnUser3Clicked();
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);   // 0x405090 (both pages: one folded copy)

	DECLARE_MESSAGE_MAP()
};
