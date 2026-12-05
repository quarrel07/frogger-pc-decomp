#ifndef D3D_H
#define D3D_H

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed short s16;
typedef long s32;

struct IDirectDraw;
struct IDirectDraw2;
struct IDirectDrawSurface;
struct IDirectDrawSurface3;
struct IDirectDrawPalette;
struct IDirectDrawClipper;
struct IDirect3D;
struct IDirect3D2;
struct IDirect3DDevice2;
struct IDirect3DTexture;
struct IDirect3DMaterial2;
struct IDirect3DViewport2;
struct IDirect3DLight;
struct IUnknown;
struct _D3DFINDDEVICESEARCH;
struct _D3DFINDDEVICERESULT;
struct _D3DSTATS;
struct _D3DMATRIX;
struct _D3DCLIPSTATUS;
struct IDirectDrawSurface;
struct _DDBLTBATCH;
struct _DDOVERLAYFX;
struct _RGNDATA;
struct IDirect3DMaterial;
struct IDirect3DViewport;
struct _D3DVIEWPORT;

struct _GUID {
    u32 Data1;
    u16 Data2;
    u16 Data3;
    u8 Data4[8];
};

struct _DDCOLORKEY {
    u32 dwColorSpaceLowValue;
    u32 dwColorSpaceHighValue;
};

struct _DDPIXELFORMAT {
    u32 dwSize;
    u32 dwFlags;
    u32 dwFourCC;
    u32 dwRGBBitCount;
    u32 dwRBitMask;
    u32 dwGBitMask;
    u32 dwBBitMask;
    u32 dwRGBAlphaBitMask;
};

struct _DDSCAPS {
    u32 dwCaps;
};

struct _DDSURFACEDESC {
    u32 dwSize;
    u32 dwFlags;
    u32 dwHeight;
    u32 dwWidth;
    s32 lPitch;
    u32 dwBackBufferCount;
    u32 dwMipMapCount;
    u32 dwAlphaBitDepth;
    u32 dwReserved;
    void * lpSurface;
    struct _DDCOLORKEY ddckCKDestOverlay;
    struct _DDCOLORKEY ddckCKDestBlt;
    struct _DDCOLORKEY ddckCKSrcOverlay;
    struct _DDCOLORKEY ddckCKSrcBlt;
    struct _DDPIXELFORMAT ddpfPixelFormat;
    struct _DDSCAPS ddsCaps;
};

struct _DDCAPS {
    u32 dwSize;
    u32 dwCaps;
    u32 dwCaps2;
    u32 dwCKeyCaps;
    u32 dwFXCaps;
    u32 dwFXAlphaCaps;
    u32 dwPalCaps;
    u32 dwSVCaps;
    u32 dwAlphaBltConstBitDepths;
    u32 dwAlphaBltPixelBitDepths;
    u32 dwAlphaBltSurfaceBitDepths;
    u32 dwAlphaOverlayConstBitDepths;
    u32 dwAlphaOverlayPixelBitDepths;
    u32 dwAlphaOverlaySurfaceBitDepths;
    u32 dwZBufferBitDepths;
    u32 dwVidMemTotal;
    u32 dwVidMemFree;
    u32 dwMaxVisibleOverlays;
    u32 dwCurrVisibleOverlays;
    u32 dwNumFourCCCodes;
    u32 dwAlignBoundarySrc;
    u32 dwAlignSizeSrc;
    u32 dwAlignBoundaryDest;
    u32 dwAlignSizeDest;
    u32 dwAlignStrideAlign;
    u32 dwRops[8];
    struct _DDSCAPS ddsCaps;
    u32 dwMinOverlayStretch;
    u32 dwMaxOverlayStretch;
    u32 dwMinLiveVideoStretch;
    u32 dwMaxLiveVideoStretch;
    u32 dwMinHwCodecStretch;
    u32 dwMaxHwCodecStretch;
    u32 dwReserved1;
    u32 dwReserved2;
    u32 dwReserved3;
    u32 dwSVBCaps;
    u32 dwSVBCKeyCaps;
    u32 dwSVBFXCaps;
    u32 dwSVBRops[8];
    u32 dwVSBCaps;
    u32 dwVSBCKeyCaps;
    u32 dwVSBFXCaps;
    u32 dwVSBRops[8];
    u32 dwSSBCaps;
    u32 dwSSBCKeyCaps;
    u32 dwSSBFXCaps;
    u32 dwSSBRops[8];
    u32 dwMaxVideoPorts;
    u32 dwCurrVideoPorts;
    u32 dwSVBCaps2;
    u32 dwNLVBCaps;
    u32 dwNLVBCaps2;
    u32 dwNLVBCKeyCaps;
    u32 dwNLVBFXCaps;
    u32 dwNLVBRops[8];
};

struct _DDBLTFX {
    u32 dwSize;
    u32 dwDDFX;
    u32 dwROP;
    u32 dwDDROP;
    u32 dwRotationAngle;
    u32 dwZBufferOpCode;
    u32 dwZBufferLow;
    u32 dwZBufferHigh;
    u32 dwZBufferBaseDest;
    u32 dwZDestConstBitDepth;
    u32 dwZDestConst;
    u32 dwZSrcConstBitDepth;
    u32 dwZSrcConst;
    u32 dwAlphaEdgeBlendBitDepth;
    u32 dwAlphaEdgeBlend;
    u32 dwReserved;
    u32 dwAlphaDestConstBitDepth;
    u32 dwAlphaDestConst;
    u32 dwAlphaSrcConstBitDepth;
    u32 dwAlphaSrcConst;
    u32 dwFillColor;
    struct _DDCOLORKEY ddckDestColorkey;
    struct _DDCOLORKEY ddckSrcColorkey;
};

struct _D3DVIEWPORT2 {
    u32 dwSize;
    u32 dwX;
    u32 dwY;
    u32 dwWidth;
    u32 dwHeight;
    float dvClipX;
    float dvClipY;
    float dvClipWidth;
    float dvClipHeight;
    float dvMinZ;
    float dvMaxZ;
};

struct _D3DCOLORVALUE {
    float r;
    float g;
    float b;
    float a;
};

