#include "d3d.h"

__declspec(dllimport) s32 __stdcall GlobalUnlock(void *);
__declspec(dllimport) void *__stdcall GlobalAlloc(u32, u32);
__declspec(dllimport) void *__stdcall GlobalLock(void *);
__declspec(dllimport) s32 __stdcall SetRect(struct tagRECT *, s32, s32, s32, s32);
__declspec(dllimport) void *__stdcall GlobalFree(void *);

/* renderer state */
extern struct IDirectDraw2 *MRD3D_ddraw;
extern struct IDirectDrawSurface *MRD3D_ddSPrimary;
extern struct IDirectDrawSurface *MRD3D_ddSBack;
extern struct IDirect3D2 *MRD3D_d3d2;
extern struct IDirect3DDevice *MRD3D_d3dDevice;
extern struct _GUID MRD3D_hal_guid;
extern struct _GUID IID_IDirectDrawSurface;
extern struct _GUID IID_IDirectDrawSurface3;
extern struct _GUID IID_IDirect3DDevice;
extern struct IDirect3DDevice2 *MRD3D_d3dDevice2;
extern struct IDirect3DViewport2 *MRD3D_d3dViewport2;
extern struct IDirect3DMaterial2 *MRD3D_d3dMaterial2;
extern struct IDirectDrawPalette *MRD3D_ddPalette;
extern struct IDirectDrawPalette *MRD3D_ddPaletteBack;
extern MR_D3D_TPAGE MRD3D_palette_tpage;
extern u32 MRD3D_ot_term;
extern u32 MRD3D_colour_black;
extern void *MRD3D_gdi_handle0;
extern void *MRD3D_gdi_handle1;
extern u8 *MRD3D_palette_lookup;
extern u32 MRD3D_palette_index;
__declspec(dllimport) void *__stdcall FindResourceA(void *, char *, char *);
__declspec(dllimport) void *__stdcall LoadResource(void *, void *);
__declspec(dllimport) void *__stdcall LockResource(void *);
__declspec(dllimport) void *__stdcall LoadImageA(void *, char *, u32, s32, s32, u32);
__declspec(dllimport) void *__stdcall CreateCompatibleDC(void *);
__declspec(dllimport) void *__stdcall SelectObject(void *, void *);
__declspec(dllimport) s32 __stdcall GetObjectA(void *, s32, void *);
__declspec(dllimport) s32 __stdcall GetDeviceCaps(void *, s32);
__declspec(dllimport) s32 __stdcall StretchBlt(void *, s32, s32, s32, s32, void *, s32, s32, s32, s32, u32);
__declspec(dllimport) s32 __stdcall DeleteDC(void *);
__declspec(dllimport) s32 __stdcall DeleteObject(void *);
#define FindResource FindResourceA
#define LoadImage LoadImageA
#define GetObject GetObjectA
s32 MRClearDDSurface(struct IDirectDrawSurface *);
void MRD3DDrawSync(s32);
void FadePrimaryPaletteToBackPalette(s32);
extern MR_D3D_TPAGE MRD3DTPage[14];
extern struct _GUID IID_IDirect3DTexture;
extern u32 MRD3D_colour_key;
extern struct _GUID *MRD3D_driver_guid_ptr;
extern struct _GUID IID_IDirectDraw2;
extern struct _GUID IID_IDirect3D;
extern struct _GUID IID_IDirect3D2;
extern u8 *MRD3D_primary_buffer;
extern u8 *MRD3D_back_buffer;
struct IDirectDraw;
s32 __stdcall DirectDrawCreate(struct _GUID *, struct IDirectDraw **, void *);
void MRD3DGetDeviceCaps(u32 *);
void MRD3DSetDrawArea(MR_RECT *);
void MRD3DKillDisplay(void);
s32 MRD3DQWORDAlignSurface(struct IDirectDrawSurface **, u8 **);
extern u8 *MRD3D_colour_trans_ptr;
extern MR_COLOUR_LINK *MRD3D_colour_history;
extern MR_CVEC *MRD3D_current_palette;
extern MR_CVEC MRD3D_palette[256];
extern struct _D3DRECT MRD3D_clip_rect;
extern u8 MRD3D_index_lookup[0x1000];
extern float MRD3D_fu_lookup[256];
extern float MRD3D_fv_lookup[256];
extern MR_DRAW_FUNC MRD3D_draw_funcs[19];
extern s32 MRColour_remap[256];
extern float MROne_over_z[0x8000];
extern struct _GUID MRD3D_device_guid;
extern struct _GUID *MRD3D_device_guid_ptr;
extern struct _GUID MRD3D_driver_guid;
#ifdef D3D_RAMP
extern u32 MRD3D_states[10];
#else
extern u32 MRD3D_states[12];
#endif
extern u32 MRD3D_rs_a;
extern u32 MRD3D_rs_b;
#ifdef D3D_RAMP
extern u32 MRCurrent_state[10];
#else
extern u32 MRCurrent_state[12];
#endif
extern u32 MRMax_exbuf_size;
extern u32 MRMax_exbuf_verts;

s32 MRD3DSetupD3D(void);
void MRD3DGetTextureFormat(void);
void MRD3DResetStates(void);
int memcmp(const void *, const void *, unsigned int);
void *memset(void *, int, unsigned int);
s32 MRD3DCreateTPages(MR_CVEC *);
void MRD3DInstallNewPalette(MR_CVEC *);
void MRD3DBuildPaletteIndexLookup(void);
#ifdef D3D_RAMP
void MRD3DBuildPaletteFloatUVLookups(void);
#endif
s32 MRD3DSetupBuffers(MR_CVEC *);
void MRD3DShutdownBuffers(void);
s32 MRD3DKillTPages(void);
void MRD3DSetDisplayClearColour(u8, u8, u8);
void MRD3DSwapBuffers(void);
void MRD3DSetRenderCaps(void);
s32 __stdcall MRD3DEnumerateTextureFormats(struct _DDSURFACEDESC *, void *);
void FadePrimaryPaletteToBlack(s32);
void MRD3DDownloadTPages(void);
void FadePrimaryPaletteTo(struct tagPALETTEENTRY *, s32);
void SetupColourTranslationTable(void);
void *memcpy(void *, const void *, unsigned int);


s32 MRInitialiseRenderer(MR_RENDERER_CORE *renderer_core)
{
    s32 i;
    s32 j;

    MRDisplay_ptr->di_flags |= 8;
    if (renderer_core->rc_type & 4)
        MRDisplay_ptr->di_flags |= 0x10;
    MRDisplay_ptr->di_device_caps = renderer_core->rc_caps;
    MRDisplay_ptr->di_change_caps = renderer_core->rc_caps_mask;
    MRDisplay_ptr->di_active_caps = renderer_core->rc_caps_user;
    MRDisplay_ptr->di_alpha_ref = (renderer_core->rc_alpha << 8) / 100;
    MRDisplay_ptr->di_disp_data->dd_width = renderer_core->rc_width;
    MRDisplay_ptr->di_disp_data->dd_height = renderer_core->rc_height;
    MRDisplay_ptr->di_disp_data->dd_bitdepth = renderer_core->rc_bitdepth;
    MRDisplay_ptr->di_disp_data->dd_flags = renderer_core->rc_flags;
    MRDisplay_ptr->di_device_caps &= ~0x400;
    for (i = 0; i < 256; i++) {
        j = i * 2;
        MRColour_remap[i] = (j < 255) ? j : 255;
    }
    for (i = 1; i < 0x8000; i++)
        MROne_over_z[i] = 1.0f / (float)i;
    MROne_over_z[0] = MROne_over_z[1];
    memset(MRD3DTPage, 0, sizeof(MRD3DTPage));
    if (renderer_core->rc_device_guid_ptr) {
        MRD3D_device_guid = *renderer_core->rc_device_guid_ptr;
        MRD3D_device_guid_ptr = &MRD3D_device_guid;
    } else {
        MRD3D_device_guid_ptr = 0;
    }
    MRD3D_driver_guid = renderer_core->rc_driver_guid;
#ifdef D3D_RAMP
    MRD3DBuildPaletteFloatUVLookups();
#endif
    for (i = 0; i < 14; i++)
        MRD3DTPage_ptrs[i] = &MRD3DTPage[i].tp_tpage;
    return 1;
}

void MRDeinitialiseRenderer(void)
{
}

