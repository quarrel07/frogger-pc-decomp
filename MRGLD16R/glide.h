#ifndef GLIDE_H
#define GLIDE_H

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed short s16;
typedef long s32;

typedef struct { float sow, tow, oow; } GrTmuVertex;
typedef struct { float x, y, z, r, g, b, ooz, a, oow; GrTmuVertex tmuvtx[2]; } GrVertex;

typedef struct __mr_clip_vert {
    GrVertex *cv_vertex;
    u32 cv_flags;
    struct __mr_clip_vert *cv_next;
} MR_CLIP_VERT;

typedef struct { s16 x, y, w, h; } MR_RECT;
typedef struct { u8 r, g, b, a; } MR_CVEC;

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
    float off_x, off_y, w, h;
} MR_FLOAT_VPOFFSET;

/* only the fields that the glide files use */
typedef struct __mr_viewport {
    u8 vp_pad0[0xc];
    MR_RECT vp_disp_inf;
    u8 vp_pad1[0x2c - 0x14];
    MR_FLOAT_VPOFFSET vp_draw_offset;
    u8 vp_pad2[0x1fc - 0x3c];
} MR_VIEWPORT;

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
    void *rc_device_guid_ptr;
    u8 rc_device_guid[16];
    u8 rc_driver_guid[16];
} MR_RENDERER_CORE;

typedef struct {
    s32 smallLod;
    s32 largeLod;
    s32 aspectRatio;
    s32 format;
    void *data;
} GrTexInfo;

typedef struct {
    s32 size;
    void *lfbPtr;
    u32 strideInBytes;
    s32 writeMode;
    s32 origin;
} GrLfbInfo_t;

typedef struct {
    u32 tp_flags;
    u32 tp_address;
    u16 tp_ushort_shadow_data[0x10000];
} MR_TPAGE;

typedef struct {
    MR_TPAGE gl_tpage;
    GrTexInfo gl_grtexinfo;
} MR_GLIDE_TPAGE;

#pragma pack(1)
typedef struct {
    u16 bfType;
    u32 bfSize;
    u16 bfReserved1;
    u16 bfReserved2;
    u32 bfOffBits;
} BMP_FILEHEADER;
typedef struct {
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
} BMP_INFOHEADER;
typedef struct {
    BMP_FILEHEADER bmp_fh;
    BMP_INFOHEADER bmp_info;
} MR_BMP_HEADER;
#pragma pack()

typedef struct {
    void (*ef_printf)(char *, ...);
    void *(*ef_allocmem)(u32, u8 *);
    void (*ef_freemem)(void *);
} MR_EXPORT_FUNC;

typedef void (__fastcall *MR_CLIP_TEST)(MR_CLIP_VERT *);
typedef void (__fastcall *MR_DRAW_FUNC)(u32 *);

#define GRAPI __stdcall

/* Glide entry points (function pointers) and renderer state, in data order */
extern MR_CLIP_TEST MRClip_test[9];
extern u32 MRGlideOT_term;
extern MR_DRAW_FUNC MRGlide_draw_funcs[20];
extern MR_TPAGE *MRGlideTPage_ptrs[14];
extern MR_GLIDE_TPAGE MRGlideTPage[14];