struct _D3DMATERIAL {
    u32 dwSize;
    struct _D3DCOLORVALUE diffuse;
    struct _D3DCOLORVALUE ambient;
    struct _D3DCOLORVALUE specular;
    struct _D3DCOLORVALUE emissive;
    float power;
    u32 hTexture;
    u32 dwRampSize;
};

struct _D3DTRANSFORMCAPS {
    u32 dwSize;
    u32 dwCaps;
};

struct _D3DLIGHTINGCAPS {
    u32 dwSize;
    u32 dwCaps;
    u32 dwLightingModel;
    u32 dwNumLights;
};

struct _D3DPrimCaps {
    u32 dwSize;
    u32 dwMiscCaps;
    u32 dwRasterCaps;
    u32 dwZCmpCaps;
    u32 dwSrcBlendCaps;
    u32 dwDestBlendCaps;
    u32 dwAlphaCmpCaps;
    u32 dwShadeCaps;
    u32 dwTextureCaps;
    u32 dwTextureFilterCaps;
    u32 dwTextureBlendCaps;
    u32 dwTextureAddressCaps;
    u32 dwStippleWidth;
    u32 dwStippleHeight;
};

struct _D3DDeviceDesc {
    u32 dwSize;
    u32 dwFlags;
    u32 dcmColorModel;
    u32 dwDevCaps;
    struct _D3DTRANSFORMCAPS dtcTransformCaps;
    s32 bClipping;
    struct _D3DLIGHTINGCAPS dlcLightingCaps;
    struct _D3DPrimCaps dpcLineCaps;
    struct _D3DPrimCaps dpcTriCaps;
    u32 dwDeviceRenderBitDepth;
    u32 dwDeviceZBufferBitDepth;
    u32 dwMaxBufferSize;
    u32 dwMaxVertexCount;
    u32 dwMinTextureWidth;
    u32 dwMinTextureHeight;
    u32 dwMaxTextureWidth;
    u32 dwMaxTextureHeight;
    u32 dwMinStippleWidth;
    u32 dwMaxStippleWidth;
    u32 dwMinStippleHeight;
    u32 dwMaxStippleHeight;
};

struct _D3DRECT {
    s32 x1;
    s32 y1;
    s32 x2;
    s32 y2;
};

struct tagRECT {
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
};

struct tagPALETTEENTRY {
    u8 peRed;
    u8 peGreen;
    u8 peBlue;
    u8 peFlags;
};

struct tagBITMAP {
    s32 bmType;
    s32 bmWidth;
    s32 bmHeight;
    s32 bmWidthBytes;
    u16 bmPlanes;
    u16 bmBitsPixel;
    void * bmBits;
};

struct tagBITMAPINFOHEADER {
    u32 biSize;
    s32 biWidth;
    s32 biHeight;
    u16 biPlanes;
    u16 biBitCount;
    u32 biCompression;
    u32 biSizeImage;
    s32 biXPelsPerMeter;
    s32 biYPelsPerMeter;
    u32 biClrUsed;
    u32 biClrImportant;
};

struct tagRGBQUAD {
    u8 rgbBlue;
    u8 rgbGreen;
    u8 rgbRed;
    u8 rgbReserved;
};

struct IDirectDraw2Vtbl {
    s32 (__stdcall *QueryInterface)(struct IDirectDraw2 *, struct _GUID *, void **);
    u32 (__stdcall *AddRef)(struct IDirectDraw2 *);
    u32 (__stdcall *Release)(struct IDirectDraw2 *);
    s32 (__stdcall *Compact)(struct IDirectDraw2 *);
    s32 (__stdcall *CreateClipper)(struct IDirectDraw2 *, u32, struct IDirectDrawClipper **, struct IUnknown *);
    s32 (__stdcall *CreatePalette)(struct IDirectDraw2 *, u32, struct tagPALETTEENTRY *, struct IDirectDrawPalette **, struct IUnknown *);
    s32 (__stdcall *CreateSurface)(struct IDirectDraw2 *, struct _DDSURFACEDESC *, struct IDirectDrawSurface **, struct IUnknown *);
    s32 (__stdcall *DuplicateSurface)(struct IDirectDraw2 *, struct IDirectDrawSurface *, struct IDirectDrawSurface **);
    s32 (__stdcall *EnumDisplayModes)(struct IDirectDraw2 *, u32, struct _DDSURFACEDESC *, void *, void *);
    s32 (__stdcall *EnumSurfaces)(struct IDirectDraw2 *, u32, struct _DDSURFACEDESC *, void *, void *);
    s32 (__stdcall *FlipToGDISurface)(struct IDirectDraw2 *);
    s32 (__stdcall *GetCaps)(struct IDirectDraw2 *, struct _DDCAPS *, struct _DDCAPS *);
    s32 (__stdcall *GetDisplayMode)(struct IDirectDraw2 *, struct _DDSURFACEDESC *);
    s32 (__stdcall *GetFourCCCodes)(struct IDirectDraw2 *, u32 *, u32 *);
    s32 (__stdcall *GetGDISurface)(struct IDirectDraw2 *, struct IDirectDrawSurface **);
    s32 (__stdcall *GetMonitorFrequency)(struct IDirectDraw2 *, u32 *);
    s32 (__stdcall *GetScanLine)(struct IDirectDraw2 *, u32 *);
    s32 (__stdcall *GetVerticalBlankStatus)(struct IDirectDraw2 *, s32 *);
    s32 (__stdcall *Initialize)(struct IDirectDraw2 *, struct _GUID *);
    s32 (__stdcall *RestoreDisplayMode)(struct IDirectDraw2 *);
    s32 (__stdcall *SetCooperativeLevel)(struct IDirectDraw2 *, void *, u32);
    s32 (__stdcall *SetDisplayMode)(struct IDirectDraw2 *, u32, u32, u32, u32, u32);
    s32 (__stdcall *WaitForVerticalBlank)(struct IDirectDraw2 *, u32, void *);
    s32 (__stdcall *GetAvailableVidMem)(struct IDirectDraw2 *, struct _DDSCAPS *, u32 *, u32 *);
};

struct IDirectDraw2 {
    struct IDirectDraw2Vtbl * lpVtbl;
};

