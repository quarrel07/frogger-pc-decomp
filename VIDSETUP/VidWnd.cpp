// VidWnd.cpp : the bitmap window

#include "stdafx.h"
#include "MainDlg.h"
#include "VidWnd.h"

// STAND-IN (unknown function): the exe's linker loads MFC's wingdi.obj right after wincore.obj, so this object
// refers to a CGdiObject function before CPicWnd's vtable; the original had something here that the linker
// dropped as unused. Nothing calls it
void UnusedGdiHelper(CGdiObject* pObj)
{
	pObj->DeleteObject();
}

CPicWnd::CPicWnd()
{
	m_hBitmap = NULL;
	m_pBitmap = NULL;
	m_pMemBitmap = NULL;
	m_hCursor = NULL;
	m_hOldImage = NULL;
	m_p98 = NULL;
	m_p94 = NULL;
	CFont* pFont = new CFont;
	m_pFont = pFont;
	pFont->Attach(::CreateFont(16, 0, 0, 0, 700, 0, 0, 0, 0, 4, 0x20, 2, 2, "Arial"));
}

// STAND-IN (fold order 1): not recovered code, never called, dropped by LINK. It only has the size (192 bytes, 9 relocations, EH funclet of 18 bytes)
// and the place of an unknown dropped function, which decide the copy LINK keeps of identical functions.
int FoldOrderStandIn1(LPCTSTR p, int a, int b) { CString s0(p); return FoldOrderStandIn1(p, a + 0, b) + FoldOrderStandIn1(p, a + 1, b) + FoldOrderStandIn1(p, a + 2, b) + (a ^ 0x1a) * 0x183 + (a ^ 0x1d) * 0x18a + (a ^ 0x20) * 0x191; }

CPicWnd::~CPicWnd()
{
	if (m_hOldImage)
		::SendMessage(m_hWnd, 0x172, 0, (LPARAM)m_hOldImage);
	FreeCursor();
	FreeBitmaps();
	delete m_pFont;
}

BEGIN_MESSAGE_MAP(CPicWnd, CStatic)
END_MESSAGE_MAP()

// STAND-IN (fold order 2): not recovered code, never called, dropped by LINK. It only has the size (272 bytes, 14 relocations, EH funclet of 34 bytes)
// and the place of an unknown dropped function, which decide the copy LINK keeps of identical functions.
int FoldOrderStandIn2(LPCTSTR p, int a, int b) { CString s0(p), s1(p), s2(p); return FoldOrderStandIn2(p, a + 0, b) + FoldOrderStandIn2(p, a + 1, b) + FoldOrderStandIn2(p, a + 2, b) + FoldOrderStandIn2(p, a + 3, b) + (a ^ 0x1a) * 0x183 + (a ^ 0x1d) * 0x18a + (a ^ 0x20) * 0x191; }

void CPicWnd::SetPos(int nRow, int nCol)
{
	m_nCol = nCol;
	m_nRow = nRow;
}

// STAND-IN (fold order 3): not recovered code, never called, dropped by LINK. It only has the size (256 bytes, 13 relocations, EH funclet of 34 bytes)
// and the place of an unknown dropped function, which decide the copy LINK keeps of identical functions.
int FoldOrderStandIn3(LPCTSTR p, int a, int b) { CString s0(p), s1(p), s2(p); return FoldOrderStandIn3(p, a + 0, b) + FoldOrderStandIn3(p, a + 1, b) + FoldOrderStandIn3(p, a + 2, b) + (a ^ 0x1a) * 0x183 + (a ^ 0x1d) * 0x18a + (a ^ 0x20) * 0x191; }

void CPicWnd::FreeCursor()
{
	if (m_hCursor)
		DeleteObject(m_hCursor);
	m_hCursor = NULL;
}

void CPicWnd::FreeBitmaps()
{
	if (m_hBitmap)
		DeleteObject(m_hBitmap);
	delete m_pMemBitmap;
	if (m_p98)
	{
		if (m_p90)
			m_p98->SelectObject(m_p90);
		delete m_p98;
	}
	delete m_p94;
}

void CPicWnd::SetCursorId(UINT nID)
{
	FreeCursor();
	if (nID == 0x7f03 || nID == 0x7f04 || nID == 0x7f00 || nID == 0x7f01 || nID == 0x7f02)
		m_hCursor = ::LoadIcon(NULL, (LPCSTR)nID);
	else
		m_hCursor = ::LoadIcon(AfxGetInstanceHandle(), (LPCSTR)nID);
}

void CPicWnd::SetCursorWord(WORD wID)
{
	SetCursorId(wID);
}

