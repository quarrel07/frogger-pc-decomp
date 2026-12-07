/* FROGGER.EXE, functions 0x45b870 to 0x45c700. */
#include <stddef.h>
#include "frogger.h"

/* Four-point screen polygon packet. */
typedef struct POLY4 {
    u32 tag;
    s32 field_04;
    u8 r, g, b, a;
    s16 x0, y0, x1, y1, x2, y2, x3, y3;
    u16 field_1c[4];
} POLY4;

/* One frame buffer's fade packets: a mode packet plus one polygon (states 1-2) or
 * two polygons (states 3-4). */
typedef union FADEBUF {
    struct {
        u32 tag;
        s32 mode;
        u32 field_08;
        POLY4 p;
    } fill;
    struct {
        POLY4 top;
        POLY4 bottom;
    } bars;
} FADEBUF;

/* Screen fade at +0x158 of the screen object. */
typedef struct FADE {
    s32 state;
    s16 start[2];
    FADEBUF buf[2];
    s32 level;
    s32 speed;
    s32 pos;
} FADE;

typedef struct MATRIX {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct VECTOR {
    s32 vx, vy, vz, pad;
} VECTOR;

typedef struct SVECTOR {
    s16 vx, vy, vz, pad;
} SVECTOR;

/* Outline packet: four screen points (the first repeated) and their depths. */
typedef struct LINE4 {
    u32 tag;
    u32 field_04;
    u32 field_08;
    u32 xy[4];
    s16 z[4];
} LINE4;

/* Triangle packet: three screen points and their depths. */
typedef struct TRI3 {
    u32 tag;
    u32 flags;
    u32 field_08;
    struct {
        s16 x, y;
    } v[3];
    s16 z[3];
    s16 pad;
} TRI3;

/* Outlined triangle: one LINE4 followed by one TRI3. */
typedef struct WIRETRI {
    LINE4 line;
    TRI3 tri;
} WIRETRI;

typedef struct DRAWCTX {
    u8 pad_00[0x10];
    PTR32(u32) vec;
    u8 pad_14[0xc];
    PTR32(u32) ot;
    u16 shift;
    s16 bias;
    s32 far_z;
    s32 near_z;
    s32 field_30;
    u8 pad_34[4];
    s32 depth;
    PTR32(WIRETRI) out;
    PTR32(u16) idx;
    s32 left;
} DRAWCTX;

/* Quad packet: four screen points and their depths. */
typedef struct QUAD4 {
    u32 tag;
    u32 flags;
    u32 field_08;
    struct {
        s16 x, y;
    } v[4];
    s16 z[4];
} QUAD4;

/* Wireframe quad: two triangle packets and one quad packet. */
typedef struct WIREQUAD {
    TRI3 t0;
    TRI3 t1;
    QUAD4 q;
} WIREQUAD;

/* Textured triangle packet: color, then per point screen xy, texture coords and depth. */
typedef struct TEXTRI {
    u32 tag;
    u32 flags;
    u32 field_08;
    u32 color;
    struct {
        s16 x, y;
        u16 uv;
        s16 z;
    } v[3];
} TEXTRI;

/* Textured quad packet: per point color, screen xy, texture coords and depth. */
typedef struct TEXQUAD {
    u32 tag;
    u32 flags;
    u32 field_08;
    struct {
        u32 color;
        s16 x, y;
        u16 uv;
        s16 z;
    } v[4];
} TEXQUAD;

/* Gouraud textured triangle packet: per point color, screen xy, texture coords and depth. */
typedef struct TEXTRIG {
    u32 tag;
    u32 flags;
    u32 field_08;
    struct {
        u32 color;
        s16 x, y;
        u16 uv;
        s16 z;
    } v[3];
} TEXTRIG;

/* Flat-lit textured quad packet: one color, then per point screen xy, texture coords and depth. */
typedef struct FTEXQUAD {
    u32 tag;
    u32 flags;
    u32 field_08;
    u32 color;
    struct {
        s16 x, y;
        u16 uv;
        s16 z;
    } v[4];
} FTEXQUAD;

/* Model data: flags, LOD table, and the distance limit. */
typedef struct MODELDATA {
    u32 flags;
    PTR32(u8) lods;
    u16 max_dist;
} MODELDATA;

/* One level of detail: vertex and normal lists per frame, bounds and face lists. */
typedef struct MODELLOD {
    u8 pad_00[4];
    u16 nverts;
    u8 pad_06[2];
    u16 nlists;
    u8 pad_0a[2];
    PTR32(u32) frames;
    PTR32(u16) lists;
    u8 pad_14[4];
    u32 prim_size;
} MODELLOD;

/* Model header: flags at 0x0a, current matrix and position, data. */
typedef struct MODELHDR {
    u8 pad_00[0x0a];
    u16 flags;
    PTR32(MATRIX) matrix;
    SVECTOR pos;
    u8 pad_18[0x14];
    PTR32(MODELDATA) data;
} MODELHDR;

/* Projected shadow or reflection layer of a model instance. */
typedef struct MODELLAYER {
    u8 pad_00[8];
    u32 flags;
    u8 shift;
    u8 pad_0d;
    u16 depth_shift;
    s32 depth;
    PTR32(MATRIX) matrix;
    u32 pos[2];
    PTR32(u32) ot[2];
    s32 bias;
} MODELLAYER;

typedef struct MODELINST {
    u8 pad_00[8];
    PTR32(MODELHDR) hdr;
    u8 pad_0c[2];
    u16 flags;
    u8 col[4];
    u8 amb[4];
    PTR32(PTR32(u32)) prims;
    u16 nlods;
    u16 mode;
    PTR32(MODELLAYER) layer;
} MODELINST;

typedef struct VIEWER {
    u8 pad_00[0x8c];
    MATRIX matrix;
    u8 pad_ac[0x106 - 0xac];
    s16 field_106;
    u8 pad_108[0xc];
    MATRIX light;
    u32 field_134;
    u32 field_138;
    u32 field_13c;
    u32 field_140;
    u32 field_144;
    u8 pad_148[0xc];
    u8 field_154[3];
} VIEWER;

/* Gouraud quad packet without texture: per point color and screen xy, then the
 * four depths. */
typedef struct G4Z {
    u32 tag;
    u32 flags;
    struct {
        u32 color;
        s16 x, y;
    } v[4];
    s16 z[4];
} G4Z;

/* Gouraud triangle packet: per point color and screen xy, then depths. */
typedef struct GTRI3 {
    u32 tag;
    u32 flags;
    struct {
        u32 color;
        s16 x, y;
    } v[3];
    s16 z[3];
    s16 pad;
} GTRI3;

/* Flat quad packet: color, four screen points and their depths. */
typedef struct QUAD4F {
    u32 tag;
    u32 flags;
    u32 color;
    struct {
        s16 x, y;
    } v[4];
    s16 z[4];
} QUAD4F;

extern s32 g_MRFrame_index_49aaa0;
extern PTR32(u8) g_49a85c;
extern PTR32(PTR32(u8)) g_MRTexture_list_ptr_49a838;
extern s32 g_49a83c;
extern PTR32(u32) g_48871c;
extern PTR32(s32) g_488720;
extern PTR32(u32) g_MRWorldtrans_ptr_4ab620;
extern PTR32(u32) g_4ab700;
extern s32 g_49aa60;
extern u16 g_49aa5c;
extern u16 g_49aa66;
extern u32 g_488540[2];
extern MATRIX g_4ab600;
extern MATRIX g_4ab650;

void Func_44ce30(u32 *a, void *b);
void MRWritePartPrimCodes_44ed10(u8 *p, s32 b);
u32 *MRPartGetPrim_44fa50(u8 *set, u16 part, u16 index);
s32 MRPartGetPrimOffset_44fad0(u8 *set, u16 part, u16 index);
s32 MRCalculatePartPrimSize_44ecc0(u8 *part);
void Func_447c70(MATRIX *a, MATRIX *b, MATRIX *out);
void Func_447400(MATRIX *m, SVECTOR *in, VECTOR *out);
void Func_448600(void);
s32 MRCheckBoundingBoxOnScreen_44f710(SVECTOR *v, u32 *z);
s32 MRCheckBoundingBoxOnScreenUsingEdges_44f8a0(SVECTOR *v, u32 *z);
void Func_44ce60(u32 *tag, u32 value, u32 *prim);
u32 MRCalculateCustomInstanceLights_4589c0(u8 *obj, u32 mode, u8 *col, u8 *amb);
void __fastcall Func_44b760(SVECTOR *v, s32 n);

#ifdef FROGGER_PORT   /* the definition's parameter types */
void MRSpecialDisplayMeshPolys_F3_465540(u32 a, u8 *norms, u16 *idx, TRI3 *p, DRAWCTX *ctx, s32 lit, u32 mode);
#else
void MRSpecialDisplayMeshPolys_F3_465540(u32 a, u8 *norms, u16 *idx, void *p, DRAWCTX *ctx, s32 lit, u32 mode);
#endif

#ifdef FROGGER_PORT   /* the definition's parameter types */
struct QUAD4F;
void MRDisplayMeshPolys_F4_465140(u32 a, u8 *norms, u16 *idx, struct QUAD4F *p, DRAWCTX *ctx, s32 lit);
#else
void MRDisplayMeshPolys_F4_465140(u32 a, u8 *norms, u16 *idx, void *p, DRAWCTX *ctx, s32 lit);
#endif

#ifdef FROGGER_PORT   /* the definition's parameter types */
struct QUAD4F;
void MRSpecialDisplayMeshPolys_F4_464ca0(u32 a, u8 *norms, u16 *idx, struct QUAD4F *p, DRAWCTX *ctx, s32 lit, u32 mode);
#else
void MRSpecialDisplayMeshPolys_F4_464ca0(u32 a, u8 *norms, u16 *idx, void *p, DRAWCTX *ctx, s32 lit, u32 mode);
#endif

#ifdef FROGGER_PORT   /* the definition's parameter types */
void MRSpecialDisplayMeshPolys_FT3_464500(u32 a, u8 *norms, u16 *idx, TEXTRI *p, DRAWCTX *ctx, s32 lit, u32 mode);
#else
void MRSpecialDisplayMeshPolys_FT3_464500(u32 a, u8 *norms, u16 *idx, void *p, DRAWCTX *ctx, s32 lit, u32 mode);
#endif

#ifdef FROGGER_PORT   /* the definition's parameter types */
void MRDisplayMeshPolys_FT4_4640e0(u32 a, u8 *norms, u16 *idx, FTEXQUAD *p, DRAWCTX *ctx, s32 lit);
#else
void MRDisplayMeshPolys_FT4_4640e0(u32 a, u8 *norms, u16 *idx, void *p, DRAWCTX *ctx, s32 lit);
#endif

#ifdef FROGGER_PORT   /* the definition's parameter types */
void MRSpecialDisplayMeshPolys_FT4_463c20(u32 a, u8 *norms, u16 *idx, FTEXQUAD *p, DRAWCTX *ctx, s32 lit, u32 mode);
#else
void MRSpecialDisplayMeshPolys_FT4_463c20(u32 a, u8 *norms, u16 *idx, void *p, DRAWCTX *ctx, s32 lit, u32 mode);
#endif

#ifdef FROGGER_PORT   /* the definition's parameter types */
struct GTRI3;
void MRDisplayMeshPolys_G3_463850(u32 a, u8 *norms, u16 *idx, struct GTRI3 *p, DRAWCTX *ctx, s32 lit);
#else
void MRDisplayMeshPolys_G3_463850(u32 a, u8 *norms, u16 *idx, void *p, DRAWCTX *ctx, s32 lit);
#endif

#ifdef FROGGER_PORT   /* the definition's parameter types */
struct GTRI3;
void MRSpecialDisplayMeshPolys_G3_463340(u32 a, u8 *norms, u16 *idx, struct GTRI3 *p, DRAWCTX *ctx, s32 lit, u32 mode);
#else
void MRSpecialDisplayMeshPolys_G3_463340(u32 a, u8 *norms, u16 *idx, void *p, DRAWCTX *ctx, s32 lit, u32 mode);
#endif

#ifdef FROGGER_PORT   /* the definition's parameter types */
struct G4Z;
void MRDisplayMeshPolys_G4_462e60(u32 a, u8 *norms, u16 *idx, struct G4Z *p, DRAWCTX *ctx, s32 lit);
#else
void MRDisplayMeshPolys_G4_462e60(u32 a, u8 *norms, u16 *idx, void *p, DRAWCTX *ctx, s32 lit);
#endif

#ifdef FROGGER_PORT   /* the definition's parameter types */
struct G4Z;
void MRSpecialDisplayMeshPolys_G4_462750(u32 a, u8 *norms, u16 *idx, struct G4Z *p, DRAWCTX *ctx, s32 lit, u32 mode);
#else
void MRSpecialDisplayMeshPolys_G4_462750(u32 a, u8 *norms, u16 *idx, void *p, DRAWCTX *ctx, s32 lit, u32 mode);
#endif

#ifdef FROGGER_PORT   /* the definition's parameter types */
void MRDisplayMeshPolys_GT3_462380(u32 a, u8 *norms, u16 *idx, TEXTRIG *p, DRAWCTX *ctx, s32 lit);
#else
void MRDisplayMeshPolys_GT3_462380(u32 a, u8 *norms, u16 *idx, void *p, DRAWCTX *ctx, s32 lit);
#endif

#ifdef FROGGER_PORT   /* the definition's parameter types */
void MRSpecialDisplayMeshPolys_GT3_461e60(u32 a, u8 *norms, u16 *idx, TEXTRIG *p, DRAWCTX *ctx, s32 lit, u32 mode);
#else
void MRSpecialDisplayMeshPolys_GT3_461e60(u32 a, u8 *norms, u16 *idx, void *p, DRAWCTX *ctx, s32 lit, u32 mode);
#endif

#ifdef FROGGER_PORT   /* the definition's parameter types */
void MRDisplayMeshPolys_GT4_461980(u32 a, u8 *norms, u16 *idx, TEXQUAD *p, DRAWCTX *ctx, s32 lit);
#else
void MRDisplayMeshPolys_GT4_461980(u32 a, u8 *norms, u16 *idx, void *p, DRAWCTX *ctx, s32 lit);
#endif

#ifdef FROGGER_PORT   /* the definition's parameter types */
void MRSpecialDisplayMeshPolys_GT4_461270(u32 a, u8 *norms, u16 *idx, TEXQUAD *p, DRAWCTX *ctx, s32 lit, u32 mode);
#else
void MRSpecialDisplayMeshPolys_GT4_461270(u32 a, u8 *norms, u16 *idx, void *p, DRAWCTX *ctx, s32 lit, u32 mode);
#endif

#ifdef FROGGER_PORT   /* the definition's parameter types */
void MRDisplayMeshPolys_E3_460ce0(u32 a, u8 *norms, u16 *idx, TEXTRI *p, DRAWCTX *ctx, s32 lit);
#else
void MRDisplayMeshPolys_E3_460ce0(u32 a, u8 *norms, u16 *idx, void *p, DRAWCTX *ctx, s32 lit);
#endif

#ifdef FROGGER_PORT   /* the definition's parameter types */
void MRSpecialDisplayMeshPolys_E3_4606a0(u32 a, u8 *norms, u16 *idx, TEXTRI *p, DRAWCTX *ctx, s32 lit, u32 mode);
#else
void MRSpecialDisplayMeshPolys_E3_4606a0(u32 a, u8 *norms, u16 *idx, void *p, DRAWCTX *ctx, s32 lit, u32 mode);
#endif

#ifdef FROGGER_PORT   /* the definition's parameter types */
void MRDebugPlotHilitePrims_45b860(void);
#else
void MRDebugPlotHilitePrims_45b860(u8 *parts, u16 part, MODELINST *inst, u32 color);
#endif

void MRDisplayMeshPolys_HLF3_45f5d0(u32 a, u32 b, u16 *idx, WIRETRI *p, DRAWCTX *ctx VC_ARG(s32 lit));
void MRDisplayMeshPolys_HLF4_45f1e0(u32 a, u32 b, u16 *idx, WIREQUAD *p, DRAWCTX *ctx VC_ARG(s32 lit));
void MRDisplayMeshPolys_F3_465960(u32 a, u8 *norms, u16 *idx, TRI3 *p, DRAWCTX *ctx, s32 lit);
void MRDisplayMeshPolys_FT3_464920(u32 a, u8 *norms, u16 *idx, TEXTRI *p, DRAWCTX *ctx, s32 lit);
void MRSpecialDisplayMeshPolys_GE4_45d610(u32 a, u8 *norms, u16 *idx, TEXQUAD *p, DRAWCTX *ctx, s32 lit, u32 mode);
void MRDisplayMeshPolys_GE4_45dd50(u32 a, u8 *norms, u16 *idx, TEXQUAD *p, DRAWCTX *ctx, s32 lit);
void MRSpecialDisplayMeshPolys_GE3_45e470(u32 a, u8 *norms, u16 *idx, TEXTRIG *p, DRAWCTX *ctx, s32 lit, u32 mode);
void MRDisplayMeshPolys_GE3_45ebd0(u32 a, u8 *norms, u16 *idx, TEXTRIG *p, DRAWCTX *ctx, s32 lit);
void MRSpecialDisplayMeshPolys_E4_45f8f0(u32 a, u8 *norms, u16 *idx, FTEXQUAD *p, DRAWCTX *ctx, s32 lit, u32 mode);
void MRDisplayMeshPolys_E4_460030(u32 a, u8 *norms, u16 *idx, FTEXQUAD *p, DRAWCTX *ctx, s32 lit);

void MRProcessEffect_45b870(u8 *obj);
void MRStaticResolveMOF_45bdf0(u8 *m);
void MRStaticResolveMOFTextures_45c020(u8 *m);
void MRStaticPatchMOFTranslucency_45c6c0(u8 *p, s32 b);
void MRStaticDisplayMeshInstance_45c700(MODELINST *inst, VIEWER *view, u8 lod, u8 frame);

/* Steps the screen fade: states 1-2 fade a full-screen polygon in or out, states
 * 3-4 close two bars from the top and bottom. Sets flag 0x10 when done. */
/* FUNCTION 0x0045b870 */
void MRProcessEffect_45b870(u8 *obj)
{
    FADE *f;
    s32 *lv;

    f = (FADE *)(obj + 0x158);
    switch (f->state) {
    case 1:
    case 2:
        if (f->start[g_MRFrame_index_49aaa0]) {
            f->start[g_MRFrame_index_49aaa0] = 0;
            f->buf[g_MRFrame_index_49aaa0].fill.p.field_04 = 1;
            f->buf[g_MRFrame_index_49aaa0].fill.p.field_1c[0] = 1;
            f->buf[g_MRFrame_index_49aaa0].fill.p.field_1c[1] = 1;
            f->buf[g_MRFrame_index_49aaa0].fill.p.field_1c[2] = 1;
            f->buf[g_MRFrame_index_49aaa0].fill.p.field_1c[3] = 1;
            f->buf[g_MRFrame_index_49aaa0].fill.p.field_04 |= 0x40000;
            f->buf[g_MRFrame_index_49aaa0].fill.p.r = 0;
            f->buf[g_MRFrame_index_49aaa0].fill.p.g = 0;
            f->buf[g_MRFrame_index_49aaa0].fill.p.b = 0;
            f->buf[g_MRFrame_index_49aaa0].fill.p.a = 0x80;
            f->buf[g_MRFrame_index_49aaa0].fill.mode = 0x20011;
            f->buf[g_MRFrame_index_49aaa0].fill.field_08 &= 0xff;
        }
        if (f->state == 1) {
            lv = &f->level;
            if (*lv) {
                *lv = (*lv - f->speed > 0) ? *lv - f->speed : 0;
                if (!*lv)
                    *(u16 *)(obj + 8) |= 0x10;
            }
        } else {
            lv = &f->level;
            if (*lv != 0x7f) {
                *lv = (*lv + f->speed < 0x7f) ? *lv + f->speed : 0x7f;
                if (*lv == 0x7f)
                    *(u16 *)(obj + 8) |= 0x10;
            }
        }
        f->buf[g_MRFrame_index_49aaa0].fill.p.a = (u8)(*lv * 2);
        f->buf[g_MRFrame_index_49aaa0].fill.p.x0 = 0;
        f->buf[g_MRFrame_index_49aaa0].fill.p.y0 = 0;
        f->buf[g_MRFrame_index_49aaa0].fill.p.x1 = *(s16 *)(obj + 0x10);
        f->buf[g_MRFrame_index_49aaa0].fill.p.y1 = 0;
        f->buf[g_MRFrame_index_49aaa0].fill.p.x2 = 0;
        f->buf[g_MRFrame_index_49aaa0].fill.p.y2 = *(s16 *)(obj + 0x12);
        f->buf[g_MRFrame_index_49aaa0].fill.p.x3 = *(s16 *)(obj + 0x10);
        f->buf[g_MRFrame_index_49aaa0].fill.p.y3 = *(s16 *)(obj + 0x12);
        Func_44ce30((u32 *)g_49a85c, &f->buf[g_MRFrame_index_49aaa0].fill.p);
        Func_44ce30((u32 *)g_49a85c, &f->buf[g_MRFrame_index_49aaa0].fill);
        return;
    case 3:
    case 4:
        if (f->start[g_MRFrame_index_49aaa0]) {
            f->start[g_MRFrame_index_49aaa0] = 0;
            f->buf[g_MRFrame_index_49aaa0].bars.top.field_04 = 1;
            f->buf[g_MRFrame_index_49aaa0].bars.top.field_1c[0] = 1;
            f->buf[g_MRFrame_index_49aaa0].bars.top.field_1c[1] = 1;
            f->buf[g_MRFrame_index_49aaa0].bars.top.field_1c[2] = 1;
            f->buf[g_MRFrame_index_49aaa0].bars.top.field_1c[3] = 1;
            f->buf[g_MRFrame_index_49aaa0].bars.top.r = 0;
            f->buf[g_MRFrame_index_49aaa0].bars.top.g = 0;
            f->buf[g_MRFrame_index_49aaa0].bars.top.b = 0;
            f->buf[g_MRFrame_index_49aaa0].bars.top.a = 0x80;
            f->buf[g_MRFrame_index_49aaa0].bars.bottom.field_04 = 1;
            f->buf[g_MRFrame_index_49aaa0].bars.bottom.field_1c[0] = 1;
            f->buf[g_MRFrame_index_49aaa0].bars.bottom.field_1c[1] = 1;
            f->buf[g_MRFrame_index_49aaa0].bars.bottom.field_1c[2] = 1;
            f->buf[g_MRFrame_index_49aaa0].bars.bottom.field_1c[3] = 1;
            f->buf[g_MRFrame_index_49aaa0].bars.bottom.r = 0;
            f->buf[g_MRFrame_index_49aaa0].bars.bottom.g = 0;
            f->buf[g_MRFrame_index_49aaa0].bars.bottom.b = 0;
            f->buf[g_MRFrame_index_49aaa0].bars.bottom.a = 0x80;
        }
        if (f->speed) {
            f->speed--;
            f->pos += f->level;
            if (!f->speed)
                *(u16 *)(obj + 8) |= 0x10;
        }
        f->buf[g_MRFrame_index_49aaa0].bars.top.x0 = 0;
        f->buf[g_MRFrame_index_49aaa0].bars.top.y0 = 0;
        f->buf[g_MRFrame_index_49aaa0].bars.top.x1 = *(s16 *)(obj + 0x10);
        f->buf[g_MRFrame_index_49aaa0].bars.top.y1 = 0;
        f->buf[g_MRFrame_index_49aaa0].bars.top.x2 = 0;
        f->buf[g_MRFrame_index_49aaa0].bars.top.y2 = (*(s16 *)(obj + 0x12) >> 1) - (s16)(f->pos >> 16);
        f->buf[g_MRFrame_index_49aaa0].bars.top.x3 = *(s16 *)(obj + 0x10);
        f->buf[g_MRFrame_index_49aaa0].bars.top.y3 = (*(s16 *)(obj + 0x12) >> 1) - (s16)(f->pos >> 16);
        f->buf[g_MRFrame_index_49aaa0].bars.bottom.x0 = 0;
        f->buf[g_MRFrame_index_49aaa0].bars.bottom.y0 = (s16)(f->pos >> 16) + (*(s16 *)(obj + 0x12) >> 1);
        f->buf[g_MRFrame_index_49aaa0].bars.bottom.x1 = *(s16 *)(obj + 0x10);
        f->buf[g_MRFrame_index_49aaa0].bars.bottom.y1 = (s16)(f->pos >> 16) + (*(s16 *)(obj + 0x12) >> 1);
        f->buf[g_MRFrame_index_49aaa0].bars.bottom.x2 = 0;
        f->buf[g_MRFrame_index_49aaa0].bars.bottom.y2 = *(s16 *)(obj + 0x12) & ~1;
        f->buf[g_MRFrame_index_49aaa0].bars.bottom.x3 = *(s16 *)(obj + 0x10);
        f->buf[g_MRFrame_index_49aaa0].bars.bottom.y3 = *(s16 *)(obj + 0x12) & ~1;
        Func_44ce30((u32 *)g_49a85c, &f->buf[g_MRFrame_index_49aaa0].bars.top);
        Func_44ce30((u32 *)g_49a85c, &f->buf[g_MRFrame_index_49aaa0].bars.bottom);
        break;
    }
}

/* Model fix-up after loading: turns file offsets into pointers (once), builds the
 * primitive lists (once), then resets every part. Parts are 0x2c bytes at +0x10. */
/* FUNCTION 0x0045bdf0 */
void MRStaticResolveMOF_45bdf0(u8 *m)
{
    u32 *p;
    u32 *e;
    u32 j;
    u32 i;
    u8 *f;
    s32 n;
    u8 *pq;
    u8 *q;

    if (!(*(u32 *)(m + 8) & 1)) {
        q = m + 0x10;
        for (i = 0; i < *(u32 *)(m + 0xc); i++) {
            *(PTR32(u8) *)(q + 0xc) = m + *(u32 *)(q + 0xc);
            *(u32 *)(q + 0x10) += ADDR32(m);
            e = *(PTR32(u32) *)(q + 0xc);
            for (j = 0; j < *(u16 *)(q + 2); j++) {
                e[0] += ADDR32(m);
                e[1] += ADDR32(m);
                if (e[2])
                    e[2] += ADDR32(m);
                e += 4;
            }
            if (*(u32 *)(q + 0x14)) {
                f = PTR_OF(u8 *, (ADDR32(m) + *(u32 *)(q + 0x14)));
                *(PTR32(u8) *)(q + 0x14) = f;
                n = *(u16 *)(q + 0xa);
                while (n--) {
                    if (f[1] & 1) {
                        *(u32 *)(f + 4) = **(PTR32(u32) *)(q + 0xc) + *(u16 *)(f + 2) * 8;
                        *(u32 *)(f + 8) = 0;
                    } else if (f[1] & 2) {
                        *(PTR32(u32) *)(f + 4) = MRPartGetPrim_44fa50(m, (u16)i, *(u16 *)(f + 2));
                        *(s32 *)(f + 8) = MRPartGetPrimOffset_44fad0(m, (u16)i, *(u16 *)(f + 2));
                    }
                    f += 0xc;
                }
            }
            if (*(u32 *)(q + 0x20))
                *(u32 *)(q + 0x20) += ADDR32(m);
            if (*(u32 *)(q + 0x1c)) {
                f = PTR_OF(u8 *, (ADDR32(m) + *(u32 *)(q + 0x1c)));
                *(PTR32(u8) *)(q + 0x1c) = f;
                do {
                    n = *(s32 *)(f + 0x20);
                    if (n == -1)
                        *(u32 *)(f + 0x20) = 0;
                    else
                        *(u32 *)(f + 0x20) = n * 0x20 + *(u32 *)(q + 0x20);
                    pq = f;
                    f += 0x24;
                } while (!(*(u16 *)(pq + 2) & 2));
            }
            q += 0x2c;
        }
        if (*(u32 *)(m + 8) & 0x10) {
            pq = PTR_OF(u8 *, (ADDR32(m) + 0x10));
            for (i = 0; i < *(u32 *)(m + 0xc); i++) {
                if (*(u16 *)pq & 1) {
                    p = (u32 *)(m + *(u32 *)(pq + 0x24));
                    *(PTR32(u32) *)(pq + 0x24) = p;
                    e = p + 1;
                    n = *p;
                    while (n--) {
                        e[2] = MRPartGetPrimOffset_44fad0(m, (u16)i, (u16)e[1]);
                        e[1] = ADDR32(MRPartGetPrim_44fa50(m, (u16)i, (u16)e[1]));
                        e[3] += ADDR32(m);
                        e += 4;
                    }
                }
                pq += 0x2c;
            }
        }
        if (*(u32 *)(m + 8) & 0x20) {
            pq = m + 0x10;
            for (j = 0; j < *(u32 *)(m + 0xc); j++) {
                f = *(PTR32(u8) *)(pq + 0x28);
                *(PTR32(u8) *)(pq + 0x28) = f + ADDR32(m);
                n = *(u16 *)(f + ADDR32(m) + 2);
                while (n--) /* empty countdown, as in the original */
                    ;
                pq += 0x2c;
            }
        }
        *(u32 *)(m + 8) |= 1;
    }
    if (!(*(u32 *)(m + 8) & 2)) {
        q = m + 0x10;
        i = 0;
        while (i < *(u32 *)(m + 0xc)) {
            *(s32 *)(q + 0x18) = MRCalculatePartPrimSize_44ecc0(q);
            i++;
            q += 0x2c;
        }
        *(u32 *)(m + 8) |= 2;
    }
    q = m + 0x10;
    for (i = 0; i < *(u32 *)(m + 0xc); i++) {
        MRWritePartPrimCodes_44ed10(q, 0);
        q += 0x2c;
    }
}

/* Applies the light table to every lit primitive of a model: walks each part's
 * primitive blocks (u16 type, u16 count) and scales the vertex colors by the
 * light entry, then takes the entry's offset back off the parts listed at +0x24. */
/* FUNCTION 0x0045c020 */
void MRStaticResolveMOFTextures_45c020(u8 *m)
{
    u8 *q;
    u16 k;
    s16 left;
    u16 n;
    u16 type;
    u32 *p;
    u8 *b;
    u8 *e;
    s16 cnt;
    u32 *r;

    *(u32 *)(m + 8) |= 4;
    q = m + 0x10;
    for (k = 0; k < *(u32 *)(m + 0xc); k++) {
        left = *(s16 *)(q + 8);
        p = *(PTR32(u32) *)(q + 0x10);
        while (left) {
            n = ((u16 *)p)[1];
            type = ((u16 *)p)[0];
            p++;
            switch (type) {
            case 0:
                p += n * 12u / 4;
                left -= n;
                break;
            case 1:
                p += n * 16u / 4;
                left -= n;
                break;
            case 2:
                while (n--) {
                    e = g_MRTexture_list_ptr_49a838[*(u16 *)((u8 *)p + 0x12)];
                    *(u16 *)((u8 *)p + 0xe) = *(u16 *)(e + 0xa);
                    ((u8 *)p)[0x8] = e[4] + e[2] * ((u8 *)p)[0x8] / 0xff;
                    ((u8 *)p)[0x9] = e[5] + e[3] * ((u8 *)p)[0x9] / 0xff;
                    ((u8 *)p)[0xc] = e[4] + e[2] * ((u8 *)p)[0xc] / 0xff;
                    ((u8 *)p)[0xd] = e[5] + e[3] * ((u8 *)p)[0xd] / 0xff;
                    ((u8 *)p)[0x10] = e[4] + e[2] * ((u8 *)p)[0x10] / 0xff;
                    ((u8 *)p)[0x11] = e[5] + e[3] * ((u8 *)p)[0x11] / 0xff;
                    left--;
                    p += 0x18 / 4;
                }
                break;
            case 3:
                while (n--) {
                    e = g_MRTexture_list_ptr_49a838[*(u16 *)((u8 *)p + 0xa)];
                    *(u16 *)((u8 *)p + 0x12) = *(u16 *)(e + 0xa);
                    ((u8 *)p)[0xc] = e[4] + e[2] * ((u8 *)p)[0xc] / 0xff;
                    ((u8 *)p)[0xd] = e[5] + e[3] * ((u8 *)p)[0xd] / 0xff;
                    ((u8 *)p)[0x10] = e[4] + e[2] * ((u8 *)p)[0x10] / 0xff;
                    ((u8 *)p)[0x11] = e[5] + e[3] * ((u8 *)p)[0x11] / 0xff;
                    ((u8 *)p)[0x14] = e[4] + e[2] * ((u8 *)p)[0x14] / 0xff;
                    ((u8 *)p)[0x15] = e[5] + e[3] * ((u8 *)p)[0x15] / 0xff;
                    ((u8 *)p)[0x16] = e[4] + e[2] * ((u8 *)p)[0x16] / 0xff;
                    ((u8 *)p)[0x17] = e[5] + e[3] * ((u8 *)p)[0x17] / 0xff;
                    left--;
                    p += 0x1c / 4;
                }
                break;
            case 4:
                p += n * 16u / 4;
                left -= n;
                break;
            case 5:
                p += n * 20u / 4;
                left -= n;
                break;
            case 6:
                while (n--) {
                    e = g_MRTexture_list_ptr_49a838[*(u16 *)((u8 *)p + 0x16)];
                    *(u16 *)((u8 *)p + 0x12) = *(u16 *)(e + 0xa);
                    ((u8 *)p)[0xc] = e[4] + e[2] * ((u8 *)p)[0xc] / 0xff;
                    ((u8 *)p)[0xd] = e[5] + e[3] * ((u8 *)p)[0xd] / 0xff;
                    ((u8 *)p)[0x10] = e[4] + e[2] * ((u8 *)p)[0x10] / 0xff;
                    ((u8 *)p)[0x11] = e[5] + e[3] * ((u8 *)p)[0x11] / 0xff;
                    ((u8 *)p)[0x14] = e[4] + e[2] * ((u8 *)p)[0x14] / 0xff;
                    ((u8 *)p)[0x15] = e[5] + e[3] * ((u8 *)p)[0x15] / 0xff;
                    left--;
                    p += 0x1c / 4;
                }
                break;
            case 7:
                while (n--) {
                    e = g_MRTexture_list_ptr_49a838[*(u16 *)((u8 *)p + 0x1c)];
                    *(u16 *)((u8 *)p + 0x16) = *(u16 *)(e + 0xa);
                    ((u8 *)p)[0x10] = e[4] + e[2] * ((u8 *)p)[0x10] / 0xff;
                    ((u8 *)p)[0x11] = e[5] + e[3] * ((u8 *)p)[0x11] / 0xff;
                    ((u8 *)p)[0x14] = e[4] + e[2] * ((u8 *)p)[0x14] / 0xff;
                    ((u8 *)p)[0x15] = e[5] + e[3] * ((u8 *)p)[0x15] / 0xff;
                    ((u8 *)p)[0x18] = e[4] + e[2] * ((u8 *)p)[0x18] / 0xff;
                    ((u8 *)p)[0x19] = e[5] + e[3] * ((u8 *)p)[0x19] / 0xff;
                    ((u8 *)p)[0x1a] = e[4] + e[2] * ((u8 *)p)[0x1a] / 0xff;
                    ((u8 *)p)[0x1b] = e[5] + e[3] * ((u8 *)p)[0x1b] / 0xff;
                    left--;
                    p += 0x24 / 4;
                }
                break;
            case 8:
                p += n * 20u / 4;
                left -= n;
                break;
            case 9:
                p += n * 24u / 4;
                left -= n;
                break;
            case 14:
                p += n * 24u / 4;
                left -= n;
                break;
            case 15:
                p += n * 28u / 4;
                left -= n;
                break;
            }
        }
        if (*q & 1) {
            p = *(PTR32(u32) *)(q + 0x24);
            cnt = *(s16 *)p;
            r = p + 1;
            while (cnt--) {
                b = PTR_OF(u8 *, r[1]);
                switch (r[0]) {
                case 2:
                    e = g_MRTexture_list_ptr_49a838[*(u16 *)(b + 0x12)];
                    b[0x8] -= e[4];
                    b[0x9] -= e[5];
                    b[0xc] -= e[4];
                    b[0xd] -= e[5];
                    b[0x10] -= e[4];
                    b[0x11] -= e[5];
                    break;
                case 3:
                    e = g_MRTexture_list_ptr_49a838[*(u16 *)(b + 0xa)];
                    b[0xc] -= e[4];
                    b[0xd] -= e[5];
                    b[0x10] -= e[4];
                    b[0x11] -= e[5];
                    b[0x14] -= e[4];
                    b[0x15] -= e[5];
                    b[0x16] -= e[4];
                    b[0x17] -= e[5];
                    break;
                case 6:
                    e = g_MRTexture_list_ptr_49a838[*(u16 *)(b + 0x16)];
                    b[0xc] -= e[4];
                    b[0xd] -= e[5];
                    b[0x10] -= e[4];
                    b[0x11] -= e[5];
                    b[0x14] -= e[4];
                    b[0x15] -= e[5];
                    break;
                case 7:
                    e = g_MRTexture_list_ptr_49a838[*(u16 *)(b + 0x1c)];
                    b[0x10] -= e[4];
                    b[0x11] -= e[5];
                    b[0x14] -= e[4];
                    b[0x15] -= e[5];
                    b[0x18] -= e[4];
                    b[0x19] -= e[5];
                    b[0x1a] -= e[4];
                    b[0x1b] -= e[5];
                    break;
                }
                r += 4;
            }
        }
        q += 0x2c;
    }
}

/* FUNCTION 0x0045c6c0 */
void MRStaticPatchMOFTranslucency_45c6c0(u8 *p, s32 b)
{
    u8 *q;
    u16 i;

    q = p + 0x10;
    for (i = 0; i < *(u32 *)(p + 0xc); i++) {
        MRWritePartPrimCodes_44ed10(q, b);
        q += 0x2c;
    }
}

/* Draws one model instance: picks the level of detail by distance, sets up
 * the matrices, depth range and lighting, then hands each face list to its
 * packet builder. */
/* FUNCTION 0x0045c700 */
void MRStaticDisplayMeshInstance_45c700(MODELINST *inst, VIEWER *view, u8 lod, u8 frame)
{
    MODELHDR *hdr;
    MATRIX *m;
    VECTOR pos;
    u32 dist;
    u32 dflags;
    MODELLOD *part;
    SVECTOR *bound;
    MODELLAYER *layer;
    u32 light;
    DRAWCTX ctx;
    SVECTOR rel;
    u16 type;
    MODELDATA *data;
    u8 *lods;
    s32 lit;
    u32 *p;
    u32 *fr;
    SVECTOR *verts;
    u8 *norms;
    u16 *idx;
    s32 n;
    u32 mode;
    u8 li;

    hdr = inst->hdr;
    data = hdr->data;
    lods = data->lods;
    if ((hdr->flags & 0x20) && g_49aa60)
        lit = 1;
    else
        lit = 0;
    if (hdr->flags & 0x80)
        m = hdr->matrix;
    else
        m = hdr->matrix + 3;
    if ((MATRIX *)g_MRWorldtrans_ptr_4ab620 != m) {
        g_MRWorldtrans_ptr_4ab620 = (u32 *)m;
        Func_447c70(&view->matrix, m, (MATRIX *)g_4ab700);
    }
    Func_447400((MATRIX *)g_MRWorldtrans_ptr_4ab620, &hdr->pos, &pos);
    rel.vx = (s16)((MATRIX *)g_MRWorldtrans_ptr_4ab620)->t[0] - (s16)view->matrix.t[0] + (s16)pos.vx;
    rel.vy = (s16)((MATRIX *)g_MRWorldtrans_ptr_4ab620)->t[1] - (s16)view->matrix.t[1] + (s16)pos.vy;
    rel.vz = (s16)((MATRIX *)g_MRWorldtrans_ptr_4ab620)->t[2] - (s16)view->matrix.t[2] + (s16)pos.vz;
    Func_447400(&view->matrix, &rel, (VECTOR *)(g_4ab700 + 5));
    g_488720[0] = g_4ab700[0];
    g_488720[1] = g_4ab700[1];
    g_488720[2] = g_4ab700[2];
    g_488720[3] = g_4ab700[3];
    g_488720[4] = g_4ab700[4];
    g_488720[5] = g_4ab700[5];
    g_488720[6] = g_4ab700[6];
    g_488720[7] = g_4ab700[7];
    g_48871c[0] = g_488540[0];
    g_48871c[1] = g_488540[1];
    Func_448600();
    dist = g_48871c[0x13];
    if (dist > data->max_dist)
        return;
    dflags = data->flags;
    if (!(dflags & 2)) {
        frame = 0;
        lod = 0;
        while (((u32 *)(lods + 8))[lod] < dist) {
            lod++;
            if (lod >= inst->nlods)
                return;
        }
    }
    li = lod;
    part = (MODELLOD *)(*(PTR32(u8) *)(lods + 4) + 0x10 + lod * 0x2c);
    bound = *(PTR32(SVECTOR) *)((u8 *)part->frames + 8 + frame * 0x10);
    if (!(dflags & 8) && bound) {
        if (dflags & 0x10) {
            if (!MRCheckBoundingBoxOnScreenUsingEdges_44f8a0(bound, &dist))
                return;
        } else {
            if (!MRCheckBoundingBoxOnScreen_44f710(bound, &dist))
                return;
        }
        if (dist >> g_49aa66 >= g_49aa5c)
            return;
    } else {
        g_49a83c = 1;
    }
    layer = inst->layer;
    if (layer) {
        s16 limit;

        if (!(layer->flags & 1)) {
            g_48871c[0] = layer->pos[0];
            g_48871c[1] = inst->layer->pos[1];
            if (inst->layer->matrix != hdr->matrix) {
                if (hdr->flags & 0x80)
                    g_MRWorldtrans_ptr_4ab620 = (u32 *)hdr->matrix;
                else
                    g_MRWorldtrans_ptr_4ab620 = (u32 *)(inst->layer->matrix + 3);
                Func_447c70(&view->matrix, (MATRIX *)g_MRWorldtrans_ptr_4ab620, &g_4ab600);
                rel.vx = (s16)((MATRIX *)g_MRWorldtrans_ptr_4ab620)->t[0] - (s16)view->matrix.t[0];
                rel.vy = (s16)((MATRIX *)g_MRWorldtrans_ptr_4ab620)->t[1] - (s16)view->matrix.t[1];
                rel.vz = (s16)((MATRIX *)g_MRWorldtrans_ptr_4ab620)->t[2] - (s16)view->matrix.t[2];
                Func_447400(&view->matrix, &rel, (VECTOR *)g_4ab600.t);
                g_488720[0] = ((u32 *)&g_4ab600)[0];
                g_488720[1] = ((u32 *)&g_4ab600)[1];
                g_488720[2] = ((u32 *)&g_4ab600)[2];
                g_488720[3] = ((u32 *)&g_4ab600)[3];
                g_488720[4] = ((u32 *)&g_4ab600)[4];
                g_488720[5] = ((u32 *)&g_4ab600)[5];
                g_488720[6] = ((u32 *)&g_4ab600)[6];
                g_488720[7] = ((u32 *)&g_4ab600)[7];
                Func_448600();
                inst->layer->depth = g_48871c[0x1b];
            } else {
                Func_448600();
                inst->layer->depth = g_48871c[0x1b];
            }
            inst->layer->depth += inst->layer->bias;
        }
        ctx.ot = inst->layer->ot[g_MRFrame_index_49aaa0];
        ctx.shift = inst->layer->depth_shift;
        ctx.far_z = 1 << inst->layer->shift;
        ctx.field_30 = inst->layer->depth;
        if (inst->layer->flags & 2) {
            limit = g_49aa5c - 1;
        } else {
            limit = (s16)(ctx.field_30 >> g_49aa66);
            if (limit < 2)
                return;
            if (limit >= (s32)g_49aa5c)
                return;
        }
        ctx.bias = (s16)(-ctx.field_30 >> ctx.shift) + (s16)((u32)ctx.far_z >> 1);
        if (-(ctx.bias << ctx.shift) >> g_49aa66 <= 2)
            ctx.near_z = ((2 << g_49aa66) >> ctx.shift) + ctx.bias;
        else
            ctx.near_z = 0;
        if (!(inst->layer->flags & 1)) {
            inst->layer->flags |= 1;
            Func_44ce60((u32 *)g_49a85c + limit, ADDR32((ctx.ot + ctx.far_z - 1)), ctx.ot);
        }
    } else {
        ctx.ot = (u32 *)g_49a85c;
        ctx.shift = g_49aa66;
        ctx.near_z = 2;
        ctx.far_z = g_49aa5c;
        ctx.bias = 0;
        ctx.field_30 = 0;
    }
    if (!(inst->mode & 3) && (hdr->flags & 1) && (hdr->flags & 2)
        && (!view->field_106 || !(hdr->flags & 4))) {
        Func_447c70(&view->light, (MATRIX *)g_MRWorldtrans_ptr_4ab620, &g_4ab650);
        g_488720[8] = ((u32 *)&g_4ab650)[0];
        g_488720[9] = ((u32 *)&g_4ab650)[1];
        g_488720[10] = ((u32 *)&g_4ab650)[2];
        g_488720[11] = ((u32 *)&g_4ab650)[3];
        g_488720[12] = ((u32 *)&g_4ab650)[4];
        light = 0;
    } else {
        light = MRCalculateCustomInstanceLights_4589c0((u8 *)hdr, inst->mode, inst->col, inst->amb);
        Func_447c70(&g_4ab650, (MATRIX *)g_MRWorldtrans_ptr_4ab620, &g_4ab650);
        g_488720[8] = ((u32 *)&g_4ab650)[0];
        g_488720[9] = ((u32 *)&g_4ab650)[1];
        g_488720[10] = ((u32 *)&g_4ab650)[2];
        g_488720[11] = ((u32 *)&g_4ab650)[3];
        g_488720[12] = ((u32 *)&g_4ab650)[4];
    }
    g_488720[0] = g_4ab700[0];
    g_488720[1] = g_4ab700[1];
    g_488720[2] = g_4ab700[2];
    g_488720[3] = g_4ab700[3];
    g_488720[4] = g_4ab700[4];
    g_488720[5] = g_4ab700[5];
    g_488720[6] = g_4ab700[6];
    g_488720[7] = g_4ab700[7];
    p = inst->prims[li] + part->prim_size / 4 * g_MRFrame_index_49aaa0;
    fr = (u32 *)((u8 *)part->frames + frame * 0x10);
    verts = PTR_OF(SVECTOR *, fr[0]);
    norms = PTR_OF(u8 *, fr[1]);
    idx = part->lists;
    n = part->nlists;
    inst->flags |= 1;
    mode = inst->flags & 0x3e;
    Func_44b760(verts, part->nverts);
    while (n) {
        type = *idx;
        idx += 2;
        switch ((s16)type) {
        case 0:
            ctx.left = n;
            if (!mode)
                MRDisplayMeshPolys_F3_465960(ADDR32(verts), norms, idx, (TRI3 *)p, &ctx, lit);
            else
                MRSpecialDisplayMeshPolys_F3_465540(ADDR32(verts), norms, idx, (TRI3 *)p, &ctx, lit, mode);
            p = (u32 *)ctx.out;
            idx = ctx.idx;
            n = ctx.left;
            break;
        case 1:
            ctx.left = n;
            if (!mode)
                MRDisplayMeshPolys_F4_465140(ADDR32(verts), norms, idx, PORT_CAST(struct QUAD4F *)p, &ctx, lit);
            else
                MRSpecialDisplayMeshPolys_F4_464ca0(ADDR32(verts), norms, idx, PORT_CAST(struct QUAD4F *)p, &ctx, lit, mode);
            p = (u32 *)ctx.out;
            idx = ctx.idx;
            n = ctx.left;
            break;
        case 2:
            ctx.left = n;
            if (!mode)
                MRDisplayMeshPolys_FT3_464920(ADDR32(verts), norms, idx, (TEXTRI *)p, &ctx, lit);
            else
                MRSpecialDisplayMeshPolys_FT3_464500(ADDR32(verts), norms, idx, (TEXTRI *)p, &ctx, lit, mode);
            p = (u32 *)ctx.out;
            idx = ctx.idx;
            n = ctx.left;
            break;
        case 3:
            ctx.left = n;
            if (!mode)
                MRDisplayMeshPolys_FT4_4640e0(ADDR32(verts), norms, idx, (FTEXQUAD *)p, &ctx, lit);
            else
                MRSpecialDisplayMeshPolys_FT4_463c20(ADDR32(verts), norms, idx, (FTEXQUAD *)p, &ctx, lit, mode);
            p = (u32 *)ctx.out;
            idx = ctx.idx;
            n = ctx.left;
            break;
        case 4:
            ctx.left = n;
            if (!mode)
                MRDisplayMeshPolys_G3_463850(ADDR32(verts), norms, idx, PORT_CAST(struct GTRI3 *)p, &ctx, lit);
            else
                MRSpecialDisplayMeshPolys_G3_463340(ADDR32(verts), norms, idx, PORT_CAST(struct GTRI3 *)p, &ctx, lit, mode);
            p = (u32 *)ctx.out;
            idx = ctx.idx;
            n = ctx.left;
            break;
        case 5:
            ctx.left = n;
            if (!mode)
                MRDisplayMeshPolys_G4_462e60(ADDR32(verts), norms, idx, PORT_CAST(struct G4Z *)p, &ctx, lit);
            else
                MRSpecialDisplayMeshPolys_G4_462750(ADDR32(verts), norms, idx, PORT_CAST(struct G4Z *)p, &ctx, lit, mode);
            p = (u32 *)ctx.out;
            idx = ctx.idx;
            n = ctx.left;
            break;
        case 6:
            ctx.left = n;
            if (!mode)
                MRDisplayMeshPolys_GT3_462380(ADDR32(verts), norms, idx, (TEXTRIG *)p, &ctx, lit);
            else
                MRSpecialDisplayMeshPolys_GT3_461e60(ADDR32(verts), norms, idx, (TEXTRIG *)p, &ctx, lit, mode);
            p = (u32 *)ctx.out;
            idx = ctx.idx;
            n = ctx.left;
            break;
        case 7:
            ctx.left = n;
            if (!mode)
                MRDisplayMeshPolys_GT4_461980(ADDR32(verts), norms, idx, (TEXQUAD *)p, &ctx, lit);
            else
                MRSpecialDisplayMeshPolys_GT4_461270(ADDR32(verts), norms, idx, (TEXQUAD *)p, &ctx, lit, mode);
            p = (u32 *)ctx.out;
            idx = ctx.idx;
            n = ctx.left;
            break;
        case 8:
            ctx.left = n;
            if (!mode)
                MRDisplayMeshPolys_E3_460ce0(ADDR32(verts), norms, idx, (TEXTRI *)p, &ctx, lit);
            else
                MRSpecialDisplayMeshPolys_E3_4606a0(ADDR32(verts), norms, idx, (TEXTRI *)p, &ctx, lit, mode);
            p = (u32 *)ctx.out;
            idx = ctx.idx;
            n = ctx.left;
            break;
        case 9:
            ctx.left = n;
            if (!mode)
                MRDisplayMeshPolys_E4_460030(ADDR32(verts), norms, idx, (FTEXQUAD *)p, &ctx, lit);
            else
                MRSpecialDisplayMeshPolys_E4_45f8f0(ADDR32(verts), norms, idx, (FTEXQUAD *)p, &ctx, lit, mode);
            p = (u32 *)ctx.out;
            idx = ctx.idx;
            n = ctx.left;
            break;
        case 0xc:
            ctx.left = n;
            MRDisplayMeshPolys_HLF3_45f5d0(ADDR32(verts), ADDR32(norms), idx, (WIRETRI *)p, &ctx VC_ARG(lit));
            p = (u32 *)ctx.out;
            idx = ctx.idx;
            n = ctx.left;
            break;
        case 0xd:
            ctx.left = n;
            MRDisplayMeshPolys_HLF4_45f1e0(ADDR32(verts), ADDR32(norms), idx, (WIREQUAD *)((void *)p), &ctx VC_ARG(lit));
            p = (u32 *)ctx.out;
            idx = ctx.idx;
            n = ctx.left;
            break;
        case 0xe:
            ctx.left = n;
            if (!mode)
                MRDisplayMeshPolys_GE3_45ebd0(ADDR32(verts), norms, idx, (TEXTRIG *)p, &ctx, lit);
            else
                MRSpecialDisplayMeshPolys_GE3_45e470(ADDR32(verts), norms, idx, (TEXTRIG *)p, &ctx, lit, mode);
            p = (u32 *)ctx.out;
            idx = ctx.idx;
            n = ctx.left;
            break;
        case 0xf:
            ctx.left = n;
            if (!mode)
                MRDisplayMeshPolys_GE4_45dd50(ADDR32(verts), norms, idx, (TEXQUAD *)p, &ctx, lit);
            else
                MRSpecialDisplayMeshPolys_GE4_45d610(ADDR32(verts), norms, idx, (TEXQUAD *)p, &ctx, lit, mode);
            p = (u32 *)ctx.out;
            idx = ctx.idx;
            n = ctx.left;
            break;
        }
    }
    if (light & 1)
        g_488720[0x10] = view->field_134;
    g_488720[0x11] = view->field_138;
    g_488720[0x12] = view->field_13c;
    g_488720[0x13] = view->field_140;
    g_488720[0x14] = view->field_144;
    if (light & 2)
        g_488720[0xd] = view->field_154[0] << 4;
    g_488720[0xe] = view->field_154[1] << 4;
    g_488720[0xf] = view->field_154[2] << 4;
    if (data->flags & 0x2000) {
#ifdef FROGGER_PORT
        MRDebugPlotHilitePrims_45b860();
#else
        MRDebugPlotHilitePrims_45b860(*(u8 **)(lods + 4), li, inst, 0xffffff);
#endif
    }
}