struct IDirectDrawVtbl {
    s32 (__stdcall *QueryInterface)(struct IDirectDraw *, struct _GUID *, void **);
    u32 (__stdcall *AddRef)(struct IDirectDraw *);
    u32 (__stdcall *Release)(struct IDirectDraw *);
    s32 (__stdcall *Compact)(struct IDirectDraw *);
    s32 (__stdcall *CreateClipper)(struct IDirectDraw *, u32, struct IDirectDrawClipper **, struct IUnknown *);
    s32 (__stdcall *CreatePalette)(struct IDirectDraw *, u32, struct tagPALETTEENTRY *, struct IDirectDrawPalette **, struct IUnknown *);
    s32 (__stdcall *CreateSurface)(struct IDirectDraw *, struct _DDSURFACEDESC *, struct IDirectDrawSurface **, struct IUnknown *);
    s32 (__stdcall *DuplicateSurface)(struct IDirectDraw *, struct IDirectDrawSurface *, struct IDirectDrawSurface **);
    s32 (__stdcall *EnumDisplayModes)(struct IDirectDraw *, u32, struct _DDSURFACEDESC *, void *, void *);
    s32 (__stdcall *EnumSurfaces)(struct IDirectDraw *, u32, struct _DDSURFACEDESC *, void *, void *);
    s32 (__stdcall *FlipToGDISurface)(struct IDirectDraw *);
    s32 (__stdcall *GetCaps)(struct IDirectDraw *, struct _DDCAPS *, struct _DDCAPS *);
    s32 (__stdcall *GetDisplayMode)(struct IDirectDraw *, struct _DDSURFACEDESC *);
    s32 (__stdcall *GetFourCCCodes)(struct IDirectDraw *, u32 *, u32 *);
    s32 (__stdcall *GetGDISurface)(struct IDirectDraw *, struct IDirectDrawSurface **);
    s32 (__stdcall *GetMonitorFrequency)(struct IDirectDraw *, u32 *);
    s32 (__stdcall *GetScanLine)(struct IDirectDraw *, u32 *);
    s32 (__stdcall *GetVerticalBlankStatus)(struct IDirectDraw *, s32 *);
    s32 (__stdcall *Initialize)(struct IDirectDraw *, struct _GUID *);
    s32 (__stdcall *RestoreDisplayMode)(struct IDirectDraw *);
    s32 (__stdcall *SetCooperativeLevel)(struct IDirectDraw *, void *, u32);
    s32 (__stdcall *SetDisplayMode)(struct IDirectDraw *, u32, u32, u32);
    s32 (__stdcall *WaitForVerticalBlank)(struct IDirectDraw *, u32, void *);
};

struct IDirectDraw {
    struct IDirectDrawVtbl * lpVtbl;
};

struct IDirectDrawSurfaceVtbl {
    s32 (__stdcall *QueryInterface)(struct IDirectDrawSurface *, struct _GUID *, void **);
    u32 (__stdcall *AddRef)(struct IDirectDrawSurface *);
    u32 (__stdcall *Release)(struct IDirectDrawSurface *);
    s32 (__stdcall *AddAttachedSurface)(struct IDirectDrawSurface *, struct IDirectDrawSurface *);
    s32 (__stdcall *AddOverlayDirtyRect)(struct IDirectDrawSurface *, struct tagRECT *);
    s32 (__stdcall *Blt)(struct IDirectDrawSurface *, struct tagRECT *, struct IDirectDrawSurface *, struct tagRECT *, u32, struct _DDBLTFX *);
    s32 (__stdcall *BltBatch)(struct IDirectDrawSurface *, struct _DDBLTBATCH *, u32, u32);
    s32 (__stdcall *BltFast)(struct IDirectDrawSurface *, u32, u32, struct IDirectDrawSurface *, struct tagRECT *, u32);
    s32 (__stdcall *DeleteAttachedSurface)(struct IDirectDrawSurface *, u32, struct IDirectDrawSurface *);
    s32 (__stdcall *EnumAttachedSurfaces)(struct IDirectDrawSurface *, void *, void *);
    s32 (__stdcall *EnumOverlayZOrders)(struct IDirectDrawSurface *, u32, void *, void *);
    s32 (__stdcall *Flip)(struct IDirectDrawSurface *, struct IDirectDrawSurface *, u32);
    s32 (__stdcall *GetAttachedSurface)(struct IDirectDrawSurface *, struct _DDSCAPS *, struct IDirectDrawSurface **);
    s32 (__stdcall *GetBltStatus)(struct IDirectDrawSurface *, u32);
    s32 (__stdcall *GetCaps)(struct IDirectDrawSurface *, struct _DDSCAPS *);
    s32 (__stdcall *GetClipper)(struct IDirectDrawSurface *, struct IDirectDrawClipper **);
    s32 (__stdcall *GetColorKey)(struct IDirectDrawSurface *, u32, struct _DDCOLORKEY *);
    s32 (__stdcall *GetDC)(struct IDirectDrawSurface *, void **);
    s32 (__stdcall *GetFlipStatus)(struct IDirectDrawSurface *, u32);
    s32 (__stdcall *GetOverlayPosition)(struct IDirectDrawSurface *, s32 *, s32 *);
    s32 (__stdcall *GetPalette)(struct IDirectDrawSurface *, struct IDirectDrawPalette **);
    s32 (__stdcall *GetPixelFormat)(struct IDirectDrawSurface *, struct _DDPIXELFORMAT *);
    s32 (__stdcall *GetSurfaceDesc)(struct IDirectDrawSurface *, struct _DDSURFACEDESC *);
    s32 (__stdcall *Initialize)(struct IDirectDrawSurface *, struct IDirectDraw *, struct _DDSURFACEDESC *);
    s32 (__stdcall *IsLost)(struct IDirectDrawSurface *);
    s32 (__stdcall *Lock)(struct IDirectDrawSurface *, struct tagRECT *, struct _DDSURFACEDESC *, u32, void *);
    s32 (__stdcall *ReleaseDC)(struct IDirectDrawSurface *, void *);
    s32 (__stdcall *Restore)(struct IDirectDrawSurface *);
    s32 (__stdcall *SetClipper)(struct IDirectDrawSurface *, struct IDirectDrawClipper *);
    s32 (__stdcall *SetColorKey)(struct IDirectDrawSurface *, u32, struct _DDCOLORKEY *);
    s32 (__stdcall *SetOverlayPosition)(struct IDirectDrawSurface *, s32, s32);
    s32 (__stdcall *SetPalette)(struct IDirectDrawSurface *, struct IDirectDrawPalette *);
    s32 (__stdcall *Unlock)(struct IDirectDrawSurface *, void *);
    s32 (__stdcall *UpdateOverlay)(struct IDirectDrawSurface *, struct tagRECT *, struct IDirectDrawSurface *, struct tagRECT *, u32, struct _DDOVERLAYFX *);
    s32 (__stdcall *UpdateOverlayDisplay)(struct IDirectDrawSurface *, u32);
    s32 (__stdcall *UpdateOverlayZOrder)(struct IDirectDrawSurface *, u32, struct IDirectDrawSurface *);
};