void CPicWnd::LoadBitmapId(UINT nID)
{
	CBitmap bm;
	bm.Attach(::LoadBitmap(AfxGetResourceHandle(), (LPCSTR)nID));
	::GetObject(bm.m_hObject, sizeof(BITMAP), &m_bm);
	FreeBitmaps();
	m_hBitmap = (HBITMAP)::LoadImage(AfxGetInstanceHandle(), (LPCSTR)nID, IMAGE_BITMAP, m_bm.bmWidth, m_bm.bmHeight, 0x3020);
	m_pBitmap = CBitmap::FromHandle(m_hBitmap);
	m_nLeft = 0;
	m_nRight = m_bm.bmWidth;
	m_nTop = 0;
	m_nBottom = m_bm.bmHeight;
	MakeMemDC();
	m_hOldImage = (HGDIOBJ)::SendMessage(m_hWnd, 0x172, 0, (LPARAM)m_pMemBitmap->GetSafeHandle());
}

void CPicWnd::MakeMemDC()
{
	m_pDC = CDC::FromHandle(::GetDC(m_hWnd));
	CDC* pSrc = new CDC;
	CDC* pDst = new CDC;
	pSrc->Attach(::CreateCompatibleDC(m_pDC->GetSafeHdc()));
	pDst->Attach(::CreateCompatibleDC(m_pDC->GetSafeHdc()));
	CBitmap* pBitmap = NULL;
	delete m_pMemBitmap;
	pBitmap = new CBitmap;
	m_pMemBitmap = pBitmap;
	pBitmap->Attach(::CreateCompatibleBitmap(m_pDC->m_hDC, m_bm.bmWidth, m_bm.bmHeight));
	CBitmap* pOldSrc = pSrc->SelectObject(m_pBitmap);
	CBitmap* pOldDst = pDst->SelectObject(m_pMemBitmap);
	pDst->BitBlt(0, 0, m_bm.bmWidth, m_bm.bmHeight, pSrc, 0, 0, SRCCOPY);
	if (m_strName.GetLength())
		DrawName(pDst);
	if (m_hCursor)
		::DrawIcon(pDst->m_hDC, m_nLeft, m_nTop + 4, m_hCursor);
	pSrc->SelectObject(pOldSrc);
	pDst->SelectObject(pOldDst);
	pSrc->DeleteDC();
	pDst->DeleteDC();
	delete pSrc;
	delete pDst;
	::ReleaseDC(m_hWnd, m_pDC->m_hDC);
}
void CPicWnd::SetRect(const RECT* pRect)
{
	m_nLeft = pRect->left;
	m_nRight = m_bm.bmWidth - pRect->right;
	m_nTop = pRect->top;
	m_nBottom = m_bm.bmHeight - pRect->bottom;
}


void CPicWnd::DrawName(CDC* pDC)
{
	static CString strLast("");
	static char abUnused[0x400];  // STAND-IN (unknown): 0x400 unreferenced bytes the exe has after strLast (0x4398e8-0x439ce8)
	RECT rcDst;
	rcDst.left = m_nLeft;
	rcDst.right = m_nRight;
	rcDst.top = m_nTop;
	rcDst.bottom = m_nBottom;
	if (m_hCursor != NULL)
		rcDst.left += 0x24;
	int nWidth = rcDst.right - rcDst.left;
	int nHeight = rcDst.bottom - rcDst.top;
	if (m_strName != strLast)
	{
		strLast = m_strName;
		if (m_p98 != NULL)
		{
			if (m_p90 != NULL)
				m_p98->SelectObject(m_p90);
			delete m_p98;
		}
		m_p98 = new CDC;
		m_p98->CreateCompatibleDC(m_pDC);
		m_p90 = m_p98->SelectObject(m_pFont);
		int nTextHeight = m_p98->DrawText(m_strName, m_strName.GetLength(), &rcDst, DT_CALCRECT | DT_WORDBREAK) + 4;
		if (nTextHeight <= nHeight)
			nTextHeight = nHeight;
		m_nA0 = nTextHeight;
		int nMax = nTextHeight - nHeight;
		m_nScrollMax = nMax;
		if (nMax != 0)
		{
			::ShowScrollBar(m_pDlg->m_scroll.m_hWnd, SB_CTL, TRUE);
			// STAND-IN (unknown form): "x ? x : 0" folds to x but leaves a compiler-merged value, which takes eax outside the
			// scratch rotation as the exe's does; the original's plain construct for it is not known. Same below for m_nA0.
			m_pDlg->m_scroll.SetScrollRange(0, m_nScrollMax ? m_nScrollMax : 0, TRUE);
			::SetScrollPos(m_pDlg->m_scroll.m_hWnd, SB_CTL, 0, TRUE);
		}
		else
			::ShowScrollBar(m_pDlg->m_scroll.m_hWnd, SB_CTL, FALSE);
		delete m_p94;
		CBitmap* pBmp = new CBitmap;
		m_p94 = pBmp;
		// STAND-IN (unknown form): see SetScrollRange above; own statement after new so the merged value is not live across it.
		pBmp->CreateCompatibleBitmap(m_p98, nWidth, m_nA0 ? m_nA0 : 0);
		m_p98->SelectObject(m_p94);
		CBrush* pBrush = CBrush::FromHandle((HBRUSH)::GetStockObject(WHITE_BRUSH));
		RECT rcFill = { 0, 0, nWidth, m_nA0 };
		m_p98->FillRect(&rcFill, pBrush);
		rcFill.top = 4;
		m_p98->DrawText(m_strName, m_strName.GetLength(), &rcFill, DT_WORDBREAK);
	}
	pDC->BitBlt(rcDst.left, rcDst.top, nWidth, nHeight, m_p98, 0, m_nScroll, SRCCOPY);
}

