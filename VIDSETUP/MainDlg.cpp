// MainDlg.cpp : the video settings dialog

#include "stdafx.h"
#include "MainDlg.h"
#include "PageDlg.h"
#include <ddraw.h>
#include <d3d.h>
#include "DxGuids.h"

// STAND-IN (unknown declarations): two declarations nothing uses. The compiler's operand order below depends on how many
// names are declared before it. How many the original had, and what they were, is not known
void UnknownDecl1();
void UnknownDecl2();

// IDirect3D2 (DirectX 5): only the methods used here
#undef INTERFACE
#define INTERFACE IDirect3D2
DECLARE_INTERFACE_(IDirect3D2, IUnknown)
{
	STDMETHOD(QueryInterface)(THIS_ REFIID riid, LPVOID* ppvObj) PURE;
	STDMETHOD_(ULONG, AddRef)(THIS) PURE;
	STDMETHOD_(ULONG, Release)(THIS) PURE;
	STDMETHOD(EnumDevices)(THIS_ LPD3DENUMDEVICESCALLBACK, LPVOID) PURE;
};


// DDCAPS of DirectX 5 (0x16c bytes)
struct DDCAPS5
{
	DWORD dwSize;
	DWORD dwCaps;
	DWORD dwCaps2;
	DWORD dwCKeyCaps;
	DWORD dwRest[0x5b - 4];
};

// a DirectDraw driver while its Direct3D devices are listed
struct DDINFO
{
	LPDIRECTDRAW2 lpDD2;
	IDirect3D2* lpD3D2;
	char szDesc[0x100];
	GUID guid;
	GUID* pGuid;
};

struct ENUMCTX
{
	CMainDlg* pThis;
	DDINFO* pInfo;
	DWORD dw8;
	DWORD dwC;
};

// a Direct3D device while its display modes are listed
static inline BOOL SameGuid(const GUID& a, const GUID& b)
{
	return !memcmp(&a, &b, sizeof(GUID));
}

static BOOL WINAPI DDEnumCallback(GUID FAR*, LPSTR, LPSTR, LPVOID);
static HRESULT CALLBACK D3DEnumCallback(LPGUID, LPSTR, LPSTR, LPD3DDEVICEDESC, LPD3DDEVICEDESC, LPVOID);
static HRESULT CALLBACK EnumModesCallback(LPDDSURFACEDESC, LPVOID);

struct MODECTX
{
	CMainDlg* pThis;
	CDevice* pDev;
	DWORD dwFlags;
	DWORD dwDepths;
};

static void ReadCaps(LPDIRECTDRAW2 lpDD2, LPD3DDEVICEDESC lpHW, LPD3DDEVICEDESC lpHEL, MODECTX* pmc);


CMainDlg::CMainDlg(CWnd* pParent)
	: CDialog(102, pParent)
{
	m_n68 = 1;
	m_n3c4 = 0;
	m_n3c8 = 0;
	AfxGetApp();
	m_hIcon = ::LoadIcon(AfxGetResourceHandle(), (LPCSTR)0x90);
	m_n3d4 = 0;
	m_pFirstDev = NULL;
	m_pSettings = NULL;
	m_pApp = (CVidApp*)AfxGetApp();
	m_pic.m_pDlg = this;
	m_n5c = 0;
}

CMainDlg::~CMainDlg()
{
	int n = m_pages.GetSize();
	for (int i = 0; i < n; i++)
	{
		CBaseDlg* p = (CBaseDlg*)m_pages[i];
		if (p)
			delete p;
	}
	FreeDevices(m_pFirstDev);
}

void CMainDlg::OpenKey(LPCSTR pszKey)
{
	DWORD dwDisp;
	LONG nError = RegCreateKeyEx(HKEY_LOCAL_MACHINE, pszKey, 0, NULL, 0, KEY_ALL_ACCESS, NULL, &m_hKey, &dwDisp);
	if (nError)
	{
		LPVOID pMsg;
		FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM, NULL, nError, 0x400, (LPSTR)&pMsg, 0, NULL);
		AfxMessageBox((LPCSTR)pMsg, 0x40030, 0);
	}
}

void CMainDlg::CloseKey()
{
	RegCloseKey(m_hKey);
}

void CMainDlg::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, 3, m_btn138);
	DDX_Control(pDX, 0x420, m_tab);
	DDX_Control(pDX, 0x416, m_scroll);
	DDX_Control(pDX, 0x42a, m_pic);
	DDX_Control(pDX, 0x3fa, m_combo);
	DDX_Control(pDX, 1, m_btn2d4);
	DDX_Control(pDX, 2, m_btn310);
	DDX_Control(pDX, 0x3ec, m_btn34c);
	DDX_Control(pDX, 0x3eb, m_btn388);
	DDX_Check(pDX, 0x3eb, m_n3c4);
	DDX_Check(pDX, 0x3ec, m_n3c8);
}

BEGIN_MESSAGE_MAP(CMainDlg, CDialog)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(0x3ec, OnNothing)
	ON_BN_CLICKED(0x3eb, OnId3EbClicked)
	ON_CBN_SELCHANGE(0x3fa, OnDeviceSelChange)
	ON_BN_CLICKED(IDOK, OnOKClicked)
	ON_CBN_SETFOCUS(0x3fa, OnNothing)
	ON_BN_CLICKED(0x408, OnId1032Clicked)
	ON_BN_CLICKED(0x40b, OnId1035Clicked)
	ON_BN_CLICKED(0x40a, OnId1034Clicked)
	ON_BN_CLICKED(0x409, OnId1033Clicked)
	ON_WM_DESTROY()
	ON_WM_CREATE()
	ON_WM_MOUSEMOVE()
	ON_WM_VSCROLL()
	ON_WM_RBUTTONDOWN()
	ON_NOTIFY(TCN_SELCHANGE, 0x420, OnTabSelChange)
	ON_BN_CLICKED(3, OnId3Clicked)
END_MESSAGE_MAP()