struct IDirectDrawSurface {
    struct IDirectDrawSurfaceVtbl * lpVtbl;
};

struct IDirectDrawSurface3Vtbl {
    s32 (__stdcall *QueryInterface)(struct IDirectDrawSurface3 *, struct _GUID *, void **);
    u32 (__stdcall *AddRef)(struct IDirectDrawSurface3 *);
    u32 (__stdcall *Release)(struct IDirectDrawSurface3 *);
    s32 (__stdcall *AddAttachedSurface)(struct IDirectDrawSurface3 *, struct IDirectDrawSurface3 *);
    s32 (__stdcall *AddOverlayDirtyRect)(struct IDirectDrawSurface3 *, struct tagRECT *);
    s32 (__stdcall *Blt)(struct IDirectDrawSurface3 *, struct tagRECT *, struct IDirectDrawSurface3 *, struct tagRECT *, u32, struct _DDBLTFX *);
    s32 (__stdcall *BltBatch)(struct IDirectDrawSurface3 *, struct _DDBLTBATCH *, u32, u32);
    s32 (__stdcall *BltFast)(struct IDirectDrawSurface3 *, u32, u32, struct IDirectDrawSurface3 *, struct tagRECT *, u32);
    s32 (__stdcall *DeleteAttachedSurface)(struct IDirectDrawSurface3 *, u32, struct IDirectDrawSurface3 *);
    s32 (__stdcall *EnumAttachedSurfaces)(struct IDirectDrawSurface3 *, void *, void *);
    s32 (__stdcall *EnumOverlayZOrders)(struct IDirectDrawSurface3 *, u32, void *, void *);
    s32 (__stdcall *Flip)(struct IDirectDrawSurface3 *, struct IDirectDrawSurface3 *, u32);
    s32 (__stdcall *GetAttachedSurface)(struct IDirectDrawSurface3 *, struct _DDSCAPS *, struct IDirectDrawSurface3 **);
    s32 (__stdcall *GetBltStatus)(struct IDirectDrawSurface3 *, u32);
    s32 (__stdcall *GetCaps)(struct IDirectDrawSurface3 *, struct _DDSCAPS *);
    s32 (__stdcall *GetClipper)(struct IDirectDrawSurface3 *, struct IDirectDrawClipper **);
    s32 (__stdcall *GetColorKey)(struct IDirectDrawSurface3 *, u32, struct _DDCOLORKEY *);
    s32 (__stdcall *GetDC)(struct IDirectDrawSurface3 *, void **);
    s32 (__stdcall *GetFlipStatus)(struct IDirectDrawSurface3 *, u32);
    s32 (__stdcall *GetOverlayPosition)(struct IDirectDrawSurface3 *, s32 *, s32 *);
    s32 (__stdcall *GetPalette)(struct IDirectDrawSurface3 *, struct IDirectDrawPalette **);
    s32 (__stdcall *GetPixelFormat)(struct IDirectDrawSurface3 *, struct _DDPIXELFORMAT *);
    s32 (__stdcall *GetSurfaceDesc)(struct IDirectDrawSurface3 *, struct _DDSURFACEDESC *);
    s32 (__stdcall *Initialize)(struct IDirectDrawSurface3 *, struct IDirectDraw *, struct _DDSURFACEDESC *);
    s32 (__stdcall *IsLost)(struct IDirectDrawSurface3 *);
    s32 (__stdcall *Lock)(struct IDirectDrawSurface3 *, struct tagRECT *, struct _DDSURFACEDESC *, u32, void *);
    s32 (__stdcall *ReleaseDC)(struct IDirectDrawSurface3 *, void *);
    s32 (__stdcall *Restore)(struct IDirectDrawSurface3 *);
    s32 (__stdcall *SetClipper)(struct IDirectDrawSurface3 *, struct IDirectDrawClipper *);
    s32 (__stdcall *SetColorKey)(struct IDirectDrawSurface3 *, u32, struct _DDCOLORKEY *);
    s32 (__stdcall *SetOverlayPosition)(struct IDirectDrawSurface3 *, s32, s32);
    s32 (__stdcall *SetPalette)(struct IDirectDrawSurface3 *, struct IDirectDrawPalette *);
    s32 (__stdcall *Unlock)(struct IDirectDrawSurface3 *, void *);
    s32 (__stdcall *UpdateOverlay)(struct IDirectDrawSurface3 *, struct tagRECT *, struct IDirectDrawSurface3 *, struct tagRECT *, u32, struct _DDOVERLAYFX *);
    s32 (__stdcall *UpdateOverlayDisplay)(struct IDirectDrawSurface3 *, u32);
    s32 (__stdcall *UpdateOverlayZOrder)(struct IDirectDrawSurface3 *, u32, struct IDirectDrawSurface3 *);
    s32 (__stdcall *GetDDInterface)(struct IDirectDrawSurface3 *, void **);
    s32 (__stdcall *PageLock)(struct IDirectDrawSurface3 *, u32);
    s32 (__stdcall *PageUnlock)(struct IDirectDrawSurface3 *, u32);
    s32 (__stdcall *SetSurfaceDesc)(struct IDirectDrawSurface3 *, struct _DDSURFACEDESC *, u32);
};

struct IDirectDrawSurface3 {
    struct IDirectDrawSurface3Vtbl * lpVtbl;
};

