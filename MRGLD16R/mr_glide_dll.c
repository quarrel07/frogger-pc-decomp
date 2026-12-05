#define GLIDE_RENDER
#define GLIDE_DLL
#include "glide.h"
/* stands for declarations of the original (system headers) that are not reproduced */
extern int dll_decl_pad0;
extern int dll_decl_pad1;
extern int dll_decl_pad2;
extern int dll_decl_pad3;
extern int dll_decl_pad4;
extern int dll_decl_pad5;
extern int dll_decl_pad6;
extern int dll_decl_pad7;

__declspec(dllimport) void *__stdcall LoadLibraryA(const char *);
__declspec(dllimport) s32 __stdcall FreeLibrary(void *);
__declspec(dllimport) u32 __stdcall GetModuleFileNameA(void *, char *, u32);
__declspec(dllimport) void *__stdcall GetProcAddress(void *, const char *);
__declspec(dllimport) s32 __stdcall IsBadCodePtr(void *);

#ifdef GAME_DATA    /* the values come from your own DLL: tools/dll_build.py */
static void *Glide_DLL = {
#include "1000e4e0.h"
};
static MR_GET_PROC_FUNCTION DLLFunction_table[48] = {
#include "1000e4e8.h"
};
#else               /* without the values (and their 47 texts), DllMain and MRDLLAttach do not match */
static void *Glide_DLL;
static MR_GET_PROC_FUNCTION DLLFunction_table[48];
#endif

static s32 MRDLLAttach(void);
static void MRDLLDetach(void);

s32 __stdcall MRGlideSetupRenderer(MR_DISPLAY *display_ptr, MR_RENDERER *re_ptr, MR_EXPORT_FUNC *funcs)
{
    MRDisplay_ptr = display_ptr;
    re_ptr->re_create_display = MRGlideCreateDisplay;
    re_ptr->re_kill_display = MRGlideKillDisplay;
    re_ptr->re_clear_buffers = MRGlideClearBuffers;
    re_ptr->re_draw_sync = MRGlideDrawSync;
    re_ptr->re_swap_buffers = MRGlideSwapBuffers;
    re_ptr->re_download_tpages = MRGlideDownloadTPages;
    re_ptr->re_set_render_caps = MRGlideSetRenderCaps;
    re_ptr->re_grab_screen = MRGlideGrabScreen;
    re_ptr->re_set_palette = MRGlideSetPalette;
    re_ptr->re_initialise_renderer = MRInitialiseRenderer;
    re_ptr->re_deinitialise_renderer = MRDeinitialiseRenderer;
    re_ptr->re_set_display_clear_colour = MRGlideSetDisplayClearColour;
    re_ptr->re_begin_scene = MRGlideBeginScene;
    re_ptr->re_end_scene = MRGlideEndScene;
    re_ptr->re_draw_otag = MRGlideDrawOTag;
    re_ptr->re_wm_activate = MRGlideWMActivate;
    re_ptr->re_set_splash_screen = 0;
    re_ptr->re_tpages = MRGlideTPage_ptrs;
    re_ptr->re_set_gamma_correction = MRGlideSetGammaCorrection;
    re_ptr->re_enable_fog = MRGlideEnableFog;
    re_ptr->re_create_fog = MRGlideCreateFog;
    DLLApp_funcs = funcs;
    if (funcs->ef_printf != 0 && IsBadCodePtr(funcs->ef_printf) == 0 &&
        funcs->ef_allocmem != 0 && IsBadCodePtr(funcs->ef_allocmem) == 0 &&
        funcs->ef_freemem != 0 && IsBadCodePtr(funcs->ef_freemem) == 0)
        return 1;
    return 0;
}

s32 __stdcall DllMain(void *handle, u32 access, void *reserved)
{
    char dllname[256];
    GrHwConfiguration hwconfig;
    char message[80];
    char version[80];

    switch (access) {
    case 0:
        if (Glide_DLL != 0) {
            FreeLibrary(Glide_DLL);
            MRDLLDetach();
            Glide_DLL = 0;
            return 1;
        }
        break;
    case 1:
        Glide_DLL = LoadLibraryA("glide2x.dll");
        if (Glide_DLL == 0)
            return 0;
        if (MRDLLAttach() == 0)
            return 0;
        GetModuleFileNameA(Glide_DLL, dllname, 256);
        GRGlideGetVersion(version);
        GRSstQueryHardware(&hwconfig);
        break;
    case 2:
    case 3:
        return 0;
    default:
        return 0;
    }
    return 1;
}

static s32 MRDLLAttach(void)
{
    MR_GET_PROC_FUNCTION *ptr;

    for (ptr = DLLFunction_table; ptr->dll != 0; ptr++) {
        *ptr->func_ptr = (u32)GetProcAddress(*ptr->dll, ptr->func_name);
        if (*ptr->func_ptr == 0)
            return 0;
    }
    DLLApp_funcs = 0;
    return 1;
}

static void MRDLLDetach(void)
{
    MR_GET_PROC_FUNCTION *ptr;

    for (ptr = DLLFunction_table; ptr->dll != 0; ptr++)
        *ptr->func_ptr = 0;
    DLLApp_funcs = 0;
}