BOOL CMainDlg::OnInitDialog()
{
	if (!m_n68)
	{
		CString* pStr = m_pApp->GetStringPtr(0x25);
		if (MessageBox(*pStr, m_pApp->m_strProduct, 0x34) == IDYES)
			EndDialog(-1);
		else
			EndDialog(0);
		delete pStr;
		return TRUE;
	}
	if (!m_pFirstDev)
	{
		CString* pStr = m_pApp->GetStringPtr(0x6f);
		AfxMessageBox(*pStr, 0x40030);
		delete pStr;
		EndDialog(0);
		return TRUE;
	}
	m_pApp->SetDlgString(this, 1, 0);
	m_pApp->SetDlgString(this, 2, 1);
	m_pApp->SetDlgString(this, 0x3eb, 0x36);
	m_pApp->SetDlgString(this, 0x42e, 0x37);
	m_pApp->SetDlgString(this, 0x3ea, 0x56);
	CDialog::OnInitDialog();
	m_pPageA = new CPageA(this, &m_tab);
	AddPage(m_pPageA);
	m_pPageB = new CPageB(this, &m_tab);
	AddPage(m_pPageB);
	SetIcon(m_hIcon, TRUE);
	SetIcon(m_hIcon, FALSE);
	OpenKey(m_pApp->m_strRegistry.GetBuffer(0));
	ReadRegistry();
	LoadAllPages();
	CloseKey();
	FillDeviceCombo();
	UpdateModeList();
	m_tab.SetCurSel(0);
	SelectPage(0);
	m_tip.Create(this, 0);
	m_tip.Activate(TRUE);
	{
		CString str;
		m_pApp->GetString(0x66, str);
		m_tip.AddTool(GetDlgItem(0x3ec), str);
		m_pApp->GetString(0x67, str);
		m_tip.AddTool(GetDlgItem(0x3eb), str);
		m_pApp->GetString(0x3a, str);
		m_tip.AddTool(GetDlgItem(0x3fa), str);
		m_pApp->GetString(0x3d, str);
		m_tip.AddTool(GetDlgItem(1), str);
		m_pApp->GetString(0x3e, str);
		m_tip.AddTool(GetDlgItem(2), str);
		m_pApp->GetString(0x4d, str);
		m_tip.AddTool(GetDlgItem(0x408), str);
		m_pApp->GetString(0x4e, str);
		m_tip.AddTool(GetDlgItem(0x409), str);
		m_pApp->GetString(0x4f, str);
		m_tip.AddTool(GetDlgItem(0x40a), str);
		m_pApp->GetString(0x50, str);
		m_tip.AddTool(GetDlgItem(0x40b), str);
		CString strFormat;
		m_pApp->GetString(0xe, strFormat);
		str.Format(strFormat, (LPCSTR)m_pApp->m_strProduct);
		m_tip.AddTool(GetDlgItem(3), str);
		CRect rc;
		rc.left = 5;
		rc.right = 0xf;
		rc.top = 2;
		rc.bottom = 0xd;
		m_pic.SetPos((int)this, 0x42a);
		m_pic.LoadBitmapId(0x83);
		m_pic.SetRect(&rc);
		CString strText;
		CString strFmt;
		m_pApp->GetString(0x49, strFmt);
		strText.Format(strFmt, (LPCSTR)m_pApp->m_strProduct);
		m_pic.SetTextAndCursor(strText, 0x90);
		if (m_pSettings && (m_pSettings->m_dwKind & 1) && (m_pSettings->m_dwCaps & 2))
		{
			if (m_pApp->m_str338 != "" && m_str6c < m_pApp->m_str338)
			{
				CString strMore = "\n\n" + m_pApp->m_str33c;
				m_pic.AppendText(strMore);
			}
		}
	}
	char szDir[0x104];
	GetSystemDirectory(szDir, 0x104);
	CString strGlide(szDir);
	m_pApp->AddSlash(strGlide, "MRGLD16D.DLL");
	CString strD3D16(szDir);
	m_pApp->AddSlash(strD3D16, "MRD3D16D.DLL");
	CString strD3D08(szDir);
	m_pApp->AddSlash(strD3D08, "MRD3D08D.DLL");
	CFileStatus status;
	if (!CFile::GetStatus(strGlide, status) && !CFile::GetStatus(strD3D16, status) && !CFile::GetStatus(strD3D08, status))
	{
		m_btn34c.ShowWindow(SW_HIDE);
		m_btn34c.SetCheck(0);
	}
	else
		m_btn34c.ShowWindow(SW_SHOW);
	m_btn138.SetIcon(m_pApp->LoadDriverIcon(&m_pApp->m_str200, 0x20, 0x20));
	m_btn138.SetWindowText(m_pApp->m_strProduct);
	m_n5c = 1;
	return TRUE;
}

void CMainDlg::SelectPage(int nSel)
{
	if (nSel >= m_pages.GetSize())
		nSel = 0;
	for (int i = 0; i < m_pages.GetSize(); i++)
	{
		if (i == nSel)
			((CWnd*)m_pages[i])->ShowWindow(SW_SHOW);
		else
			((CWnd*)m_pages[i])->ShowWindow(SW_HIDE);
	}
}

void CMainDlg::AddPage(CBaseDlg* pPage)
{
	int n = m_pages.Add((DWORD)pPage);
	m_tab.InsertItem(n, (TC_ITEM*)&pPage->m_nKind);   // the page's TC_ITEM sits at 0x5c-0x74
	pPage->m_n78 = n;
}

void CMainDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	Default();
}

void CMainDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this);
		SendMessage(WM_ICONERASEBKGND, (WPARAM)dc.GetSafeHdc(), 0);
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
		CDialog::OnPaint();
	static BOOL bShown = FALSE;
	if (m_n70 == 1 && !bShown)
	{
		m_n70 = 0;
		bShown = TRUE;
		CString str;
		CString* pFormat = m_pApp->GetStringPtr(0x6e);
		str.Format(*pFormat, m_pApp->m_strProduct, m_pApp->m_strProduct);
		MessageBox(str, m_pApp->m_strProduct, 0);
		delete pFormat;
	}
}

// STAND-IN (fold order 8): not recovered code, never called, dropped by LINK. It only has the size (144 bytes, 1 relocation)
// and the place of an unknown dropped function, which decide the copy LINK keeps of identical functions.
int FoldOrderStandIn8(int a, int b, int c, int d) { return FoldOrderStandIn8(b, c, d, a + 0) + (a ^ 0x1b) * 0x190 + (a ^ 0x1e) * 0x197 + (a ^ 0x21) * 0x19e + (a ^ 0x24) * 0x1a5 + (a ^ 0x27) * 0x1ac + (a ^ 0x2a) * 0x1b3; }

HCURSOR CMainDlg::OnQueryDragIcon()
{
	return (HCURSOR)m_hIcon;
}

void CMainDlg::OnNothing()
{
}

void CMainDlg::OnId3EbClicked()
{
	FillDeviceCombo();
	OnDeviceSelChange();
}

void CMainDlg::EnumDevices()
{
	DirectDrawEnumerate(DDEnumCallback, this);
}