struct IDirectDrawPaletteVtbl {
    s32 (__stdcall *QueryInterface)(struct IDirectDrawPalette *, struct _GUID *, void **);
    u32 (__stdcall *AddRef)(struct IDirectDrawPalette *);
    u32 (__stdcall *Release)(struct IDirectDrawPalette *);
    s32 (__stdcall *GetCaps)(struct IDirectDrawPalette *, u32 *);
    s32 (__stdcall *GetEntries)(struct IDirectDrawPalette *, u32, u32, u32, struct tagPALETTEENTRY *);
    s32 (__stdcall *Initialize)(struct IDirectDrawPalette *, struct IDirectDraw *, u32, struct tagPALETTEENTRY *);
    s32 (__stdcall *SetEntries)(struct IDirectDrawPalette *, u32, u32, u32, struct tagPALETTEENTRY *);
};

struct IDirectDrawPalette {
    struct IDirectDrawPaletteVtbl * lpVtbl;
};

struct IDirectDrawClipperVtbl {
    s32 (__stdcall *QueryInterface)(struct IDirectDrawClipper *, struct _GUID *, void **);
    u32 (__stdcall *AddRef)(struct IDirectDrawClipper *);
    u32 (__stdcall *Release)(struct IDirectDrawClipper *);
    s32 (__stdcall *GetClipList)(struct IDirectDrawClipper *, struct tagRECT *, struct _RGNDATA *, u32 *);
    s32 (__stdcall *GetHWnd)(struct IDirectDrawClipper *, void **);
    s32 (__stdcall *Initialize)(struct IDirectDrawClipper *, struct IDirectDraw *, u32);
    s32 (__stdcall *IsClipListChanged)(struct IDirectDrawClipper *, s32 *);
    s32 (__stdcall *SetClipList)(struct IDirectDrawClipper *, struct _RGNDATA *, u32);
    s32 (__stdcall *SetHWnd)(struct IDirectDrawClipper *, u32, void *);
};

struct IDirectDrawClipper {
    struct IDirectDrawClipperVtbl * lpVtbl;
};

struct IDirect3DVtbl {
    s32 (__stdcall *QueryInterface)(struct IDirect3D *, struct _GUID *, void **);
    u32 (__stdcall *AddRef)(struct IDirect3D *);
    u32 (__stdcall *Release)(struct IDirect3D *);
    s32 (__stdcall *Initialize)(struct IDirect3D *, struct _GUID *);
    s32 (__stdcall *EnumDevices)(struct IDirect3D *, void *, void *);
    s32 (__stdcall *CreateLight)(struct IDirect3D *, struct IDirect3DLight **, struct IUnknown *);
    s32 (__stdcall *CreateMaterial)(struct IDirect3D *, struct IDirect3DMaterial **, struct IUnknown *);
    s32 (__stdcall *CreateViewport)(struct IDirect3D *, struct IDirect3DViewport **, struct IUnknown *);
    s32 (__stdcall *FindDevice)(struct IDirect3D *, struct _D3DFINDDEVICESEARCH *, struct _D3DFINDDEVICERESULT *);
};

struct IDirect3D {
    struct IDirect3DVtbl * lpVtbl;
};

struct IDirect3D2Vtbl {
    s32 (__stdcall *QueryInterface)(struct IDirect3D2 *, struct _GUID *, void **);
    u32 (__stdcall *AddRef)(struct IDirect3D2 *);
    u32 (__stdcall *Release)(struct IDirect3D2 *);
    s32 (__stdcall *EnumDevices)(struct IDirect3D2 *, void *, void *);
    s32 (__stdcall *CreateLight)(struct IDirect3D2 *, struct IDirect3DLight **, struct IUnknown *);
    s32 (__stdcall *CreateMaterial)(struct IDirect3D2 *, struct IDirect3DMaterial2 **, struct IUnknown *);
    s32 (__stdcall *CreateViewport)(struct IDirect3D2 *, struct IDirect3DViewport2 **, struct IUnknown *);
    s32 (__stdcall *FindDevice)(struct IDirect3D2 *, struct _D3DFINDDEVICESEARCH *, struct _D3DFINDDEVICERESULT *);
    s32 (__stdcall *CreateDevice)(struct IDirect3D2 *, struct _GUID *, struct IDirectDrawSurface *, struct IDirect3DDevice2 **);
};

struct IDirect3D2 {
    struct IDirect3D2Vtbl * lpVtbl;
};

struct IDirect3DDeviceVtbl {
    s32 (__stdcall *QueryInterface)(struct IDirect3DDevice *, struct _GUID *, void **);
    u32 (__stdcall *AddRef)(struct IDirect3DDevice *);
    u32 (__stdcall *Release)(struct IDirect3DDevice *);
    s32 (__stdcall *Initialize)(struct IDirect3DDevice *, struct IDirect3D *, struct _GUID *, struct _D3DDeviceDesc *);
    s32 (__stdcall *GetCaps)(struct IDirect3DDevice *, struct _D3DDeviceDesc *, struct _D3DDeviceDesc *);
    s32 (__stdcall *SwapTextureHandles)(struct IDirect3DDevice *, struct IDirect3DTexture *, struct IDirect3DTexture *);
    s32 (__stdcall *CreateExecuteBuffer)(struct IDirect3DDevice *, struct _D3DExecuteBufferDesc *, struct IDirect3DExecuteBuffer **, struct IUnknown *);
    s32 (__stdcall *GetStats)(struct IDirect3DDevice *, struct _D3DSTATS *);
    s32 (__stdcall *Execute)(struct IDirect3DDevice *, struct IDirect3DExecuteBuffer *, struct IDirect3DViewport *, u32);
    s32 (__stdcall *AddViewport)(struct IDirect3DDevice *, struct IDirect3DViewport *);
    s32 (__stdcall *DeleteViewport)(struct IDirect3DDevice *, struct IDirect3DViewport *);
    s32 (__stdcall *NextViewport)(struct IDirect3DDevice *, struct IDirect3DViewport *, struct IDirect3DViewport **, u32);
    s32 (__stdcall *Pick)(struct IDirect3DDevice *, struct IDirect3DExecuteBuffer *, struct IDirect3DViewport *, u32, struct _D3DRECT *);
    s32 (__stdcall *GetPickRecords)(struct IDirect3DDevice *, u32 *, struct _D3DPICKRECORD *);
    s32 (__stdcall *EnumTextureFormats)(struct IDirect3DDevice *, void *, void *);
    s32 (__stdcall *CreateMatrix)(struct IDirect3DDevice *, u32 *);
    s32 (__stdcall *SetMatrix)(struct IDirect3DDevice *, u32, struct _D3DMATRIX *);
    s32 (__stdcall *GetMatrix)(struct IDirect3DDevice *, u32, struct _D3DMATRIX *);
    s32 (__stdcall *DeleteMatrix)(struct IDirect3DDevice *, u32);
    s32 (__stdcall *BeginScene)(struct IDirect3DDevice *);
    s32 (__stdcall *EndScene)(struct IDirect3DDevice *);
    s32 (__stdcall *GetDirect3D)(struct IDirect3DDevice *, struct IDirect3D **);
};