void CPicWnd::SetTextAndCursor(int nStrID, WORD wCursor)
{
	SetCursorWord(wCursor);
	SetTextId(nStrID);
}

void CPicWnd::SetTextAndCursor(CString strText, WORD wCursor)
{
	SetCursorWord(wCursor);
	SetText(strText);
}

// STAND-IN (fold order 4): not recovered code, never called, dropped by LINK. It only has the size (112 bytes, 7 relocations, EH funclet of 18 bytes)
// and the place of an unknown dropped function, which decide the copy LINK keeps of identical functions.
int FoldOrderStandIn4(LPCTSTR p, int a, int b) { CString s0(p); return FoldOrderStandIn4(p, a + 0, b); }

void CPicWnd::SetTextAndCursorId(CString strText, UINT nCursor)
{
	SetCursorId(nCursor);
	SetText(strText);
}

void CPicWnd::SetText(CString strText)
{
	ClearScroll(strText);
	Refresh();
}

void CPicWnd::AppendText(CString strText)
{
	m_strName += strText;
	Refresh();
}

void CPicWnd::SetTextId(int nStrID)
{
	LoadText(nStrID);
	Refresh();
}

void CPicWnd::ClearScroll(CString strText)
{
	m_nScroll = 0;
	m_strName = strText;
}

void CPicWnd::LoadText(int nStrID)
{
	m_nScroll = 0;
	CString* pStr = m_pDlg->m_pApp->GetStringPtr(nStrID);
	m_strName = *pStr;
	delete pStr;
}

// STAND-IN (fold order 5): not recovered code, never called, dropped by LINK. It only has the size (64 bytes, 2 relocations)
// and the place of an unknown dropped function, which decide the copy LINK keeps of identical functions.
int FoldOrderStandIn5(int a, int b, int c, int d) { return FoldOrderStandIn5(b, c, d, a + 0) + FoldOrderStandIn5(b, c, d, a + 1); }

void CPicWnd::Refresh()
{
	if (m_hBitmap)
	{
		MakeMemDC();
		::SendMessage(m_hWnd, 0x172, 0, (LPARAM)m_pMemBitmap->GetSafeHandle());
	}
}

void CPicWnd::ScrollDown(int nBy)
{
	m_nScroll += nBy;
	SetScroll(m_nScroll);
}

void CPicWnd::ScrollUp(int nBy)
{
	m_nScroll -= nBy;
	SetScroll(m_nScroll);
}

void CPicWnd::SetScroll(int nPos)
{
	if (nPos <= 0)
	{
		m_nScroll = 0;
		::EnableScrollBar(m_pDlg->m_scroll.m_hWnd, SB_CTL, ESB_DISABLE_LTUP);
	}
	else if (nPos >= m_nScrollMax)
	{
		m_nScroll = m_nScrollMax;
		::EnableScrollBar(m_pDlg->m_scroll.m_hWnd, SB_CTL, ESB_DISABLE_RTDN);
	}
	else
	{
		::EnableScrollBar(m_pDlg->m_scroll.m_hWnd, SB_CTL, ESB_ENABLE_BOTH);
		m_nScroll = nPos;
	}
	::SetScrollPos(m_pDlg->m_scroll.m_hWnd, SB_CTL, m_nScroll, TRUE);
}