s32 MRD3DCreateDisplay(void)
{
#ifdef D3D_RAMP
    u32 blit_ok;
    struct _DDSCAPS ddscaps;
    struct IDirect3D *temp_d3d;
    struct IDirectDraw *ddraw;
    struct _DDSURFACEDESC ddsd;
    struct _DDCAPS ddcaps;
    s32 result;
    u32 flags;
#else
    s32 result;
    u32 flags;
    struct _DDSCAPS ddscaps;
    u32 blit_ok;
    struct IDirectDraw *ddraw;
    struct _DDSURFACEDESC ddsd;
    struct _DDCAPS ddcaps;
    struct IDirect3D *temp_d3d;
#endif

    MRD3D_ddraw = 0;
    MRD3D_d3d2 = 0;
    ddraw = 0;
    temp_d3d = 0;
    result = DirectDrawCreate(MRD3D_driver_guid_ptr, &ddraw, 0);
    if (result)
        goto fail;
    result = ddraw->lpVtbl->QueryInterface(ddraw, &IID_IDirectDraw2, (void **)&MRD3D_ddraw);
    if (result)
        goto fail;
    if (ddraw) {
        ddraw->lpVtbl->Release(ddraw);
        ddraw = 0;
    }
    result = MRD3D_ddraw->lpVtbl->QueryInterface(MRD3D_ddraw, &IID_IDirect3D, (void **)&temp_d3d);
    if (result)
        goto fail;
    result = temp_d3d->lpVtbl->QueryInterface(temp_d3d, &IID_IDirect3D2, (void **)&MRD3D_d3d2);
    if (result)
        goto fail;
    if (temp_d3d) {
        temp_d3d->lpVtbl->Release(temp_d3d);
        temp_d3d = 0;
    }
    result = MRD3D_ddraw->lpVtbl->SetCooperativeLevel(MRD3D_ddraw, MRDisplay_ptr->di_hwnd, 0x57);
    if (result)
        goto fail;
    flags = (MRDisplay_ptr->di_disp_data->dd_flags & 2) ? 1 : 0;
    if (MRD3D_ddraw->lpVtbl->SetDisplayMode(MRD3D_ddraw, MRDisplay_ptr->di_disp_data->dd_width, MRDisplay_ptr->di_disp_data->dd_height,
                                            MRDisplay_ptr->di_disp_data->dd_bitdepth, 0, flags))
        goto fail;
    MRD3DSetDrawArea(&MRDisplay_ptr->di_screen[0]);
    if (MRDisplay_ptr->di_flags & 0x10) {
        memset(&ddsd, 0, sizeof(ddsd));
        ddsd.dwSize = sizeof(ddsd);
        ddsd.dwFlags = 1;
        ddsd.ddsCaps.dwCaps = 0x2a00;
        result = MRD3D_ddraw->lpVtbl->CreateSurface(MRD3D_ddraw, &ddsd, &MRD3D_ddSPrimary, 0);
        if (result)
            goto fail;
        if (!MRD3DQWORDAlignSurface(&MRD3D_ddSPrimary, &MRD3D_primary_buffer))
            goto fail;
        memset(&ddsd, 0, sizeof(ddsd));
        ddsd.dwSize = sizeof(ddsd);
        ddsd.dwFlags = 0xe;
        result = MRD3D_ddSPrimary->lpVtbl->GetSurfaceDesc(MRD3D_ddSPrimary, &ddsd);
        ddsd.dwSize = sizeof(ddsd);
        ddsd.dwFlags = 0xf;
        ddsd.ddsCaps.dwCaps = 0x2800;
        result = MRD3D_ddraw->lpVtbl->CreateSurface(MRD3D_ddraw, &ddsd, &MRD3D_ddSBack, 0);
        if (result)
            goto fail;
        if (!MRD3DQWORDAlignSurface(&MRD3D_ddSBack, &MRD3D_back_buffer))
            goto fail;
    } else {
        if (MRDisplay_ptr->di_active_caps & 0x40000) {
            memset(&ddsd, 0, sizeof(ddsd));
            ddsd.dwSize = sizeof(ddsd);
            ddsd.dwFlags = 0x21;
            ddsd.ddsCaps.dwCaps = 0x2a18;
            ddsd.dwBackBufferCount = 1;
            result = MRD3D_ddraw->lpVtbl->CreateSurface(MRD3D_ddraw, &ddsd, &MRD3D_ddSPrimary, 0);
        } else
            result = 1;
        if (result) {
            memset(&ddsd, 0, sizeof(ddsd));
            ddsd.dwSize = sizeof(ddsd);
            ddsd.dwFlags = 0x21;
            ddsd.ddsCaps.dwCaps = 0x2218;
            ddsd.dwBackBufferCount = 1;
            result = MRD3D_ddraw->lpVtbl->CreateSurface(MRD3D_ddraw, &ddsd, &MRD3D_ddSPrimary, 0);
            if (result) {
                if (MRD3D_ddSPrimary) {
                    MRD3D_ddSPrimary->lpVtbl->Release(MRD3D_ddSPrimary);
                    MRD3D_ddSPrimary = 0;
                }
                return 0;
            }
        }
        memset(&ddscaps, 0, sizeof(ddscaps));
        ddscaps.dwCaps = 4;
        result = MRD3D_ddSPrimary->lpVtbl->GetAttachedSurface(MRD3D_ddSPrimary, &ddscaps, &MRD3D_ddSBack);
    }
    if (!MRD3DSetupBuffers(0))
        goto fail;
    memset(&ddsd, 0, sizeof(ddsd));
    ddsd.dwSize = sizeof(ddsd);
    ddsd.dwFlags = 1;
    result = MRD3D_ddSBack->lpVtbl->GetSurfaceDesc(MRD3D_ddSBack, &ddsd);
    memset(&ddcaps, 0, sizeof(ddcaps));
    ddcaps.dwSize = sizeof(ddcaps);
    if (MRDisplay_ptr->di_device_caps & 1)
        result = MRD3D_ddraw->lpVtbl->GetCaps(MRD3D_ddraw, &ddcaps, 0);
    else
        result = MRD3D_ddraw->lpVtbl->GetCaps(MRD3D_ddraw, 0, &ddcaps);
    blit_ok = 0;
    if (ddsd.ddsCaps.dwCaps & 0x800) {
        if (ddcaps.dwSSBCaps & 0x40)
            DLLApp_funcs->ef_printf("ddcaps.dwSSBCaps & DDCAPS_BLT\n");
        if (ddcaps.dwSSBCaps & 0x200) {
            DLLApp_funcs->ef_printf("ddcaps.dwSSBCaps & DDCAPS_BLTSTRETCH\n");
            blit_ok = 1;
        }
        if (ddcaps.dwSSBCaps & 0x20000000)
            DLLApp_funcs->ef_printf("ddcaps.dwSSBCaps & DDCAPS_CANCLIP\n");
        if (ddcaps.dwSSBCaps & 0x40000000)
            DLLApp_funcs->ef_printf("ddcaps.dwSSBCaps & DDCAPS_CANCLIPSTRETCHED\n");
        if (ddcaps.dwSSBCKeyCaps & 0x40)
            DLLApp_funcs->ef_printf("ddcaps.dwSSBCKeyCaps & DDCAPS_BLT\n");
        if (ddcaps.dwSSBCKeyCaps & 0x200) {
            DLLApp_funcs->ef_printf("ddcaps.dwSSBCKeyCaps & DDCAPS_BLTSTRETCH\n");
            blit_ok++;
        }
        if (ddcaps.dwSSBCKeyCaps & 0x20000000)
            DLLApp_funcs->ef_printf("ddcaps.dwSSBCKeyCaps & DDCAPS_CANCLIP\n");
        if (ddcaps.dwSSBCKeyCaps & 0x40000000)
            DLLApp_funcs->ef_printf("ddcaps.dwSSBCKeyCaps & DDCAPS_CANCLIPSTRETCHED\n");
    }
    if (ddsd.ddsCaps.dwCaps & 0x10000000)
        DLLApp_funcs->ef_printf("DDSCAPS_LOCALVIDMEM\n");
    if (ddsd.ddsCaps.dwCaps & 0x4000) {
        DLLApp_funcs->ef_printf("DDSCAPS_VIDEOMEMORY\n");
        if (ddcaps.dwSVBCaps & 0x40)
            DLLApp_funcs->ef_printf("ddcaps.dwSVBCaps & DDCAPS_BLT\n");
        if (ddcaps.dwSVBCaps & 0x200) {
            DLLApp_funcs->ef_printf("ddcaps.dwSVBCaps & DDCAPS_BLTSTRETCH\n");
            blit_ok = 1;
        }
        if (ddcaps.dwSVBCaps & 0x20000000)
            DLLApp_funcs->ef_printf("ddcaps.dwSVBCaps & DDCAPS_CANCLIP\n");
        if (ddcaps.dwSVBCaps & 0x40000000)
            DLLApp_funcs->ef_printf("ddcaps.dwSVBCaps & DDCAPS_CANCLIPSTRETCHED\n");
        if (ddcaps.dwSVBCKeyCaps & 0x40)
            DLLApp_funcs->ef_printf("ddcaps.dwSVBCKeyCaps & DDCAPS_BLT\n");
        if (ddcaps.dwSVBCKeyCaps & 0x200) {
            DLLApp_funcs->ef_printf("ddcaps.dwSVBCKeyCaps & DDCAPS_BLTSTRETCH\n");
            blit_ok++;
        }
        if (ddcaps.dwSVBCKeyCaps & 0x20000000)
            DLLApp_funcs->ef_printf("ddcaps.dwSVBCKeyCaps & DDCAPS_CANCLIP\n");
        if (ddcaps.dwSVBCKeyCaps & 0x40000000)
            DLLApp_funcs->ef_printf("ddcaps.dwSVBCKeyCaps & DDCAPS_CANCLIPSTRETCHED\n");
    }
    if (!result && !(ddcaps.dwCaps2 & 2) && !(MRDisplay_ptr->di_device_caps & 1)
        && (MRDisplay_ptr->di_flags & 0x20) && (MRDisplay_ptr->di_flags & 0x40) && blit_ok == 2) {
        MRDisplay_ptr->di_device_caps |= 0x100000;
        if (ddcaps.dwFXCaps & 0x40)
            MRDisplay_ptr->di_device_caps |= 0x200000;
        if (ddcaps.dwFXCaps & 0x80)
            MRDisplay_ptr->di_device_caps |= 0x400000;
    }
    return 1;
fail:
    if (ddraw) {
        ddraw->lpVtbl->Release(ddraw);
        ddraw = 0;
    }
    if (temp_d3d) {
        temp_d3d->lpVtbl->Release(temp_d3d);
        temp_d3d = 0;
    }
    MRD3DKillDisplay();
    return 0;
}

#ifdef D3D_RAMP
extern int d3d_pad_3_0;
extern int d3d_pad_3_1;
extern int d3d_pad_3_2;
extern int d3d_pad_3_3;
extern int d3d_pad_3_4;
extern int d3d_pad_3_5;
extern int d3d_pad_3_6;
extern int d3d_pad_3_7;
extern int d3d_pad_3_8;
extern int d3d_pad_3_9;
extern int d3d_pad_3_10;
extern int d3d_pad_3_11;
#else
extern int d3d_pad_3_0;
extern int d3d_pad_3_1;
extern int d3d_pad_3_2;
extern int d3d_pad_3_3;
extern int d3d_pad_3_4;
extern int d3d_pad_3_5;
extern int d3d_pad_3_6;
extern int d3d_pad_3_7;
extern int d3d_pad_3_8;
extern int d3d_pad_3_9;
extern int d3d_pad_3_10;
extern int d3d_pad_3_11;
extern int d3d_pad_3_12;
extern int d3d_pad_3_13;
extern int d3d_pad_3_14;
extern int d3d_pad_3_15;
extern int d3d_pad_3_16;
extern int d3d_pad_3_17;
extern int d3d_pad_3_18;
extern int d3d_pad_3_19;
extern int d3d_pad_3_20;
extern int d3d_pad_3_21;
extern int d3d_pad_3_22;
extern int d3d_pad_3_23;
#endif
s32 MRD3DQWORDAlignSurface(struct IDirectDrawSurface **psurface, u8 **pbuffer)
{
    struct IDirectDrawSurface3 *surface3;
    u8 *surface_data;
    s32 offset;
    struct _DDSURFACEDESC ddsd;
    s32 result;

    surface3 = 0;
    memset(&ddsd, 0, sizeof(ddsd));
    ddsd.dwSize = sizeof(ddsd);
    ddsd.dwFlags = 0xff9ee;
    result = (*psurface)->lpVtbl->Lock(*psurface, 0, &ddsd, 0x11, 0);
    if (result)
        return 1;
    (*psurface)->lpVtbl->Unlock(*psurface, 0);
    if (!((u32)ddsd.lpSurface & 7))
        return 1;
    DLLApp_funcs->ef_printf("D3DAPI: Surface %08x not QWORD aligned. Aligning!\n", *psurface);
    (*psurface)->lpVtbl->QueryInterface(*psurface, &IID_IDirectDrawSurface3, (void **)&surface3);
    if (ddsd.lPitch & 7)
        ddsd.lPitch += 8 - (ddsd.lPitch & 7);
    if (*pbuffer) {
        GlobalUnlock(*pbuffer);
        GlobalFree(*pbuffer);
        *pbuffer = 0;
    }
    *pbuffer = GlobalLock(GlobalAlloc(0x40, ddsd.dwWidth * ddsd.lPitch + 8));
    surface_data = *pbuffer;
    if (!surface_data) {
        if (surface3)
            surface3->lpVtbl->Release(surface3);
        return 1;
    }
    offset = (u32)surface_data & 7;
    if (offset)
        surface_data += 8 - offset;
    ddsd.lpSurface = surface_data;
    ddsd.dwSize = sizeof(ddsd);
    ddsd.dwFlags = 0x180e;
    result = surface3->lpVtbl->SetSurfaceDesc(surface3, &ddsd, 0);
    if (result) {
        if (surface3) {
            surface3->lpVtbl->Release(surface3);
            surface3 = 0;
        }
        if (*pbuffer) {
            GlobalUnlock(*pbuffer);
            GlobalFree(*pbuffer);
            *pbuffer = 0;
        }
        return 1;
    }
    if (*psurface) {
        (*psurface)->lpVtbl->Release(*psurface);
        *psurface = 0;
    }
    surface3->lpVtbl->QueryInterface(surface3, &IID_IDirectDrawSurface, (void **)psurface);
    if (surface3)
        surface3->lpVtbl->Release(surface3);
    return 1;
}