struct IDirect3DDevice {
    struct IDirect3DDeviceVtbl * lpVtbl;
};

struct IDirect3DDevice2Vtbl {
    s32 (__stdcall *QueryInterface)(struct IDirect3DDevice2 *, struct _GUID *, void **);
    u32 (__stdcall *AddRef)(struct IDirect3DDevice2 *);
    u32 (__stdcall *Release)(struct IDirect3DDevice2 *);
    s32 (__stdcall *GetCaps)(struct IDirect3DDevice2 *, struct _D3DDeviceDesc *, struct _D3DDeviceDesc *);
    s32 (__stdcall *SwapTextureHandles)(struct IDirect3DDevice2 *, struct IDirect3DTexture2 *, struct IDirect3DTexture2 *);
    s32 (__stdcall *GetStats)(struct IDirect3DDevice2 *, struct _D3DSTATS *);
    s32 (__stdcall *AddViewport)(struct IDirect3DDevice2 *, struct IDirect3DViewport2 *);
    s32 (__stdcall *DeleteViewport)(struct IDirect3DDevice2 *, struct IDirect3DViewport2 *);
    s32 (__stdcall *NextViewport)(struct IDirect3DDevice2 *, struct IDirect3DViewport2 *, struct IDirect3DViewport2 **, u32);
    s32 (__stdcall *EnumTextureFormats)(struct IDirect3DDevice2 *, void *, void *);
    s32 (__stdcall *BeginScene)(struct IDirect3DDevice2 *);
    s32 (__stdcall *EndScene)(struct IDirect3DDevice2 *);
    s32 (__stdcall *GetDirect3D)(struct IDirect3DDevice2 *, struct IDirect3D2 **);
    s32 (__stdcall *SetCurrentViewport)(struct IDirect3DDevice2 *, struct IDirect3DViewport2 *);
    s32 (__stdcall *GetCurrentViewport)(struct IDirect3DDevice2 *, struct IDirect3DViewport2 **);
    s32 (__stdcall *SetRenderTarget)(struct IDirect3DDevice2 *, struct IDirectDrawSurface *, u32);
    s32 (__stdcall *GetRenderTarget)(struct IDirect3DDevice2 *, struct IDirectDrawSurface **);
    s32 (__stdcall *Begin)(struct IDirect3DDevice2 *, s32, s32, u32);
    s32 (__stdcall *BeginIndexed)(struct IDirect3DDevice2 *, s32, s32, void *, u32, u32);
    s32 (__stdcall *Vertex)(struct IDirect3DDevice2 *, void *);
    s32 (__stdcall *Index)(struct IDirect3DDevice2 *, u16);
    s32 (__stdcall *End)(struct IDirect3DDevice2 *, u32);
    s32 (__stdcall *GetRenderState)(struct IDirect3DDevice2 *, s32, u32 *);
    s32 (__stdcall *SetRenderState)(struct IDirect3DDevice2 *, s32, u32);
    s32 (__stdcall *GetLightState)(struct IDirect3DDevice2 *, s32, u32 *);
    s32 (__stdcall *SetLightState)(struct IDirect3DDevice2 *, s32, u32);
    s32 (__stdcall *SetTransform)(struct IDirect3DDevice2 *, s32, struct _D3DMATRIX *);
    s32 (__stdcall *GetTransform)(struct IDirect3DDevice2 *, s32, struct _D3DMATRIX *);
    s32 (__stdcall *MultiplyTransform)(struct IDirect3DDevice2 *, s32, struct _D3DMATRIX *);
    s32 (__stdcall *DrawPrimitive)(struct IDirect3DDevice2 *, s32, s32, void *, u32, u32);
    s32 (__stdcall *DrawIndexedPrimitive)(struct IDirect3DDevice2 *, s32, s32, void *, u32, u16 *, u32, u32);
    s32 (__stdcall *SetClipStatus)(struct IDirect3DDevice2 *, struct _D3DCLIPSTATUS *);
    s32 (__stdcall *GetClipStatus)(struct IDirect3DDevice2 *, struct _D3DCLIPSTATUS *);
};

struct IDirect3DDevice2 {
    struct IDirect3DDevice2Vtbl * lpVtbl;
};

struct IDirect3DTextureVtbl {
    s32 (__stdcall *QueryInterface)(struct IDirect3DTexture *, struct _GUID *, void **);
    u32 (__stdcall *AddRef)(struct IDirect3DTexture *);
    u32 (__stdcall *Release)(struct IDirect3DTexture *);
    s32 (__stdcall *Initialize)(struct IDirect3DTexture *, struct IDirect3DDevice *, struct IDirectDrawSurface *);
    s32 (__stdcall *GetHandle)(struct IDirect3DTexture *, struct IDirect3DDevice *, u32 *);
    s32 (__stdcall *PaletteChanged)(struct IDirect3DTexture *, u32, u32);
    s32 (__stdcall *Load)(struct IDirect3DTexture *, struct IDirect3DTexture *);
    s32 (__stdcall *Unload)(struct IDirect3DTexture *);
};

struct IDirect3DTexture {
    struct IDirect3DTextureVtbl * lpVtbl;
};