static BOOL WINAPI DDEnumCallback(GUID FAR* lpGUID, LPSTR lpDriverDesc, LPSTR lpDriverName, LPVOID lpContext)
{
	OutputDebugString(lpDriverName);
	LPDIRECTDRAW lpDD;
	LPDIRECTDRAW2 lpDD2;
	LPDIRECT3D lpD3D;
	IDirect3D2* lpD3D2;
	ENUMCTX ctx;
	DDINFO info;
	HRESULT hr;
	ctx.pThis = (CMainDlg*)lpContext;
	HWND hWnd = ctx.pThis->m_hWnd;
	hr = DirectDrawCreate(lpGUID, &lpDD, NULL);
	if (hr != DD_OK)
		return DDENUMRET_OK;
	hr = lpDD->QueryInterface(IID_IDirectDraw2, (LPVOID*)&lpDD2);
	if (hr != DD_OK)
	{
		lpDD->Release();
		return DDENUMRET_OK;
	}
	lpDD->Release();
	hr = lpDD2->QueryInterface(IID_IDirect3D, (LPVOID*)&lpD3D);
	if (hr != DD_OK)
		OutputDebugString("bad query interface\n");
	hr = lpD3D->QueryInterface(IID_IDirect3D2, (LPVOID*)&lpD3D2);
	if (hr != DD_OK)
	{
		lpD3D->Release();
		lpDD2->Release();
		ctx.pThis->m_n68 = 0;
		return DDENUMRET_CANCEL;
	}
	lpD3D->Release();
	info.lpDD2 = lpDD2;
	info.lpD3D2 = lpD3D2;
	strncpy(info.szDesc, lpDriverDesc, 0x100);
	if (lpGUID)
	{
		info.pGuid = &info.guid;
		info.guid = *lpGUID;
	}
	else
		info.pGuid = NULL;
	hr = lpDD2->SetCooperativeLevel(hWnd, 0x55);
	if (hr != DD_OK)
	{
		switch (hr)
		{
		case DDERR_OUTOFMEMORY:
			OutputDebugString("DDERR_OUTOFMEMORY \n");
			return DDENUMRET_OK;
		case DDERR_INVALIDPARAMS:
			OutputDebugString("DDERR_INVALIDPARAMS \n");
			return DDENUMRET_OK;
		case DDERR_INVALIDOBJECT:
			OutputDebugString("DDERR_INVALIDOBJECT \n");
			return DDENUMRET_OK;
		case DDERR_HWNDSUBCLASSED:
			OutputDebugString("DDERR_HWNDSUBCLASSED \n");
			return DDENUMRET_OK;
		case DDERR_EXCLUSIVEMODEALREADYSET:
			OutputDebugString("DDERR_EXCLUSIVEMODEALREADYSET \n");
			return DDENUMRET_OK;
		case DDERR_HWNDALREADYSET:
			OutputDebugString("DDERR_HWNDALREADYSET \n");
			return DDENUMRET_OK;
		}
		return DDENUMRET_OK;
	}
	ctx.pInfo = &info;
	hr = lpD3D2->EnumDevices(D3DEnumCallback, &ctx);
	if (hr != DD_OK)
		OutputDebugString("Bad enum devices\n");
	hr = lpDD2->SetCooperativeLevel(hWnd, DDSCL_NORMAL);
	if (hr != DD_OK)
		OutputDebugString("Bad set coop normal\n");
	lpD3D2->Release();
	lpDD2->Release();
	return DDENUMRET_OK;
}

static HRESULT CALLBACK D3DEnumCallback(LPGUID lpGuid, LPSTR lpDesc, LPSTR lpName, LPD3DDEVICEDESC lpHW, LPD3DDEVICEDESC lpHEL, LPVOID lpContext)
{
	MODECTX mc;
	char szName[0x100];
	BOOL bMMX = FALSE;
	mc.pThis = ((ENUMCTX*)lpContext)->pThis;
	DDINFO* pInfo = ((ENUMCTX*)lpContext)->pInfo;
	if (pInfo->pGuid && FALSE == SameGuid(IID_IDirect3DHALDevice, *lpGuid))
	{
		for (CDevice* p = mc.pThis->m_pFirstDev; p; p = p->m_pNext)
			if (TRUE == SameGuid(p->m_guidDev, *lpGuid))
				return D3DENUMRET_OK;
	}
	ReadCaps(pInfo->lpDD2, lpHW, lpHEL, &mc);
	DWORD dwFlags = mc.dwFlags;
	if (TRUE == SameGuid(IID_IDirect3DRGBDevice, *lpGuid))
		return D3DENUMRET_OK;
	if (TRUE == SameGuid(IID_IDirect3DRampDevice, *lpGuid))
	{
		CString* pStr = ((ENUMCTX*)lpContext)->pThis->m_pApp->GetStringPtr(0x6d);
		strcpy(szName, *pStr);
		delete pStr;
	}
	else
	{
		bMMX = SameGuid(IID_IDirect3DMMXDevice, *lpGuid);
		if (bMMX)
			strcpy(szName, "MMX");
		else
		{
			CString* pStr = ((ENUMCTX*)lpContext)->pThis->m_pApp->GetStringPtr(0x6c);
			CString str;
			str.Format(*pStr, pInfo->szDesc);
			strcpy(szName, str);
			delete pStr;
		}
	}
	CDevice* pDev = mc.pThis->AddDevice((bMMX ? 4 : 0) | 1, szName, dwFlags);
	DWORD bHW = dwFlags & 1;
	if ((bHW && (lpHW->dwDevCaps & 0x400)) || (!bHW && (lpHEL->dwDevCaps & 0x400)))
	{
		pDev->m_dwKind |= 2;
		pDev->m_dwFlagsC |= 0x80000;
	}
	if (bHW)
	{
		DWORD dwTotal = 0;
		DWORD dwFree = 0;
		DDSCAPS caps;
		caps.dwCaps = 0x10000000;
		if (pInfo->lpDD2->GetAvailableVidMem(&caps, &dwTotal, &dwFree) == DD_OK && dwTotal < 0x400000)
			pDev->m_dwKind |= 4;
	}
	DWORD f = pDev->m_dwFlagsC;
	pDev->m_dw10 = f & 0x1c000;
	if (f & 1)
		pDev->m_dwFlags = f & 0x1c000;
	else
	{
		pDev->m_dwFlags = 0x40000;
		if (!(pDev->m_dwCaps & 4))
			pDev->m_dw10 = (f & 0x1c000) | 0x40000;
	}
	if (f & 0x400)
		pDev->m_dwFlags |= 0x400;
	if (f & 0x200)
		pDev->m_dwFlags |= 0x200;
	pDev->m_guidDev = *lpGuid;
	if (pInfo->pGuid)
	{
		pDev->m_guidDD = pInfo->guid;
		pDev->m_dw9c = (DWORD)&pDev->m_guidDD;
	}
	else
		pDev->m_dw9c = 0;
	DDSURFACEDESC ddsd;
	memset(&ddsd, 0, sizeof(ddsd));
	ddsd.dwSize = sizeof(ddsd);
	mc.pDev = pDev;
	pInfo->lpDD2->EnumDisplayModes((~dwFlags & 1) << 1, &ddsd, &mc, EnumModesCallback);
	CMode* apMode[10];
	memset(apMode, 0, sizeof(apMode));
	CMode** ppEnd = apMode;
	for (CMode* pMode = pDev->m_pFirstMode; pMode; pMode = pMode->m_pNext)
	{
		BOOL bFound = FALSE;
		for (CMode** pp = apMode; pp < apMode + 10; pp++)
		{
			CMode* q = *pp;
			if (q && q->m_nWidth == pMode->m_nWidth)
			{
				BOOL bBetter = FALSE;
				bFound = TRUE;
				if (q->m_nWidth == 320)
				{
					if (pMode->m_nHeight == 200)
					{
						if (q->m_nHeight == 200)
						{
							if (!(pMode->m_dwFlags & 1) && (q->m_dwFlags & 1))
								bBetter = TRUE;
						}
						else
							bBetter = TRUE;
					}
				}
				else if ((DWORD)(pMode->m_nHeight << 2) / (DWORD)pMode->m_nWidth == 3 &&
						 (DWORD)(q->m_nHeight << 2) / (DWORD)q->m_nWidth != 3)
					bBetter = TRUE;
				if (bBetter)
					*pp = pMode;
			}
		}
		if (!bFound && ppEnd < apMode + 10)
			*ppEnd++ = pMode;
	}
	for (CMode** pp = apMode; pp < apMode + 10; pp++)
		if (*pp)
			(*pp)->m_dw10 = 1;
	pDev->m_pCurMode = apMode[0];
	return D3DENUMRET_OK;
}

