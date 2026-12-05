#include <stdio.h>
#include <io.h>
#include <fcntl.h>
#include <string.h>
#include "glide.h"

s32 MRInitialiseRenderer(MR_RENDERER_CORE *renderer_core)
{
    s32 j;
    s32 i;
    u32 store;

    GRGlideInit();
    MRDisplay_ptr->di_flags |= 4;
    MRDisplay_ptr->di_device_caps = renderer_core->rc_caps;
    MRDisplay_ptr->di_change_caps = renderer_core->rc_caps_mask;
    MRDisplay_ptr->di_active_caps = renderer_core->rc_caps_user;
    MRDisplay_ptr->di_alpha_ref = (renderer_core->rc_alpha << 8) / 100;
    MRDisplay_ptr->di_disp_data->dd_width = (u16)renderer_core->rc_width;
    MRDisplay_ptr->di_disp_data->dd_height = (u16)renderer_core->rc_height;
    MRDisplay_ptr->di_disp_data->dd_bitdepth = (u16)renderer_core->rc_bitdepth;
    MRDisplay_ptr->di_disp_data->dd_flags = renderer_core->rc_flags;

    switch (MRDisplay_ptr->di_disp_data->dd_height) {
    case 384:
        MRDisplay_ptr->di_disp_data->dd_resolution = 3;
        break;
    case 400:
        MRDisplay_ptr->di_disp_data->dd_resolution = 6;
        break;
    case 480:
        MRDisplay_ptr->di_disp_data->dd_resolution = 7;
        break;
    case 600:
        MRDisplay_ptr->di_disp_data->dd_resolution = 8;
        break;
    }

    memset(MRGlideTPage, 0, sizeof(MRGlideTPage));
    memset(MRGlideTPage_ptrs, 0, sizeof(MRGlideTPage_ptrs));

    for (i = 0; i < 256; i++) {
        j = i * 2;
        MRColour_remap[i] = j < 255 ? j : 255;
    }

    for (i = 1; i < 0x8000; i++)
        MROne_over_z[i] = 1.0f / (float)i;
    MROne_over_z[0] = MROne_over_z[1];

    _asm {
        finit
        fwait
        fstcw word ptr store
        fwait
        mov eax, store
        and eax, 0xfffffcff
        mov store, eax
        fldcw word ptr store
        fwait
    }
    return 1;
}

void MRDeinitialiseRenderer(void)
{
    GRGlideShutdown();
}

s32 MRGlideCreateDisplay(void)
{
    MRDisplay_ptr->di_texture_format.rgb_bits.a = 1;
    MRDisplay_ptr->di_texture_format.rgb_bits.r = 5;
    MRDisplay_ptr->di_texture_format.rgb_bits.g = 5;
    MRDisplay_ptr->di_texture_format.rgb_bits.b = 5;
    MRDisplay_ptr->di_texture_format.rgb_amask16 = 0x8000;
    MRDisplay_ptr->di_texture_format.rgb_rmask16 = 0x7c00;
    MRDisplay_ptr->di_texture_format.rgb_gmask16 = 0x3e0;
    MRDisplay_ptr->di_texture_format.rgb_bmask16 = 0x1f;
    MRGlidePrepDisplay();
    if (!MRGlideCreateTPages())
        return 0;
    return 1;
}

void MRGlidePrepDisplay(void)
{
    GRSstSelect(0);
    GRSstWinOpen((u32)MRDisplay_ptr->di_hwnd, MRDisplay_ptr->di_disp_data->dd_resolution, 0, 1, 0, 2, 0);
    GRDepthBufferMode(0);
    GRDepthMask(0);
    GRCullMode(0);
    GRTexMipMapMode(0, 0, 0);
    GRTexCombine(0, 1, 8, 1, 0, 0, 0);
    GRChromakeyValue(0);
    GRAlphaTestReferenceValue((u8)MRDisplay_ptr->di_alpha_ref);
    MRGlideSetDrawArea(&MRDisplay_ptr->di_screen[0]);
    MRGlide_set_render_caps = 0;
    MRGlideSetRenderCaps();
}

void MRGlideKillDisplay(void)
{
    MRGlideKillTPages();
    GRSstWinClose();
}

void MRGlideClearBuffers(void)
{
    if ((MRDisplay_ptr->di_flags & 1) && MRDisplay_ptr->di_drawenv.isbg)
        GRBufferClear(MRDisplay_ptr->di_drawenv.bgcol, 0, 0xffff);
}