struct IDirect3DMaterial2Vtbl {
    s32 (__stdcall *QueryInterface)(struct IDirect3DMaterial2 *, struct _GUID *, void **);
    u32 (__stdcall *AddRef)(struct IDirect3DMaterial2 *);
    u32 (__stdcall *Release)(struct IDirect3DMaterial2 *);
    s32 (__stdcall *SetMaterial)(struct IDirect3DMaterial2 *, struct _D3DMATERIAL *);
    s32 (__stdcall *GetMaterial)(struct IDirect3DMaterial2 *, struct _D3DMATERIAL *);
    s32 (__stdcall *GetHandle)(struct IDirect3DMaterial2 *, struct IDirect3DDevice2 *, u32 *);
};

struct IDirect3DMaterial2 {
    struct IDirect3DMaterial2Vtbl * lpVtbl;
};

struct IDirect3DViewport2Vtbl {
    s32 (__stdcall *QueryInterface)(struct IDirect3DViewport2 *, struct _GUID *, void **);
    u32 (__stdcall *AddRef)(struct IDirect3DViewport2 *);
    u32 (__stdcall *Release)(struct IDirect3DViewport2 *);
    s32 (__stdcall *Initialize)(struct IDirect3DViewport2 *, struct IDirect3D *);
    s32 (__stdcall *GetViewport)(struct IDirect3DViewport2 *, struct _D3DVIEWPORT *);
    s32 (__stdcall *SetViewport)(struct IDirect3DViewport2 *, struct _D3DVIEWPORT *);
    s32 (__stdcall *TransformVertices)(struct IDirect3DViewport2 *, u32, struct _D3DTRANSFORMDATA *, u32, u32 *);
    s32 (__stdcall *LightElements)(struct IDirect3DViewport2 *, u32, struct _D3DLIGHTDATA *);
    s32 (__stdcall *SetBackground)(struct IDirect3DViewport2 *, u32);
    s32 (__stdcall *GetBackground)(struct IDirect3DViewport2 *, u32 *, s32 *);
    s32 (__stdcall *SetBackgroundDepth)(struct IDirect3DViewport2 *, struct IDirectDrawSurface *);
    s32 (__stdcall *GetBackgroundDepth)(struct IDirect3DViewport2 *, struct IDirectDrawSurface **, s32 *);
    s32 (__stdcall *Clear)(struct IDirect3DViewport2 *, u32, struct _D3DRECT *, u32);
    s32 (__stdcall *AddLight)(struct IDirect3DViewport2 *, struct IDirect3DLight *);
    s32 (__stdcall *DeleteLight)(struct IDirect3DViewport2 *, struct IDirect3DLight *);
    s32 (__stdcall *NextLight)(struct IDirect3DViewport2 *, struct IDirect3DLight *, struct IDirect3DLight **, u32);
    s32 (__stdcall *GetViewport2)(struct IDirect3DViewport2 *, struct _D3DVIEWPORT2 *);
    s32 (__stdcall *SetViewport2)(struct IDirect3DViewport2 *, struct _D3DVIEWPORT2 *);
};

struct IDirect3DViewport2 {
    struct IDirect3DViewport2Vtbl * lpVtbl;
};

struct IUnknownVtbl {
    s32 (__stdcall *QueryInterface)(struct IUnknown *, struct _GUID *, void **);
    u32 (__stdcall *AddRef)(struct IUnknown *);
    u32 (__stdcall *Release)(struct IUnknown *);
};

struct IUnknown {
    struct IUnknownVtbl * lpVtbl;
};

typedef struct {
    float sx, sy, sz, rhw;
    u32 color;
    u32 specular;
    float tu, tv;
} D3DTLVERTEX;

typedef struct __mr_clip_vert {
    D3DTLVERTEX *cv_vertex;
    u32 cv_flags;
    struct __mr_clip_vert *cv_next;
} MR_CLIP_VERT;

typedef struct { s16 x, y, w, h; } MR_RECT;
typedef struct { u8 r, g, b, a; } MR_CVEC;

typedef struct {
    float off_x, off_y, w, h;
} MR_FLOAT_VPOFFSET;

/* only the fields that the renderer files use */
typedef struct __mr_viewport {
    u8 vp_pad0[0xc];
    MR_RECT vp_disp_inf;
    u8 vp_pad1[0x2c - 0x14];
    MR_FLOAT_VPOFFSET vp_draw_offset;
    u8 vp_pad2[0x1fc - 0x3c];
} MR_VIEWPORT;

typedef struct {
    u16 dd_width;
    u16 dd_height;
    u32 dd_refreshrate;
    u16 dd_bitdepth;
    u16 dd_resolution;
    u32 dd_flags;
} MR_DISP_DATA;

typedef struct {
    u32 rgb_flags;
    MR_CVEC rgb_bits;
    u16 rgb_rmask16;
    u16 rgb_gmask16;
    u16 rgb_bmask16;
    u16 rgb_amask16;
} MR_RGB_FORMAT;

typedef struct {
    u32 bgcol;
    u32 isbg;
} MR_DRAWENV;

typedef struct __mr_display {
    void *di_hinstance;
    void *di_hwnd;
    void *di_hdc;
    void *di_hmodule;
    MR_DISP_DATA *di_disp_data;
    MR_DISP_DATA di_disp_data_struct;
    MR_RGB_FORMAT di_texture_format;
    u32 di_device_caps;
    u32 di_active_caps;
    u32 di_change_caps;
    u32 di_num_viewports;
    u32 di_alpha_ref;
    u32 di_flags;
    MR_RECT di_screen[2];
    MR_DRAWENV di_drawenv;
    MR_CVEC di_palette[256];
} MR_DISPLAY;

typedef struct {
    u32 rc_version;
    u32 rc_size;
    u32 rc_type;
    u32 rc_caps;
    u32 rc_caps_mask;
    u32 rc_caps_user;
    u32 rc_alpha;
    u32 rc_width;
    u32 rc_height;
    u32 rc_bitdepth;
    u32 rc_flags;
    char rc_dll_name[16];
    char rc_setup_func[32];
    char rc_renderer_name[64];
    struct _GUID *rc_device_guid_ptr;
    struct _GUID rc_device_guid;
    struct _GUID rc_driver_guid;
} MR_RENDERER_CORE;

