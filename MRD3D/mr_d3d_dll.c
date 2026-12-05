#include "d3d.h"

__declspec(dllimport) s32 __stdcall IsBadCodePtr(void *);

s32 MRInitialiseRenderer(void *);
void MRDeinitialiseRenderer(void);
s32 MRD3DCreateDisplay(void);
void MRD3DKillDisplay(void);
void MRD3DClearBuffers(void);
void MRD3DDrawSync(s32);
void MRD3DSwapBuffers(void);
void MRD3DDownloadTPages(void);
void MRD3DSetRenderCaps(void);
void MRD3DGrabScreen(void);
void MRD3DSetPalette(MR_CVEC *);
void MRD3DSetDisplayClearColour(u8, u8, u8);
void MRD3DBeginScene(void);
void MRD3DEndScene(void);
void MRD3DDrawOTag(MR_VIEWPORT *, u32 *);
s32 MRD3DWMActivate(void *, u32, u32, s32);
s32 MRD3DSetSplashScreen(u32);

#ifdef D3D_RAMP
extern int d3d_dll_A_0;
extern int d3d_dll_A_1;
extern int d3d_dll_A_2;
extern int d3d_dll_A_3;
extern int d3d_dll_A_4;
extern int d3d_dll_A_5;
extern int d3d_dll_A_6;
extern int d3d_dll_A_7;
extern int d3d_dll_A_8;
extern int d3d_dll_A_9;
extern int d3d_dll_A_10;
extern int d3d_dll_A_11;
extern int d3d_dll_A_12;
#else
#endif
s32 __stdcall MRD3DSetupRenderer(MR_DISPLAY *display_ptr, MR_RENDERER *re_ptr, MR_EXPORT_FUNC *funcs)
{
    MRDisplay_ptr = display_ptr;
    re_ptr->re_create_display = MRD3DCreateDisplay;
    re_ptr->re_kill_display = MRD3DKillDisplay;
    re_ptr->re_clear_buffers = MRD3DClearBuffers;
    re_ptr->re_draw_sync = MRD3DDrawSync;
    re_ptr->re_swap_buffers = MRD3DSwapBuffers;
    re_ptr->re_download_tpages = MRD3DDownloadTPages;
    re_ptr->re_set_render_caps = MRD3DSetRenderCaps;
    re_ptr->re_grab_screen = MRD3DGrabScreen;
    re_ptr->re_set_palette = MRD3DSetPalette;
    re_ptr->re_set_display_clear_colour = MRD3DSetDisplayClearColour;
    re_ptr->re_begin_scene = MRD3DBeginScene;
    re_ptr->re_end_scene = MRD3DEndScene;
    re_ptr->re_initialise_renderer = MRInitialiseRenderer;
    re_ptr->re_deinitialise_renderer = MRDeinitialiseRenderer;
    re_ptr->re_tpages = MRD3DTPage_ptrs;
    re_ptr->re_draw_otag = MRD3DDrawOTag;
    re_ptr->re_wm_activate = MRD3DWMActivate;
    re_ptr->re_set_splash_screen = MRD3DSetSplashScreen;
    DLLApp_funcs = funcs;
    if (funcs->ef_printf && !IsBadCodePtr((void *)funcs->ef_printf)
        && funcs->ef_allocmem && !IsBadCodePtr((void *)funcs->ef_allocmem)
        && funcs->ef_freemem && !IsBadCodePtr((void *)funcs->ef_freemem)) {
        DLLApp_funcs->ef_printf("API: USING D3D DLL\n");
        return 1;
    }
    return 0;
}

s32 __stdcall DllMain(void *handle, u32 access, void *reserved)
{
    switch (access) {
    case 0:
        MRD3D_hinstance = 0;
        return 1;
    case 1:
        MRD3D_hinstance = handle;
        return 1;
    case 2:
    case 3:
        return 0;
    }
    return 0;
}