extern void (GRAPI *GRDitherMode)(s32);
extern void (GRAPI *GRGlideShutdown)(void);
extern void (GRAPI *GRDepthMask)(s32);
extern u32 (GRAPI *GRTexMaxAddress)(s32);
extern void (GRAPI *GRClipWindow)(s32, s32, s32, s32);
extern void (GRAPI *GRDrawTriangle)(const GrVertex *, const GrVertex *, const GrVertex *);
extern void (GRAPI *GRTexFilterMode)(s32, s32, s32);
extern void (GRAPI *GRDepthBufferMode)(s32);
extern void (GRAPI *GRTexSource)(s32, u32, u32, GrTexInfo *);
extern void (GRAPI *GRCullMode)(s32);
extern void (GRAPI *GRAlphaBlendFunction)(s32, s32, s32, s32);
extern s32 (GRAPI *GRSstControl)(u32);
extern MR_DISPLAY *MRDisplay_ptr;
extern s32 (GRAPI *GRSstQueryHardware)(void *);
extern void (GRAPI *GRFogColorValue)(u32);
extern s32 (GRAPI *GRLfbUnlock)(u32, s32);
extern void (GRAPI *GRDrawPoint)(const GrVertex *);
extern void (GRAPI *GRChromakeyMode)(s32);
extern u32 (GRAPI *GRTexMinAddress)(s32);
extern void (GRAPI *GRTexCombine)(s32, s32, s32, s32, s32, s32, s32);
extern void (GRAPI *GRGlideInit)(void);
extern s32 (GRAPI *GRSstWinOpen)(u32, s32, s32, s32, s32, s32, s32);
extern void (GRAPI *GRColorMask)(s32, s32);
extern void (GRAPI *GRAlphaCombine)(s32, s32, s32, s32, s32);
extern s32 (GRAPI *GRLfbLock)(u32, s32, s32, s32, s32, GrLfbInfo_t *);
extern void (GRAPI *GRTexMipMapMode)(s32, s32, s32);
extern void (GRAPI *GRChromakeyValue)(u32);
extern void (GRAPI *GRConstantColorValue)(u32);
extern void (GRAPI *GRGammaCorrectionValue)(float);
extern void (GRAPI *GUFogGenerateExp)(u8 *, float);
extern void (GRAPI *GRAlphaTestReferenceValue)(u8);
extern void (GRAPI *GRSstWinClose)(void);
extern void (GRAPI *GRBufferClear)(u32, u8, u16);
extern MR_EXPORT_FUNC *DLLApp_funcs;
extern void (GRAPI *GRFogTable)(u8 *);
extern void (GRAPI *GRColorCombine)(s32, s32, s32, s32, s32);
extern void (GRAPI *GRBufferSwap)(s32);
extern void (GRAPI *GRFogMode)(s32);
extern s32 (GRAPI *GRBufferNumPending)(void);
extern void (GRAPI *GRDrawLine)(const GrVertex *, const GrVertex *);
extern void (GRAPI *GUFogGenerateExp2)(u8 *, float);
extern void (GRAPI *GRGlideGetVersion)(char *);
extern void (GRAPI *GUFogGenerateLinear)(u8 *, float, float);
extern u32 (GRAPI *GRTexTextureMemRequired)(u32, GrTexInfo *);
extern void (GRAPI *GRGlideShamelessPlug)(u32);
extern void (GRAPI *GRAlphaTestFunction)(s32);
extern void (GRAPI *GRTexDownloadMipMap)(s32, u32, u32, GrTexInfo *);
extern void (GRAPI *GRDepthBufferFunction)(s32);
extern void (GRAPI *GRSstSelect)(s32);

extern u32 MRGlide_set_render_caps;
extern s32 MRViewport_clip_height;
extern MR_VIEWPORT *MRREDraw_viewport;
extern s32 edgel, edget, edger, edgeb;
extern s32 MRViewport_clip_width;
extern s32 MRPrim_current_abr;
extern u32 MRPrim_state_gouraud;
extern MR_CLIP_VERT *MRClip_head;
extern MR_CLIP_VERT *MRClip_free_vert;
extern u32 MRPrim_state_triangle;
extern float MROne_over_z[0x8000];
extern u32 MRPrim_state_textured;
extern GrVertex *MRFree_grvertex;
extern u32 MRColour_remap[256];

/* clip test and clip functions (mr_glide_clip.c) */
s32 __fastcall MRRectInViewport(u32 *, u32 *, u32 *);
MR_CLIP_VERT *__fastcall MRGenerateNewVertex(MR_CLIP_VERT *, MR_CLIP_VERT *, u32);
s32 __fastcall MRPrimClip(u32);

/* renderer entry points (mr_glide.c) */
s32 MRInitialiseRenderer(MR_RENDERER_CORE *);
void MRDeinitialiseRenderer(void);
s32 MRGlideCreateDisplay(void);
void MRGlidePrepDisplay(void);
void MRGlideKillDisplay(void);
void MRGlideClearBuffers(void);
void MRGlideSetDrawArea(MR_RECT *);
void MRGlideDrawSync(s32);
void MRGlideSwapBuffers(void);
s32 MRGlideCreateTPages(void);
void MRGlideKillTPages(void);
void MRGlideDownloadTPages(void);
void MRGlideSetRenderCaps(void);
void MRGlideGrabScreen(void);
void MRGlideDrawOTag(MR_VIEWPORT *, u32 *);
s32 MRGlideWMActivate(void *, u32, u32, s32);
void MRGlideSetGammaCorrection(float);
void MRGlideEnableFog(s32);
void MRGlideCreateFog(MR_CVEC *, u32, u32, u32);
void MRGlideSetDisplayClearColour(u8, u8, u8);
void MRGlideBeginScene(void);
void MRGlideEndScene(void);
void MRGlideSetPalette(MR_CVEC *);