s32 MRD3DSetupBuffers(MR_CVEC *palette)
{
    struct tagPALETTEENTRY black_palette[256];
    s32 result;

    if (MRDisplay_ptr->di_disp_data->dd_bitdepth == 8) {
        MRDisplay_ptr->di_flags |= 0x20;
        memset(black_palette, 0, sizeof(black_palette));
        result = MRD3D_ddraw->lpVtbl->CreatePalette(MRD3D_ddraw, 0x44, black_palette, &MRD3D_ddPalette, 0);
        result = MRD3D_ddraw->lpVtbl->CreatePalette(MRD3D_ddraw, 0x44, black_palette, &MRD3D_ddPaletteBack, 0);
        MRD3DInstallNewPalette(palette);
    } else {
        MRDisplay_ptr->di_flags &= ~0x20;
    }
    if (!MRD3DSetupD3D())
        return 0;
    if (!MRD3DCreateTPages(palette))
        return 0;
    MRD3DBuildPaletteIndexLookup();
    return 1;
}

void MRD3DInstallNewPalette(MR_CVEC *palette)
{
    s32 index;
    s32 i;
    struct tagPALETTEENTRY black_palette[256];
    s32 match;
    s32 result;
    u32 col;

    match = 1;
    if (MRDisplay_ptr->di_disp_data->dd_bitdepth == 8 && (MRDisplay_ptr->di_device_caps & 8) && !(MRDisplay_ptr->di_flags & 0x10)) {
        for (i = 0; i < 256; i++)
            MRDisplay_ptr->di_palette[i].a = 0;
    } else if (!palette) {
        for (index = 0; index < 256; index++) {
            MRDisplay_ptr->di_palette[index].a = 0x44;
            col = *(u32 *)&MRDisplay_ptr->di_palette[index];
            MRDisplay_ptr->di_palette[index].r = ((index & 0xe0) >> 5) * 255 / 7;
            MRDisplay_ptr->di_palette[index].g = ((index & 0x1c) >> 2) * 255 / 7;
            MRDisplay_ptr->di_palette[index].b = (index & 3) * 255 / 3;
            if (*(u32 *)&MRDisplay_ptr->di_palette[index] != col)
                match = 0;
        }
    } else {
        for (i = 0; i < 256; i++)
            palette[i].a = 0x44;
        for (i = 0; i < 256; i++)
            MRDisplay_ptr->di_palette[i].a = 0x44;
        if (memcmp(palette, MRDisplay_ptr->di_palette, sizeof(MRDisplay_ptr->di_palette)))
            match = 0;
        memcpy(MRDisplay_ptr->di_palette, palette, sizeof(MRDisplay_ptr->di_palette));
    }
    memset(black_palette, 0, sizeof(black_palette));
    if (!MRD3D_ddPalette)
        result = MRD3D_ddraw->lpVtbl->CreatePalette(MRD3D_ddraw, 0x44, black_palette, &MRD3D_ddPalette, 0);
    if (!MRD3D_ddPaletteBack)
        result = MRD3D_ddraw->lpVtbl->CreatePalette(MRD3D_ddraw, 0x44, black_palette, &MRD3D_ddPaletteBack, 0);
    result = MRD3D_current_palette ? MRD3D_ddPalette->lpVtbl->SetEntries(MRD3D_ddPalette, 0, 0, 0x100, (struct tagPALETTEENTRY *)MRD3D_current_palette) : MRD3D_ddPalette->lpVtbl->SetEntries(MRD3D_ddPalette, 0, 0, 0x100, black_palette);
    result = MRD3D_ddPaletteBack->lpVtbl->SetEntries(MRD3D_ddPaletteBack, 0, 0, 0x100, (struct tagPALETTEENTRY *)MRDisplay_ptr->di_palette);
    if (MRDisplay_ptr->di_flags & 0x20) {
        result = MRD3D_ddSPrimary->lpVtbl->SetPalette(MRD3D_ddSPrimary, MRD3D_ddPalette);
        result = MRD3D_ddSBack->lpVtbl->SetPalette(MRD3D_ddSBack, MRD3D_ddPaletteBack);
    }
    if (!match) {
        for (i = 0; i < 14; i++)
            MRD3DTPage_ptrs[i]->tp_flags |= 1;
    }
    SetupColourTranslationTable();
}

s32 MRD3DSetupD3D(void)
{
    s32 result;
    struct _D3DVIEWPORT2 viewData;

    if (!memcmp(&MRD3D_hal_guid, &MRD3D_driver_guid, sizeof(struct _GUID)))
        DLLApp_funcs->ef_printf("Stored driver IID == HAL driver IID\n");
    result = MRD3D_d3d2->lpVtbl->CreateDevice(MRD3D_d3d2, &MRD3D_driver_guid, MRD3D_ddSBack, &MRD3D_d3dDevice2);
    result = MRD3D_d3dDevice2->lpVtbl->QueryInterface(MRD3D_d3dDevice2, &IID_IDirect3DDevice, (void **)&MRD3D_d3dDevice);
    result = MRD3D_d3d2->lpVtbl->CreateViewport(MRD3D_d3d2, &MRD3D_d3dViewport2, 0);
    result = MRD3D_d3dDevice2->lpVtbl->AddViewport(MRD3D_d3dDevice2, MRD3D_d3dViewport2);
    memset(&viewData, 0, sizeof(viewData));
    viewData.dwSize = sizeof(viewData);
    viewData.dwX = 0;
    viewData.dwY = 0;
    viewData.dwWidth = MRDisplay_ptr->di_disp_data->dd_width;
    viewData.dwHeight = MRDisplay_ptr->di_disp_data->dd_height;
    viewData.dvClipX = 0;
    viewData.dvClipY = 0;
    viewData.dvClipWidth = (float)(u32)MRDisplay_ptr->di_disp_data->dd_width;
    viewData.dvClipHeight = (float)(u32)MRDisplay_ptr->di_disp_data->dd_height;
    viewData.dvMinZ = 0;
    viewData.dvMaxZ = 1.0f;
    result = MRD3D_d3dViewport2->lpVtbl->SetViewport2(MRD3D_d3dViewport2, &viewData);
    result = MRD3D_d3d2->lpVtbl->CreateMaterial(MRD3D_d3d2, &MRD3D_d3dMaterial2, 0);
    MRD3DGetTextureFormat();
    if ((MRDisplay_ptr->di_device_caps & 0x400) && !MRDisplay_ptr->di_texture_format.rgb_bits.a) {
        DLLApp_funcs->ef_printf("Driver says it can alpha test, but couldn't find an alpha texture. Huh?\n");
        MRDisplay_ptr->di_device_caps &= ~0x400;
    }
    MRD3DResetStates();
    return 1;
}

void MRD3DResetStates(void)
{
    MRD3D_rs_a = 0;
    memset(MRD3D_states, 0xab, sizeof(MRD3D_states));
    MRD3D_rs_b = 0;
    MRCurrent_state[0] = 1;
    MRCurrent_state[1] = 0;
    MRCurrent_state[2] = 0;
    MRCurrent_state[4] = 1;
    MRCurrent_state[5] = 1;
    MRCurrent_state[8] = 0;
    MRCurrent_state[3] = 2;
    MRCurrent_state[6] = 5;
    MRCurrent_state[7] = 6;
#ifdef D3D_RAMP
    MRCurrent_state[9] = 0;
#else
    MRCurrent_state[10] = 0;
#endif
#ifndef D3D_RAMP
    MRCurrent_state[9] = 0;
    MRCurrent_state[11] = 0;
#endif
    MRD3DSetRenderCaps();
}

void MRD3DGetTextureFormat(void)
{
    RGBA_MATCH rgba_match;
    s32 result;

    memset(&rgba_match, 0, sizeof(rgba_match));
    rgba_match.found_16bit = 0;
    result = MRD3D_d3dDevice2->lpVtbl->EnumTextureFormats(MRD3D_d3dDevice2, MRD3DEnumerateTextureFormats, &rgba_match);
    memcpy(&MRDisplay_ptr->di_texture_format, &rgba_match, 0x10);
    if (MRDisplay_ptr->di_texture_format.rgb_flags & 0x20) {
        MRDisplay_ptr->di_flags |= 0x40;
        DLLApp_funcs->ef_printf("API: selected texture: 8 bit palettised\n");
        MRDisplay_ptr->di_texture_format.rgb_amask16 = 0;
        MRDisplay_ptr->di_texture_format.rgb_rmask16 = 0xf800;
        MRDisplay_ptr->di_texture_format.rgb_gmask16 = 0x7e0;
        MRDisplay_ptr->di_texture_format.rgb_bmask16 = 0x1f;
        MRDisplay_ptr->di_texture_format.rgb_bits.a = 0;
        MRDisplay_ptr->di_texture_format.rgb_bits.r = 5;
        MRDisplay_ptr->di_texture_format.rgb_bits.g = 6;
        MRDisplay_ptr->di_texture_format.rgb_bits.b = 5;
    } else if (MRDisplay_ptr->di_texture_format.rgb_flags & 0x40) {
        DLLApp_funcs->ef_printf("API: selected texture: (%1d,%1d,%1d,%1d)\n", MRDisplay_ptr->di_texture_format.rgb_bits.r, MRDisplay_ptr->di_texture_format.rgb_bits.g, MRDisplay_ptr->di_texture_format.rgb_bits.b, MRDisplay_ptr->di_texture_format.rgb_bits.a);
    }
}