void MRGlideSetDrawArea(MR_RECT *clip_window)
{
    GRClipWindow(clip_window->x, clip_window->y, clip_window->x + clip_window->w, clip_window->y + clip_window->h);
}

void MRGlideDrawSync(s32 val)
{
    while (GRBufferNumPending() > 0)
        ;
}

void MRGlideSwapBuffers(void)
{
    GRBufferSwap(1);
}

s32 MRGlideCreateTPages(void)
{
    s32 i;
    u32 start_address;
    u32 mem_req;
    u32 end_address;
    s32 num_tpages;
    MR_GLIDE_TPAGE *tpage;

    start_address = GRTexMinAddress(0);
    end_address = GRTexMaxAddress(0);
    num_tpages = 14;
    for (i = 0; i < num_tpages; i++) {
        tpage = &MRGlideTPage[i];
        MRGlideTPage_ptrs[i] = &tpage->gl_tpage;
        tpage->gl_grtexinfo.smallLod = 0;
        tpage->gl_grtexinfo.largeLod = 0;
        tpage->gl_grtexinfo.aspectRatio = 3;
        tpage->gl_grtexinfo.format = 11;
        tpage->gl_grtexinfo.data = tpage->gl_tpage.tp_ushort_shadow_data;
        tpage->gl_tpage.tp_address = start_address;
        mem_req = GRTexTextureMemRequired(1, &tpage->gl_grtexinfo);
        start_address += mem_req;
        if (start_address > end_address)
            return 0;
    }
    return 1;
}

void MRGlideKillTPages(void)
{
}

/* declaration spacing (matches the original's numbering) */
extern int glide_decl_pad0;
extern int glide_decl_pad1;
extern int glide_decl_pad2;
extern int glide_decl_pad3;
extern int glide_decl_pad4;
extern int glide_decl_pad5;
extern int glide_decl_pad6;
extern int glide_decl_pad7;

void MRGlideDownloadTPages(void)
{
    s32 i;
    MR_GLIDE_TPAGE *tpage_ptr;

    tpage_ptr = MRGlideTPage;
    for (i = 0; i < 14; i++) {
        if (tpage_ptr->gl_tpage.tp_flags & 1)
            GRTexDownloadMipMap(0, tpage_ptr->gl_tpage.tp_address, 1, &tpage_ptr->gl_grtexinfo);
        tpage_ptr++;
    }
}

void MRGlideSetRenderCaps(void)
{
    u32 set;
    u32 newcaps;

    set = MRDisplay_ptr->di_active_caps & MRDisplay_ptr->di_change_caps;
    if (MRGlide_set_render_caps == 0) {
        newcaps = 0xffffffff;
        MRGlide_set_render_caps = set;
    } else {
        newcaps = MRGlide_set_render_caps ^ set;
        MRGlide_set_render_caps = set;
    }
    if (newcaps & 0x4000) {
        if (set & 0x4000)
            GRTexFilterMode(0, 1, 1);
        else
            GRTexFilterMode(0, 0, 0);
    }
    if (newcaps & 0x10000) {
        if (set & 0x10000)
            GRDitherMode(2);
        else
            GRDitherMode(0);
    }
}