#ifdef GLIDE_RENDER
/* primitive layouts and renderer state used by mr_gliderender.c and mr_glide_dll.c */
typedef struct {
    u32 tag;
    u32 prim;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 a0;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s16 x2;
    s16 y2;
    s16 z0;
    s16 z1;
    s16 z2;
    s16 pad;
} MR_POLY_F3;
typedef struct {
    u32 tag;
    u32 prim;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 a0;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s16 x2;
    s16 y2;
    s16 x3;
    s16 y3;
    s16 z0;
    s16 z1;
    s16 z2;
    s16 z3;
} MR_POLY_F4;
typedef struct {
    u32 tag;
    u32 prim;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 a0;
    s16 x0;
    s16 y0;
    u8 r1;
    u8 g1;
    u8 b1;
    u8 a1;
    s16 x1;
    s16 y1;
    u8 r2;
    u8 g2;
    u8 b2;
    u8 a2;
    s16 x2;
    s16 y2;
    s16 z0;
    s16 z1;
    s16 z2;
    s16 pad;
} MR_POLY_G3;
typedef struct {
    u32 tag;
    u32 prim;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 a0;
    s16 x0;
    s16 y0;
    u8 r1;
    u8 g1;
    u8 b1;
    u8 a1;
    s16 x1;
    s16 y1;
    u8 r2;
    u8 g2;
    u8 b2;
    u8 a2;
    s16 x2;
    s16 y2;
    u8 r3;
    u8 g3;
    u8 b3;
    u8 a3;
    s16 x3;
    s16 y3;
    s16 z0;
    s16 z1;
    s16 z2;
    s16 z3;
} MR_POLY_G4;
typedef struct {
    u32 tag;
    u32 prim;
    u32 tpage;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 a0;
    s16 x0;
    s16 y0;
    u8 u0;
    u8 v0;
    s16 z0;
    s16 x1;
    s16 y1;
    u8 u1;
    u8 v1;
    s16 z1;
    s16 x2;
    s16 y2;
    u8 u2;
    u8 v2;
    s16 z2;
} MR_POLY_FT3;
typedef struct {
    u32 tag;
    u32 prim;
    u32 tpage;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 a0;
    s16 x0;
    s16 y0;
    u8 u0;
    u8 v0;
    s16 z0;
    s16 x1;
    s16 y1;
    u8 u1;
    u8 v1;
    s16 z1;
    s16 x2;
    s16 y2;
    u8 u2;
    u8 v2;
    s16 z2;
    s16 x3;
    s16 y3;
    u8 u3;
    u8 v3;
    s16 z3;
} MR_POLY_FT4;
typedef struct {
    u32 tag;
    u32 prim;
    u32 tpage;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 a0;
    s16 x0;
    s16 y0;
    u8 u0;
    u8 v0;
    s16 z0;
    u8 r1;
    u8 g1;
    u8 b1;
    u8 a1;
    s16 x1;
    s16 y1;
    u8 u1;
    u8 v1;
    s16 z1;
    u8 r2;
    u8 g2;
    u8 b2;
    u8 a2;
    s16 x2;
    s16 y2;
    u8 u2;
    u8 v2;
    s16 z2;
} MR_POLY_GT3;
typedef struct {
    u32 tag;
    u32 prim;
    u32 tpage;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 a0;
    s16 x0;
    s16 y0;
    u8 u0;
    u8 v0;
    s16 z0;
    u8 r1;
    u8 g1;
    u8 b1;
    u8 a1;
    s16 x1;
    s16 y1;
    u8 u1;
    u8 v1;
    s16 z1;
    u8 r2;
    u8 g2;
    u8 b2;
    u8 a2;
    s16 x2;
    s16 y2;
    u8 u2;
    u8 v2;
    s16 z2;
    u8 r3;
    u8 g3;
    u8 b3;
    u8 a3;
    s16 x3;
    s16 y3;
    u8 u3;
    u8 v3;
    s16 z3;
} MR_POLY_GT4;
typedef struct {
    u32 tag;
    u32 prim;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 a0;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s16 z0;
    s16 z1;
} MR_LINE_F2;
typedef struct {
    u32 tag;
    u32 prim;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 a0;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s16 x2;
    s16 y2;
    s16 z0;
    s16 z1;
    s16 z2;
    s16 pad;
} MR_LINE_F3;
typedef struct {
    u32 tag;
    u32 prim;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 a0;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s16 x2;
    s16 y2;
    s16 x3;
    s16 y3;
    s16 z0;
    s16 z1;
    s16 z2;
    s16 z3;
} MR_LINE_F4;
typedef struct {
    u32 tag;
    u32 prim;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 a0;
    s16 x0;
    s16 y0;
    u8 r1;
    u8 g1;
    u8 b1;
    u8 a1;
    s16 x1;
    s16 y1;
    s16 z0;
    s16 z1;
} MR_LINE_G2;
typedef struct {
    u32 tag;
    u32 prim;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 a0;
    s16 x0;
    s16 y0;
    u8 r1;
    u8 g1;
    u8 b1;
    u8 a1;
    s16 x1;
    s16 y1;
    u8 r2;
    u8 g2;
    u8 b2;
    u8 a2;
    s16 x2;
    s16 y2;
    s16 z0;
    s16 z1;
    s16 z2;
    s16 pad;
} MR_LINE_G3;
typedef struct {
    u32 tag;
    u32 prim;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 a0;
    s16 x0;
    s16 y0;
    u8 r1;
    u8 g1;
    u8 b1;
    u8 a1;
    s16 x1;
    s16 y1;
    u8 r2;
    u8 g2;
    u8 b2;
    u8 a2;
    s16 x2;
    s16 y2;
    u8 r3;
    u8 g3;
    u8 b3;
    u8 a3;
    s16 x3;
    s16 y3;
    s16 z0;
    s16 z1;
    s16 z2;
    s16 z3;
} MR_LINE_G4;
typedef struct {
    u32 tag;
    u32 prim;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 a0;
    s16 x0;
    s16 y0;
    s16 w;
    s16 h;
    s16 z0;
    s16 pad;
} MR_TILE;
typedef struct {
    u32 tag;
    u32 prim;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 a0;
    s16 x0;
    s16 y0;
    s16 z0;
    s16 pad;
} MR_TILE_1;
typedef struct {
    u32 tag;
    u32 prim;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 a0;
    s16 x0;
    s16 y0;
    u8 u0;
    u8 v0;
    s16 z0;
    s16 w;
    s16 h;
} MR_SPRT;

