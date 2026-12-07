// VidWnd.h : a window class that shows a bitmap and keeps a cursor (vtable 0x426038, code at 0x401000-0x402100)
#pragma once

class CMainDlg;

class CPicWnd : public CStatic   // a picture control (STM_SETIMAGE)
{
public:
	CPicWnd();
	virtual ~CPicWnd();

	void SetPos(int nRow, int nCol);        // 0x401180
	void FreeCursor();                      // 0x4011a0
	void FreeBitmaps();                     // 0x4011c0
	void SetCursorId(UINT nID);             // 0x401220
	void SetCursorWord(WORD wID);           // 0x401280
	void SetRect(const RECT* pRect);        // 0x4015a0
	void LoadBitmapId(UINT nID);            // 0x4012a0
	void MakeMemDC();                       // 0x4013a0
	void DrawName(CDC* pDC);                // 0x4015e0
	void SetTextAndCursor(int nStrID, WORD wCursor);                // 0x401940
	void SetTextAndCursor(CString strText, WORD wCursor);           // 0x401960
	void SetTextAndCursorId(CString strText, UINT nCursor);         // 0x4019d0
	void SetText(CString strText);          // 0x401a40
	void AppendText(CString strText);       // 0x401ab0
	void SetTextId(int nStrID);             // 0x401b10
	void ClearScroll(CString strText);      // 0x401b30
	void LoadText(int nStrID);              // 0x401b80
	void Refresh();                         // 0x401bd0
	void ScrollDown(int nBy);               // 0x401c10
	void ScrollUp(int nBy);                 // 0x401c30
	void SetScroll(int nPos);               // 0x401c50

	CString m_strName;              // 0x3c
	HCURSOR m_hCursor;              // 0x40
	int m_nCol;                     // 0x44
	int m_nRow;                     // 0x48
	int m_n4c;                      // 0x4c
	CDC* m_pDC;                     // 0x50
	HBITMAP m_hBitmap;              // 0x54
	HGDIOBJ m_hOldImage;            // 0x58
	CBitmap* m_pBitmap;             // 0x5c
	CBitmap* m_pMemBitmap;            // 0x60
	BITMAP m_bm;                    // 0x64
	int m_nLeft;                    // 0x7c
	int m_nTop;                     // 0x80
	int m_nRight;                   // 0x84
	int m_nBottom;                  // 0x88
	CFont* m_pFont;                 // 0x8c
	CFont* m_p90;                 // 0x90
	CBitmap* m_p94;                 // 0x94
	CDC* m_p98;                 // 0x98
	int m_nScroll;                  // 0x9c
	int m_nA0;                      // 0xa0
	int m_nScrollMax;               // 0xa4
	CMainDlg* m_pDlg;               // 0xa8

	DECLARE_MESSAGE_MAP()
};