void MRGlideGrabScreen(void)
{
    u32 *ul_ptr;
    u32 width;
    u32 pixel2;
    char filename[25];
#ifdef GAME_DATA    /* the values come from your own DLL: tools/dll_build.py */
    static s32 count = {
#include "1000e0c0.h"
    };
#else
    static s32 count;
#endif
    s32 fh;
    s32 imagesize;
    GrLfbInfo_t info;
    s32 i;
    u8 *buffer_ptr;
    s32 j;
    MR_BMP_HEADER bmp;
    u8 *buffer;
    char *read_ptr;

    DLLApp_funcs->ef_printf("GLIDEAPI: Screen grab: ");
    if (!GRLfbLock(0, 0, 0xff, 0, 0, &info))
        return;
    imagesize = MRDisplay_ptr->di_disp_data->dd_height * MRDisplay_ptr->di_disp_data->dd_width * 9;
    memset(&bmp, 0, 0x36);
    bmp.bmp_fh.bfType = 0x4d42;
    bmp.bmp_fh.bfSize = imagesize + 0x36;
    bmp.bmp_fh.bfOffBits = 0x36;
    bmp.bmp_info.biSize = 0x28;
    bmp.bmp_info.biWidth = MRDisplay_ptr->di_disp_data->dd_width;
    bmp.bmp_info.biHeight = MRDisplay_ptr->di_disp_data->dd_height;
    bmp.bmp_info.biPlanes = 1;
    bmp.bmp_info.biBitCount = 24;
    bmp.bmp_info.biCompression = 0;
    bmp.bmp_info.biSizeImage = imagesize;
    do {
        sprintf(filename, "%s%02d.bmp", "screen", count);
        count++;
    } while (access(filename, 0) == 0);
    fh = open(filename, 0x8101);
    if (fh <= 0) {
        DLLApp_funcs->ef_printf("failed.\n");
        return;
    }
    write(fh, &bmp, 0x36);
    read_ptr = (char *)info.lfbPtr + MRDisplay_ptr->di_disp_data->dd_height * info.strideInBytes;
    width = MRDisplay_ptr->di_disp_data->dd_width;
    buffer = DLLApp_funcs->ef_allocmem(width * 3, "LINEREAD");
    for (i = MRDisplay_ptr->di_disp_data->dd_height * 2; i; i--) {
        ul_ptr = (u32 *)read_ptr;
        buffer_ptr = buffer;
        for (j = width >> 1; j; j--) {
            pixel2 = *ul_ptr++;
            *buffer_ptr++ = (pixel2 & 0x1f) << 3;
            *buffer_ptr++ = (pixel2 & 0x7e0) >> 3;
            *buffer_ptr++ = (pixel2 & 0xf800) >> 8;
            *buffer_ptr++ = (pixel2 & 0x1f0000) >> 13;
            *buffer_ptr++ = (pixel2 & 0x7e00000) >> 19;
            *buffer_ptr++ = (pixel2 & 0xf8ffffff) >> 24;
        }
        write(fh, buffer, width * 3);
        if (!(i & 0x3f))
            DLLApp_funcs->ef_printf(".");
        read_ptr -= info.strideInBytes;
    }
    close(fh);
    GRLfbUnlock(0, 0);
    DLLApp_funcs->ef_freemem(buffer);
    DLLApp_funcs->ef_printf(" saved to %s.\n", filename);
}

void MRGlideDrawOTag(MR_VIEWPORT *viewport, u32 *ptr)
{
    u8 index;

    MRREDraw_viewport = viewport;
    MRViewport_clip_width = viewport->vp_disp_inf.w;
    MRViewport_clip_height = viewport->vp_disp_inf.h;
    while (*ptr != MRGlideOT_term) {
        if (!(*ptr & 1)) {
            index = *((u8 *)ptr + 4);
            MRGlide_draw_funcs[index](ptr);
        }
        ptr = (u32 *)(*ptr & 0xfffffffe);
    }
}

s32 MRGlideWMActivate(void *hWnd, u32 msg, u32 wParam, s32 lParam)
{
    s32 i;
    s32 activated;

    activated = wParam;
    if (!(MRDisplay_ptr->di_flags & 1))
        return 0;
    if (activated) {
        GRSstControl(1);
        MRGlidePrepDisplay();
        for (i = 0; i < 14; i++)
            MRGlideTPage_ptrs[i]->tp_flags |= 1;
        MRGlideDownloadTPages();
        MRDisplay_ptr->di_flags |= 2;
    } else {
        GRSstControl(2);
        GRSstWinClose();
        MRDisplay_ptr->di_flags &= ~2;
    }
    return 1;
}

void MRGlideSetGammaCorrection(float value)
{
    if (*(u32 *)&value > 0x80000000)
        value = 0.0f;
    if (*(s32 *)&value > 0x41a00000)
        value = 20.0f;
    GRGammaCorrectionValue(value);
}

void MRGlideEnableFog(s32 fog_enable)
{
    GRFogMode(fog_enable ? 2 : 0);
}

void MRGlideCreateFog(MR_CVEC *fog_colour, u32 fog_type, u32 fog_param1, u32 fog_param2)
{
    u8 fog_table[64];

    if (fog_colour)
        GRFogColorValue(*(u32 *)fog_colour);
    switch (fog_type) {
    case 0:
        return;
    case 1:
        memcpy(fog_table, (void *)fog_param1, 64);
        break;
    case 2:
        GUFogGenerateExp(fog_table, *(float *)fog_param1);
        break;
    case 3:
        GUFogGenerateExp2(fog_table, *(float *)fog_param1);
        break;
    case 4:
        GUFogGenerateLinear(fog_table, (float)fog_param1, (float)fog_param2);
        break;
    }
    GRFogTable(fog_table);
}

void MRGlideSetDisplayClearColour(u8 r, u8 g, u8 b)
{
}

void MRGlideBeginScene(void)
{
}

void MRGlideEndScene(void)
{
}

void MRGlideSetPalette(MR_CVEC *palette)
{
}