static HRESULT CALLBACK EnumModesCallback(LPDDSURFACEDESC lpDDSD, LPVOID lpContext)
{
	MODECTX* pmc = (MODECTX*)lpContext;
	CDevice* pDev = pmc->pDev;
	DWORD dwFlags;
	if (lpDDSD->ddsCaps.dwCaps & DDSCAPS_MODEX)
		dwFlags |= 1;
	if (lpDDSD->ddsCaps.dwCaps & 0x40000000)
		dwFlags |= 2;
	if (pDev->m_dwFlagsC & 8)
	{
		if (lpDDSD->ddpfPixelFormat.dwRGBBitCount != 16)
			goto done;
	}
	else if (lpDDSD->ddpfPixelFormat.dwRGBBitCount != 8)
		goto done;
	if (lpDDSD->ddpfPixelFormat.dwRGBBitCount <= 16 && lpDDSD->dwWidth <= 640 && ((lpDDSD->ddpfPixelFormat.dwRGBBitCount == 8 ? 0x800 : 0x400) & pmc->dwDepths))
		pmc->pThis->AddMode(pDev, (short)lpDDSD->dwWidth, (short)lpDDSD->dwHeight, (short)lpDDSD->ddpfPixelFormat.dwRGBBitCount, dwFlags, 0);
done:
	return DDENUMRET_OK;
}

static void ReadCaps(LPDIRECTDRAW2 lpDD2, LPD3DDEVICEDESC lpHW, LPD3DDEVICEDESC lpHEL, MODECTX* pmc)
{
	pmc->dwFlags = 0x40000;
	if ((lpHW->dwFlags & 1) && lpHW->dcmColorModel)
		pmc->dwFlags = 0x40001;
	else
		lpHW = lpHEL;
	pmc->dwDepths = lpHW->dwDeviceRenderBitDepth;
	if ((lpHW->dwFlags & 1) && (lpHW->dcmColorModel & 2))
		pmc->dwFlags |= 8;
	DDCAPS5 hel;
	DDCAPS5 hal;
	memset(&hel, 0, sizeof(hel));
	memset(&hal, 0, sizeof(hal));
	hel.dwSize = sizeof(DDCAPS5);
	hal.dwSize = sizeof(DDCAPS5);
	if (lpDD2->GetCaps((LPDDCAPS)&hal, (LPDDCAPS)&hel) != DD_OK)
		return;
	if (pmc->dwFlags & 1)
		hel = hal;
	if (hel.dwCaps & 1)
		pmc->dwFlags |= 2;
	if (hel.dwCaps2 & 1)
		pmc->dwFlags |= 4;
	pmc->dwFlags |= 0x40;
	if (!(pmc->dwFlags & 1) || (lpHW->dwFlags & 0x20))
		pmc->dwFlags |= 0x20;
	if (!(lpHW->dwFlags & 0x40))
		return;
	pmc->dwFlags |= 0x10;
	if (lpHW->dwFlags & 1)
	{
		if (lpHW->dcmColorModel == 1)
		{
			if (lpHW->dpcTriCaps.dwShadeCaps & 4)
				pmc->dwFlags |= 0x80;
		}
		else if (lpHW->dpcTriCaps.dwShadeCaps & 8)
			pmc->dwFlags |= 0x80;
	}
	if (lpHW->dpcTriCaps.dwTextureFilterCaps & 1)
	{
		pmc->dwFlags |= 0x100;
		if (lpHW->dpcTriCaps.dwTextureFilterCaps & 2)
			pmc->dwFlags |= 0x4000;
		if ((pmc->dwFlags & 1) && (lpHW->dpcTriCaps.dwAlphaCmpCaps & 0xc0))
			pmc->dwFlags |= 0x400;
		if ((hel.dwCaps & 0x400000) && (hel.dwCKeyCaps & 0x200) && (lpHW->dpcTriCaps.dwTextureCaps & 8))
			pmc->dwFlags |= 0x800;
	}
	if (pmc->dwFlags & 1)
	{
		DWORD dwShade = lpHW->dpcTriCaps.dwShadeCaps;
		if ((dwShade & 0x1000) && (lpHW->dpcTriCaps.dwSrcBlendCaps & 0x13) && (lpHW->dpcTriCaps.dwSrcBlendCaps & 0x23))
			pmc->dwFlags |= 0x1000;
		else if (dwShade & 0x2000)
			pmc->dwFlags |= 0x3000;
	}
	if (lpHW->dpcTriCaps.dwMiscCaps & 0x10)
		pmc->dwFlags |= 0x200;
	if (lpHW->dpcTriCaps.dwRasterCaps & 1)
		pmc->dwFlags |= 0x10000;
	if (lpHW->dpcTriCaps.dwTextureCaps & 1)
		pmc->dwFlags |= 0x8000;
	if (!(pmc->dwFlags & 8) && (lpHW->dpcTriCaps.dwTextureBlendCaps & 0x40))
		pmc->dwFlags |= 0x20000;
}

typedef void (__stdcall* PFNGLIDEGETVERSION)(char*);
typedef int (__stdcall* PFNSSTQUERYBOARDS)(void*);

void CMainDlg::InitDirectDraw()
{
	char* pValue = NULL;
	DWORD dwHandle;
	UINT uLen = 0;
	const char* apszBoard[3];
	char szVersion[0x50];
	char szPath[0x100];
	char szSubsys[0x100];
	char szName[0x100];
	apszBoard[0] = "Voodoo Graphics";
	apszBoard[1] = "Voodoo Rush";
	apszBoard[2] = "Unknown Voodoo";
	HMODULE hLib = ::LoadLibrary("glide2x.dll");
	if (hLib)
	{
		::GetModuleFileName(hLib, szPath, 0x100);
		m_pfnGetVersion = ::GetProcAddress(hLib, "_grGlideGetVersion@4");
		m_pfnQueryBoards = ::GetProcAddress(hLib, "_grSstQueryBoards@4");
		if (m_pfnGetVersion && m_pfnQueryBoards)
		{
			((PFNSSTQUERYBOARDS)m_pfnQueryBoards)(&m_nBoards);
			((PFNGLIDEGETVERSION)m_pfnGetVersion)(szVersion);
			m_str6c = szVersion;
			if (m_nBoards)
			{
				int nBoard = 2;
				DWORD dwSize = ::GetFileVersionInfoSize(szPath, &dwHandle);
				if (dwSize)
				{
					void* pData = malloc(dwSize);
					::GetFileVersionInfo(szPath, dwHandle, dwSize, pData);
					::VerQueryValue(pData, "\\StringFileInfo\\040904E4\\Graphics Subsystem", (void**)&pValue, &uLen);
					sprintf(szSubsys, "%s", pValue);
					if (strstr(szSubsys, "Voodoo Graphics"))
						nBoard = 0;
					else if (strstr(szSubsys, "Voodoo Rush"))
						nBoard = 1;
					free(pData);
				}
				sprintf(szName, "3Dfx %s (Glide %s)", apszBoard[nBoard], szVersion);
				CDevice* pDev = AddDevice(2, szName, 0x1dffb);
				AddMode(pDev, 0x200, 0x180, 0x10, 0, 1);
				AddMode(pDev, 0x280, 0x1e0, 0x10, 0, 1);
				pDev->m_dw10 = 0x14000;
				pDev->m_dwFlags = 0x1c600;
			}
		}
		::FreeLibrary(hLib);
	}
}