s32 __stdcall MRD3DEnumerateTextureFormats(struct _DDSURFACEDESC *lpDDSD, void *lpContext)
{
    RGBA_MATCH *rgba_match;
    u8 a;
    u32 m;
    u8 r;
    u8 g;
    MR_RGB_FORMAT dest;
    u8 b;

    rgba_match = (RGBA_MATCH *)lpContext;
    if (!(lpDDSD->dwFlags & 0x1000))
        return 1;
    if (lpDDSD->ddpfPixelFormat.dwRGBBitCount == 16) {
        for (r = 0, m = lpDDSD->ddpfPixelFormat.dwRBitMask; !(m & 1); r++, m >>= 1)
            ;
        for (r = 0; m & 1; r++, m >>= 1)
            ;
        for (g = 0, m = lpDDSD->ddpfPixelFormat.dwGBitMask; !(m & 1); g++, m >>= 1)
            ;
        for (g = 0; m & 1; g++, m >>= 1)
            ;
        for (b = 0, m = lpDDSD->ddpfPixelFormat.dwBBitMask; !(m & 1); b++, m >>= 1)
            ;
        for (b = 0; m & 1; b++, m >>= 1)
            ;
        if (lpDDSD->ddpfPixelFormat.dwFlags & 1) {
            for (a = 0, m = lpDDSD->ddpfPixelFormat.dwRGBAlphaBitMask; !(m & 1); a++, m >>= 1)
                ;
            for (a = 0; m & 1; a++, m >>= 1)
                ;
        } else
            a = 0;
        dest.rgb_flags = lpDDSD->ddpfPixelFormat.dwFlags;
        dest.rgb_rmask16 = lpDDSD->ddpfPixelFormat.dwRBitMask;
        dest.rgb_gmask16 = lpDDSD->ddpfPixelFormat.dwGBitMask;
        dest.rgb_bmask16 = lpDDSD->ddpfPixelFormat.dwBBitMask;
        dest.rgb_bits.r = r;
        dest.rgb_bits.g = g;
        dest.rgb_bits.b = b;
        dest.rgb_bits.a = a;
        if (a)
            dest.rgb_amask16 = lpDDSD->ddpfPixelFormat.dwRGBAlphaBitMask;
        else
            dest.rgb_amask16 = 0;
        if (!(rgba_match->format.rgb_flags & 0x40)) {
            memcpy(rgba_match, &dest, 0x10);
            rgba_match->found_16bit = 1;
        } else if (MRDisplay_ptr->di_device_caps & 0x400) {
            if (dest.rgb_bits.a == 1) {
                if (!rgba_match->format.rgb_bits.a
                    || rgba_match->format.rgb_bits.r + rgba_match->format.rgb_bits.g + rgba_match->format.rgb_bits.b
                       < dest.rgb_bits.r + dest.rgb_bits.g + dest.rgb_bits.b) {
                    memcpy(rgba_match, &dest, 0x10);
                    rgba_match->found_16bit = 1;
                }
            } else if (rgba_match->format.rgb_bits.a != 1
                       && rgba_match->format.rgb_bits.r + rgba_match->format.rgb_bits.g + rgba_match->format.rgb_bits.b
                          < dest.rgb_bits.r + dest.rgb_bits.g + dest.rgb_bits.b) {
                memcpy(rgba_match, &dest, 0x10);
                rgba_match->found_16bit = 1;
            }
        } else if (rgba_match->format.rgb_bits.a > dest.rgb_bits.a
                   || rgba_match->format.rgb_bits.r + rgba_match->format.rgb_bits.g + rgba_match->format.rgb_bits.b
                      < dest.rgb_bits.r + dest.rgb_bits.g + dest.rgb_bits.b) {
            memcpy(rgba_match, &dest, 0x10);
            rgba_match->found_16bit = 1;
        }
    } else if ((lpDDSD->ddpfPixelFormat.dwFlags & 0x20) && !rgba_match->found_16bit) {
        memset(rgba_match, 0, 0x10);
        rgba_match->format.rgb_flags = lpDDSD->ddpfPixelFormat.dwFlags;
    }
    return 1;
}

#ifndef D3D_RAMP
extern int d3d_caps_pad0;
extern int d3d_caps_pad1;
extern int d3d_caps_pad2;
extern int d3d_caps_pad3;
extern int d3d_caps_pad4;
extern int d3d_caps_pad5;
extern int d3d_caps_pad6;
#endif
void MRD3DSetRenderCaps(void)
{
    u32 set;
    u32 newcaps;
    s32 result;

    set = MRDisplay_ptr->di_active_caps & MRDisplay_ptr->di_change_caps;
    if (MRD3D_rs_a == 0) {
        newcaps = 0xffffffff;
        MRD3D_rs_a = set;
    } else {
        newcaps = MRD3D_rs_a ^ set;
        MRD3D_rs_a = set;
    }
    result = MRD3D_d3dDevice2->lpVtbl->BeginScene(MRD3D_d3dDevice2);
    if (MRDisplay_ptr->di_device_caps & 8)
        result = MRD3D_d3dDevice2->lpVtbl->SetLightState(MRD3D_d3dDevice2, 3, 2);
    else
        result = MRD3D_d3dDevice2->lpVtbl->SetLightState(MRD3D_d3dDevice2, 3, 1);
    result = MRD3D_d3dDevice2->lpVtbl->SetRenderState(MRD3D_d3dDevice2, 7, 0);
    result = MRD3D_d3dDevice2->lpVtbl->SetRenderState(MRD3D_d3dDevice2, 0xe, 0);
    result = MRD3D_d3dDevice2->lpVtbl->SetRenderState(MRD3D_d3dDevice2, 0x17, 4);
    result = MRD3D_d3dDevice2->lpVtbl->SetRenderState(MRD3D_d3dDevice2, 8, 3);
    result = MRD3D_d3dDevice2->lpVtbl->SetRenderState(MRD3D_d3dDevice2, 0x1d, 0);
    result = MRD3D_d3dDevice2->lpVtbl->SetRenderState(MRD3D_d3dDevice2, 2, 0);
    if (MRDisplay_ptr->di_device_caps & 0x1000) {
        result = MRD3D_d3dDevice2->lpVtbl->SetRenderState(MRD3D_d3dDevice2, 0x27, 0);
        result = MRD3D_d3dDevice2->lpVtbl->SetRenderState(MRD3D_d3dDevice2, 0x21, 0);
    } else if (MRDisplay_ptr->di_device_caps & 0x2000) {
        result = MRD3D_d3dDevice2->lpVtbl->SetRenderState(MRD3D_d3dDevice2, 0x27, 1);
        result = MRD3D_d3dDevice2->lpVtbl->SetRenderState(MRD3D_d3dDevice2, 0x21, 1);
    }
    if (MRDisplay_ptr->di_device_caps & 0x400) {
        result = MRD3D_d3dDevice2->lpVtbl->SetRenderState(MRD3D_d3dDevice2, 0x19, 7);
        result = MRD3D_d3dDevice2->lpVtbl->SetRenderState(MRD3D_d3dDevice2, 0x18, MRDisplay_ptr->di_alpha_ref);
    }
    if (MRDisplay_ptr->di_device_caps & 0x200)
        result = MRD3D_d3dDevice2->lpVtbl->SetRenderState(MRD3D_d3dDevice2, 0x16, 1);
    else
        result = MRD3D_d3dDevice2->lpVtbl->SetRenderState(MRD3D_d3dDevice2, 0x16, 3);
    result = MRD3D_d3dDevice2->lpVtbl->SetRenderState(MRD3D_d3dDevice2, 4, 1);
    if (newcaps & 0x10000) {
        if (set & 0x10000)
            result = MRD3D_d3dDevice2->lpVtbl->SetRenderState(MRD3D_d3dDevice2, 0x1a, 1);
        else
            result = MRD3D_d3dDevice2->lpVtbl->SetRenderState(MRD3D_d3dDevice2, 0x1a, 0);
    }
    result = MRD3D_d3dDevice2->lpVtbl->SetLightState(MRD3D_d3dDevice2, 1, MRCurrent_state[8]);
    result = MRD3D_d3dDevice2->lpVtbl->SetRenderState(MRD3D_d3dDevice2, 0x13, MRCurrent_state[6]);
    result = MRD3D_d3dDevice2->lpVtbl->SetRenderState(MRD3D_d3dDevice2, 0x14, MRCurrent_state[7]);
    result = MRD3D_d3dDevice2->lpVtbl->SetRenderState(MRD3D_d3dDevice2, 9, MRCurrent_state[0]);
    result = MRD3D_d3dDevice2->lpVtbl->SetRenderState(MRD3D_d3dDevice2, 1, MRCurrent_state[2]);
    result = MRD3D_d3dDevice2->lpVtbl->SetRenderState(MRD3D_d3dDevice2, 0x29, MRCurrent_state[1]);
    result = MRD3D_d3dDevice2->lpVtbl->SetRenderState(MRD3D_d3dDevice2, 0x15, MRCurrent_state[3]);
    result = MRD3D_d3dDevice2->lpVtbl->SetRenderState(MRD3D_d3dDevice2, 0x11, MRCurrent_state[5]);
    result = MRD3D_d3dDevice2->lpVtbl->SetRenderState(MRD3D_d3dDevice2, 0x12, MRCurrent_state[4]);
#ifndef D3D_RAMP
    result = MRD3D_d3dDevice2->lpVtbl->SetRenderState(MRD3D_d3dDevice2, 0x1b, MRCurrent_state[9]);
#endif
    result = MRD3D_d3dDevice2->lpVtbl->EndScene(MRD3D_d3dDevice2);
}