typedef struct { void **dll; u32 *func_ptr; char *func_name; } MR_GET_PROC_FUNCTION;

typedef struct { s32 tmuRev; s32 tmuRam; } GrTMUConfig_St;
typedef struct { s32 fbRam; s32 fbiRev; s32 nTexelfx; s32 sliDetect; GrTMUConfig_St tmuConfig[2]; } GrVoodooConfig_St;
typedef struct { s32 fbRam; s32 nTexelfx; GrTMUConfig_St tmuConfig; } GrSst96Config_St;
typedef struct { s32 rev; } GrAT3DConfig_St;
typedef union { GrVoodooConfig_St VoodooConfig; GrSst96Config_St SST96Config; GrAT3DConfig_St AT3DConfig; } SstBoard_u;
typedef struct { s32 type; SstBoard_u sstBoard; } GrSstEntry;
typedef struct { s32 num_sst; GrSstEntry SSTs[4]; } GrHwConfiguration;

extern u32 glide_prev_tpage;
extern u32 MROT_current_prim;
extern u32 MROT_current_tpage;
extern GrVertex MRClip_grvertex_block[];
extern MR_CLIP_VERT MRClip_vertices[];

void __fastcall MRGlideStateChange(u32 *, u32 *, u32);
void __fastcall MRGlideDrawF3(u32 *);
void __fastcall MRGlideDrawF4(u32 *);
void __fastcall MRGlideDrawG3(u32 *);
void __fastcall MRGlideDrawG4(u32 *);
void __fastcall MRGlideDrawFT3(u32 *);
void __fastcall MRGlideDrawFT4(u32 *);
void __fastcall MRGlideDrawGT3(u32 *);
void __fastcall MRGlideDrawGT4(u32 *);
void __fastcall MRGlideDrawLF2(u32 *);
extern u32 MROT_current_colour;
void __fastcall MRGlideDrawLF3(u32 *);
void __fastcall MRGlideDrawLF4(u32 *);
void __fastcall MRGlideDrawLG2(u32 *);
void __fastcall MRGlideDrawLG3(u32 *);
void __fastcall MRGlideDrawLG4(u32 *);
void __fastcall MRGlideDrawTILE(u32 *);
void __fastcall MRGlideDrawTILE1(u32 *);
void __fastcall MRGlideDrawSPRT(u32 *);
void __fastcall MRGlideTPageChange(u32 *);
void __fastcall MRGlideDrawClippedTriangle(GrVertex *, GrVertex *, GrVertex *);
void __fastcall MRGlideDrawClippedQuad(GrVertex *, GrVertex *, GrVertex *, GrVertex *);
void __fastcall MRGlideDrawClippedLine2(GrVertex *, GrVertex *);
void __fastcall MRGlideDrawClippedLine3(GrVertex *, GrVertex *, GrVertex *);
void __fastcall MRGlideDrawClippedLine4(GrVertex *, GrVertex *, GrVertex *, GrVertex *);
void MRGlideDrawNTris(void);
void MRGlideDrawNLines(void);
s32 __stdcall DllMain(void *, u32, void *);
#endif

#ifdef GLIDE_DLL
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
s32 __stdcall MRGlideSetupRenderer(MR_DISPLAY *, MR_RENDERER *, MR_EXPORT_FUNC *);
#endif

#endif