CMode* CMainDlg::AddMode(CDevice* pDev, short nWidth, short nHeight, short nDepth, DWORD dw0c, DWORD dw10)
{
	CMode* pMode = NULL;
	if (!(pDev->m_dwFlagsC & 1) || (nDepth >> 3) * nHeight * nWidth * 2 <= 0x200000)
	{
		pMode = (CMode*)malloc(sizeof(CMode));
		if (pMode)
		{
			memset(pMode, 0, sizeof(CMode));
			pMode->m_nWidth = nWidth;
			pMode->m_nHeight = nHeight;
			pMode->m_nDepth = nDepth;
			pMode->m_dwFlags = dw0c;
			pMode->m_dw10 = dw10;
			if (pDev->m_pCurMode)
			{
				pDev->m_pCurMode->m_pNext = pMode;
				pDev->m_pCurMode = pMode;
			}
			else
			{
				pDev->m_pFirstMode = pMode;
				pDev->m_pCurMode = pMode;
			}
		}
	}
	return pMode;
}

void CMainDlg::FreeDevices(CDevice* pDev)
{
	while (pDev)
	{
		CDevice* pNext = pDev->m_pNext;
		FreeModes(pDev->m_pFirstMode);
		free(pDev);
		pDev = pNext;
	}
}

void CMainDlg::FreeModes(CMode* pMode)
{
	while (pMode)
	{
		CMode* pNext = pMode->m_pNext;
		free(pMode);
		pMode = pNext;
	}
}

CDevice* CMainDlg::AddDevice(DWORD dwCaps, const char* pszName, DWORD dwFlags)
{
	CDevice* pDev = (CDevice*)malloc(sizeof(CDevice));
	if (pDev)
	{
		memset(pDev, 0, sizeof(CDevice));
		if (dwCaps & 2)
			pDev->m_nMode = 2;
		else if (dwFlags & 1)
			pDev->m_nMode = 2;
		else if (dwCaps & 4)
		{
			dwFlags &= ~0x200;
			pDev->m_nMode = 1;
		}
		else
		{
			dwFlags |= 0x200;
			pDev->m_nMode = 0;
		}
		pDev->m_dwFlagsC = dwFlags;
		pDev->m_dwCaps = dwCaps;
		pDev->m_n18 = 0x32;
		if ((dwFlags & 0x990) == 0x990)
			pDev->m_dwKind |= 1;
		strncpy(pDev->m_szDesc, pszName, 0x40);
		strncpy(pDev->m_szName, pszName, 0x40);
		if (m_pSettings)
			m_pSettings->m_pNext = pDev;
		else
			m_pFirstDev = pDev;
		m_pSettings = pDev;
	}
	return pDev;
}

void CMainDlg::FillDeviceCombo()
{
	int n = 0;
	CDevice* p = m_pFirstDev;
	::SendMessage(m_combo.m_hWnd, CB_RESETCONTENT, 0, 0);
	BOOL bEnable = FALSE;
	for (; p; p = p->m_pNext)
	{
		if (!(p->m_dwKind & 1))
			bEnable = TRUE;
		if (!::SendMessage(m_btn388.m_hWnd, BM_GETCHECK, 0, 0) || (p->m_dwKind & 1))
		{
			int nIdx = ::SendMessage(m_combo.m_hWnd, CB_ADDSTRING, 0, (LPARAM)p->m_szDesc);
			::SendMessage(m_combo.m_hWnd, CB_SETITEMDATA, nIdx, (LPARAM)p);
			if (n == 0 || p == m_pSettings)
				::SendMessage(m_combo.m_hWnd, CB_SETCURSEL, n, 0);
			n++;
		}
	}
	m_btn388.EnableWindow(bEnable);
}

void CMainDlg::UpdateAllPages()
{
	int n = m_pages.GetSize();
	for (int i = 0; i < n; i++)
	{
		CBaseDlg* p = (CBaseDlg*)m_pages[i];
		if (p)
			p->UpdateControls();
	}
}

void CMainDlg::SaveAllPages()
{
	int n = m_pages.GetSize();
	for (int i = 0; i < n; i++)
	{
		CBaseDlg* p = (CBaseDlg*)m_pages[i];
		if (p)
			p->SaveSettings();
	}
}

void CMainDlg::LoadAllPages()
{
	int n = m_pages.GetSize();
	for (int i = 0; i < n; i++)
	{
		CBaseDlg* p = (CBaseDlg*)m_pages[i];
		if (p)
			p->LoadSettings();
	}
}