s32 MRD3DCreateTPages(MR_CVEC *palette)
{
    s32 i;
    MR_D3D_TPAGE *d3d_tpage;
    s32 result;

    if ((MRDisplay_ptr->di_flags & 0x40) && !MRD3D_ddPalette)
        MRD3DInstallNewPalette(palette);
    for (i = 0; i < 14; i++) {
        d3d_tpage = &MRD3DTPage[i];
        d3d_tpage->tp_surface = 0;
        d3d_tpage->tp_texture = 0;
        d3d_tpage->tp_texture_handle = 0;
        d3d_tpage->tp_material = 0;
        d3d_tpage->tp_material_handle = 0;
        d3d_tpage->tp_surface_desc.dwSize = sizeof(struct _DDSURFACEDESC);
        d3d_tpage->tp_surface_desc.ddpfPixelFormat.dwSize = sizeof(struct _DDPIXELFORMAT);
        d3d_tpage->tp_surface_desc.dwFlags = 0x1007;
        d3d_tpage->tp_surface_desc.dwHeight = 0x100;
        d3d_tpage->tp_surface_desc.dwWidth = 0x100;
        if (MRDisplay_ptr->di_flags & 0x40) {
            d3d_tpage->tp_surface_desc.ddpfPixelFormat.dwFlags = MRDisplay_ptr->di_texture_format.rgb_flags;
            d3d_tpage->tp_surface_desc.ddpfPixelFormat.dwRGBBitCount = 8;
            if (!(MRDisplay_ptr->di_device_caps & 8))
                result = MRD3D_d3d2->lpVtbl->CreateMaterial(MRD3D_d3d2, &d3d_tpage->tp_material, 0);
        } else {
            d3d_tpage->tp_surface_desc.ddpfPixelFormat.dwFlags = 0x40;
            d3d_tpage->tp_surface_desc.ddpfPixelFormat.dwRGBBitCount = 0x10;
            d3d_tpage->tp_surface_desc.ddpfPixelFormat.dwRBitMask = MRDisplay_ptr->di_texture_format.rgb_rmask16;
            d3d_tpage->tp_surface_desc.ddpfPixelFormat.dwGBitMask = MRDisplay_ptr->di_texture_format.rgb_gmask16;
            d3d_tpage->tp_surface_desc.ddpfPixelFormat.dwBBitMask = MRDisplay_ptr->di_texture_format.rgb_bmask16;
            d3d_tpage->tp_surface_desc.ddpfPixelFormat.dwRGBAlphaBitMask = MRDisplay_ptr->di_texture_format.rgb_amask16;
            d3d_tpage->tp_material = 0;
        }
    }
#ifdef D3D_RAMP
    d3d_tpage = &MRD3D_palette_tpage;
    d3d_tpage->tp_surface = 0;
    d3d_tpage->tp_texture = 0;
    d3d_tpage->tp_texture_handle = 0;
    d3d_tpage->tp_material = 0;
    d3d_tpage->tp_material_handle = 0;
    d3d_tpage->tp_surface_desc.dwSize = sizeof(struct _DDSURFACEDESC);
    d3d_tpage->tp_surface_desc.ddpfPixelFormat.dwSize = sizeof(struct _DDPIXELFORMAT);
    d3d_tpage->tp_surface_desc.dwFlags = 0x1007;
    d3d_tpage->tp_surface_desc.dwHeight = 0x40;
    d3d_tpage->tp_surface_desc.dwWidth = 0x40;
    d3d_tpage->tp_surface_desc.ddpfPixelFormat.dwFlags = MRDisplay_ptr->di_texture_format.rgb_flags;
    d3d_tpage->tp_surface_desc.ddpfPixelFormat.dwRGBBitCount = 8;
    result = MRD3D_d3d2->lpVtbl->CreateMaterial(MRD3D_d3d2, &d3d_tpage->tp_material, 0);
#endif
    return 1;
}

#ifdef D3D_RAMP
extern int d3d_pad_12_0;
extern int d3d_pad_12_1;
extern int d3d_pad_12_2;
#else
#endif
s32 MRD3DKillTPages(void)
{
    s32 i;
    MR_D3D_TPAGE *d3d_tpage;

    d3d_tpage = MRD3DTPage;
    for (i = 0; i < 14; i++, d3d_tpage++) {
        if (d3d_tpage->tp_texture) {
            d3d_tpage->tp_texture->lpVtbl->Unload(d3d_tpage->tp_texture);
            if (d3d_tpage->tp_texture) {
                d3d_tpage->tp_texture->lpVtbl->Release(d3d_tpage->tp_texture);
                d3d_tpage->tp_texture = 0;
            }
        }
        if (d3d_tpage->tp_surface) {
            d3d_tpage->tp_surface->lpVtbl->Release(d3d_tpage->tp_surface);
            d3d_tpage->tp_surface = 0;
        }
        if (d3d_tpage->tp_material) {
            d3d_tpage->tp_material->lpVtbl->Release(d3d_tpage->tp_material);
            d3d_tpage->tp_material = 0;
        }
    }
#ifdef D3D_RAMP
    if (MRD3D_palette_tpage.tp_texture) {
        MRD3D_palette_tpage.tp_texture->lpVtbl->Unload(MRD3D_palette_tpage.tp_texture);
        if (MRD3D_palette_tpage.tp_texture) {
            MRD3D_palette_tpage.tp_texture->lpVtbl->Release(MRD3D_palette_tpage.tp_texture);
            MRD3D_palette_tpage.tp_texture = 0;
        }
    }
    if (MRD3D_palette_tpage.tp_surface) {
        MRD3D_palette_tpage.tp_surface->lpVtbl->Release(MRD3D_palette_tpage.tp_surface);
        MRD3D_palette_tpage.tp_surface = 0;
    }
    if (MRD3D_palette_tpage.tp_material) {
        MRD3D_palette_tpage.tp_material->lpVtbl->Release(MRD3D_palette_tpage.tp_material);
        MRD3D_palette_tpage.tp_material = 0;
    }
#endif
    return 1;
}