typedef struct {
    u32 tp_flags;
    u32 tp_address;
    u16 tp_ushort_shadow_data[0x10000];
} MR_TPAGE;

typedef struct {
    MR_TPAGE tp_tpage;
    struct IDirectDrawSurface *tp_surface;
    struct _DDSURFACEDESC tp_surface_desc;
    struct IDirect3DTexture *tp_texture;
    u32 tp_texture_handle;
    struct IDirect3DMaterial2 *tp_material;
    u32 tp_material_handle;
} MR_D3D_TPAGE;

typedef struct {
    u16 b : 5;
    u16 g : 6;
    u16 r : 5;
} PALETTECOLOUR_565;

typedef struct __mr_colour_link {
    PALETTECOLOUR_565 colour;
    u16 pad;
    u32 index;
    struct __mr_colour_link *next_link;
    struct __mr_colour_link *prev_link;
} MR_COLOUR_LINK;

typedef struct {
    MR_CVEC *palette_ptr;
    s32 colour_index;
} COLOUR_INDEX;

typedef struct {
    MR_RGB_FORMAT format;
    s32 found_16bit;
} RGBA_MATCH;

typedef struct {
    void (*ef_printf)(char *, ...);
    void *(*ef_allocmem)(u32, u8 *);
    void (*ef_freemem)(void *);
} MR_EXPORT_FUNC;

typedef struct {
    MR_TPAGE **re_tpages;
    s32 (*re_create_display)(void);
    void (*re_kill_display)(void);
    void (*re_clear_buffers)(void);
    void (*re_draw_sync)(s32);
    void (*re_swap_buffers)(void);
    void (*re_download_tpages)(void);
    void (*re_set_render_caps)(void);
    void (*re_grab_screen)(void);
    void (*re_set_palette)(MR_CVEC *);
    void (*re_set_display_clear_colour)(u8, u8, u8);
    void (*re_begin_scene)(void);
    void (*re_end_scene)(void);
    void (*re_draw_otag)(MR_VIEWPORT *, u32 *);
    s32 (*re_wm_activate)(void *, u32, u32, s32);
    void (*re_set_gamma_correction)(float);
    void (*re_enable_fog)(s32);
    void (*re_create_fog)(MR_CVEC *, u32, u32, u32);
    s32 (*re_initialise_renderer)(MR_RENDERER_CORE *);
    void (*re_deinitialise_renderer)(void);
    s32 (*re_set_splash_screen)(u32);
} MR_RENDERER;

typedef void (__fastcall *MR_CLIP_TEST)(MR_CLIP_VERT *);
typedef void (__fastcall *MR_DRAW_FUNC)(u32 *);


/* renderer state */
extern MR_DISPLAY *MRDisplay_ptr;
extern MR_EXPORT_FUNC *DLLApp_funcs;
extern void *MRD3D_hinstance;
extern MR_TPAGE *MRD3DTPage_ptrs[14];
extern MR_D3D_TPAGE MRD3DTPage[14];
extern MR_CLIP_TEST MRClip_test[9];
extern MR_VIEWPORT *MRREDraw_viewport;
#ifdef D3D_RAMP
extern int d3d_hdr_pad0;
extern int d3d_hdr_pad1;
extern int d3d_hdr_pad2;
#else
extern int d3d_hdr_pad0;
extern int d3d_hdr_pad1;
extern int d3d_hdr_pad2;
extern int d3d_hdr_pad3;
extern int d3d_hdr_pad4;
extern int d3d_hdr_pad5;
extern int d3d_hdr_pad6;
extern int d3d_hdr_pad7;
extern int d3d_hdr_pad8;
extern int d3d_hdr_pad9;
extern int d3d_hdr_pad10;
extern int d3d_hdr_pad11;
extern int d3d_hdr_pad12;
extern int d3d_hdr_pad13;
extern int d3d_hdr_pad14;
extern int d3d_hdr_pad15;
extern int d3d_hdr_pad16;
extern int d3d_hdr_pad17;
extern int d3d_hdr_pad18;
extern int d3d_hdr_pad19;
extern int d3d_hdr_pad20;
extern int d3d_hdr_pad21;
extern int d3d_hdr_pad22;
extern int d3d_hdr_pad23;
extern int d3d_hdr_pad24;
extern int d3d_hdr_pad25;
extern int d3d_hdr_pad26;
extern int d3d_hdr_pad27;
extern int d3d_hdr_pad28;
extern int d3d_hdr_pad29;
extern int d3d_hdr_pad30;
extern int d3d_hdr_pad31;
extern int d3d_hdr_pad32;
extern int d3d_hdr_pad33;
extern int d3d_hdr_pad34;
extern int d3d_hdr_pad35;
extern int d3d_hdr_pad36;
extern int d3d_hdr_pad37;
extern int d3d_hdr_pad38;
extern int d3d_hdr_pad39;
extern int d3d_hdr_pad40;
extern int d3d_hdr_pad41;
extern int d3d_hdr_pad42;
extern int d3d_hdr_pad43;
extern int d3d_hdr_pad44;
extern int d3d_hdr_pad45;
extern int d3d_hdr_pad46;
extern int d3d_hdr_pad47;
extern int d3d_hdr_pad48;
extern int d3d_hdr_pad49;
extern int d3d_hdr_pad50;
extern int d3d_hdr_pad51;
extern int d3d_hdr_pad52;
extern int d3d_hdr_pad53;
extern int d3d_hdr_pad54;
extern int d3d_hdr_pad55;
#endif
extern s32 MRViewport_clip_height;
extern s32 MRViewport_clip_width;
extern u32 MRPrim_state_gouraud;
extern MR_CLIP_VERT *MRClip_head;
extern MR_CLIP_VERT *MRClip_free_vert;
extern u32 MRPrim_state_triangle;
extern u32 MRPrim_state_textured;
extern D3DTLVERTEX *MRFree_vertex;

s32 __fastcall MRRectInViewport(u32 *, u32 *, u32 *);
MR_CLIP_VERT *__fastcall MRGenerateNewVertex(MR_CLIP_VERT *, MR_CLIP_VERT *, u32);
s32 __fastcall MRPrimClip(u32);

#endif