void CMainDlg::UpdateModeList()
{
	CMode* pBest;
	int nSel = ::SendMessage(m_combo.m_hWnd, CB_GETCURSEL, 0, 0);
	if (nSel != -1)
	{
		nSel = ::SendMessage(m_combo.m_hWnd, CB_GETITEMDATA, nSel, 0);
		if (nSel != -1)
		{
			m_pSettings = (CDevice*)nSel;
			m_nMode = m_pSettings->m_nMode;
			UpdateAllPages();
			switch (m_nMode)
			{
			case 0:
			{
				SetRadioText(0x408, 0x52, 0x9b, 0, 1);
				SetRadioText(0x409, 0x53, 0x9b, 0, 0);
				SetRadioText(0x40a, 0x54, 0x9b, 0, 0);
				SetRadioText(0x40b, 0x55, 0x9b, 0, 0);
				CheckRadioButton(0x408, 0x40b, 0x408);
				m_pSettings->m_dwFlags &= ~m_pSettings->m_dw10;
				m_pSettings->m_dwFlags |= m_pSettings->m_dw10 & 0x40000;
				int nMin = 0x7fffffff;
				for (CMode* p = m_pSettings->m_pFirstMode; p; p = p->m_pNext)
				{
					if (p->m_dw10)
						m_pSettings->m_pCurMode = p;
					int nArea = p->m_nDepth * p->m_nHeight * p->m_nWidth;
					if (nArea < nMin && p->m_dw10)
					{
						nMin = nArea;
						pBest = p;
					}
				}
				if (pBest)
					m_pSettings->m_pCurMode = pBest;
				break;
			}
			case 1:
			{
				SetRadioText(0x408, 0x52, 0x9b, 0, 0);
				SetRadioText(0x409, 0x53, 0x9b, 0, 1);
				SetRadioText(0x40a, 0x54, 0x9b, 0, 0);
				SetRadioText(0x40b, 0x55, 0x9b, 0, 0);
				CheckRadioButton(0x408, 0x40b, 0x409);
				m_pSettings->m_dwFlags &= ~m_pSettings->m_dw10;
				if (m_pSettings->m_dwFlagsC & 1)
					m_pSettings->m_dwFlags |= m_pSettings->m_dw10 & 0x4000;
				m_pSettings->m_dwFlags |= m_pSettings->m_dw10 & 0x40000;
				int nMin = 0x7fffffff;
				for (CMode* p = m_pSettings->m_pFirstMode; p; p = p->m_pNext)
				{
					if (p->m_dw10)
						m_pSettings->m_pCurMode = p;
					if ((UINT)p->m_nWidth > 0x140)
					{
						int nArea = p->m_nDepth * p->m_nHeight * p->m_nWidth;
						if (nArea < nMin && p->m_dw10)
						{
							nMin = nArea;
							pBest = p;
						}
					}
				}
				if (pBest)
					m_pSettings->m_pCurMode = pBest;
				break;
			}
			case 2:
			{
				// STAND-IN (unknown locals): three unused locals. The operand order of the products below follows the count
				// of names declared before them (period 16, in bands of 8); with 3 to 10 more here this loop gets the exe's order
				int nUnused1, nUnused2, nUnused3;
				SetRadioText(0x408, 0x52, 0x9b, 0, 0);
				SetRadioText(0x409, 0x53, 0x9b, 0, 0);
				SetRadioText(0x40a, 0x54, 0x9b, 0, 1);
				SetRadioText(0x40b, 0x55, 0x9b, 0, 0);
				CheckRadioButton(0x408, 0x40b, 0x40a);
				m_pSettings->m_dwFlags |= m_pSettings->m_dw10;
				if (!(m_pSettings->m_dwFlagsC & 1))
				{
					m_pSettings->m_dwFlags &= ~(m_pSettings->m_dw10 & 0x4000);
					m_pSettings->m_dwFlags &= ~(m_pSettings->m_dw10 & 0x10000);
				}
				int nMax = 0;
				for (CMode* p = m_pSettings->m_pFirstMode; p; p = p->m_pNext)
				{
					if (p->m_dw10)
						m_pSettings->m_pCurMode = p;
					if ((UINT)p->m_nWidth > 0x140 && (UINT)p->m_nWidth < 0x320)
					{
						int nArea = p->m_nDepth * p->m_nHeight * p->m_nWidth;
						if (nArea > nMax && p->m_dw10)
						{
							nMax = nArea;
							pBest = p;
						}
					}
				}
				if (pBest)
					m_pSettings->m_pCurMode = pBest;
				break;
			}
			case 3:
				SetRadioText(0x408, 0x52, 0x9b, 0, 0);
				SetRadioText(0x409, 0x53, 0x9b, 0, 0);
				SetRadioText(0x40a, 0x54, 0x9b, 0, 0);
				SetRadioText(0x40b, 0x55, 0x9b, 0, 1);
				CheckRadioButton(0x408, 0x40b, 0x40b);
				break;
			}
			m_pPageA->m_btn1.SetCheck((m_pSettings->m_dwFlags >> 16) & 1);
			m_pPageA->m_btn2.SetCheck((m_pSettings->m_dwFlags >> 14) & 1);
			FillModeCombo(m_pSettings);
			CString strTitle = m_pApp->m_strProduct + " Video Setup";
			SetWindowText(strTitle);
			if (m_pSettings->m_dwKind & 1)
			{
				m_btn2d4.EnableWindow(TRUE);
				m_btn138.EnableWindow(TRUE);
				GetDlgItem(0x408)->EnableWindow(TRUE);
				GetDlgItem(0x409)->EnableWindow(TRUE);
				GetDlgItem(0x40a)->EnableWindow(TRUE);
				GetDlgItem(0x40b)->EnableWindow(TRUE);
			}
			else
			{
				m_btn2d4.EnableWindow(FALSE);
				m_btn138.EnableWindow(FALSE);
				GetDlgItem(0x408)->EnableWindow(FALSE);
				GetDlgItem(0x409)->EnableWindow(FALSE);
				GetDlgItem(0x40a)->EnableWindow(FALSE);
				GetDlgItem(0x40b)->EnableWindow(FALSE);
			}
			if ((m_pSettings->m_dwKind & 1) && m_nMode == 3)
			{
				m_pPageA->m_combo.EnableWindow(FALSE);
				m_pPageA->m_combo.EnableWindow(TRUE);
				m_pPageA->m_btn1.EnableWindow((m_pSettings->m_dw10 >> 16) & 1);
				m_pPageA->m_btn2.EnableWindow((m_pSettings->m_dw10 >> 14) & 1);
			}
			else
			{
				m_pPageA->m_combo.EnableWindow(FALSE);
				m_pPageA->m_btn1.EnableWindow(FALSE);
				m_pPageA->m_btn2.EnableWindow(FALSE);
			}
		}
	}
}

void CMainDlg::FillModeCombo(CDevice* pDev)
{
	char szText[0x50];
	int n = 0;
	CMode* p = pDev->m_pFirstMode;
	::SendMessage(m_pPageA->m_combo.m_hWnd, CB_RESETCONTENT, 0, 0);
	for (; p; p = p->m_pNext)
	{
		if (p->m_dw10)
		{
			sprintf(szText, "%d x %d %s", p->m_nWidth, p->m_nHeight, (p->m_dwFlags & 1) ? "(ModeX)" : "");
			int nIdx = ::SendMessage(m_pPageA->m_combo.m_hWnd, CB_ADDSTRING, 0, (LPARAM)szText);
			::SendMessage(m_pPageA->m_combo.m_hWnd, CB_SETITEMDATA, nIdx, (LPARAM)p);
			if (p == pDev->m_pCurMode)
				::SendMessage(m_pPageA->m_combo.m_hWnd, CB_SETCURSEL, n, 0);
			n++;
		}
	}
	OnComboSelChange();
}

void CMainDlg::OnComboSelChange()
{
	int nSel = ::SendMessage(m_pPageA->m_combo.m_hWnd, CB_GETCURSEL, 0, 0);
	if (nSel != -1)
	{
		nSel = ::SendMessage(m_pPageA->m_combo.m_hWnd, CB_GETITEMDATA, nSel, 0);
		if (nSel != -1)
		{
			m_pSettings->m_pCurMode = (CMode*)nSel;
			m_pSettings->m_adwMode[0] = m_pSettings->m_pCurMode->m_nWidth;
			m_pSettings->m_adwMode[1] = m_pSettings->m_pCurMode->m_nHeight;
			m_pSettings->m_adwMode[2] = m_pSettings->m_pCurMode->m_nDepth;
			m_pSettings->m_adwMode[3] = m_pSettings->m_pCurMode->m_dwFlags;
		}
	}
}