#ifdef D3D_RAMP
extern int d3d_dl_pad0;
extern int d3d_dl_pad1;
extern int d3d_dl_pad2;
extern int d3d_dl_pad3;
extern int d3d_dl_pad4;
extern int d3d_dl_pad5;
extern int d3d_dl_pad6;
extern int d3d_dl_pad7;
extern int d3d_dl_pad8;
extern int d3d_dl_pad9;
#endif
void MRD3DDownloadTPages(void)
{
#ifdef D3D_RAMP
    s32 index;
    struct _D3DMATERIAL material;
    s32 i;
    s32 j;
    struct IDirect3DTexture *lpintertex;
    u16 *palcolour_src;
    struct IDirectDrawSurface *lpintersurf;
    u16 *ushort_srcptr;
    MR_D3D_TPAGE *d3d_tpage;
    u8 *ubyte_destptr;
    struct _DDSURFACEDESC ddsd;
    u16 *ushort_destptr;
    struct _DDCOLORKEY colorkey;
    s32 result;
#else
    struct IDirect3DTexture *lpintertex;
    s32 i;
    struct _DDSURFACEDESC ddsd;
    struct _DDCOLORKEY colorkey;
    struct IDirectDrawSurface *lpintersurf;
    struct _D3DMATERIAL material;
    s32 result;
    MR_D3D_TPAGE *d3d_tpage;
    u16 *ushort_destptr;
    s32 j;
    u16 *ushort_srcptr;
    s32 index;
    u16 *palcolour_src;
    u8 *ubyte_destptr;
#endif

    for (index = 0; index < 14; index++) {
        d3d_tpage = &MRD3DTPage[index];
        if (d3d_tpage->tp_tpage.tp_flags & 1) {
            d3d_tpage->tp_tpage.tp_flags &= ~1;
            if (d3d_tpage->tp_texture) {
                d3d_tpage->tp_texture->lpVtbl->Unload(d3d_tpage->tp_texture);
                if (d3d_tpage->tp_texture) {
                    d3d_tpage->tp_texture->lpVtbl->Release(d3d_tpage->tp_texture);
                    d3d_tpage->tp_texture = 0;
                }
            }
            if (d3d_tpage->tp_surface) {
                d3d_tpage->tp_surface->lpVtbl->Release(d3d_tpage->tp_surface);
                d3d_tpage->tp_surface = 0;
            }
            if (!(MRDisplay_ptr->di_device_caps & 1)) {
                d3d_tpage->tp_surface_desc.ddsCaps.dwCaps = 0x4001800;
                result = MRD3D_ddraw->lpVtbl->CreateSurface(MRD3D_ddraw, &d3d_tpage->tp_surface_desc, &d3d_tpage->tp_surface, 0);
            } else
                result = 1;
            if (result) {
                d3d_tpage->tp_surface_desc.ddsCaps.dwCaps = 0x4001000;
                result = MRD3D_ddraw->lpVtbl->CreateSurface(MRD3D_ddraw, &d3d_tpage->tp_surface_desc, &d3d_tpage->tp_surface, 0);
            }
            if (MRDisplay_ptr->di_flags & 0x40) {
                result = d3d_tpage->tp_surface->lpVtbl->SetPalette(d3d_tpage->tp_surface, MRD3D_ddPaletteBack);
                colorkey.dwColorSpaceLowValue = MRD3D_colour_key;
                colorkey.dwColorSpaceHighValue = MRD3D_colour_key;
            } else {
                colorkey.dwColorSpaceLowValue = 0;
                colorkey.dwColorSpaceHighValue = 0;
            }
            if (!(MRDisplay_ptr->di_device_caps & 0x400) && (d3d_tpage->tp_tpage.tp_flags & 2))
                result = d3d_tpage->tp_surface->lpVtbl->SetColorKey(d3d_tpage->tp_surface, 8, &colorkey);
            result = d3d_tpage->tp_surface->lpVtbl->QueryInterface(d3d_tpage->tp_surface, &IID_IDirect3DTexture, (void **)&d3d_tpage->tp_texture);
            memset(&ddsd, 0, sizeof(ddsd));
            ddsd.dwSize = sizeof(ddsd);
            ddsd.dwFlags = 0x1006;
            result = d3d_tpage->tp_surface->lpVtbl->GetSurfaceDesc(d3d_tpage->tp_surface, &ddsd);
            ddsd.dwFlags |= 1;
            ddsd.ddsCaps.dwCaps = 0x1800;
            result = MRD3D_ddraw->lpVtbl->CreateSurface(MRD3D_ddraw, &ddsd, &lpintersurf, 0);
            if (MRDisplay_ptr->di_flags & 0x40)
                result = lpintersurf->lpVtbl->SetPalette(lpintersurf, MRD3D_ddPaletteBack);
            memset(&ddsd, 0, sizeof(ddsd));
            ddsd.dwSize = sizeof(ddsd);
            result = lpintersurf->lpVtbl->Lock(lpintersurf, 0, &ddsd, 0, 0);
            if (MRDisplay_ptr->di_flags & 0x40) {
                palcolour_src = d3d_tpage->tp_tpage.tp_ushort_shadow_data;
                for (i = 0; i < 256; i++) {
                    ubyte_destptr = ddsd.lpSurface;
                    j = 256;
                    while (j--) {
                        *ubyte_destptr = MRD3D_colour_trans_ptr[*palcolour_src];
                        ubyte_destptr++;
                        palcolour_src++;
                    }
                    ddsd.lpSurface = (u8 *)ddsd.lpSurface + ddsd.lPitch;
                }
            } else {
                ushort_srcptr = d3d_tpage->tp_tpage.tp_ushort_shadow_data;
                for (i = 0; i < 256; i++) {
                    ushort_destptr = (u16 *)((u8 *)ddsd.lpSurface + ddsd.lPitch * i);
                    memcpy(ushort_destptr, ushort_srcptr, 0x200);
                    ushort_srcptr += 256;
                }
            }
            result = lpintersurf->lpVtbl->Unlock(lpintersurf, 0);
            result = lpintersurf->lpVtbl->QueryInterface(lpintersurf, &IID_IDirect3DTexture, (void **)&lpintertex);
            result = d3d_tpage->tp_texture->lpVtbl->Load(d3d_tpage->tp_texture, lpintertex);
            d3d_tpage->tp_texture_handle = 0;
            result = d3d_tpage->tp_texture->lpVtbl->GetHandle(d3d_tpage->tp_texture, MRD3D_d3dDevice, &d3d_tpage->tp_texture_handle);
            if (!(MRDisplay_ptr->di_device_caps & 8)) {
                memset(&material, 0, sizeof(material));
                material.dwSize = sizeof(material);
                material.diffuse.r = 1.0f;
                material.diffuse.g = 1.0f;
                material.diffuse.b = 1.0f;
                material.diffuse.a = 1.0f;
                material.ambient.r = 1.0f;
                material.ambient.g = 1.0f;
                material.ambient.b = 1.0f;
                material.ambient.a = 1.0f;
                material.hTexture = d3d_tpage->tp_texture_handle;
                material.power = 0.0f;
                material.dwRampSize = 16;
                result = d3d_tpage->tp_material->lpVtbl->SetMaterial(d3d_tpage->tp_material, &material);
                result = d3d_tpage->tp_material->lpVtbl->GetHandle(d3d_tpage->tp_material, MRD3D_d3dDevice2, &d3d_tpage->tp_material_handle);
            }
            if (lpintertex) {
                lpintertex->lpVtbl->Release(lpintertex);
                lpintertex = 0;
            }
            if (lpintersurf) {
                lpintersurf->lpVtbl->Release(lpintersurf);
                lpintersurf = 0;
            }
        }
    }
#ifdef D3D_RAMP
    d3d_tpage = &MRD3D_palette_tpage;
    if (d3d_tpage->tp_texture) {
        d3d_tpage->tp_texture->lpVtbl->Unload(d3d_tpage->tp_texture);
        if (d3d_tpage->tp_texture) {
            d3d_tpage->tp_texture->lpVtbl->Release(d3d_tpage->tp_texture);
            d3d_tpage->tp_texture = 0;
        }
    }
    if (d3d_tpage->tp_surface) {
        d3d_tpage->tp_surface->lpVtbl->Release(d3d_tpage->tp_surface);
        d3d_tpage->tp_surface = 0;
    }
    d3d_tpage->tp_surface_desc.ddsCaps.dwCaps = 0x4001800;
    result = MRD3D_ddraw->lpVtbl->CreateSurface(MRD3D_ddraw, &d3d_tpage->tp_surface_desc, &d3d_tpage->tp_surface, 0);
    result = d3d_tpage->tp_surface->lpVtbl->SetPalette(d3d_tpage->tp_surface, MRD3D_ddPaletteBack);
    result = d3d_tpage->tp_surface->lpVtbl->QueryInterface(d3d_tpage->tp_surface, &IID_IDirect3DTexture, (void **)&d3d_tpage->tp_texture);
    memset(&ddsd, 0, sizeof(ddsd));
    ddsd.dwSize = sizeof(ddsd);
    ddsd.dwFlags = 0x1006;
    result = d3d_tpage->tp_surface->lpVtbl->GetSurfaceDesc(d3d_tpage->tp_surface, &ddsd);
    ddsd.dwFlags |= 1;
    ddsd.ddsCaps.dwCaps = 0x1800;
    result = MRD3D_ddraw->lpVtbl->CreateSurface(MRD3D_ddraw, &ddsd, &lpintersurf, 0);
    result = lpintersurf->lpVtbl->SetPalette(lpintersurf, MRD3D_ddPaletteBack);
    memset(&ddsd, 0, sizeof(ddsd));
    ddsd.dwSize = sizeof(ddsd);
    result = lpintersurf->lpVtbl->Lock(lpintersurf, 0, &ddsd, 0, 0);
    for (i = 0; i < 64; i++)
        for (j = 0; j < 64; j++)
            ((u8 *)ddsd.lpSurface + ddsd.lPitch * i)[j] = ((i & ~3) << 2) + (j >> 2);
    result = lpintersurf->lpVtbl->Unlock(lpintersurf, 0);
    result = lpintersurf->lpVtbl->QueryInterface(lpintersurf, &IID_IDirect3DTexture, (void **)&lpintertex);
    result = d3d_tpage->tp_texture->lpVtbl->Load(d3d_tpage->tp_texture, lpintertex);
    d3d_tpage->tp_texture_handle = 0;
    result = d3d_tpage->tp_texture->lpVtbl->GetHandle(d3d_tpage->tp_texture, MRD3D_d3dDevice, &d3d_tpage->tp_texture_handle);
    memset(&material, 0, sizeof(material));
    material.dwSize = sizeof(material);
    material.diffuse.r = 1.0f;
    material.diffuse.g = 1.0f;
    material.diffuse.b = 1.0f;
    material.ambient.r = 1.0f;
    material.ambient.g = 1.0f;
    material.ambient.b = 1.0f;
    material.power = 0.0f;
    material.hTexture = d3d_tpage->tp_texture_handle;
    material.dwRampSize = 0;
    result = d3d_tpage->tp_material->lpVtbl->SetMaterial(d3d_tpage->tp_material, &material);
    result = d3d_tpage->tp_material->lpVtbl->GetHandle(d3d_tpage->tp_material, MRD3D_d3dDevice2, &d3d_tpage->tp_material_handle);
    if (lpintertex) {
        lpintertex->lpVtbl->Release(lpintertex);
        lpintertex = 0;
    }
    if (lpintersurf)
        lpintersurf->lpVtbl->Release(lpintersurf);
#endif
}

void MRD3DShutdownBuffers(void)
{
    MRD3DKillTPages();
    if (MRD3D_ddPalette) {
        MRD3D_ddPalette->lpVtbl->Release(MRD3D_ddPalette);
        MRD3D_ddPalette = 0;
    }
    if (MRD3D_ddPaletteBack) {
        MRD3D_ddPaletteBack->lpVtbl->Release(MRD3D_ddPaletteBack);
        MRD3D_ddPaletteBack = 0;
    }
    if (MRD3D_d3dMaterial2) {
        MRD3D_d3dMaterial2->lpVtbl->Release(MRD3D_d3dMaterial2);
        MRD3D_d3dMaterial2 = 0;
    }
    if (MRD3D_d3dDevice2) {
        if (MRD3D_d3dViewport2)
            MRD3D_d3dDevice2->lpVtbl->DeleteViewport(MRD3D_d3dDevice2, MRD3D_d3dViewport2);
    }
    if (MRD3D_d3dViewport2) {
        MRD3D_d3dViewport2->lpVtbl->Release(MRD3D_d3dViewport2);
        MRD3D_d3dViewport2 = 0;
    }
    if (MRD3D_d3dDevice) {
        MRD3D_d3dDevice->lpVtbl->Release(MRD3D_d3dDevice);
        MRD3D_d3dDevice = 0;
    }
    if (MRD3D_d3dDevice2) {
        MRD3D_d3dDevice2->lpVtbl->Release(MRD3D_d3dDevice2);
        MRD3D_d3dDevice2 = 0;
    }
}

void MRD3DKillDisplay(void)
{
    s32 clear;
    s32 result;

    FadePrimaryPaletteToBlack(5);
    if (MRD3D_d3dViewport2) {
        result = MRD3D_d3dViewport2->lpVtbl->Clear(MRD3D_d3dViewport2, 1, &MRD3D_clip_rect, 1);
        MRD3DSwapBuffers();
        result = MRD3D_d3dViewport2->lpVtbl->Clear(MRD3D_d3dViewport2, 1, &MRD3D_clip_rect, 1);
        MRD3DSwapBuffers();
    }
    MRD3DShutdownBuffers();
    if (MRD3D_ddSBack) {
        MRD3D_ddSBack->lpVtbl->Release(MRD3D_ddSBack);
        MRD3D_ddSBack = 0;
    }
    if (MRD3D_ddSPrimary) {
        MRD3D_ddSPrimary->lpVtbl->Release(MRD3D_ddSPrimary);
        MRD3D_ddSPrimary = 0;
    }
    if (MRD3D_gdi_handle0) {
        GlobalUnlock(MRD3D_gdi_handle0);
        GlobalFree(MRD3D_gdi_handle0);
        MRD3D_gdi_handle0 = 0;
    }
    if (MRD3D_gdi_handle1) {
        GlobalUnlock(MRD3D_gdi_handle1);
        GlobalFree(MRD3D_gdi_handle1);
        MRD3D_gdi_handle1 = 0;
    }
    if (MRD3D_ddraw) {
        MRD3D_ddraw->lpVtbl->RestoreDisplayMode(MRD3D_ddraw);
        MRD3D_ddraw->lpVtbl->SetCooperativeLevel(MRD3D_ddraw, MRDisplay_ptr->di_hwnd, 0xc);
    }
    if (MRD3D_d3d2) {
        MRD3D_d3d2->lpVtbl->Release(MRD3D_d3d2);
        MRD3D_d3d2 = 0;
    }
    if (MRD3D_ddraw) {
        MRD3D_ddraw->lpVtbl->Release(MRD3D_ddraw);
        MRD3D_ddraw = 0;
    }
}

void MRD3DClearBuffers(void)
{
    s32 clear;
    s32 result;

    if ((MRDisplay_ptr->di_flags & 1) && MRDisplay_ptr->di_drawenv.isbg)
        result = MRD3D_d3dViewport2->lpVtbl->Clear(MRD3D_d3dViewport2, 1, &MRD3D_clip_rect, 1);
}

void MRD3DSetDrawArea(MR_RECT *clip_window)
{
    MRD3D_clip_rect.x1 = clip_window->x;
    MRD3D_clip_rect.y1 = clip_window->y;
    MRD3D_clip_rect.x2 = clip_window->x + clip_window->w;
    MRD3D_clip_rect.y2 = clip_window->y + clip_window->h;
}

