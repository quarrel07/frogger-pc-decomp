// MainDlg.h : the video settings dialog (vtable 0x426980) and the structures it works on
#pragma once

#include <afxtempl.h>
#include "VidApp.h"
#include "VidWnd.h"

class CBaseDlg;
class CPageA;

// a display mode of a device (0x18 bytes, allocated with malloc)
struct CMode
{
	int m_nWidth;                   // 0x0
	int m_nHeight;                  // 0x4
	int m_nDepth;                   // 0x8
	DWORD m_dwFlags;                // 0xc
	DWORD m_dw10;                   // 0x10
	CMode* m_pNext;                 // 0x14
};

// the first 0xc0 bytes of a device: the block that is written to the registry
struct CDevBlock
{
	DWORD m_dwVersion;              // 0x0
	DWORD m_dwSize;                 // 0x4
	DWORD m_dwCaps;                 // 0x8
	DWORD m_dwFlagsC;               // 0xc
	DWORD m_dw10;                   // 0x10
	DWORD m_dwFlags;                // 0x14
	int m_n18;                      // 0x18
	DWORD m_adwMode[4];             // 0x1c
	char m_szDll[0x10];             // 0x2c
	char m_szSetup[0x20];           // 0x3c
	char m_szName[0x40];            // 0x5c
	DWORD m_dw9c;                   // 0x9c (the address of m_guidDD, or 0)
	GUID m_guidDD;                  // 0xa0 the DirectDraw driver
	GUID m_guidDev;                 // 0xb0 the Direct3D device
};

// a display device with its mode list (0x118 bytes, allocated with malloc)
struct CDevice : CDevBlock
{
	DWORD m_dwKind;                 // 0xc0
	char m_padC4[4];
	char m_szDesc[0x40];            // 0xc8
	CDevice* m_pNext;               // 0x108
	CMode* m_pFirstMode;            // 0x10c
	CMode* m_pCurMode;              // 0x110
	int m_nMode;                    // 0x114
};

typedef CButton CPlainBtn;

typedef CComboBox CPlainCombo;

typedef CTabCtrl CPlainTab;

typedef CScrollBar CPlainScroll;

// the four picture buttons are MFC's CBitmapButton (its DrawItem is in the exe; its 4 bitmaps at 0x3c-0x5c)
typedef CBitmapButton CBmpWnd;

class CMainDlg : public CDialog
{
public:
	CMainDlg(CWnd* pParent = NULL);         // 0x4053d0
	virtual ~CMainDlg();                    // 0x4056b0

	void OpenKey(LPCSTR pszKey);            // 0x405980
	void CloseKey();                        // 0x4059e0
	void SelectPage(int nSel);              // 0x4062b0
	void AddPage(CBaseDlg* pPage);          // 0x406300
	void FreeModes(CMode* pMode);           // 0x407290
	void FreeDevices(CDevice* pDev);        // 0x407250
	CMode* AddMode(CDevice* pDev, short nWidth, short nHeight, short nDepth, DWORD dw0c, DWORD dw10);    // 0x4071a0
	CDevice* AddDevice(DWORD dwCaps, const char* pszName, DWORD dwFlags);    // 0x4072b0
	void FillDeviceCombo();                 // 0x4073a0
	void FillModeCombo(CDevice* pDev);      // 0x407b10
	void ReadRegistry();                    // 0x4081b0
	void MatchDevice(CDevBlock* pBlk);        // 0x4083e0
	void UpdateAllPages();                  // 0x407460
	void SaveAllPages();                    // 0x407490
	void LoadAllPages();                    // 0x4074c0
	void OnComboSelChange();                // 0x407c00
	void SaveRegistry();                    // 0x407fb0
	void WriteDevice();                     // 0x408020
	void UpdateModeList();                  // 0x4074f0
	void SetRadioText(int nID, int nStrID, int nCursor, int n4, int bSel);        // 0x408780
	void InitDirectDraw();                  // 0x406fa0
	void EnumDevices();                     // 0x406530

	int m_n5c;                      // 0x5c
	CVidApp* m_pApp;                // 0x60
	int m_nMode;                    // 0x64
	int m_n68;                      // 0x68
	CString m_str6c;                // 0x6c
	int m_n70;                      // 0x70
	CDevice* m_pSettings;           // 0x74
	CDevBlock m_blk;                // 0x78
	CPlainBtn m_btn138;             // 0x138
	CPlainTab m_tab;                // 0x174
	CPlainScroll m_scroll;          // 0x1b0
	CPicWnd m_pic;                  // 0x1ec
	CPlainCombo m_combo;            // 0x298
	CPlainBtn m_btn2d4;             // 0x2d4
	CPlainBtn m_btn310;             // 0x310
	CPlainBtn m_btn34c;             // 0x34c
	CPlainBtn m_btn388;             // 0x388
	int m_n3c4;                     // 0x3c4
	int m_n3c8;                     // 0x3c8
	CPageA* m_pPageA;               // 0x3cc
	CBaseDlg* m_pPageB;             // 0x3d0
	int m_n3d4;                     // 0x3d4
	CArray<DWORD, DWORD> m_pages;   // 0x3d8
	HKEY m_hKey;                    // 0x3ec
	CDevice* m_pFirstDev;           // 0x3f0
	char m_pad3f4[0x400 - 0x3f4];
	FARPROC m_pfnGetVersion;        // 0x400 grGlideGetVersion
	FARPROC m_pfnQueryBoards;       // 0x404 grSstQueryBoards
	int m_nBoards;                  // 0x408 the Glide hardware configuration
	char m_hw40c[0x49c - 0x40c];
	HGDIOBJ m_hObj[4];              // 0x49c
	CBmpWnd m_bw0;                  // 0x4ac
	CBmpWnd m_bw1;                  // 0x508
	CBmpWnd m_bw2;                  // 0x564
	CBmpWnd m_bw3;                  // 0x5c0
	CToolTipCtrl m_tip;             // 0x61c
	HICON m_hIcon;                  // 0x674

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	virtual void OnCancel();
	afx_msg void OnNothing();
	afx_msg void OnDeviceSelChange();
	afx_msg void OnId3EbClicked();
	afx_msg void OnOKClicked();
	afx_msg void OnId1032Clicked();
	afx_msg void OnId1033Clicked();
	afx_msg void OnId1034Clicked();
	afx_msg void OnId1035Clicked();
	afx_msg void OnDestroy();
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnTabSelChange(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnId3Clicked();
	DECLARE_MESSAGE_MAP()
};