void CMainDlg::OnDeviceSelChange()
{
	CString str;
	int nSel = ::SendMessage(m_combo.m_hWnd, CB_GETCURSEL, 0, 0);
	if (nSel != -1)
	{
		CDevice* pDev = (CDevice*)::SendMessage(m_combo.m_hWnd, CB_GETITEMDATA, nSel, 0);
		if (pDev != (CDevice*)-1)
		{
			if (pDev->m_dwKind & 1)
			{
				if (pDev->m_dwCaps & 1)
				{
					if (pDev->m_dwFlagsC & 1)
						m_pic.SetTextAndCursor(0x26, 0x91);
					else if ((pDev->m_dwFlagsC & 8) && (pDev->m_dwCaps & 4))
						m_pic.SetTextAndCursor(0x27, 0x91);
					else
						m_pic.SetTextAndCursor(0x28, 0x91);
				}
				else
				{
					m_pic.SetTextAndCursor(0x29, 0x95);
					if (m_str6c < m_pApp->m_str338)
					{
						CString strMore = "\n\n" + m_pApp->m_str33c;
						m_pic.AppendText(strMore);
					}
				}
				if (pDev->m_dwKind & 4)
				{
					CString* pStr = m_pApp->GetStringPtr(0x70);
					CString strNote = "\n\n" + *pStr;
					delete pStr;
					m_pic.AppendText(strNote);
				}
			}
			else
			{
				CString* pStr = m_pApp->GetStringPtr(0x2a);
				str = *pStr;
				delete pStr;
				if (!(pDev->m_dwFlagsC & 0x10))
				{
					pStr = m_pApp->GetStringPtr(0x2b);
					str += *pStr;
					delete pStr;
				}
				if (!(pDev->m_dwFlagsC & 0x80))
				{
					pStr = m_pApp->GetStringPtr(0x2c);
					str += *pStr;
					delete pStr;
				}
				if (!(pDev->m_dwFlagsC & 0x100))
				{
					pStr = m_pApp->GetStringPtr(0x2d);
					str += *pStr;
					delete pStr;
				}
				if (!(pDev->m_dwFlagsC & 0x800))
				{
					pStr = m_pApp->GetStringPtr(0x2e);
					str += *pStr;
					delete pStr;
				}
				m_pic.SetTextAndCursorId(str, 0x7f03);
			}
		}
	}
	UpdateModeList();
}

void CMainDlg::SaveRegistry()
{
	OpenKey(m_pApp->m_strRegistry.GetBuffer(0));
	WriteDevice();
	SaveAllPages();
	CloseKey();
}

void CMainDlg::OnOKClicked()
{
	SaveRegistry();
	CDialog::OnOK();
}

void CMainDlg::OnCancel()
{
	CDialog::OnCancel();
}

void CMainDlg::WriteDevice()
{
	m_blk = *m_pSettings;
	m_blk.m_dwVersion = 0x10005;
	m_blk.m_dwSize = 0xc0;
	DWORD dwValue = m_btn388.GetCheck();
	RegSetValueEx(m_hKey, "Valid", 0, REG_DWORD, (LPBYTE)&dwValue, 4);
	dwValue = m_btn34c.GetCheck();
	if (m_blk.m_dwCaps & 1)
	{
		strcpy(m_blk.m_szSetup, "MRD3DSetupRenderer");
		sprintf(m_blk.m_szDll, "MRd3d%02d%1c.dll", (m_blk.m_dwFlagsC & 8) ? 16 : 8, dwValue ? 'D' : 'R');
	}
	else
	{
		strcpy(m_blk.m_szSetup, "MRGlideSetupRenderer");
		sprintf(m_blk.m_szDll, "MRgld16%1c.dll", dwValue ? 'D' : 'R');
	}
	RegSetValueEx(m_hKey, "Radio", 0, REG_DWORD, (LPBYTE)&m_nMode, 4);
	RegSetValueEx(m_hKey, "Debug", 0, REG_DWORD, (LPBYTE)&dwValue, 4);
	RegSetValueEx(m_hKey, "MR_RENDERER_CORE", 0, REG_BINARY, (LPBYTE)&m_blk, m_blk.m_dwSize);
}

void CMainDlg::ReadRegistry()
{
	m_n70 = 0;
	m_pSettings = m_pFirstDev;
	for (CDevice* pDev = m_pFirstDev; pDev; pDev = pDev->m_pNext)
	{
		CMode* pMode = pDev->m_pFirstMode;
		while (pMode && !pMode->m_dw10)
			pMode = pMode->m_pNext;
		pDev->m_pCurMode = pMode;
	}
	DWORD dw;
	DWORD cb = 4;
	if (RegQueryValueEx(m_hKey, "Valid", 0, 0, (LPBYTE)&dw, &cb) == 0)
		::SendMessage(m_btn388.m_hWnd, BM_SETCHECK, dw, 0);
	else
		::SendMessage(m_btn388.m_hWnd, BM_SETCHECK, 1, 0);
	cb = 4;
	if (RegQueryValueEx(m_hKey, "Debug", 0, 0, (LPBYTE)&dw, &cb) == 0)
		::SendMessage(m_btn34c.m_hWnd, BM_SETCHECK, dw, 0);
	else
		::SendMessage(m_btn34c.m_hWnd, BM_SETCHECK, 0, 0);
	cb = 4;
	if (RegQueryValueEx(m_hKey, "Radio", 0, 0, (LPBYTE)&m_nMode, &cb))
		m_nMode = 0;
	cb = 0xc0;
	if (RegQueryValueEx(m_hKey, "MR_RENDERER_CORE", 0, 0, (LPBYTE)&m_blk, &cb) == 0)
	{
		if (m_blk.m_dwVersion == 0x10005 && m_blk.m_dwSize == cb)
			MatchDevice(&m_blk);
	}
	else
	{
		m_btn310.EnableWindow(FALSE);
		SetWindowPos(&wndTopMost, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE | SWP_NOACTIVATE);
		CDevice* pBest = NULL;
		int nBest = 0;
		for (CDevice* p = m_pFirstDev; p; p = p->m_pNext)
		{
			if (!(p->m_dwKind & 1))
				continue;
			if (p->m_dwCaps & 2)
			{
				pBest = p;
				nBest = 4;
			}
			else if ((p->m_dwFlagsC & 1) && nBest < 3)
			{
				pBest = p;
				nBest = 3;
			}
			else if ((p->m_dwCaps & 4) && nBest < 2)
			{
				pBest = p;
				nBest = 2;
			}
			else if (!(p->m_dwFlagsC & 9) && nBest == 0)
			{
				pBest = p;
				nBest = 1;
			}
		}
		if (pBest)
			m_pSettings = pBest;
		if (nBest <= 2)
			m_n70 = 1;
	}
	m_nMode = m_pSettings->m_nMode;
}

void CMainDlg::MatchDevice(CDevBlock* pBlk)
{
	CDevice* pFound = NULL;
	for (CDevice* p = m_pFirstDev; p; p = p->m_pNext)
	{
		if (p->m_dwCaps == pBlk->m_dwCaps)
		{
			if (!(pBlk->m_dwCaps & 1))
				pFound = p;
			else if (TRUE == SameGuid(p->m_guidDev, pBlk->m_guidDev))
			{
				if (pBlk->m_dw9c)
				{
					if (TRUE == SameGuid(p->m_guidDD, pBlk->m_guidDD))
						pFound = p;
				}
				else if (!p->m_dw9c)
					pFound = p;
			}
		}
	}
	if (pFound)
	{
		pFound->m_nMode = m_nMode;
		DWORD dwFlagsC = pFound->m_dwFlagsC;
		DWORD dw10 = pFound->m_dw10;
		*(CDevBlock*)pFound = *pBlk;
		pFound->m_dwFlagsC = dwFlagsC;
		pFound->m_dw10 = dw10;
		if (pFound->m_dw9c)
			pFound->m_dw9c = (DWORD)pFound + 0xa0;
		m_pSettings = pFound;
		CMode* pMode = pFound->m_pFirstMode;
		if (pMode)
		{
			int nWidth = pFound->m_adwMode[0];
			do
			{
				if (pMode->m_nWidth == nWidth && pMode->m_nHeight == (int)pFound->m_adwMode[1] &&
					pMode->m_nDepth == (int)pFound->m_adwMode[2] && pMode->m_dw10)
					pFound->m_pCurMode = pMode;
				pMode = pMode->m_pNext;
			} while (pMode);
		}
	}
}