void MRD3DDrawSync(s32 val)
{
    s32 result;

    if (MRD3D_ddSBack) {
        if (MRDisplay_ptr->di_flags & 0x10) {
            do {
                result = MRD3D_ddSBack->lpVtbl->GetBltStatus(MRD3D_ddSBack, 2);
            } while (result == 0x8876021c);
        } else {
            do {
                result = MRD3D_ddSBack->lpVtbl->GetFlipStatus(MRD3D_ddSBack, 2);
            } while (result == 0x8876021c);
        }
    }
}

void MRD3DSwapBuffers(void)
{
    s32 result;

    if (MRDisplay_ptr->di_flags & 0x10) {
        MRD3D_ddraw->lpVtbl->WaitForVerticalBlank(MRD3D_ddraw, 1, 0);
        result = MRD3D_ddSPrimary->lpVtbl->BltFast(MRD3D_ddSPrimary, 0, 0, MRD3D_ddSBack, (struct tagRECT *)&MRD3D_clip_rect, 0x10);
    } else {
        result = MRD3D_ddSPrimary->lpVtbl->Flip(MRD3D_ddSPrimary, 0, 1);
    }
    if (result && result == 0x887601c2) {
        DLLApp_funcs->ef_printf("Flip(): Lost surface\n");
        MRD3D_ddSPrimary->lpVtbl->Restore(MRD3D_ddSPrimary);
    }
}

void MRD3DSetDisplayClearColour(u8 red, u8 green, u8 blue)
{
    u32 bg_handle;
    struct _D3DMATERIAL background;
    s32 result;

    memset(&background, 0, sizeof(background));
    background.dwSize = sizeof(background);
    background.diffuse.r = (float)(u32)red / 255.0f;
    background.diffuse.g = (float)(u32)green / 255.0f;
    background.diffuse.b = (float)(u32)blue / 255.0f;
    background.ambient.r = (float)(u32)red / 255.0f;
    background.ambient.g = (float)(u32)green / 255.0f;
    background.ambient.b = (float)(u32)blue / 255.0f;
    background.power = 0;
    background.dwRampSize = 1;
    result = MRD3D_d3dMaterial2->lpVtbl->SetMaterial(MRD3D_d3dMaterial2, &background);
    result = MRD3D_d3dMaterial2->lpVtbl->GetHandle(MRD3D_d3dMaterial2, MRD3D_d3dDevice2, &bg_handle);
    result = MRD3D_d3dViewport2->lpVtbl->SetBackground(MRD3D_d3dViewport2, bg_handle);
}

void MRD3DDrawOTag(MR_VIEWPORT *viewport, u32 *ptr)
{
    u32 index;
    s32 result;

    MRREDraw_viewport = viewport;
    MRViewport_clip_width = viewport->vp_disp_inf.w;
    MRViewport_clip_height = viewport->vp_disp_inf.h;
    result = MRD3D_d3dDevice2->lpVtbl->SetCurrentViewport(MRD3D_d3dDevice2, MRD3D_d3dViewport2);
    for (; *ptr != MRD3D_ot_term; ptr = (u32 *)(*ptr & ~1)) {
        if (!(*ptr & 1)) {
            index = ptr[1] & 0xff;
            MRD3D_draw_funcs[index](ptr);
        }
    }
}

s32 MRD3DWMActivate(void *hWnd, u32 msg, u32 wParam, s32 lParam)
{
    s32 activate;
    s32 i;
    s32 result;
    u32 flags;

    activate = wParam;
    if (!(MRDisplay_ptr->di_flags & 1))
        return 0;
    if (activate) {
        if (MRD3D_ddraw) {
            result = MRD3D_ddraw->lpVtbl->SetCooperativeLevel(MRD3D_ddraw, MRDisplay_ptr->di_hwnd, 0x57);
            flags = (MRDisplay_ptr->di_disp_data->dd_flags & 2) ? 1 : 0;
            DLLApp_funcs->ef_printf("\nPossible unhandled exception in IDirectDraw2::SetDisplayMode:\n");
            result = MRD3D_ddraw->lpVtbl->SetDisplayMode(MRD3D_ddraw, MRDisplay_ptr->di_disp_data->dd_width, MRDisplay_ptr->di_disp_data->dd_height, MRDisplay_ptr->di_disp_data->dd_bitdepth, 0, flags);
            if (MRD3D_ddSPrimary)
                result = MRD3D_ddSPrimary->lpVtbl->Restore(MRD3D_ddSPrimary);
            if (MRD3D_ddSBack)
                result = MRD3D_ddSBack->lpVtbl->Restore(MRD3D_ddSBack);
            for (i = 0; i < 14; i++) {
                if (MRD3DTPage[i].tp_surface)
                    result = MRD3DTPage[i].tp_surface->lpVtbl->Restore(MRD3DTPage[i].tp_surface);
                MRD3DTPage[i].tp_tpage.tp_flags |= 1;
            }
            if (MRDisplay_ptr->di_flags & 0x20) {
                result = MRD3D_ddSBack->lpVtbl->SetPalette(MRD3D_ddSBack, MRD3D_ddPaletteBack);
                result = MRD3D_ddSPrimary->lpVtbl->SetPalette(MRD3D_ddSPrimary, MRD3D_ddPalette);
            }
            MRD3DDownloadTPages();
            MRD3DResetStates();
        }
        MRDisplay_ptr->di_flags |= 2;
        return 0;
    }
    if (MRD3D_ddraw) {
        result = MRD3D_ddraw->lpVtbl->FlipToGDISurface(MRD3D_ddraw);
        DLLApp_funcs->ef_printf("\nPossible unhandled exception in IDirectDraw2::RestoreDisplayMode:\n");
        result = MRD3D_ddraw->lpVtbl->RestoreDisplayMode(MRD3D_ddraw);
        result = MRD3D_ddraw->lpVtbl->SetCooperativeLevel(MRD3D_ddraw, MRDisplay_ptr->di_hwnd, 0xc);
    }
    MRDisplay_ptr->di_flags &= ~2;
    return 0;
}

void MRD3DGrabScreen(void)
{
    DLLApp_funcs->ef_printf("API: Sorry screen grab does not exist for D3D\n");
}

void MRD3DSetPalette(MR_CVEC *palette)
{
    u8 blue;
    u8 green;
    u8 red;
    s32 result;

    if (MRDisplay_ptr->di_flags & 0x60) {
        red = MRDisplay_ptr->di_drawenv.bgcol;
        green = MRDisplay_ptr->di_drawenv.bgcol >> 8;
        blue = MRDisplay_ptr->di_drawenv.bgcol >> 16;
        MRD3D_current_palette = MRD3D_palette;
        result = MRD3D_ddPalette->lpVtbl->GetEntries(MRD3D_ddPalette, 0, 0, 0x100, (struct tagPALETTEENTRY *)MRD3D_palette);
        MRD3DShutdownBuffers();
        MRD3DSetupBuffers(palette);
        MRD3D_current_palette = 0;
        MRD3DSetDisplayClearColour(red, green, blue);
    }
}

#ifndef D3D_RAMP
/* The 16-bit build has this function too, but nothing calls it there: its link drops it and these COMMON variables.
   Its two address relocations still count in the size of the .reloc section. */
MR_COLOUR_LINK *MRD3D_colour_history;
u32 MRD3DBlack_index;
#endif
void MRResetColourHistoryList(void)
{
    s32 i;
    MR_COLOUR_LINK *link;

    i = 64;
    link = MRD3D_colour_history;
    for (; i != 0; i--) {
        *(u16 *)&link->colour = 0;
#ifdef D3D_RAMP
        link->index = MRD3D_colour_black;
#else
        link->index = MRD3DBlack_index;
#endif
        link = link->next_link;
    }
}

#ifdef D3D_RAMP
extern int d3d_pad_26_0;
extern int d3d_pad_26_1;
extern int d3d_pad_26_2;
extern int d3d_pad_26_3;
extern int d3d_pad_26_4;
extern int d3d_pad_26_5;
extern int d3d_pad_26_6;
extern int d3d_pad_26_7;
extern int d3d_pad_26_8;
extern int d3d_pad_26_9;
#else
extern int d3d_pad_16_0;
extern int d3d_pad_16_1;
extern int d3d_pad_16_2;
extern int d3d_pad_16_3;
extern int d3d_pad_16_4;
#endif
#ifdef D3D_RAMP
void MRD3DBuildPaletteIndexLookup(void)
{
    PALETTECOLOUR_565 pal;
    u8 r;
    u8 g;
    u8 b;

    pal.b = 0;
    pal.g = 0;
    pal.r = 0;
    MRD3D_colour_black = MRD3D_palette_lookup[0];
    for (r = 0; r < 16; r++) {
        for (g = 0; g < 16; g++) {
            for (b = 0; b < 16; b++) {
                pal.r = r << 1;
                pal.g = g << 2;
                pal.b = b << 1;
                MRD3D_index_lookup[((r << 4) + g << 4) + b] = MRD3D_palette_lookup[*(u16 *)&pal];
            }
        }
    }
}
#else
void MRD3DBuildPaletteIndexLookup(void)
{
    MRD3D_palette_index = *MRD3D_palette_lookup;
}
#endif

#ifdef D3D_RAMP
void MRD3DBuildPaletteFloatUVLookups(void)
{
    s32 index;
    u8 u;
    u8 v;

    for (index = 0; index < 256; index++) {
        v = index >> 4;
        u = index - (v << 4);
        u = u * 4 + 1;
        v = v * 4 + 1;
        MRD3D_fu_lookup[index] = (float)(u32)u * (1.0f / 64.0f);
        MRD3D_fv_lookup[index] = (float)(u32)v * (1.0f / 64.0f);
    }
}
#endif

#ifdef D3D_RAMP
void MRD3DCalculateUVs(u8 r, u8 g, u8 b, float *fu, float *fv)
{
    u8 palette_index;

    r >>= 4;
    g >>= 4;
    b >>= 4;
    palette_index = MRD3D_index_lookup[(((r << 4) + g) << 4) + b];
    *fu = MRD3D_fu_lookup[palette_index];
    *fv = MRD3D_fv_lookup[palette_index];
}
#endif