BOOL CMainDlg::PreTranslateMessage(MSG* pMsg)
{
	::SendMessage(m_tip.m_hWnd, TTM_RELAYEVENT, 0, (LPARAM)pMsg);
	return CDialog::PreTranslateMessage(pMsg);
}

void CMainDlg::OnId1032Clicked()
{
	m_pic.SetTextAndCursor(0x4d, 0x96);
	m_pSettings->m_nMode = 0;
	UpdateModeList();
}

void CMainDlg::OnId1033Clicked()
{
	m_pic.SetTextAndCursor(0x4e, 0x96);
	m_pSettings->m_nMode = 1;
	UpdateModeList();
}

void CMainDlg::OnId1034Clicked()
{
	m_pic.SetTextAndCursor(0x4f, 0x96);
	m_pSettings->m_nMode = 2;
	UpdateModeList();
}

void CMainDlg::OnId1035Clicked()
{
	m_pic.SetTextAndCursor(0x50, 0x96);
	m_pSettings->m_nMode = 3;
	UpdateModeList();
}

void CMainDlg::OnDestroy()
{
	DeleteObject(m_hObj[0]);
	DeleteObject(m_hObj[1]);
	DeleteObject(m_hObj[2]);
	DeleteObject(m_hObj[3]);
	CDialog::OnDestroy();
}

int CMainDlg::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	CRect rect;
	GetWindowRect(&rect);
	InitDirectDraw();
	EnumDevices();
	SetWindowPos(&wndTop, rect.left, rect.top, rect.Width(), rect.Height(), SWP_FRAMECHANGED);
	if (CDialog::OnCreate(lpCreateStruct) == -1)
		return -1;
	return 0;
}

void CMainDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	ShowCursor(TRUE);
	SetCursor(LoadCursor(NULL, IDC_ARROW));
	Default();
}

void CMainDlg::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	if (pScrollBar == &m_scroll)
	{
		switch (nSBCode)
		{
		case SB_BOTTOM:
			m_pic.SetScroll(0);
			break;
		case SB_TOP:
			m_pic.SetScroll(-1);
			break;
		case SB_THUMBTRACK:
		case SB_THUMBPOSITION:
			m_pic.SetScroll(nPos);
			break;
		case SB_LINEDOWN:
			m_pic.ScrollDown(1);
			break;
		case SB_LINEUP:
			m_pic.ScrollUp(1);
			break;
		case SB_PAGEDOWN:
			m_pic.ScrollDown(10);
			break;
		case SB_PAGEUP:
			m_pic.ScrollUp(10);
			break;
		}
		m_pic.Refresh();
		CDialog::OnVScroll(nSBCode, nPos, pScrollBar);
	}
}

void CMainDlg::SetRadioText(int nID, int nStrID, int nBitmap, int nLeft, int bSel)
{
	int nSize;
	int h;
	CRect rcText;
	CRect rc;
	CBitmap bmp;
	CString str;
	char buf[0x100];
	if (::LoadString(AfxGetInstanceHandle(), nStrID, buf, 0x100))
		str = buf;
	else
	{
		CString* pStr = m_pApp->GetStringPtr(nStrID);
		str = *pStr;
		delete pStr;
	}
	bmp.Attach(::LoadBitmap(AfxGetResourceHandle(), MAKEINTRESOURCE(nBitmap)));
	BITMAP bm;
	::GetObject(bmp.m_hObject, sizeof(BITMAP), &bm);
	HANDLE hImg = ::LoadImage(AfxGetInstanceHandle(), MAKEINTRESOURCE(nBitmap), IMAGE_BITMAP, bm.bmWidth, bm.bmHeight, 0x3000);
	CDC* pDC = GetDC();
	CDC* pMemDC = new CDC;
	pMemDC->CreateCompatibleDC(pDC);
	COLORREF clrText = ::GetSysColor(0x12);
	pMemDC->SetTextColor(clrText);
	nSize = 0x20;
	GetDlgItem(nID)->GetClientRect(&rc);
	if (rc.right < bm.bmWidth)
	{
		rc.left = (bm.bmWidth - rc.right) >> 1;
		rc.right += rc.left;
	}
	rc.left += nLeft;
	if (rc.bottom < bm.bmHeight)
	{
		rc.top = (bm.bmHeight - rc.bottom) >> 1;
		rc.bottom += rc.top;
	}
	rcText = rc;
	CFont* pFont;
	CFont* pOldFont;
	for (;;)
	{
		pFont = new CFont;
		pFont->CreateFont(nSize, 0, 0, 0, 0x2bc, 0, 0, 0, 0, 4, 0x20, 2, 0, "Arial");
		pOldFont = pMemDC->SelectObject(pFont);
		rc = rcText;
		h = pMemDC->DrawText(str, &rc, 0x411);
		if (rc.Width() < rcText.Width() - 10 && h < rcText.Height())
			break;
		nSize--;
		pMemDC->SelectObject(pOldFont);
		delete pFont;
	}
	CBitmap* pOldBmp = pMemDC->SelectObject(CBitmap::FromHandle((HBITMAP)hImg));
	rc.left = 0;
	rc.top = 0;
	rc.right = bm.bmWidth;
	rc.bottom = bm.bmHeight;
	CBrush brush;
	COLORREF clr = ::GetSysColor(0xf);
	pMemDC->SetBkMode(2);
	brush.CreateSolidBrush(clr);
	pMemDC->FillRect(&rc, &brush);
	pMemDC->SetBkMode(1);
	pMemDC->SetMapMode(1);
	int d = (rcText.bottom - h - rcText.top) / 2;
	rcText.top += d;
	rcText.bottom += d;
	pMemDC->DrawText(str, &rcText, 0x11);
	pMemDC->SelectObject(pOldFont);
	delete pFont;
	pMemDC->SelectObject(pOldBmp);
	delete pMemDC;
	ReleaseDC(pDC);
	((CButton*)GetDlgItem(nID))->SetBitmap((HBITMAP)hImg);
}

void CMainDlg::OnRButtonDown(UINT nFlags, CPoint point)
{
}

void CMainDlg::OnTabSelChange(NMHDR* pNMHDR, LRESULT* pResult)
{
	SelectPage(::SendMessage(m_tab.m_hWnd, TCM_GETCURSEL, 0, 0));
	*pResult = 0;
}

void CMainDlg::OnId3Clicked()
{
	SaveRegistry();
	m_pApp->RunSetup();
	EndDialog(0);
}