s32 MRD3DSetSplashScreen(u32 splash_id)
{
    struct tagBITMAPINFOHEADER *lpbi;
    struct tagBITMAP bm;
    s32 xx;
    s32 n;
    struct _DDSURFACEDESC ddsd;
    void *hdc;
    struct tagPALETTEENTRY stored[256];
    s32 hh;
    struct tagRGBQUAD *prgb;
    u16 splash_screen;
    void *h;
    void *hbm;
    void *hdcImage;
    s32 i;
    s32 yy;
    s32 clear;
    u16 fade_shift;
    s32 ww;
    struct tagPALETTEENTRY ape[256];
    s32 result;

    clear = 0;
    splash_screen = (u16)splash_id;
    fade_shift = (u16)(splash_id >> 16);
    if (!fade_shift)
        fade_shift = 5;
    if (!splash_screen) {
        if (MRDisplay_ptr->di_flags & 0x20) {
            DLLApp_funcs->ef_printf("Fading to original palette\n");
            FadePrimaryPaletteToBlack(fade_shift);
            clear |= 1;
            result = MRD3D_d3dViewport2->lpVtbl->Clear(MRD3D_d3dViewport2, 1, &MRD3D_clip_rect, clear);
            MRD3DSwapBuffers();
            FadePrimaryPaletteToBackPalette(fade_shift);
        }
        return 1;
    }
    DLLApp_funcs->ef_printf("Fading in splash screen\n");
    h = FindResource(MRDisplay_ptr->di_hmodule, (char *)splash_screen, (char *)2);
    if (!h)
        return 0;
    lpbi = LockResource(LoadResource(MRDisplay_ptr->di_hmodule, h));
    if (!lpbi)
        return 0;
    prgb = (struct tagRGBQUAD *)(lpbi->biSize + (u8 *)lpbi);
    if (!lpbi || lpbi->biSize < 0x28 || lpbi->biBitCount > 8)
        n = 0;
    else if (lpbi->biClrUsed)
        n = lpbi->biClrUsed;
    else
        n = 1 << lpbi->biBitCount;
    if (!n)
        return 0;
    for (i = 0; i < n; i++) {
        ape[i].peRed = prgb[i].rgbRed;
        ape[i].peGreen = prgb[i].rgbGreen;
        ape[i].peBlue = prgb[i].rgbBlue;
        ape[i].peFlags = 0x40;
    }
    for (; i < 256; i++) {
        ape[i].peRed = 0;
        ape[i].peGreen = 0;
        ape[i].peBlue = 0;
        ape[i].peFlags = 0x40;
    }
    hbm = LoadImage(MRDisplay_ptr->di_hinstance, (char *)splash_screen, 0, 0, 0, 0x2000);
    if (!hbm)
        return 0;
    hdcImage = CreateCompatibleDC(0);
    if (!hdcImage)
        return 0;
    SelectObject(hdcImage, hbm);
    GetObject(hbm, 0x18, &bm);
    ddsd.dwSize = sizeof(ddsd);
    ddsd.dwFlags = 6;
    MRD3D_ddSBack->lpVtbl->Restore(MRD3D_ddSBack);
    MRD3D_ddSBack->lpVtbl->GetSurfaceDesc(MRD3D_ddSBack, &ddsd);
    if (MRD3D_ddPaletteBack) {
        MRD3D_ddPaletteBack->lpVtbl->GetEntries(MRD3D_ddPaletteBack, 0, 0, 256, stored);
        MRD3D_ddPaletteBack->lpVtbl->SetEntries(MRD3D_ddPaletteBack, 0, 0, 256, ape);
    }
    MRClearDDSurface(MRD3D_ddSBack);
    result = MRD3D_ddSPrimary->lpVtbl->GetDC(MRD3D_ddSBack, &hdc);
    if (!result) {
        xx = (ddsd.dwWidth - bm.bmWidth) >> 1;
        yy = (ddsd.dwHeight - bm.bmHeight) >> 1;
        ww = bm.bmWidth;
        hh = bm.bmHeight;
        if (xx < 0) {
            xx = 0;
            ww = ddsd.dwWidth;
        }
        if (yy < 0) {
            yy = 0;
            hh = ddsd.dwHeight;
        }
        if (GetDeviceCaps(hdc, 0x26) & 0x800)
            result = StretchBlt(hdc, xx, yy, ww, hh, hdcImage, 0, 0, bm.bmWidth, bm.bmHeight, 0xcc0020);
        MRD3D_ddSBack->lpVtbl->ReleaseDC(MRD3D_ddSBack, hdc);
    }
    DeleteDC(hdcImage);
    DeleteObject(hbm);
    MRD3DDrawSync(0);
    FadePrimaryPaletteToBlack(fade_shift);
    MRD3DSwapBuffers();
    FadePrimaryPaletteToBackPalette(fade_shift);
    if (MRD3D_ddPaletteBack)
        MRD3D_ddPaletteBack->lpVtbl->SetEntries(MRD3D_ddPaletteBack, 0, 0, 256, stored);
    return 1;
}

s32 MRClearDDSurface(struct IDirectDrawSurface *lpSurface)
{
    struct tagRECT DestRect;
    struct _DDBLTFX ddbltfx;
    struct _DDSURFACEDESC ddsd;

    if (!lpSurface)
        return 0;
    memset(&ddsd, 0, sizeof(ddsd));
    ddsd.dwSize = sizeof(ddsd);
    if (lpSurface->lpVtbl->GetSurfaceDesc(lpSurface, &ddsd))
        return 0;
    memset(&ddbltfx, 0, sizeof(ddbltfx));
    ddbltfx.dwSize = sizeof(ddbltfx);
    ddbltfx.dwFillColor = 0;
    SetRect(&DestRect, 0, 0, ddsd.dwWidth, ddsd.dwHeight);
    return lpSurface->lpVtbl->Blt(lpSurface, &DestRect, 0, 0, 0x1000400, &ddbltfx) == 0;
}

void FadePrimaryPaletteToBackPalette(s32 shift)
{
    struct tagPALETTEENTRY source_palette[256];
    s32 result;

    if (MRD3D_ddPalette) {
        result = MRD3D_ddPaletteBack->lpVtbl->GetEntries(MRD3D_ddPaletteBack, 0, 0, 0x100, source_palette);
        FadePrimaryPaletteTo(source_palette, shift);
    }
}

void FadePrimaryPaletteToBlack(s32 shift)
{
    struct tagPALETTEENTRY source_palette[256];

    if (MRD3D_ddPalette) {
        memset(source_palette, 0, sizeof(source_palette));
        FadePrimaryPaletteTo(source_palette, shift);
    }
}

#define CLAMP_LOW(x) ((x) > 0 ? (x) : 0)
#define CLAMP_HIGH(x) ((x) < 255 ? (x) : 255)

void FadePrimaryPaletteTo(struct tagPALETTEENTRY *dest_palette, s32 shift)
{
    s32 deltag[256];
    s32 palr[256];
    s32 palb[256];
    struct tagPALETTEENTRY source_palette[256];
    s32 deltar[256];
    s32 deltab[256];
    s32 j;
    s32 i;
    s32 palg[256];
    s32 result;

    if (MRD3D_ddPalette) {
        result = MRD3D_ddPalette->lpVtbl->GetEntries(MRD3D_ddPalette, 0, 0, 0x100, source_palette);
        for (i = 0; i < 256; i++) {
            deltar[i] = dest_palette[i].peRed - source_palette[i].peRed;
            deltag[i] = dest_palette[i].peGreen - source_palette[i].peGreen;
            deltab[i] = dest_palette[i].peBlue - source_palette[i].peBlue;
            palr[i] = source_palette[i].peRed << shift;
            palg[i] = source_palette[i].peGreen << shift;
            palb[i] = source_palette[i].peBlue << shift;
        }
        for (j = 1 << shift; j; j--) {
            for (i = 0; i < 256; i++) {
                palr[i] += deltar[i];
                palg[i] += deltag[i];
                palb[i] += deltab[i];
                source_palette[i].peRed = CLAMP_HIGH(CLAMP_LOW(palr[i] >> shift));
                source_palette[i].peGreen = CLAMP_HIGH(CLAMP_LOW(palg[i] >> shift));
                source_palette[i].peBlue = CLAMP_HIGH(CLAMP_LOW(palb[i] >> shift));
            }
            result = MRD3D_ddraw->lpVtbl->WaitForVerticalBlank(MRD3D_ddraw, 1, 0);
            result = MRD3D_ddPalette->lpVtbl->SetEntries(MRD3D_ddPalette, 0, 0, 0x100, source_palette);
        }
    }
}

void SetupColourTranslationTable(void)
{
#ifdef D3D_RAMP
    COLOUR_INDEX *colour_index_ptr;
    u32 b;
    s32 tempb;
    u8 *colour_trans_tab_ptr;
    s32 i;
    u32 g;
    MR_CVEC *palette;
    u32 min_colour_dist;
    s32 tempg;
    MR_CVEC *temp_palette;
    s32 tempr;
    COLOUR_INDEX colour_table[257];
    u32 r;
#else
    COLOUR_INDEX colour_table[257];
    MR_CVEC *palette;
    u32 b;
    u8 *colour_trans_tab_ptr;
    MR_CVEC *temp_palette;
    s32 tempr;
    s32 tempg;
    COLOUR_INDEX *colour_index_ptr;
    s32 i;
    u32 min_colour_dist;
    s32 tempb;
    u32 g;
    u32 r;
#endif

    colour_trans_tab_ptr = MRD3D_colour_trans_ptr;
    colour_index_ptr = colour_table;
    palette = MRDisplay_ptr->di_palette;
    for (i = 0; i < 256; i++) {
        if (palette->b + palette->r + palette->g == 0) {
            *colour_trans_tab_ptr = (u8)i;
        } else {
            temp_palette = MRDisplay_ptr->di_palette;
            while (temp_palette != palette) {
                if (temp_palette->r == palette->r && temp_palette->g == palette->g && temp_palette->b == palette->b)
                    break;
                temp_palette++;
            }
            if (temp_palette == palette) {
                colour_index_ptr->palette_ptr = palette;
                colour_index_ptr->colour_index = i;
                colour_index_ptr++;
            }
        }
        palette++;
    }
    colour_index_ptr->colour_index = -1;
    b = 8;
    for (r = 0; r < 256; r += 8) {
        for (g = 0; g < 256; g += 4) {
            for (; b < 256; b += 8) {
                min_colour_dist = 0xffffffff;
                colour_index_ptr = colour_table;
                colour_trans_tab_ptr++;
                while (colour_index_ptr->colour_index != -1) {
                    tempr = r - colour_index_ptr->palette_ptr->r;
                    tempr *= tempr;
                    tempg = g - colour_index_ptr->palette_ptr->g;
                    tempr += tempg * tempg;
                    tempb = b - colour_index_ptr->palette_ptr->b;
                    tempr += tempb * tempb;
                    if (min_colour_dist > (u32)tempr) {
                        *colour_trans_tab_ptr = (u8)colour_index_ptr->colour_index;
                        min_colour_dist = tempr;
                        if (tempr == 0)
                            break;
                    }
                    colour_index_ptr++;
                }
            }
            b = 0;
        }
    }
}
