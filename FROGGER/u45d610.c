/* FROGGER.EXE, functions 0x45d610 to 0x465960. */
#include <stddef.h>
#include "frogger.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))

#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* Transformed vertex: screen x, y and depth z. */
typedef struct SCRVTX {
    u32 field_00;
    s16 x, y;
    s16 z;
    s16 pad[3];
} SCRVTX;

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

/* Two words of the transform result: texture u and v before scaling. */
typedef struct UVPAIR {
    s32 u, v, w, pad;
} UVPAIR;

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

typedef struct NVEC {
    s16 x, y, z, pad;
} NVEC;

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

extern SCRVTX g_49b570[];
extern u16 g_49a84c;
extern u16 g_49a858;
extern s32 g_49a83c;
extern PTR32(u32) g_48871c;
extern PTR32(s32) g_488720;
extern PTR32(u8) g_MREnv_strip_d_49a840;
extern PTR32(u32) g_MRWorldtrans_ptr_4ab620;
extern PTR32(u32) g_4ab700;
extern s32 g_49aa60;

void Func_44ce30(u32 *a, void *b);
void Func_448dd0(void);
void Func_449960(void);
void Func_44b660(void);
void Func_449ba0(void);
void Func_4490c0(void);
void MRSpecialDisplayMeshPolys_GE4_45d610(u32 a, u8 *norms, u16 *idx, TEXQUAD *p, DRAWCTX *ctx, s32 lit, u32 mode);
void MRDisplayMeshPolys_GE4_45dd50(u32 a, u8 *norms, u16 *idx, TEXQUAD *p, DRAWCTX *ctx, s32 lit);
void MRSpecialDisplayMeshPolys_GE3_45e470(u32 a, u8 *norms, u16 *idx, TEXTRIG *p, DRAWCTX *ctx, s32 lit, u32 mode);
void MRDisplayMeshPolys_GE3_45ebd0(u32 a, u8 *norms, u16 *idx, TEXTRIG *p, DRAWCTX *ctx, s32 lit);
void MRDisplayMeshPolys_HLF4_45f1e0(u32 a, u32 b, u16 *idx, WIREQUAD *p, DRAWCTX *ctx VC_ARG(s32 lit));
void MRDisplayMeshPolys_HLF3_45f5d0(u32 a, u32 b, u16 *idx, WIRETRI *p, DRAWCTX *ctx VC_ARG(s32 lit));
void MRSpecialDisplayMeshPolys_E4_45f8f0(u32 a, u8 *norms, u16 *idx, FTEXQUAD *p, DRAWCTX *ctx, s32 lit, u32 mode);
void MRDisplayMeshPolys_E4_460030(u32 a, u8 *norms, u16 *idx, FTEXQUAD *p, DRAWCTX *ctx, s32 lit);
#ifdef FROGGER_PORT   /* the definition's parameter types */
void MRSpecialDisplayMeshPolys_E3_4606a0(u32 a, u8 *norms, u16 *idx, TEXTRI *p, DRAWCTX *ctx, s32 lit, u32 mode);
#else
void MRSpecialDisplayMeshPolys_E3_4606a0(u32 a, u8 *norms, u16 *idx, void *p, DRAWCTX *ctx, s32 lit, u32 mode);
#endif
#ifdef FROGGER_PORT   /* the definition's parameter types */
void MRDisplayMeshPolys_E3_460ce0(u32 a, u8 *norms, u16 *idx, TEXTRI *p, DRAWCTX *ctx, s32 lit);
#else
void MRDisplayMeshPolys_E3_460ce0(u32 a, u8 *norms, u16 *idx, void *p, DRAWCTX *ctx, s32 lit);
#endif
#ifdef FROGGER_PORT   /* the definition's parameter types */
void MRSpecialDisplayMeshPolys_GT4_461270(u32 a, u8 *norms, u16 *idx, TEXQUAD *p, DRAWCTX *ctx, s32 lit, u32 mode);
#else
void MRSpecialDisplayMeshPolys_GT4_461270(u32 a, u8 *norms, u16 *idx, void *p, DRAWCTX *ctx, s32 lit, u32 mode);
#endif
#ifdef FROGGER_PORT   /* the definition's parameter types */
void MRDisplayMeshPolys_GT4_461980(u32 a, u8 *norms, u16 *idx, TEXQUAD *p, DRAWCTX *ctx, s32 lit);
#else
void MRDisplayMeshPolys_GT4_461980(u32 a, u8 *norms, u16 *idx, void *p, DRAWCTX *ctx, s32 lit);
#endif
#ifdef FROGGER_PORT   /* the definition's parameter types */
void MRSpecialDisplayMeshPolys_GT3_461e60(u32 a, u8 *norms, u16 *idx, TEXTRIG *p, DRAWCTX *ctx, s32 lit, u32 mode);
#else
void MRSpecialDisplayMeshPolys_GT3_461e60(u32 a, u8 *norms, u16 *idx, void *p, DRAWCTX *ctx, s32 lit, u32 mode);
#endif
#ifdef FROGGER_PORT   /* the definition's parameter types */
void MRDisplayMeshPolys_GT3_462380(u32 a, u8 *norms, u16 *idx, TEXTRIG *p, DRAWCTX *ctx, s32 lit);
#else
void MRDisplayMeshPolys_GT3_462380(u32 a, u8 *norms, u16 *idx, void *p, DRAWCTX *ctx, s32 lit);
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
void MRSpecialDisplayMeshPolys_FT4_463c20(u32 a, u8 *norms, u16 *idx, FTEXQUAD *p, DRAWCTX *ctx, s32 lit, u32 mode);
#else
void MRSpecialDisplayMeshPolys_FT4_463c20(u32 a, u8 *norms, u16 *idx, void *p, DRAWCTX *ctx, s32 lit, u32 mode);
#endif
#ifdef FROGGER_PORT   /* the definition's parameter types */
void MRDisplayMeshPolys_FT4_4640e0(u32 a, u8 *norms, u16 *idx, FTEXQUAD *p, DRAWCTX *ctx, s32 lit);
#else
void MRDisplayMeshPolys_FT4_4640e0(u32 a, u8 *norms, u16 *idx, void *p, DRAWCTX *ctx, s32 lit);
#endif
#ifdef FROGGER_PORT   /* the definition's parameter types */
void MRSpecialDisplayMeshPolys_FT3_464500(u32 a, u8 *norms, u16 *idx, TEXTRI *p, DRAWCTX *ctx, s32 lit, u32 mode);
#else
void MRSpecialDisplayMeshPolys_FT3_464500(u32 a, u8 *norms, u16 *idx, void *p, DRAWCTX *ctx, s32 lit, u32 mode);
#endif
void MRDisplayMeshPolys_FT3_464920(u32 a, u8 *norms, u16 *idx, TEXTRI *p, DRAWCTX *ctx, s32 lit);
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
void MRSpecialDisplayMeshPolys_F3_465540(u32 a, u8 *norms, u16 *idx, TRI3 *p, DRAWCTX *ctx, s32 lit, u32 mode);
#else
void MRSpecialDisplayMeshPolys_F3_465540(u32 a, u8 *norms, u16 *idx, void *p, DRAWCTX *ctx, s32 lit, u32 mode);
#endif
void MRDisplayMeshPolys_F3_465960(u32 a, u8 *norms, u16 *idx, TRI3 *p, DRAWCTX *ctx, s32 lit);

/* Unused names: they keep the next functions identical. */
typedef char pad_45d610_0[1], pad_45d610_1[1], pad_45d610_2[1], pad_45d610_3[1], pad_45d610_4[1],
    pad_45d610_5[1], pad_45d610_6[1], pad_45d610_7[1], pad_45d610_8[1], pad_45d610_9[1], pad_45d610_10[1],
    pad_45d610_11[1], pad_45d610_12[1], pad_45d610_13[1];

/* Environment-mapped quads: texture coords come from the transformed normals,
 * colors from lighting (with depth cueing when lit is set) unless flags has 0x20. */
/* FUNCTION 0x0045d610 */
void MRSpecialDisplayMeshPolys_GE4_45d610(u32 a, u8 *norms, u16 *idx, TEXQUAD *p, DRAWCTX *ctx, s32 lit, u32 mode)
{
    s32 cb;
    u32 *ot;
    u32 shift;
    u32 flags;
    s32 ca;
    SCRVTX *q0;
    s32 far_z;
    NVEC neg[4];
    u32 count;
    s32 cc;
    s32 near_z;
    s32 d;
    SCRVTX *q1;
    SCRVTX *q2;
    s32 cd;
    SCRVTX *q3;
    UVPAIR t;
    u32 col;
    s32 back;
    u16 u0;
    u16 v0;
    s32 e;

    ot = ctx->ot;
    shift = ctx->shift;
    far_z = ctx->far_z;
    near_z = ctx->near_z;
    count = idx[-1];
    u0 = g_MREnv_strip_d_49a840[4] + 0x40;
    v0 = g_MREnv_strip_d_49a840[5] + 0x40;
    for (; count--; p++, idx += 14, ctx->left--) {
        back = 0;
        q0 = &g_49b570[idx[0]];
        q1 = &g_49b570[idx[1]];
        q2 = &g_49b570[idx[2]];
        q3 = &g_49b570[idx[3]];
        /* The line that would set back is missing, so this test never skips a quad. */
        if (q0->y * (q3->x - q1->x) + (q1->y - q3->y) * q0->x - q3->x * q1->y + q1->x * q3->y <= 0) {
            if (!(mode & 2) && back)
                continue;
        }
        d = q3->z + q2->z + q1->z + q0->z >> 2;
        ctx->depth = d;
        d = ctx->bias + (d >> shift);
        ctx->depth = d;
        if (d < near_z || d >= far_z)
            continue;
        col = *(u32 *)(idx + 12);
        if (((mode & 0x18) != 0) | ((u8 *)&col)[3])
            p->flags |= 0x40000;
        else
            p->flags &= ~0x40000;
        ((u8 *)&col)[3] = 0x80;
        g_48871c[6] = col;
        *(u32 *)&p->v[0].x = *(u32 *)&q0->x;
        *(u32 *)&p->v[1].x = *(u32 *)&q1->x;
        *(u32 *)&p->v[2].x = *(u32 *)&q3->x;
        *(u32 *)&p->v[3].x = *(u32 *)&q2->x;
        flags = p->flags & ~0x100;
        p->flags = flags;
        if (g_49a83c != 2) {
            ca = (p->v[0].x >= 0) + (p->v[1].x >= 0) + (p->v[2].x >= 0) + (p->v[3].x >= 0);
            if (!ca)
                continue;
            cb = (p->v[0].y >= 0) + (p->v[1].y >= 0) + (p->v[2].y >= 0) + (p->v[3].y >= 0);
            if (!cb)
                continue;
            cc = (p->v[0].x <= g_49a84c) + (p->v[1].x <= g_49a84c) + (p->v[2].x <= g_49a84c) + (p->v[3].x <= g_49a84c);
            if (!cc)
                continue;
            cd = (p->v[0].y <= g_49a858) + (p->v[1].y <= g_49a858) + (p->v[2].y <= g_49a858) + (p->v[3].y <= g_49a858);
            if (!cd)
                continue;
            if (ca + cb + cc + cd != 16)
                p->flags = flags | 0x100;
        }
        p->v[0].z = q0->z;
        p->v[1].z = q1->z;
        p->v[2].z = q3->z;
        p->v[3].z = q2->z;
        g_488720[0] = g_MRWorldtrans_ptr_4ab620[0];
        g_488720[1] = g_MRWorldtrans_ptr_4ab620[1];
        g_488720[2] = g_MRWorldtrans_ptr_4ab620[2];
        g_488720[3] = g_MRWorldtrans_ptr_4ab620[3];
        g_488720[4] = g_MRWorldtrans_ptr_4ab620[4];
        ctx->vec = (u32 *)(norms + idx[4] * 8);
        g_48871c[0] = ctx->vec[0];
        g_48871c[1] = ctx->vec[1];
        Func_44b660();
        ctx->vec = (u32 *)(norms + idx[5] * 8);
        ((u32 *)&t)[0] = g_48871c[0x19];
        ((u32 *)&t)[1] = g_48871c[0x1a];
        g_48871c[0] = ctx->vec[0];
        g_48871c[1] = ctx->vec[1];
        Func_44b660();
        p->v[0].uv = ((s16)(-t.v >> 6) + v0) * 0x100 + (s16)(t.u >> 6) + u0;
        ctx->vec = (u32 *)(norms + idx[6] * 8);
        ((u32 *)&t)[0] = g_48871c[0x19];
        ((u32 *)&t)[1] = g_48871c[0x1a];
        g_48871c[0] = ctx->vec[0];
        g_48871c[1] = ctx->vec[1];
        Func_44b660();
        p->v[1].uv = ((s16)(-t.v >> 6) + v0) * 0x100 + (s16)(t.u >> 6) + u0;
        ctx->vec = (u32 *)(norms + idx[7] * 8);
        ((u32 *)&t)[0] = g_48871c[0x19];
        ((u32 *)&t)[1] = g_48871c[0x1a];
        g_48871c[0] = ctx->vec[0];
        g_48871c[1] = ctx->vec[1];
        Func_44b660();
        p->v[3].uv = ((s16)(-t.v >> 6) + v0) * 0x100 + (s16)(t.u >> 6) + u0;
        ((u32 *)&t)[0] = g_48871c[0x19];
        ((u32 *)&t)[1] = g_48871c[0x1a];
        p->v[2].uv = ((s16)(-t.v >> 6) + v0) * 0x100 + (s16)(t.u >> 6) + u0;
        g_488720[0] = g_4ab700[0];
        g_488720[1] = g_4ab700[1];
        g_488720[2] = g_4ab700[2];
        g_488720[3] = g_4ab700[3];
        g_488720[4] = g_4ab700[4];
        if (!(mode & 0x20)) {
            NVEC *n;

            if ((mode & 2) && (mode & 4) && back) {
                n = (NVEC *)(norms + idx[8] * 8);
                neg[0].x = -n->x;
                neg[0].y = -n->y;
                neg[0].z = -n->z;
                n = (NVEC *)(norms + idx[9] * 8);
                neg[1].x = -n->x;
                neg[1].y = -n->y;
                neg[1].z = -n->z;
                n = (NVEC *)(norms + idx[10] * 8);
                neg[2].x = -n->x;
                neg[2].y = -n->y;
                neg[2].z = -n->z;
                n = (NVEC *)(norms + idx[11] * 8);
                neg[3].x = -n->x;
                neg[3].y = -n->y;
                neg[3].z = -n->z;
                g_48871c[0] = *(u32 *)&neg[0].x;
                g_48871c[1] = *(u32 *)&neg[0].z;
                g_48871c[2] = *(u32 *)&neg[1].x;
                g_48871c[3] = *(u32 *)&neg[1].z;
                g_48871c[4] = *(u32 *)&neg[3].x;
                g_48871c[5] = *(u32 *)&neg[3].z;
            } else {
                g_48871c[0] = *(u32 *)(norms + idx[8] * 8);
                g_48871c[1] = *(u32 *)(norms + idx[8] * 8 + 4);
                g_48871c[2] = *(u32 *)(norms + idx[9] * 8);
                g_48871c[3] = *(u32 *)(norms + idx[9] * 8 + 4);
                g_48871c[4] = *(u32 *)(norms + idx[11] * 8);
                g_48871c[5] = *(u32 *)(norms + idx[11] * 8 + 4);
            }
            if (lit) {
                e = (g_488720[0x1b] * (s32)q3->field_00 + g_488720[0x1c]) >> 12;
                if (e >= 0xfff)
                    e = 0xfff;
                if (e <= 0)
                    e = 0;
                g_48871c[8] = e;
                Func_4490c0();
                Func_44ce30(ot + ctx->depth, p);
                p->v[0].color = g_48871c[0x14];
                p->v[1].color = g_48871c[0x15];
                p->v[2].color = g_48871c[0x16];
                if ((mode & 2) && (mode & 4) && back) {
                    g_48871c[0] = *(u32 *)&neg[2].x;
                    g_48871c[1] = *(u32 *)&neg[2].z;
                    Func_448dd0();
                } else {
                    g_48871c[0] = *(u32 *)(norms + idx[10] * 8);
                    g_48871c[1] = *(u32 *)(norms + idx[10] * 8 + 4);
                    Func_448dd0();
                }
            } else {
                Func_449ba0();
                Func_44ce30(ot + ctx->depth, p);
                p->v[0].color = g_48871c[0x14];
                p->v[1].color = g_48871c[0x15];
                p->v[2].color = g_48871c[0x16];
                if ((mode & 2) && (mode & 4) && back) {
                    g_48871c[0] = *(u32 *)&neg[2].x;
                    g_48871c[1] = *(u32 *)&neg[2].z;
                } else {
                    g_48871c[0] = *(u32 *)(norms + idx[10] * 8);
                    g_48871c[1] = *(u32 *)(norms + idx[10] * 8 + 4);
                }
                Func_449960();
            }
            p->v[3].color = g_48871c[0x16];
        } else {
            p->v[0].color = col;
            p->v[1].color = col;
            p->v[2].color = col;
            p->v[3].color = col;
            Func_44ce30(ot + ctx->depth, p);
        }
    }
    ctx->out = (WIRETRI *)p;
    ctx->idx = idx;
}

/* Like MRSpecialDisplayMeshPolys_GE4_45d610 for quads that may face away: skips a quad only when both
 * of its triangles face away; no flat-color mode. */
/* FUNCTION 0x0045dd50 */
void MRDisplayMeshPolys_GE4_45dd50(u32 a, u8 *norms, u16 *idx, TEXQUAD *p, DRAWCTX *ctx, s32 lit)
{
    s32 d;
    s32 cc;
    u32 col;
    s32 far_z;
    s32 ca;
    u32 flags;
    s32 v0;
    s32 bias;
    UVPAIR f;
    s32 cd;
    u32 *ot;
    SCRVTX *q0;
    s32 e;
    SCRVTX *q1;
    SCRVTX *q2;
    SCRVTX *q3;
    u32 *vp;
    TEXQUAD *q;
    s32 cb;
    s32 near_z;
    s32 u0;
    u32 shift;
    u32 count;
    u16 *rec;

    q = p;
    rec = idx;
    ot = ctx->ot;
    count = rec[-1];
    u0 = g_MREnv_strip_d_49a840[4] + 0x40;
    v0 = g_MREnv_strip_d_49a840[5] + 0x40;
    near_z = ctx->near_z;
    far_z = ctx->far_z;
    bias = ctx->bias;
    shift = ctx->shift + 2;
    for (; count; q++, rec += 14, ctx->left--, count--) {
        q0 = &g_49b570[rec[0]];
        q1 = &g_49b570[rec[1]];
        q2 = &g_49b570[rec[2]];
        q3 = &g_49b570[rec[3]];
        if (q0->y * (q3->x - q1->x) + (q1->x - q0->x) * q3->y + (q0->x - q3->x) * q1->y <= 0
            && (q2->x - q1->x) * q3->y + (q1->y - q2->y) * q3->x - q2->x * q1->y + q1->x * q2->y < 0)
            continue;
        d = (q2->z + q1->z + q0->z + q3->z >> shift) + bias;
        if (d < near_z || d >= far_z)
            continue;
        col = *(u32 *)(rec + 12);
        if (((u8 *)&col)[3])
            q->flags |= 0x40000;
        else
            q->flags &= ~0x40000;
        ((u8 *)&col)[3] = 0x80;
        g_48871c[6] = col;
        *(u32 *)&q->v[0].x = *(u32 *)&q0->x;
        *(u32 *)&q->v[1].x = *(u32 *)&q1->x;
        *(u32 *)&q->v[2].x = *(u32 *)&q3->x;
        *(u32 *)&q->v[3].x = *(u32 *)&q2->x;
        flags = q->flags & ~0x100;
        q->flags = flags;
        if (g_49a83c != 2) {
            ca = (q->v[0].x >= 0) + (q->v[1].x >= 0) + (q->v[2].x >= 0) + (q->v[3].x >= 0);
            if (!ca)
                continue;
            cb = (q->v[0].y >= 0) + (q->v[1].y >= 0) + (q->v[2].y >= 0) + (q->v[3].y >= 0);
            if (!cb)
                continue;
            cc = (q->v[0].x <= g_49a84c) + (q->v[1].x <= g_49a84c) + (q->v[2].x <= g_49a84c) + (q->v[3].x <= g_49a84c);
            if (!cc)
                continue;
            cd = (q->v[0].y <= g_49a858) + (q->v[1].y <= g_49a858) + (q->v[2].y <= g_49a858) + (q->v[3].y <= g_49a858);
            if (!cd)
                continue;
            if (ca + cb + cc + cd != 16)
                q->flags = flags | 0x100;
        }
        q->v[0].z = q0->z;
        q->v[1].z = q1->z;
        q->v[2].z = q3->z;
        q->v[3].z = q2->z;
        g_488720[0] = g_MRWorldtrans_ptr_4ab620[0];
        g_488720[1] = g_MRWorldtrans_ptr_4ab620[1];
        g_488720[2] = g_MRWorldtrans_ptr_4ab620[2];
        g_488720[3] = g_MRWorldtrans_ptr_4ab620[3];
        g_488720[4] = g_MRWorldtrans_ptr_4ab620[4];
        vp = (u32 *)(norms + rec[4] * 8);
        g_48871c[0] = vp[0];
        g_48871c[1] = vp[1];
        Func_44b660();
        vp = (u32 *)(norms + rec[5] * 8);
        ((u32 *)&f)[0] = g_48871c[0x19];
        ((u32 *)&f)[1] = g_48871c[0x1a];
        g_48871c[0] = vp[0];
        g_48871c[1] = vp[1];
        Func_44b660();
        q->v[0].uv = ((s16)(-f.v >> 6) + v0) * 0x100 + (s16)(f.u >> 6) + u0;
        vp = (u32 *)(norms + rec[6] * 8);
        ((u32 *)&f)[0] = g_48871c[0x19];
        ((u32 *)&f)[1] = g_48871c[0x1a];
        g_48871c[0] = vp[0];
        g_48871c[1] = vp[1];
        Func_44b660();
        q->v[1].uv = ((s16)(-f.v >> 6) + v0) * 0x100 + (s16)(f.u >> 6) + u0;
        vp = (u32 *)(norms + rec[7] * 8);
        ((u32 *)&f)[0] = g_48871c[0x19];
        ((u32 *)&f)[1] = g_48871c[0x1a];
        g_48871c[0] = vp[0];
        g_48871c[1] = vp[1];
        Func_44b660();
        q->v[3].uv = ((s16)(-f.v >> 6) + v0) * 0x100 + (s16)(f.u >> 6) + u0;
        ((u32 *)&f)[0] = g_48871c[0x19];
        ((u32 *)&f)[1] = g_48871c[0x1a];
        q->v[2].uv = ((s16)(-f.v >> 6) + v0) * 0x100 + (s16)(f.u >> 6) + u0;
        g_488720[0] = g_4ab700[0];
        g_488720[1] = g_4ab700[1];
        g_488720[2] = g_4ab700[2];
        g_488720[3] = g_4ab700[3];
        g_488720[4] = g_4ab700[4];
        g_48871c[0] = *(u32 *)(norms + rec[8] * 8);
        g_48871c[1] = *(u32 *)(norms + rec[8] * 8 + 4);
        g_48871c[2] = *(u32 *)(norms + rec[9] * 8);
        g_48871c[3] = *(u32 *)(norms + rec[9] * 8 + 4);
        g_48871c[4] = *(u32 *)(norms + rec[11] * 8);
        g_48871c[5] = *(u32 *)(norms + rec[11] * 8 + 4);
        if (lit) {
            e = (g_488720[0x1b] * (s32)q3->field_00 + g_488720[0x1c]) >> 12;
            if (e >= 0xfff)
                e = 0xfff;
            if (e <= 0)
                e = 0;
            g_48871c[8] = e;
            Func_4490c0();
            Func_44ce30(ot + d, q);
            g_48871c[0] = *(u32 *)(norms + rec[10] * 8);
            g_48871c[1] = *(u32 *)(norms + rec[10] * 8 + 4);
            q->v[0].color = g_48871c[0x14];
            q->v[1].color = g_48871c[0x15];
            q->v[2].color = g_48871c[0x16];
            Func_448dd0();
        } else {
            Func_449ba0();
            Func_44ce30(ot + d, q);
            g_48871c[0] = *(u32 *)(norms + rec[10] * 8);
            g_48871c[1] = *(u32 *)(norms + rec[10] * 8 + 4);
            q->v[0].color = g_48871c[0x14];
            q->v[1].color = g_48871c[0x15];
            q->v[2].color = g_48871c[0x16];
            Func_449960();
        }
        q->v[3].color = g_48871c[0x16];
    }
    ctx->out = (WIRETRI *)q;
    ctx->idx = rec;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_45e470_0[1], pad_45e470_1[1], pad_45e470_2[1], pad_45e470_3[1], pad_45e470_4[1],
    pad_45e470_5[1], pad_45e470_6[1], pad_45e470_7[1], pad_45e470_8[1], pad_45e470_9[1], pad_45e470_10[1],
    pad_45e470_11[1], pad_45e470_12[1];

/* Triangle form of MRSpecialDisplayMeshPolys_GE4_45d610 (twelve-entry face records). With mode bit 2
 * back faces are kept too, lit with negated normals when bit 4 is also set. */
/* FUNCTION 0x0045e470 */
void MRSpecialDisplayMeshPolys_GE3_45e470(u32 a, u8 *norms, u16 *idx, TEXTRIG *p, DRAWCTX *ctx, s32 lit, u32 mode)
{
    SCRVTX *q2;
    u32 flags;
    u32 shift;
    s32 far_z;
    u32 count;
    s32 near_z;
    u16 u0;
    s32 ca;
    u32 *ot;
    NVEC neg[3];
    s16 *n;
    SCRVTX *q0;
    SCRVTX *q1;
    s32 cb;
    s32 d;
    s32 cd;
    u16 v0;
    s32 area;

    ot = ctx->ot;
    shift = ctx->shift;
    far_z = ctx->far_z;
    near_z = ctx->near_z;
    count = idx[-1];
    u0 = g_MREnv_strip_d_49a840[4] + 0x40;
    v0 = g_MREnv_strip_d_49a840[5] + 0x40;
    for (; count--; p++, idx += 12, ctx->left--) {
        u32 col;
        UVPAIR t;
        s32 k;

        q0 = &g_49b570[idx[0]];
        q1 = &g_49b570[idx[1]];
        q2 = &g_49b570[idx[2]];
        area = q0->y * (q2->x - q1->x) + q2->y * (q1->x - q0->x) + q1->y * (q0->x - q2->x);
        if (!(mode & 2) && area <= 0)
            continue;
        d = (q1->z + q2->z + q0->z) * 0x5555 >> 16;
        ctx->depth = d;
        d = (ctx->depth >> shift) + ctx->bias;
        ctx->depth = d;
        if (d < near_z || d >= far_z)
            continue;
        col = *(u32 *)(idx + 10);
        if (((mode & 0x18) != 0) | ((u8 *)&col)[3])
            p->flags |= 0x40000;
        else
            p->flags &= ~0x40000;
        ((u8 *)&col)[3] = 0x80;
        g_48871c[6] = col;
        *(u32 *)&p->v[0].x = *(u32 *)&q0->x;
        *(u32 *)&p->v[1].x = *(u32 *)&q1->x;
        *(u32 *)&p->v[2].x = *(u32 *)&q2->x;
        flags = p->flags & ~0x100;
        p->flags = flags;
        if (g_49a83c != 2) {
            s32 cc;

            ca = (p->v[0].x >= 0) + (p->v[1].x >= 0) + (p->v[2].x >= 0);
            if (!ca)
                continue;
            cb = (p->v[0].y >= 0) + (p->v[1].y >= 0) + (p->v[2].y >= 0);
            if (!cb)
                continue;
            cc = (p->v[0].x <= g_49a84c) + (p->v[1].x <= g_49a84c) + (p->v[2].x <= g_49a84c);
            if (!cc)
                continue;
            cd = (p->v[0].y <= g_49a858) + (p->v[1].y <= g_49a858) + (p->v[2].y <= g_49a858);
            if (!cd)
                continue;
            if (ca + cb + cc + cd != 12)
                p->flags = flags | 0x100;
        }
        p->v[0].z = q0->z;
        p->v[1].z = q1->z;
        p->v[2].z = q2->z;
        g_488720[0] = g_MRWorldtrans_ptr_4ab620[0];
        g_488720[1] = g_MRWorldtrans_ptr_4ab620[1];
        g_488720[2] = g_MRWorldtrans_ptr_4ab620[2];
        g_488720[3] = g_MRWorldtrans_ptr_4ab620[3];
        g_488720[4] = g_MRWorldtrans_ptr_4ab620[4];
        ctx->vec = (u32 *)(norms + idx[3] * 8);
        g_48871c[0] = ctx->vec[0];
        g_48871c[1] = ctx->vec[1];
        Func_44b660();
        ctx->vec = (u32 *)(norms + idx[4] * 8);
        ((u32 *)&t)[0] = g_48871c[0x19];
        ((u32 *)&t)[1] = g_48871c[0x1a];
        g_48871c[0] = ctx->vec[0];
        g_48871c[1] = ctx->vec[1];
        Func_44b660();
        p->v[0].uv = ((s16)(-t.v >> 6) + v0) * 0x100 + (s16)(t.u >> 6) + u0;
        ctx->vec = (u32 *)(norms + idx[5] * 8);
        ((u32 *)&t)[0] = g_48871c[0x19];
        ((u32 *)&t)[1] = g_48871c[0x1a];
        g_48871c[0] = ctx->vec[0];
        g_48871c[1] = ctx->vec[1];
        Func_44b660();
        p->v[1].uv = ((s16)(-t.v >> 6) + v0) * 0x100 + (s16)(t.u >> 6) + u0;
        ((u32 *)&t)[0] = g_48871c[0x19];
        ((u32 *)&t)[1] = g_48871c[0x1a];
        p->v[2].uv = ((s16)(-t.v >> 6) + v0) * 0x100 + (s16)(t.u >> 6) + u0;
        g_488720[0] = g_4ab700[0];
        g_488720[1] = g_4ab700[1];
        g_488720[2] = g_4ab700[2];
        g_488720[3] = g_4ab700[3];
        g_488720[4] = g_4ab700[4];
        if (!(mode & 0x20)) {
            if ((mode & 2) && (mode & 4) && area <= 0) {
                n = (s16 *)(norms + idx[6] * 8);
                neg[0].x = -n[0];
                neg[0].y = -n[1];
                neg[0].z = -n[2];
                n = (s16 *)(norms + idx[7] * 8);
                neg[1].x = -n[0];
                neg[1].y = -n[1];
                neg[1].z = -n[2];
                n = (s16 *)(norms + idx[8] * 8);
                neg[2].x = -n[0];
                neg[2].y = -n[1];
                neg[2].z = -n[2];
                g_48871c[0] = ((u32 *)neg)[0];
                g_48871c[1] = ((u32 *)neg)[1];
                g_48871c[2] = ((u32 *)neg)[2];
                g_48871c[3] = ((u32 *)neg)[3];
                g_48871c[4] = ((u32 *)neg)[4];
                g_48871c[5] = ((u32 *)neg)[5];
            } else {
                g_48871c[0] = *(u32 *)(norms + idx[6] * 8);
                g_48871c[1] = *(u32 *)(norms + idx[6] * 8 + 4);
                g_48871c[2] = *(u32 *)(norms + idx[7] * 8);
                g_48871c[3] = *(u32 *)(norms + idx[7] * 8 + 4);
                g_48871c[4] = *(u32 *)(norms + idx[8] * 8);
                g_48871c[5] = *(u32 *)(norms + idx[8] * 8 + 4);
            }
            if (lit) {
                k = (g_488720[0x1b] * (s32)q2->field_00 + g_488720[0x1c]) >> 12;
                if (k >= 0xfff)
                    k = 0xfff;
                if (k <= 0)
                    k = 0;
                g_48871c[8] = k;
                Func_4490c0();
            } else {
                Func_449ba0();
            }
            p->v[0].color = g_48871c[0x14];
            p->v[1].color = g_48871c[0x15];
            p->v[2].color = g_48871c[0x16];
        } else {
            p->v[0].color = col;
            p->v[1].color = col;
            p->v[2].color = col;
        }
        Func_44ce30(ot + ctx->depth, p);
    }
    ctx->out = (WIRETRI *)p;
    ctx->idx = idx;
}

/* Front-facing lit triangles only: MRSpecialDisplayMeshPolys_GE3_45e470 without the mode bits. */
/* FUNCTION 0x0045ebd0 */
void MRDisplayMeshPolys_GE3_45ebd0(u32 a, u8 *norms, u16 *idx, TEXTRIG *p, DRAWCTX *ctx, s32 lit)
{
    u32 col;
    u16 v0;
    UVPAIR t;
    u32 *ot;
    u32 flags;
    s32 near_z;
    s32 cc;
    s32 ca;
    s32 e;
    u16 u0;
    u32 shift;
    s32 d;
    s32 cd;
    SCRVTX *q0, *q1, *q2;
    u32 count;
    s32 far_z;
    s32 cb;

    ot = ctx->ot;
    shift = ctx->shift;
    far_z = ctx->far_z;
    near_z = ctx->near_z;
    count = idx[-1];
    u0 = g_MREnv_strip_d_49a840[4] + 0x40;
    v0 = g_MREnv_strip_d_49a840[5] + 0x40;
    for (; count--; p++, idx += 12, ctx->left--) {
        q0 = &g_49b570[idx[0]];
        q1 = &g_49b570[idx[1]];
        q2 = &g_49b570[idx[2]];
        if (q2->y * (q1->x - q0->x) + q1->y * (q0->x - q2->x) + q0->y * (q2->x - q1->x) <= 0)
            continue;
        d = (q1->z + q2->z + q0->z) * 0x5555 >> 16;
        ctx->depth = d;
        d = (ctx->depth >> shift) + ctx->bias;
        ctx->depth = d;
        if (d < near_z || d >= far_z)
            continue;
        col = *(u32 *)(idx + 10);
        if (((u8 *)&col)[3])
            p->flags |= 0x40000;
        else
            p->flags &= ~0x40000;
        ((u8 *)&col)[3] = 0x80;
        g_48871c[6] = col;
        *(u32 *)&p->v[0].x = *(u32 *)&q0->x;
        *(u32 *)&p->v[1].x = *(u32 *)&q1->x;
        *(u32 *)&p->v[2].x = *(u32 *)&q2->x;
        flags = p->flags & ~0x100;
        p->flags = flags;
        if (g_49a83c != 2) {
            ca = (p->v[0].x >= 0) + (p->v[1].x >= 0) + (p->v[2].x >= 0);
            if (!ca)
                continue;
            cb = (p->v[0].y >= 0) + (p->v[1].y >= 0) + (p->v[2].y >= 0);
            if (!cb)
                continue;
            cc = (p->v[0].x <= g_49a84c) + (p->v[1].x <= g_49a84c) + (p->v[2].x <= g_49a84c);
            if (!cc)
                continue;
            cd = (p->v[0].y <= g_49a858) + (p->v[1].y <= g_49a858) + (p->v[2].y <= g_49a858);
            if (!cd)
                continue;
            if (ca + cb + cc + cd != 12)
                p->flags = flags | 0x100;
        }
        p->v[0].z = q0->z;
        p->v[1].z = q1->z;
        p->v[2].z = q2->z;
        g_488720[0] = g_MRWorldtrans_ptr_4ab620[0];
        g_488720[1] = g_MRWorldtrans_ptr_4ab620[1];
        g_488720[2] = g_MRWorldtrans_ptr_4ab620[2];
        g_488720[3] = g_MRWorldtrans_ptr_4ab620[3];
        g_488720[4] = g_MRWorldtrans_ptr_4ab620[4];
        ctx->vec = (u32 *)(norms + idx[3] * 8);
        g_48871c[0] = ctx->vec[0];
        g_48871c[1] = ctx->vec[1];
        Func_44b660();
        ctx->vec = (u32 *)(norms + idx[4] * 8);
        ((u32 *)&t)[0] = g_48871c[0x19];
        ((u32 *)&t)[1] = g_48871c[0x1a];
        g_48871c[0] = ctx->vec[0];
        g_48871c[1] = ctx->vec[1];
        Func_44b660();
        p->v[0].uv = ((s16)(-t.v >> 6) + v0) * 0x100 + (s16)(t.u >> 6) + u0;
        ctx->vec = (u32 *)(norms + idx[5] * 8);
        ((u32 *)&t)[0] = g_48871c[0x19];
        ((u32 *)&t)[1] = g_48871c[0x1a];
        g_48871c[0] = ctx->vec[0];
        g_48871c[1] = ctx->vec[1];
        Func_44b660();
        p->v[1].uv = ((s16)(-t.v >> 6) + v0) * 0x100 + (s16)(t.u >> 6) + u0;
        ((u32 *)&t)[0] = g_48871c[0x19];
        ((u32 *)&t)[1] = g_48871c[0x1a];
        p->v[2].uv = ((s16)(-t.v >> 6) + v0) * 0x100 + (s16)(t.u >> 6) + u0;
        g_488720[0] = g_4ab700[0];
        g_488720[1] = g_4ab700[1];
        g_488720[2] = g_4ab700[2];
        g_488720[3] = g_4ab700[3];
        g_488720[4] = g_4ab700[4];
        g_48871c[0] = *(u32 *)(norms + idx[6] * 8);
        g_48871c[1] = *(u32 *)(norms + idx[6] * 8 + 4);
        g_48871c[2] = *(u32 *)(norms + idx[7] * 8);
        g_48871c[3] = *(u32 *)(norms + idx[7] * 8 + 4);
        g_48871c[4] = *(u32 *)(norms + idx[8] * 8);
        g_48871c[5] = *(u32 *)(norms + idx[8] * 8 + 4);
        if (lit) {
            e = (g_488720[0x1b] * (s32)q2->field_00 + g_488720[0x1c]) >> 12;
            if (e >= 0xfff)
                e = 0xfff;
            if (e <= 0)
                e = 0;
            g_48871c[8] = e;
            Func_4490c0();
        } else {
            Func_449ba0();
        }
        Func_44ce30(ot + ctx->depth, p);
        p->v[0].color = g_48871c[0x14];
        p->v[1].color = g_48871c[0x15];
        p->v[2].color = g_48871c[0x16];
    }
    ctx->out = (WIRETRI *)p;
    ctx->idx = idx;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_45f1e0_0[1], pad_45f1e0_1[1], pad_45f1e0_2[1], pad_45f1e0_3[1], pad_45f1e0_4[1],
    pad_45f1e0_5[1];

/* Adds the front-facing quads of a face list to the depth-sorted list as a quad
 * and two triangles, skipping ones fully off screen (unless g_49a83c is 2). */
/* FUNCTION 0x0045f1e0 */
void MRDisplayMeshPolys_HLF4_45f1e0(u32 a, u32 b, u16 *idx, WIREQUAD *p, DRAWCTX *ctx VC_ARG(s32 lit))
{
    s32 cb;
    s32 d;
    s32 cd;
    u32 count;
    s32 far_z;
    TRI3 *t1;
    s32 ca;
    u32 flags;
    QUAD4 *q;
    s32 cc;
    SCRVTX *v0, *v1, *v2, *v3;
    u32 *ot;
    s32 near_z;
    u32 shift;
    s32 area;
    s32 clip;

    ot = ctx->ot;
    shift = ctx->shift;
    far_z = ctx->far_z;
    near_z = ctx->near_z;
    count = idx[-1];
    for (; count--; p++, idx += 6, ctx->left--) {
        v0 = &g_49b570[idx[0]];
        v1 = &g_49b570[idx[1]];
        v2 = &g_49b570[idx[2]];
        v3 = &g_49b570[idx[3]];
        area = v0->y * (v3->x - v1->x) + (v1->y - v3->y) * v0->x - v3->x * v1->y + v1->x * v3->y;
        if (area <= 0
            && v2->y * (v1->x - v3->x) + (v2->x - v1->x) * v3->y + (v3->x - v2->x) * v1->y < 0)
            continue;
        d = (v3->z + v2->z + v1->z + v0->z) >> 2;
        ctx->depth = d;
        d = ctx->bias + (d >> shift);
        ctx->depth = d;
        if (d < near_z || d >= far_z)
            continue;
        q = &p->q;
        t1 = &p->t1;
        *(u32 *)&q->v[0] = *(u32 *)&v0->x;
        *(u32 *)&q->v[1] = *(u32 *)&v1->x;
        *(u32 *)&q->v[2] = *(u32 *)&v3->x;
        *(u32 *)&q->v[3] = *(u32 *)&v2->x;
        flags = q->flags & ~0x100;
        q->flags = flags;
        if (g_49a83c != 2) {
            ca = (q->v[0].x >= 0) + (q->v[1].x >= 0) + (q->v[2].x >= 0) + (q->v[3].x >= 0);
            if (!ca)
                continue;
            cb = (q->v[0].y >= 0) + (q->v[1].y >= 0) + (q->v[2].y >= 0) + (q->v[3].y >= 0);
            if (!cb)
                continue;
            cc = (q->v[0].x <= g_49a84c) + (q->v[1].x <= g_49a84c) + (q->v[2].x <= g_49a84c) + (q->v[3].x <= g_49a84c);
            if (!cc)
                continue;
            cd = (q->v[0].y <= g_49a858) + (q->v[1].y <= g_49a858) + (q->v[2].y <= g_49a858) + (q->v[3].y <= g_49a858);
            if (!cd)
                continue;
            clip = ca + cb + cc + cd;
            if (clip != 16)
                q->flags = flags | 0x100;
        }
        p->t0.z[0] = t1->z[0] = q->z[0] = v0->z;
        p->t0.z[1] = q->z[1] = v1->z;
        t1->z[1] = q->z[2] = v3->z;
        /* The middle store lands on t1's third point and is overwritten below. */
        p->t0.z[2] = t1->v[2].x = q->z[3] = v2->z;
        *(u32 *)&p->t0.v[0] = *(u32 *)&q->v[0];
        *(u32 *)&p->t0.v[1] = *(u32 *)&q->v[1];
        *(u32 *)&p->t0.v[2] = *(u32 *)&q->v[3];
        *(u32 *)&t1->v[0] = *(u32 *)&q->v[0];
        *(u32 *)&t1->v[1] = *(u32 *)&q->v[2];
        *(u32 *)&t1->v[2] = *(u32 *)&q->v[3];
        Func_44ce30(ot + ctx->depth, &p->t0);
        Func_44ce30(ot + ctx->depth, t1);
        Func_44ce30(ot + ctx->depth, q);
    }
    ctx->out = (WIRETRI *)p;
    ctx->idx = idx;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_45f5d0_0[1], pad_45f5d0_1[1], pad_45f5d0_2[1], pad_45f5d0_3[1], pad_45f5d0_4[1],
    pad_45f5d0_5[1], pad_45f5d0_6[1], pad_45f5d0_7[1], pad_45f5d0_8[1], pad_45f5d0_9[1], pad_45f5d0_10[1],
    pad_45f5d0_11[1], pad_45f5d0_12[1], pad_45f5d0_13[1], pad_45f5d0_14[1];

/* Adds the front-facing triangles of a face list as outlined triangles to the
 * depth-sorted list, skipping ones fully off screen (unless g_49a83c is 2). */
/* FUNCTION 0x0045f5d0 */
void MRDisplayMeshPolys_HLF3_45f5d0(u32 a, u32 b, u16 *idx, WIRETRI *p, DRAWCTX *ctx VC_ARG(s32 lit))
{
    u32 *ot;
    u32 count;
    s32 far_z;
    u32 flags;
    SCRVTX *v0;
    u32 shift;
    s32 ca;
    s32 cc;
    SCRVTX *v1;
    s32 near_z;
    s32 cb;

    ot = ctx->ot;
    shift = ctx->shift;
    far_z = ctx->far_z;
    near_z = ctx->near_z;
    count = idx[-1];
    for (; count--; p++, idx += 6, ctx->left--) {
        s32 cd;
        SCRVTX *v2;
        s32 d;
        TRI3 *s;

        v0 = &g_49b570[idx[0]];
        v1 = &g_49b570[idx[1]];
        v2 = &g_49b570[idx[2]];
        if (v1->y * (v0->x - v2->x) + v2->y * (v1->x - v0->x) + v0->y * (v2->x - v1->x) <= 0)
            continue;
        d = (v1->z + v2->z + v0->z) * 0x5555 >> 16;
        ctx->depth = d;
        d = ctx->bias + (d >> shift);
        ctx->depth = d;
        if (d < near_z || d >= far_z)
            continue;
        s = &p->tri;
        *(u32 *)&s->v[0] = *(u32 *)&v0->x;
        *(u32 *)&s->v[1] = *(u32 *)&v1->x;
        *(u32 *)&s->v[2] = *(u32 *)&v2->x;
        flags = s->flags & ~0x100;
        s->flags = flags;
        if (g_49a83c != 2) {
            ca = (s->v[0].x >= 0) + (s->v[1].x >= 0) + (s->v[2].x >= 0);
            if (!ca)
                continue;
            cb = (s->v[0].y >= 0) + (s->v[1].y >= 0) + (s->v[2].y >= 0);
            if (!cb)
                continue;
            cc = (s->v[0].x <= g_49a84c) + (s->v[1].x <= g_49a84c) + (s->v[2].x <= g_49a84c);
            if (!cc)
                continue;
            cd = (s->v[0].y <= g_49a858) + (s->v[1].y <= g_49a858) + (s->v[2].y <= g_49a858);
            if (!cd)
                continue;
            if (ca + cb + cc + cd != 12)
                s->flags = flags | 0x100;
        }
        p->line.z[0] = p->line.z[3] = s->z[0] = v0->z;
        p->line.z[1] = s->z[1] = v1->z;
        p->line.z[2] = s->z[2] = v2->z;
        p->line.xy[0] = *(u32 *)&s->v[0];
        p->line.xy[1] = *(u32 *)&s->v[1];
        p->line.xy[2] = *(u32 *)&s->v[2];
        p->line.xy[3] = *(u32 *)&s->v[0];
        Func_44ce30(ot + ctx->depth, &p->line);
        Func_44ce30(ot + ctx->depth, s);
    }
    ctx->out = p;
    ctx->idx = idx;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_45f8f0_0[1], pad_45f8f0_1[1];

/* Flat-lit form of MRSpecialDisplayMeshPolys_GE4_45d610 (twelve-entry face records, one normal). With
 * mode bit 2 back faces are kept too, lit with the negated normal when bit 4 is also set. */
/* FUNCTION 0x0045f8f0 */
void MRSpecialDisplayMeshPolys_E4_45f8f0(u32 a, u8 *norms, u16 *idx, FTEXQUAD *p, DRAWCTX *ctx, s32 lit, u32 mode)
{
    s32 d;
    s32 area;
    s32 near_z;
    SCRVTX *q0;
    s32 back;
    SCRVTX *q1;
    SCRVTX *q3;
    u16 v0;
    s32 k;
    s32 cd;
    u16 u0;
    u32 col;
    u32 *ot;
    u32 shift;
    u32 flags;
    u32 count;
    UVPAIR t;
    s32 far_z;

    ot = ctx->ot;
    shift = ctx->shift;
    far_z = ctx->far_z;
    near_z = ctx->near_z;
    count = idx[-1];
    u0 = g_MREnv_strip_d_49a840[4] + 0x40;
    v0 = g_MREnv_strip_d_49a840[5] + 0x40;
    for (; count--; p++, idx += 12, ctx->left--) {
        s32 ca;
        s16 *n;
        SCRVTX *q2;
        s32 cc;
        s32 cb;
        s32 clip;

        back = 0;
        q0 = &g_49b570[idx[0]];
        q1 = &g_49b570[idx[1]];
        q2 = &g_49b570[idx[2]];
        q3 = &g_49b570[idx[3]];
        area = q0->y * (q3->x - q1->x) + (q1->y - q3->y) * q0->x - q3->x * q1->y + q1->x * q3->y;
        if (area <= 0) {
            area = q2->y * (q1->x - q3->x) + (q2->x - q1->x) * q3->y + (q3->x - q2->x) * q1->y;
            if (area < 0)
                back = 1;
            if (!(mode & 2) && back)
                continue;
        }
        d = q3->z + q2->z + q1->z + q0->z >> 2;
        ctx->depth = d;
        d = ctx->bias + (d >> shift);
        ctx->depth = d;
        if (d < near_z || d >= far_z)
            continue;
        col = *(u32 *)(idx + 10);
        if (((mode & 0x18) != 0) | ((u8 *)&col)[3])
            p->flags |= 0x40000;
        else
            p->flags &= ~0x40000;
        ((u8 *)&col)[3] = 0x80;
        g_48871c[6] = col;
        *(u32 *)&p->v[0].x = *(u32 *)&q0->x;
        *(u32 *)&p->v[1].x = *(u32 *)&q1->x;
        *(u32 *)&p->v[2].x = *(u32 *)&q3->x;
        *(u32 *)&p->v[3].x = *(u32 *)&q2->x;
        flags = p->flags & ~0x100;
        p->flags = flags;
        if (g_49a83c != 2) {
            ca = (p->v[0].x >= 0) + (p->v[1].x >= 0) + (p->v[2].x >= 0) + (p->v[3].x >= 0);
            if (!ca)
                continue;
            cb = (p->v[0].y >= 0) + (p->v[1].y >= 0) + (p->v[2].y >= 0) + (p->v[3].y >= 0);
            if (!cb)
                continue;
            cc = (p->v[0].x <= g_49a84c) + (p->v[1].x <= g_49a84c) + (p->v[2].x <= g_49a84c) + (p->v[3].x <= g_49a84c);
            if (!cc)
                continue;
            cd = (p->v[0].y <= g_49a858) + (p->v[1].y <= g_49a858) + (p->v[2].y <= g_49a858) + (p->v[3].y <= g_49a858);
            if (!cd)
                continue;
            clip = ca + cb + cc + cd;
            if (clip != 16)
                p->flags = flags | 0x100;
        }
        p->v[0].z = q0->z;
        p->v[1].z = q1->z;
        p->v[2].z = q3->z;
        p->v[3].z = q2->z;
        g_488720[0] = g_MRWorldtrans_ptr_4ab620[0];
        g_488720[1] = g_MRWorldtrans_ptr_4ab620[1];
        g_488720[2] = g_MRWorldtrans_ptr_4ab620[2];
        g_488720[3] = g_MRWorldtrans_ptr_4ab620[3];
        g_488720[4] = g_MRWorldtrans_ptr_4ab620[4];
        ctx->vec = (u32 *)(norms + idx[4] * 8);
        g_48871c[0] = ctx->vec[0];
        g_48871c[1] = ctx->vec[1];
        Func_44b660();
        ctx->vec = (u32 *)(norms + idx[5] * 8);
        ((u32 *)&t)[0] = g_48871c[0x19];
        ((u32 *)&t)[1] = g_48871c[0x1a];
        g_48871c[0] = ctx->vec[0];
        g_48871c[1] = ctx->vec[1];
        Func_44b660();
        p->v[0].uv = ((s16)(-t.v >> 6) + v0) * 0x100 + (s16)(t.u >> 6) + u0;
        ctx->vec = (u32 *)(norms + idx[6] * 8);
        ((u32 *)&t)[0] = g_48871c[0x19];
        ((u32 *)&t)[1] = g_48871c[0x1a];
        g_48871c[0] = ctx->vec[0];
        g_48871c[1] = ctx->vec[1];
        Func_44b660();
        p->v[1].uv = ((s16)(-t.v >> 6) + v0) * 0x100 + (s16)(t.u >> 6) + u0;
        ctx->vec = (u32 *)(norms + idx[7] * 8);
        ((u32 *)&t)[0] = g_48871c[0x19];
        ((u32 *)&t)[1] = g_48871c[0x1a];
        g_48871c[0] = ctx->vec[0];
        g_48871c[1] = ctx->vec[1];
        Func_44b660();
        p->v[3].uv = ((s16)(-t.v >> 6) + v0) * 0x100 + (s16)(t.u >> 6) + u0;
        ((u32 *)&t)[0] = g_48871c[0x19];
        ((u32 *)&t)[1] = g_48871c[0x1a];
        p->v[2].uv = ((s16)(-t.v >> 6) + v0) * 0x100 + (s16)(t.u >> 6) + u0;
        g_488720[0] = g_4ab700[0];
        g_488720[1] = g_4ab700[1];
        g_488720[2] = g_4ab700[2];
        g_488720[3] = g_4ab700[3];
        g_488720[4] = g_4ab700[4];
        if (!(mode & 0x20)) {
            if ((mode & 2) && (mode & 4) && back) {
                NVEC neg;

                n = (s16 *)(norms + idx[8] * 8);
                neg.x = -n[0];
                neg.y = -n[1];
                neg.z = -n[2];
                g_48871c[0] = ((u32 *)&neg)[0];
                g_48871c[1] = ((u32 *)&neg)[1];
            } else {
                g_48871c[0] = *(u32 *)(norms + idx[8] * 8);
                g_48871c[1] = *(u32 *)(norms + idx[8] * 8 + 4);
            }
            if (lit) {
                k = (g_488720[0x1b] * (s32)q3->field_00 + g_488720[0x1c]) >> 12;
                if (k >= 0xfff)
                    k = 0xfff;
                if (k <= 0)
                    k = 0;
                g_48871c[8] = k;
                Func_448dd0();
            } else {
                Func_449960();
            }
            p->color = g_48871c[0x16];
        } else {
            p->color = col;
        }
        Func_44ce30(ot + ctx->depth, p);
    }
    ctx->out = (WIRETRI *)p;
    ctx->idx = idx;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_460030_0[1];

/* MRSpecialDisplayMeshPolys_E4_45f8f0 without the mode bits: a quad is skipped only when both of its
 * triangles face away. */
/* FUNCTION 0x00460030 */
void MRDisplayMeshPolys_E4_460030(u32 a, u8 *norms, u16 *idx, FTEXQUAD *p, DRAWCTX *ctx, s32 lit)
{
    u32 count;
    s32 d;
    s32 cb;
    s32 far_z;
    u16 u0;
    u32 shift;
    u32 *ot;
    u16 v0;
    s32 near_z;
    u32 flags;
    FTEXQUAD *q;
    UVPAIR t;
    s32 ca;
    s32 k;
    s32 cc;
    SCRVTX *q0;
    SCRVTX *q1;
    u32 col;
    SCRVTX *q2;
    SCRVTX *q3;
    s32 cd;

    ot = ctx->ot;
    shift = ctx->shift;
    far_z = ctx->far_z;
    near_z = ctx->near_z;
    count = idx[-1];
    u0 = g_MREnv_strip_d_49a840[4] + 0x40;
    v0 = g_MREnv_strip_d_49a840[5] + 0x40;
    q = p;
    for (; count--; q++, idx += 12, ctx->left--) {
        q0 = &g_49b570[idx[0]];
        q1 = &g_49b570[idx[1]];
        q2 = &g_49b570[idx[2]];
        q3 = &g_49b570[idx[3]];
        if (q0->y * (q3->x - q1->x) + (q1->y - q3->y) * q0->x - q3->x * q1->y + q1->x * q3->y <= 0
            && q2->y * (q1->x - q3->x) + (q3->x - q2->x) * q1->y + (q2->x - q1->x) * q3->y < 0)
            continue;
        d = q3->z + q2->z + q1->z + q0->z >> 2;
        ctx->depth = d;
        d = ctx->bias + (d >> shift);
        ctx->depth = d;
        if (d < near_z || d >= far_z)
            continue;
        col = *(u32 *)(idx + 10);
        if (((u8 *)&col)[3])
            q->flags |= 0x40000;
        else
            q->flags &= ~0x40000;
        ((u8 *)&col)[3] = 0x80;
        g_48871c[6] = col;
        *(u32 *)&q->v[0].x = *(u32 *)&q0->x;
        *(u32 *)&q->v[1].x = *(u32 *)&q1->x;
        *(u32 *)&q->v[2].x = *(u32 *)&q3->x;
        *(u32 *)&q->v[3].x = *(u32 *)&q2->x;
        flags = q->flags & ~0x100;
        q->flags = flags;
        if (g_49a83c != 2) {
            ca = (q->v[0].x >= 0) + (q->v[1].x >= 0) + (q->v[2].x >= 0) + (q->v[3].x >= 0);
            if (!ca)
                continue;
            cb = (q->v[0].y >= 0) + (q->v[1].y >= 0) + (q->v[2].y >= 0) + (q->v[3].y >= 0);
            if (!cb)
                continue;
            cc = (q->v[0].x <= g_49a84c) + (q->v[1].x <= g_49a84c) + (q->v[2].x <= g_49a84c) + (q->v[3].x <= g_49a84c);
            if (!cc)
                continue;
            cd = (q->v[0].y <= g_49a858) + (q->v[1].y <= g_49a858) + (q->v[2].y <= g_49a858) + (q->v[3].y <= g_49a858);
            if (!cd)
                continue;
            if (ca + cb + cc + cd != 16)
                q->flags = flags | 0x100;
        }
        q->v[0].z = q0->z;
        q->v[1].z = q1->z;
        q->v[2].z = q3->z;
        q->v[3].z = q2->z;
        g_488720[0] = g_MRWorldtrans_ptr_4ab620[0];
        g_488720[1] = g_MRWorldtrans_ptr_4ab620[1];
        g_488720[2] = g_MRWorldtrans_ptr_4ab620[2];
        g_488720[3] = g_MRWorldtrans_ptr_4ab620[3];
        g_488720[4] = g_MRWorldtrans_ptr_4ab620[4];
        ctx->vec = (u32 *)(norms + idx[4] * 8);
        g_48871c[0] = ctx->vec[0];
        g_48871c[1] = ctx->vec[1];
        Func_44b660();
        ctx->vec = (u32 *)(norms + idx[5] * 8);
        ((u32 *)&t)[0] = g_48871c[0x19];
        ((u32 *)&t)[1] = g_48871c[0x1a];
        g_48871c[0] = ctx->vec[0];
        g_48871c[1] = ctx->vec[1];
        Func_44b660();
        q->v[0].uv = ((s16)(-t.v >> 6) + v0) * 0x100 + (s16)(t.u >> 6) + u0;
        ctx->vec = (u32 *)(norms + idx[6] * 8);
        ((u32 *)&t)[0] = g_48871c[0x19];
        ((u32 *)&t)[1] = g_48871c[0x1a];
        g_48871c[0] = ctx->vec[0];
        g_48871c[1] = ctx->vec[1];
        Func_44b660();
        q->v[1].uv = ((s16)(-t.v >> 6) + v0) * 0x100 + (s16)(t.u >> 6) + u0;
        ctx->vec = (u32 *)(norms + idx[7] * 8);
        ((u32 *)&t)[0] = g_48871c[0x19];
        ((u32 *)&t)[1] = g_48871c[0x1a];
        g_48871c[0] = ctx->vec[0];
        g_48871c[1] = ctx->vec[1];
        Func_44b660();
        q->v[3].uv = ((s16)(-t.v >> 6) + v0) * 0x100 + (s16)(t.u >> 6) + u0;
        ((u32 *)&t)[0] = g_48871c[0x19];
        ((u32 *)&t)[1] = g_48871c[0x1a];
        q->v[2].uv = ((s16)(-t.v >> 6) + v0) * 0x100 + (s16)(t.u >> 6) + u0;
        g_488720[0] = g_4ab700[0];
        g_488720[1] = g_4ab700[1];
        g_488720[2] = g_4ab700[2];
        g_488720[3] = g_4ab700[3];
        g_488720[4] = g_4ab700[4];
        g_48871c[0] = *(u32 *)(norms + idx[8] * 8);
        g_48871c[1] = *(u32 *)(norms + idx[8] * 8 + 4);
        if (lit) {
            k = (g_488720[0x1b] * (s32)q3->field_00 + g_488720[0x1c]) >> 12;
            k = MIN(k, 0xfff);
            k = MAX(k, 0);
            g_48871c[8] = k;
            Func_448dd0();
        } else {
            Func_449960();
        }
        Func_44ce30(ot + ctx->depth, q);
        q->color = g_48871c[0x16];
    }
    ctx->out = (WIRETRI *)q;
    ctx->idx = idx;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_4606a0_0[1], pad_4606a0_1[1], pad_4606a0_2[1], pad_4606a0_3[1], pad_4606a0_4[1],
    pad_4606a0_5[1], pad_4606a0_6[1], pad_4606a0_7[1], pad_4606a0_8[1], pad_4606a0_9[1], pad_4606a0_10[1],
    pad_4606a0_11[1], pad_4606a0_12[1], pad_4606a0_13[1], pad_4606a0_14[1];

/* Normal vector as stored in the face normal list. */

/* Like MRDisplayMeshPolys_E3_460ce0 with the draw-mode bits of MRSpecialDisplayMeshPolys_GT3_461e60. */
/* FUNCTION 0x004606a0 */
void MRSpecialDisplayMeshPolys_E3_4606a0(u32 a, u8 *norms, u16 *idx, TEXTRI *p, DRAWCTX *ctx, s32 lit, u32 mode)
{
    s32 k;
    u32 count;
    u32 shift;
    s32 clip;
    s32 ca;
    s32 far_z;
    UVPAIR my;
    s32 cc;
    u16 ub;
    NVEC neg;
    s32 cb;
    u32 *ot;
    s32 cd;
    SCRVTX *v0, *v1, *v2;
    s32 d;
    NVEC *n;
    s32 area;
    u32 col;
    u16 vb;
    u32 flags;
    s32 near_z;

    ot = ctx->ot;
    shift = ctx->shift;
    far_z = ctx->far_z;
    near_z = ctx->near_z;
    count = idx[-1];
    ub = g_MREnv_strip_d_49a840[4] + 0x40;
    vb = g_MREnv_strip_d_49a840[5] + 0x40;
    for (; count--; p++, idx += 10, ctx->left--) {
        v0 = &g_49b570[idx[0]];
        v1 = &g_49b570[idx[1]];
        v2 = &g_49b570[idx[2]];
        area = v2->y * (v1->x - v0->x) + v1->y * (v0->x - v2->x) + v0->y * (v2->x - v1->x);
        if (!(mode & 2) && area <= 0)
            continue;
        d = (v1->z + v2->z + v0->z) * 0x5555 >> 16;
        ctx->depth = d;
        d = (ctx->depth >> shift) + ctx->bias;
        ctx->depth = d;
        if (d < near_z || far_z <= d)
            continue;
        col = *(u32 *)(idx + 8);
        if ((mode & 0x18) != 0 | ((u8 *)&col)[3])
            p->flags |= 0x40000;
        else
            p->flags &= ~0x40000;
        ((u8 *)&col)[3] = 0x80;
        g_48871c[6] = col;
        *(u32 *)&p->v[0] = *(u32 *)&v0->x;
        *(u32 *)&p->v[1] = *(u32 *)&v1->x;
        *(u32 *)&p->v[2] = *(u32 *)&v2->x;
        flags = p->flags & ~0x100;
        p->flags = flags;
        if (g_49a83c != 2) {
            ca = (p->v[0].x >= 0) + (p->v[1].x >= 0) + (p->v[2].x >= 0);
            if (!ca)
                continue;
            cb = (p->v[0].y >= 0) + (p->v[1].y >= 0) + (p->v[2].y >= 0);
            if (!cb)
                continue;
            cc = (p->v[0].x <= g_49a84c) + (p->v[1].x <= g_49a84c) + (p->v[2].x <= g_49a84c);
            if (!cc)
                continue;
            cd = (p->v[0].y <= g_49a858) + (p->v[1].y <= g_49a858) + (p->v[2].y <= g_49a858);
            if (!cd)
                continue;
            clip = ca + cb + cc + cd;
            if (clip != 12)
                p->flags = flags | 0x100;
        }
        p->v[0].z = v0->z;
        p->v[1].z = v1->z;
        p->v[2].z = v2->z;
        g_488720[0] = g_MRWorldtrans_ptr_4ab620[0];
        g_488720[1] = g_MRWorldtrans_ptr_4ab620[1];
        g_488720[2] = g_MRWorldtrans_ptr_4ab620[2];
        g_488720[3] = g_MRWorldtrans_ptr_4ab620[3];
        g_488720[4] = g_MRWorldtrans_ptr_4ab620[4];
        ctx->vec = (u32 *)(norms + idx[3] * 8);
        g_48871c[0] = ctx->vec[0];
        g_48871c[1] = ctx->vec[1];
        Func_44b660();
        ctx->vec = (u32 *)(norms + idx[4] * 8);
        ((u32 *)&my)[0] = g_48871c[0x19];
        ((u32 *)&my)[1] = g_48871c[0x1a];
        g_48871c[0] = ctx->vec[0];
        g_48871c[1] = ctx->vec[1];
        Func_44b660();
        p->v[0].uv = ((s16)(-my.v >> 6) + vb) * 0x100 + (s16)(my.u >> 6) + ub;
        ctx->vec = (u32 *)(norms + idx[5] * 8);
        ((u32 *)&my)[0] = g_48871c[0x19];
        ((u32 *)&my)[1] = g_48871c[0x1a];
        g_48871c[0] = ctx->vec[0];
        g_48871c[1] = ctx->vec[1];
        Func_44b660();
        p->v[1].uv = ((s16)(-my.v >> 6) + vb) * 0x100 + (s16)(my.u >> 6) + ub;
        ((u32 *)&my)[0] = g_48871c[0x19];
        ((u32 *)&my)[1] = g_48871c[0x1a];
        p->v[2].uv = ((s16)(-my.v >> 6) + vb) * 0x100 + (s16)(my.u >> 6) + ub;
        g_488720[0] = g_4ab700[0];
        g_488720[1] = g_4ab700[1];
        g_488720[2] = g_4ab700[2];
        g_488720[3] = g_4ab700[3];
        g_488720[4] = g_4ab700[4];
        if (!(mode & 0x20)) {
            if ((mode & 2) && (mode & 4) && area <= 0) {
                n = (NVEC *)(norms + idx[6] * 8);
                neg.x = -n->x;
                neg.y = -n->y;
                neg.z = -n->z;
                g_48871c[0] = *(u32 *)&neg.x;
                g_48871c[1] = *(u32 *)&neg.z;
            } else {
                g_48871c[0] = *(u32 *)(norms + idx[6] * 8);
                g_48871c[1] = *(u32 *)(norms + idx[6] * 8 + 4);
            }
            if (lit) {
                k = (g_488720[0x1b] * (s32)v2->field_00 + g_488720[0x1c]) >> 12;
                if (k >= 0xfff)
                    k = 0xfff;
                if (k <= 0)
                    k = 0;
                g_48871c[8] = k;
                Func_448dd0();
            } else {
                Func_449960();
            }
            p->color = g_48871c[0x16];
        } else {
            p->color = col;
        }
        Func_44ce30(ot + ctx->depth, p);
    }
    ctx->out = (WIRETRI *)p;
    ctx->idx = idx;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_460ce0_0[1], pad_460ce0_1[1], pad_460ce0_2[1], pad_460ce0_3[1], pad_460ce0_4[1],
    pad_460ce0_5[1], pad_460ce0_6[1], pad_460ce0_7[1], pad_460ce0_8[1];

/* Adds the front-facing environment-mapped triangles of a face list (ten-entry
 * face records) to the depth-sorted list: texture coords come from the point
 * normals turned by the g_MRWorldtrans_ptr_4ab620 matrix. */
/* FUNCTION 0x00460ce0 */
void MRDisplayMeshPolys_E3_460ce0(u32 a, u8 *norms, u16 *idx, TEXTRI *p, DRAWCTX *ctx, s32 lit)
{
    u32 *ot;
    s32 cc;
    TEXTRI *q;
    s32 cb;
    u32 col;
    SCRVTX *v0;
    SCRVTX *v2;
    u32 count;
    s32 cd;
    u32 flags;
    u16 ub;
    s32 far_z;
    UVPAIR my;
    s32 ca;
    u16 vb;
    s32 near_z;
    s32 d;
    s32 k;
    u16 *rec;
    SCRVTX *v1;
    u32 shift;

    ot = ctx->ot;
    shift = ctx->shift;
    far_z = ctx->far_z;
    near_z = ctx->near_z;
    count = idx[-1];
    ub = g_MREnv_strip_d_49a840[4] + 0x40;
    vb = g_MREnv_strip_d_49a840[5] + 0x40;
    q = p;
    rec = idx;
    for (; count; q++, rec += 10, ctx->left--, count--) {
        v0 = &g_49b570[rec[0]];
        v1 = &g_49b570[rec[1]];
        v2 = &g_49b570[rec[2]];
        if (v2->y * (v1->x - v0->x) + v1->y * (v0->x - v2->x) + v0->y * (v2->x - v1->x) <= 0)
            continue;
        d = (v1->z + v2->z + v0->z) * 0x5555 >> 16;
        ctx->depth = d;
        d = (ctx->depth >> shift) + ctx->bias;
        ctx->depth = d;
        if (d < near_z || far_z <= d)
            continue;
        col = *(u32 *)(rec + 8);
        if (((u8 *)&col)[3])
            q->flags |= 0x40000;
        else
            q->flags &= ~0x40000;
        ((u8 *)&col)[3] = 0x80;
        g_48871c[6] = col;
        *(u32 *)&q->v[0] = *(u32 *)&v0->x;
        *(u32 *)&q->v[1] = *(u32 *)&v1->x;
        *(u32 *)&q->v[2] = *(u32 *)&v2->x;
        flags = q->flags & ~0x100;
        q->flags = flags;
        if (g_49a83c != 2) {
            ca = (q->v[0].x >= 0) + (q->v[1].x >= 0) + (q->v[2].x >= 0);
            if (!ca)
                continue;
            cb = (q->v[0].y >= 0) + (q->v[1].y >= 0) + (q->v[2].y >= 0);
            if (!cb)
                continue;
            cc = (q->v[0].x <= g_49a84c) + (q->v[1].x <= g_49a84c) + (q->v[2].x <= g_49a84c);
            if (!cc)
                continue;
            cd = (q->v[0].y <= g_49a858) + (q->v[1].y <= g_49a858) + (q->v[2].y <= g_49a858);
            if (!cd)
                continue;
            if (ca + cb + cc + cd != 12)
                q->flags = flags | 0x100;
        }
        q->v[0].z = v0->z;
        q->v[1].z = v1->z;
        q->v[2].z = v2->z;
        g_488720[0] = g_MRWorldtrans_ptr_4ab620[0];
        g_488720[1] = g_MRWorldtrans_ptr_4ab620[1];
        g_488720[2] = g_MRWorldtrans_ptr_4ab620[2];
        g_488720[3] = g_MRWorldtrans_ptr_4ab620[3];
        g_488720[4] = g_MRWorldtrans_ptr_4ab620[4];
        ctx->vec = (u32 *)(norms + rec[3] * 8);
        g_48871c[0] = ctx->vec[0];
        g_48871c[1] = ctx->vec[1];
        Func_44b660();
        ctx->vec = (u32 *)(norms + rec[4] * 8);
        ((u32 *)&my)[0] = g_48871c[0x19];
        ((u32 *)&my)[1] = g_48871c[0x1a];
        g_48871c[0] = ctx->vec[0];
        g_48871c[1] = ctx->vec[1];
        Func_44b660();
        q->v[0].uv = ((s16)(-my.v >> 6) + vb) * 0x100 + (s16)(my.u >> 6) + ub;
        ctx->vec = (u32 *)(norms + rec[5] * 8);
        ((u32 *)&my)[0] = g_48871c[0x19];
        ((u32 *)&my)[1] = g_48871c[0x1a];
        g_48871c[0] = ctx->vec[0];
        g_48871c[1] = ctx->vec[1];
        Func_44b660();
        q->v[1].uv = ((s16)(-my.v >> 6) + vb) * 0x100 + (s16)(my.u >> 6) + ub;
        ((u32 *)&my)[0] = g_48871c[0x19];
        ((u32 *)&my)[1] = g_48871c[0x1a];
        q->v[2].uv = ((s16)(-my.v >> 6) + vb) * 0x100 + (s16)(my.u >> 6) + ub;
        g_488720[0] = g_4ab700[0];
        g_488720[1] = g_4ab700[1];
        g_488720[2] = g_4ab700[2];
        g_488720[3] = g_4ab700[3];
        g_488720[4] = g_4ab700[4];
        g_48871c[0] = *(u32 *)(norms + rec[6] * 8);
        g_48871c[1] = *(u32 *)(norms + rec[6] * 8 + 4);
        if (lit) {
            k = (g_488720[0x1b] * (s32)v2->field_00 + g_488720[0x1c]) >> 12;
            if (k >= 0xfff)
                k = 0xfff;
            if (k <= 0)
                k = 0;
            g_48871c[8] = k;
            Func_448dd0();
        } else {
            Func_449960();
        }
        Func_44ce30(ot + ctx->depth, q);
        q->color = g_48871c[0x16];
    }
    ctx->out = (WIRETRI *)q;
    ctx->idx = rec;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_461270_0[1], pad_461270_1[1], pad_461270_2[1], pad_461270_3[1], pad_461270_4[1],
    pad_461270_5[1], pad_461270_6[1], pad_461270_7[1], pad_461270_8[1], pad_461270_9[1], pad_461270_10[1],
    pad_461270_11[1];

/* Like MRDisplayMeshPolys_GT4_461980 with the draw-mode bits of MRSpecialDisplayMeshPolys_GT3_461e60. */
/* FUNCTION 0x00461270 */
void MRSpecialDisplayMeshPolys_GT4_461270(u32 a, u8 *norms, u16 *idx, TEXQUAD *p, DRAWCTX *ctx, s32 lit, u32 mode)
{
    s32 d;
    u32 flags;
    NVEC *n;
    u16 *rec;
    s32 ca;
    s32 cc;
    s32 cb;
    u32 shift;
    s32 k;
    u32 *ot;
    s32 near_z;
    SCRVTX *v0;
    SCRVTX *v1;
    SCRVTX *v3;
    SCRVTX *v2;
    s32 far_z;
    u32 count;
    s32 cd;
    s32 back;
    u32 col;
    NVEC neg[4];

    ot = ctx->ot;
    shift = ctx->shift;
    far_z = ctx->far_z;
    near_z = ctx->near_z;
    rec = idx;
    count = rec[-1];
    for (; count; p++, rec += 18, count--, ctx->left--) {
        back = 0;
        v0 = &g_49b570[rec[0]];
        v1 = &g_49b570[rec[1]];
        v2 = &g_49b570[rec[2]];
        v3 = &g_49b570[rec[3]];
        if (v0->y * (v3->x - v1->x) + (v1->y - v3->y) * v0->x - v3->x * v1->y + v1->x * v3->y <= 0) {
            if (v2->y * (v1->x - v3->x) + (v2->x - v1->x) * v3->y + (v3->x - v2->x) * v1->y < 0)
                back = 1;
            if (!(mode & 2) && back)
                continue;
        }
        d = (v3->z + v2->z + v1->z + v0->z) >> 2;
        ctx->depth = d;
        d = ctx->bias + (d >> shift);
        ctx->depth = d;
        if (d < near_z || far_z <= d)
            continue;
        col = *(u32 *)(rec + 16);
        if ((mode & 0x18) != 0 | ((u8 *)&col)[3])
            p->flags |= 0x40000;
        else
            p->flags &= ~0x40000;
        ((u8 *)&col)[3] = 0x80;
        g_48871c[6] = col;
        *(u32 *)&p->v[0].x = *(u32 *)&v0->x;
        *(u32 *)&p->v[1].x = *(u32 *)&v1->x;
        *(u32 *)&p->v[2].x = *(u32 *)&v3->x;
        *(u32 *)&p->v[3].x = *(u32 *)&v2->x;
        flags = p->flags & ~0x100;
        p->flags = flags;
        if (g_49a83c != 2) {
            ca = (p->v[0].x >= 0) + (p->v[1].x >= 0) + (p->v[2].x >= 0) + (p->v[3].x >= 0);
            if (!ca)
                continue;
            cb = (p->v[0].y >= 0) + (p->v[1].y >= 0) + (p->v[2].y >= 0) + (p->v[3].y >= 0);
            if (!cb)
                continue;
            cc = (p->v[0].x <= g_49a84c) + (p->v[1].x <= g_49a84c) + (p->v[2].x <= g_49a84c) + (p->v[3].x <= g_49a84c);
            if (!cc)
                continue;
            cd = (p->v[0].y <= g_49a858) + (p->v[1].y <= g_49a858) + (p->v[2].y <= g_49a858) + (p->v[3].y <= g_49a858);
            if (!cd)
                continue;
            if (ca + cb + cc + cd != 16)
                p->flags = flags | 0x100;
        }
        p->v[0].z = v0->z;
        p->v[1].z = v1->z;
        p->v[2].z = v3->z;
        p->v[3].z = v2->z;
        if (!(mode & 0x20)) {
            if ((mode & 2) && (mode & 4) && back) {
                n = (NVEC *)(norms + rec[4] * 8);
                neg[0].x = -n->x;
                neg[0].y = -n->y;
                neg[0].z = -n->z;
                n = (NVEC *)(norms + rec[5] * 8);
                neg[1].x = -n->x;
                neg[1].y = -n->y;
                neg[1].z = -n->z;
                n = (NVEC *)(norms + rec[6] * 8);
                neg[2].x = -n->x;
                neg[2].y = -n->y;
                neg[2].z = -n->z;
                n = (NVEC *)(norms + rec[7] * 8);
                neg[3].x = -n->x;
                neg[3].y = -n->y;
                neg[3].z = -n->z;
                g_48871c[0] = *(u32 *)&neg[0].x;
                g_48871c[1] = *(u32 *)&neg[0].z;
                g_48871c[2] = *(u32 *)&neg[1].x;
                g_48871c[3] = *(u32 *)&neg[1].z;
                g_48871c[4] = *(u32 *)&neg[3].x;
                g_48871c[5] = *(u32 *)&neg[3].z;
            } else {
                g_48871c[0] = *(u32 *)(norms + rec[4] * 8);
                g_48871c[1] = *(u32 *)(norms + rec[4] * 8 + 4);
                g_48871c[2] = *(u32 *)(norms + rec[5] * 8);
                g_48871c[3] = *(u32 *)(norms + rec[5] * 8 + 4);
                g_48871c[4] = *(u32 *)(norms + rec[7] * 8);
                g_48871c[5] = *(u32 *)(norms + rec[7] * 8 + 4);
            }
            if (lit) {
                k = (g_488720[0x1b] * (s32)v3->field_00 + g_488720[0x1c]) >> 12;
                if (k >= 0xfff)
                    k = 0xfff;
                if (k <= 0)
                    k = 0;
                g_48871c[8] = k;
                Func_4490c0();
                Func_44ce30(ot + ctx->depth, p);
                p->v[0].color = g_48871c[0x14];
                p->v[1].color = g_48871c[0x15];
                p->v[2].color = g_48871c[0x16];
                if ((mode & 2) && (mode & 4) && back) {
                    g_48871c[0] = *(u32 *)&neg[2].x;
                    g_48871c[1] = *(u32 *)&neg[2].z;
                    Func_448dd0();
                } else {
                    g_48871c[0] = *(u32 *)(norms + rec[6] * 8);
                    g_48871c[1] = *(u32 *)(norms + rec[6] * 8 + 4);
                    Func_448dd0();
                }
            } else {
                Func_449ba0();
                Func_44ce30(ot + ctx->depth, p);
                p->v[0].color = g_48871c[0x14];
                p->v[1].color = g_48871c[0x15];
                p->v[2].color = g_48871c[0x16];
                if ((mode & 2) && (mode & 4) && back) {
                    g_48871c[0] = *(u32 *)&neg[2].x;
                    g_48871c[1] = *(u32 *)&neg[2].z;
                } else {
                    g_48871c[0] = *(u32 *)(norms + rec[6] * 8);
                    g_48871c[1] = *(u32 *)(norms + rec[6] * 8 + 4);
                }
                Func_449960();
            }
            p->v[3].color = g_48871c[0x16];
        } else {
            p->v[0].color = col;
            p->v[1].color = col;
            p->v[2].color = col;
            p->v[3].color = col;
        }
    }
    ctx->out = (WIRETRI *)p;
    ctx->idx = rec;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_461980_0[1], pad_461980_1[1], pad_461980_2[1], pad_461980_3[1], pad_461980_4[1],
    pad_461980_5[1], pad_461980_6[1], pad_461980_7[1], pad_461980_8[1], pad_461980_9[1], pad_461980_10[1],
    pad_461980_11[1];

/* Adds the front-facing Gouraud-lit quads of a face list (eighteen-entry face
 * records) to the depth-sorted list. */
/* FUNCTION 0x00461980 */
void MRDisplayMeshPolys_GT4_461980(u32 a, u8 *norms, u16 *idx, TEXQUAD *p, DRAWCTX *ctx, s32 lit)
{
    s32 far_z;
    s32 k;
    s32 cd;
    u32 flags;
    s32 near_z;
    s32 cc;
    u32 count;
    SCRVTX *v0, *v1, *v2, *v3;
    u32 *ot;
    s32 ca;
    u32 shift;
    s32 d;
    s32 cb;
    u32 col;

    ot = ctx->ot;
    shift = ctx->shift;
    far_z = ctx->far_z;
    near_z = ctx->near_z;
    count = idx[-1];
    for (; count; p++, idx += 18, count--, ctx->left--) {
        v0 = &g_49b570[idx[0]];
        v1 = &g_49b570[idx[1]];
        v2 = &g_49b570[idx[2]];
        v3 = &g_49b570[idx[3]];
        if (v0->y * (v3->x - v1->x) + (v1->y - v3->y) * v0->x - v3->x * v1->y + v1->x * v3->y <= 0
            && v2->y * (v1->x - v3->x) + (v2->x - v1->x) * v3->y + (v3->x - v2->x) * v1->y < 0)
            continue;
        d = (v3->z + v2->z + v1->z + v0->z) >> 2;
        ctx->depth = d;
        d = ctx->bias + (d >> shift);
        ctx->depth = d;
        if (d < near_z || d >= far_z)
            continue;
        col = *(u32 *)(idx + 16);
        if (((u8 *)&col)[3])
            p->flags |= 0x40000;
        else
            p->flags &= ~0x40000;
        ((u8 *)&col)[3] = 0x80;
        g_48871c[6] = col;
        *(u32 *)&p->v[0].x = *(u32 *)&v0->x;
        *(u32 *)&p->v[1].x = *(u32 *)&v1->x;
        *(u32 *)&p->v[2].x = *(u32 *)&v3->x;
        *(u32 *)&p->v[3].x = *(u32 *)&v2->x;
        flags = p->flags & ~0x100;
        p->flags = flags;
        if (g_49a83c != 2) {
            ca = (p->v[0].x >= 0) + (p->v[1].x >= 0) + (p->v[2].x >= 0) + (p->v[3].x >= 0);
            if (!ca)
                continue;
            cb = (p->v[0].y >= 0) + (p->v[1].y >= 0) + (p->v[2].y >= 0) + (p->v[3].y >= 0);
            if (!cb)
                continue;
            cc = (p->v[0].x <= g_49a84c) + (p->v[1].x <= g_49a84c) + (p->v[2].x <= g_49a84c) + (p->v[3].x <= g_49a84c);
            if (!cc)
                continue;
            cd = (p->v[0].y <= g_49a858) + (p->v[1].y <= g_49a858) + (p->v[2].y <= g_49a858) + (p->v[3].y <= g_49a858);
            if (!cd)
                continue;
            if (ca + cb + cc + cd != 16)
                p->flags = flags | 0x100;
        }
        p->v[0].z = v0->z;
        p->v[1].z = v1->z;
        p->v[2].z = v3->z;
        p->v[3].z = v2->z;
        g_48871c[0] = *(u32 *)(norms + idx[5] * 8);
        g_48871c[1] = *(u32 *)(norms + idx[5] * 8 + 4);
        g_48871c[2] = *(u32 *)(norms + idx[4] * 8);
        g_48871c[3] = *(u32 *)(norms + idx[4] * 8 + 4);
        g_48871c[4] = *(u32 *)(norms + idx[7] * 8);
        g_48871c[5] = *(u32 *)(norms + idx[7] * 8 + 4);
        if (lit) {
            k = (g_488720[0x1b] * (s32)v3->field_00 + g_488720[0x1c]) >> 12;
            if (k >= 0xfff)
                k = 0xfff;
            if (k <= 0)
                k = 0;
            g_48871c[8] = k;
            Func_4490c0();
            p->v[1].color = g_48871c[0x14];
            p->v[0].color = g_48871c[0x15];
            p->v[2].color = g_48871c[0x16];
            g_48871c[0] = *(u32 *)(norms + idx[6] * 8);
            g_48871c[1] = *(u32 *)(norms + idx[6] * 8 + 4);
            Func_448dd0();
        } else {
            Func_449ba0();
            p->v[1].color = g_48871c[0x14];
            p->v[0].color = g_48871c[0x15];
            p->v[2].color = g_48871c[0x16];
            g_48871c[0] = *(u32 *)(norms + idx[6] * 8);
            g_48871c[1] = *(u32 *)(norms + idx[6] * 8 + 4);
            Func_449960();
        }
        p->v[3].color = g_48871c[0x16];
        Func_44ce30(ot + ctx->depth, p);
    }
    ctx->out = (WIRETRI *)p;
    ctx->idx = idx;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_461e60_0[1], pad_461e60_1[1], pad_461e60_2[1], pad_461e60_3[1], pad_461e60_4[1],
    pad_461e60_5[1], pad_461e60_6[1], pad_461e60_7[1], pad_461e60_8[1], pad_461e60_9[1];

/* Like MRDisplayMeshPolys_GT3_462380 with draw-mode bits: 2 = two-sided (back faces use negated
 * normals when 4 is also set), 0x18 = force the 0x40000 flag, 0x20 = flat color
 * without lighting. */
/* FUNCTION 0x00461e60 */
void MRSpecialDisplayMeshPolys_GT3_461e60(u32 a, u8 *norms, u16 *idx, TEXTRIG *p, DRAWCTX *ctx, s32 lit, u32 mode)
{
    NVEC neg[3];
    u32 count;
    s32 cb;
    u16 *rec;
    NVEC *n;
    s32 ca;
    u32 col;
    s32 near_z;
    s32 far_z;
    s32 area;
    u32 *ot;
    s32 d;
    u32 shift;
    SCRVTX *v0;
    SCRVTX *v1;
    SCRVTX *v2;
    u32 flags;
    s32 cc;
    s32 k;
    s32 cd;

    ot = ctx->ot;
    shift = ctx->shift;
    far_z = ctx->far_z;
    near_z = ctx->near_z;
    rec = idx;
    count = rec[-1];
    for (; count; p++, rec += 14, count--, ctx->left--) {
        v0 = &g_49b570[rec[0]];
        v1 = &g_49b570[rec[1]];
        v2 = &g_49b570[rec[2]];
        area = v2->y * (v1->x - v0->x) + v1->y * (v0->x - v2->x) + v0->y * (v2->x - v1->x);
        if (!(mode & 2) && area <= 0)
            continue;
        d = (v1->z + v2->z + v0->z) * 0x5555 >> 16;
        ctx->depth = d;
        d = ctx->bias + (d >> shift);
        ctx->depth = d;
        if (d < near_z || d >= far_z)
            continue;
        col = *(u32 *)(rec + 12);
        if ((mode & 0x18) != 0 | ((u8 *)&col)[3])
            p->flags |= 0x40000;
        else
            p->flags &= ~0x40000;
        ((u8 *)&col)[3] = 0x80;
        g_48871c[6] = col;
        *(u32 *)&p->v[0].x = *(u32 *)&v0->x;
        *(u32 *)&p->v[1].x = *(u32 *)&v1->x;
        *(u32 *)&p->v[2].x = *(u32 *)&v2->x;
        flags = p->flags & ~0x100;
        p->flags = flags;
        if (g_49a83c != 2) {
            ca = (p->v[0].x >= 0) + (p->v[1].x >= 0) + (p->v[2].x >= 0);
            if (!ca)
                continue;
            cb = (p->v[0].y >= 0) + (p->v[1].y >= 0) + (p->v[2].y >= 0);
            if (!cb)
                continue;
            cc = (p->v[0].x <= g_49a84c) + (p->v[1].x <= g_49a84c) + (p->v[2].x <= g_49a84c);
            if (!cc)
                continue;
            cd = (p->v[0].y <= g_49a858) + (p->v[1].y <= g_49a858) + (p->v[2].y <= g_49a858);
            if (!cd)
                continue;
            if (ca + cb + cc + cd != 12)
                p->flags = flags | 0x100;
        }
        p->v[0].z = v0->z;
        p->v[1].z = v1->z;
        p->v[2].z = v2->z;
        if (!(mode & 0x20)) {
            if ((mode & 2) && (mode & 4) && area <= 0) {
                n = (NVEC *)(norms + rec[3] * 8);
                neg[0].x = -n->x;
                neg[0].y = -n->y;
                neg[0].z = -n->z;
                n = (NVEC *)(norms + rec[4] * 8);
                neg[1].x = -n->x;
                neg[1].y = -n->y;
                neg[1].z = -n->z;
                n = (NVEC *)(norms + rec[5] * 8);
                neg[2].x = -n->x;
                neg[2].y = -n->y;
                neg[2].z = -n->z;
                g_48871c[0] = *(u32 *)&neg[0].x;
                g_48871c[1] = *(u32 *)&neg[0].z;
                g_48871c[2] = *(u32 *)&neg[1].x;
                g_48871c[3] = *(u32 *)&neg[1].z;
                g_48871c[4] = *(u32 *)&neg[2].x;
                g_48871c[5] = *(u32 *)&neg[2].z;
            } else {
                g_48871c[0] = *(u32 *)(norms + rec[3] * 8);
                g_48871c[1] = *(u32 *)(norms + rec[3] * 8 + 4);
                g_48871c[2] = *(u32 *)(norms + rec[4] * 8);
                g_48871c[3] = *(u32 *)(norms + rec[4] * 8 + 4);
                g_48871c[4] = *(u32 *)(norms + rec[5] * 8);
                g_48871c[5] = *(u32 *)(norms + rec[5] * 8 + 4);
            }
            if (lit) {
                k = (g_488720[0x1b] * (s32)v2->field_00 + g_488720[0x1c]) >> 12;
                if (k >= 0xfff)
                    k = 0xfff;
                if (k <= 0)
                    k = 0;
                g_48871c[8] = k;
                Func_4490c0();
            } else {
                Func_449ba0();
            }
            p->v[0].color = g_48871c[0x14];
            p->v[1].color = g_48871c[0x15];
            p->v[2].color = g_48871c[0x16];
        } else {
            p->v[0].color = col;
            p->v[1].color = col;
            p->v[2].color = col;
        }
        Func_44ce30(ot + ctx->depth, p);
    }
    ctx->out = (WIRETRI *)p;
    ctx->idx = rec;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_462380_0[1];

/* Adds the front-facing Gouraud-lit triangles of a face list (fourteen-entry
 * face records) to the depth-sorted list. */
/* FUNCTION 0x00462380 */
void MRDisplayMeshPolys_GT3_462380(u32 a, u8 *norms, u16 *idx, TEXTRIG *p, DRAWCTX *ctx, s32 lit)
{
    s32 d;
    s32 far_z;
    s32 cb;
    s32 cd;
    u32 col;
    u32 flags;
    u32 count;
    s32 k;
    SCRVTX *v0;
    SCRVTX *v1;
    SCRVTX *v2;
    u32 *ot;
    s32 cc;
    u32 shift;
    s32 ca;
    s32 near_z;

    ot = ctx->ot;
    shift = ctx->shift;
    far_z = ctx->far_z;
    near_z = ctx->near_z;
    count = idx[-1];
    for (; count; p++, idx += 14, count--, ctx->left--) {
        v0 = &g_49b570[idx[0]];
        v1 = &g_49b570[idx[1]];
        v2 = &g_49b570[idx[2]];
        if (v2->y * (v1->x - v0->x) + v1->y * (v0->x - v2->x) + v0->y * (v2->x - v1->x) <= 0)
            continue;
        d = (v1->z + v2->z + v0->z) * 0x5555 >> 16;
        ctx->depth = d;
        d = ctx->bias + (d >> shift);
        ctx->depth = d;
        if (d < near_z || far_z <= d)
            continue;
        col = *(u32 *)(idx + 12);
        if (((u8 *)&col)[3])
            p->flags |= 0x40000;
        else
            p->flags &= ~0x40000;
        ((u8 *)&col)[3] = 0x80;
        g_48871c[6] = col;
        *(u32 *)&p->v[0].x = *(u32 *)&v0->x;
        *(u32 *)&p->v[1].x = *(u32 *)&v1->x;
        *(u32 *)&p->v[2].x = *(u32 *)&v2->x;
        flags = p->flags & ~0x100;
        p->flags = flags;
        if (g_49a83c != 2) {
            ca = (p->v[0].x >= 0) + (p->v[1].x >= 0) + (p->v[2].x >= 0);
            if (!ca)
                continue;
            cb = (p->v[0].y >= 0) + (p->v[1].y >= 0) + (p->v[2].y >= 0);
            if (!cb)
                continue;
            cc = (p->v[0].x <= g_49a84c) + (p->v[1].x <= g_49a84c) + (p->v[2].x <= g_49a84c);
            if (!cc)
                continue;
            cd = (p->v[0].y <= g_49a858) + (p->v[1].y <= g_49a858) + (p->v[2].y <= g_49a858);
            if (!cd)
                continue;
            if (ca + cb + cc + cd != 12)
                p->flags = flags | 0x100;
        }
        p->v[0].z = v0->z;
        p->v[1].z = v1->z;
        p->v[2].z = v2->z;
        g_48871c[0] = *(u32 *)(norms + idx[3] * 8);
        g_48871c[1] = *(u32 *)(norms + idx[3] * 8 + 4);
        g_48871c[2] = *(u32 *)(norms + idx[4] * 8);
        g_48871c[3] = *(u32 *)(norms + idx[4] * 8 + 4);
        g_48871c[4] = *(u32 *)(norms + idx[5] * 8);
        g_48871c[5] = *(u32 *)(norms + idx[5] * 8 + 4);
        if (lit) {
            k = (g_488720[0x1b] * (s32)v2->field_00 + g_488720[0x1c]) >> 12;
            if (k >= 0xfff)
                k = 0xfff;
            if (k <= 0)
                k = 0;
            g_48871c[8] = k;
            Func_4490c0();
        } else {
            Func_449ba0();
        }
        p->v[0].color = g_48871c[0x14];
        p->v[1].color = g_48871c[0x15];
        p->v[2].color = g_48871c[0x16];
        Func_44ce30(ot + ctx->depth, p);
    }
    ctx->out = (WIRETRI *)p;
    ctx->idx = idx;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_462750_0[1], pad_462750_1[1], pad_462750_2[1], pad_462750_3[1], pad_462750_4[1],
    pad_462750_5[1], pad_462750_6[1];

/* Gouraud-lit quads with the draw-mode bits of MRSpecialDisplayMeshPolys_GT3_461e60 (ten-entry face
 * records; 0x10 forces the 0x40000 flag). */
/* FUNCTION 0x00462750 */
void MRSpecialDisplayMeshPolys_G4_462750(u32 a, u8 *norms, u16 *idx, G4Z *p, DRAWCTX *ctx, s32 lit, u32 mode)
{
    s32 near_z;
    u32 flags;
    u16 *rec;
    u32 col;
    u32 *ot;
    NVEC neg[4];
    s32 back;
    s32 ca;
    s32 cc;
    s32 k;
    s32 cb;
    SCRVTX *v0;
    s32 far_z;
    NVEC *n;
    SCRVTX *v1;
    SCRVTX *v2;
    SCRVTX *v3;
    u32 count;
    s32 d;
    s32 cd;
    u32 shift;

    ot = ctx->ot;
    shift = ctx->shift;
    far_z = ctx->far_z;
    near_z = ctx->near_z;
    rec = idx;
    count = rec[-1];
    for (; count; p++, rec += 10, count--, ctx->left--) {
        back = 0;
        v0 = &g_49b570[rec[0]];
        v1 = &g_49b570[rec[1]];
        v2 = &g_49b570[rec[2]];
        v3 = &g_49b570[rec[3]];
        if (v0->y * (v3->x - v1->x) + (v1->y - v3->y) * v0->x - v3->x * v1->y + v1->x * v3->y <= 0) {
            if (v2->y * (v1->x - v3->x) + (v2->x - v1->x) * v3->y + (v3->x - v2->x) * v1->y < 0)
                back = 1;
            if (!(mode & 2) && back)
                continue;
        }
        d = (v3->z + v2->z + v1->z + v0->z) >> 2;
        ctx->depth = d;
        d = ctx->bias + (d >> shift);
        ctx->depth = d;
        if (d < near_z || far_z <= d)
            continue;
        col = *(u32 *)(rec + 8);
        if (((mode & 0x10) >> 4) | ((u8 *)&col)[3])
            p->flags |= 0x40000;
        else
            p->flags &= ~0x40000;
        ((u8 *)&col)[3] = 0x80;
        g_48871c[6] = col;
        *(u32 *)&p->v[0].x = *(u32 *)&v0->x;
        *(u32 *)&p->v[1].x = *(u32 *)&v1->x;
        *(u32 *)&p->v[2].x = *(u32 *)&v3->x;
        *(u32 *)&p->v[3].x = *(u32 *)&v2->x;
        flags = p->flags & ~0x100;
        p->flags = flags;
        if (g_49a83c != 2) {
            ca = (p->v[0].x >= 0) + (p->v[1].x >= 0) + (p->v[2].x >= 0) + (p->v[3].x >= 0);
            if (!ca)
                continue;
            cb = (p->v[0].y >= 0) + (p->v[1].y >= 0) + (p->v[2].y >= 0) + (p->v[3].y >= 0);
            if (!cb)
                continue;
            cc = (p->v[0].x <= g_49a84c) + (p->v[1].x <= g_49a84c) + (p->v[2].x <= g_49a84c) + (p->v[3].x <= g_49a84c);
            if (!cc)
                continue;
            cd = (p->v[0].y <= g_49a858) + (p->v[1].y <= g_49a858) + (p->v[2].y <= g_49a858) + (p->v[3].y <= g_49a858);
            if (!cd)
                continue;
            if (ca + cb + cc + cd != 16)
                p->flags = flags | 0x100;
        }
        p->z[0] = v0->z;
        p->z[1] = v1->z;
        p->z[2] = v3->z;
        p->z[3] = v2->z;
        if (!(mode & 0x20)) {
            if ((mode & 2) && (mode & 4) && back) {
                n = (NVEC *)(norms + rec[4] * 8);
                neg[0].x = -n->x;
                neg[0].y = -n->y;
                neg[0].z = -n->z;
                n = (NVEC *)(norms + rec[5] * 8);
                neg[1].x = -n->x;
                neg[1].y = -n->y;
                neg[1].z = -n->z;
                n = (NVEC *)(norms + rec[6] * 8);
                neg[2].x = -n->x;
                neg[2].y = -n->y;
                neg[2].z = -n->z;
                n = (NVEC *)(norms + rec[7] * 8);
                neg[3].x = -n->x;
                neg[3].y = -n->y;
                neg[3].z = -n->z;
                g_48871c[0] = *(u32 *)&neg[0].x;
                g_48871c[1] = *(u32 *)&neg[0].z;
                g_48871c[2] = *(u32 *)&neg[1].x;
                g_48871c[3] = *(u32 *)&neg[1].z;
                g_48871c[4] = *(u32 *)&neg[3].x;
                g_48871c[5] = *(u32 *)&neg[3].z;
            } else {
                g_48871c[0] = *(u32 *)(norms + rec[4] * 8);
                g_48871c[1] = *(u32 *)(norms + rec[4] * 8 + 4);
                g_48871c[2] = *(u32 *)(norms + rec[5] * 8);
                g_48871c[3] = *(u32 *)(norms + rec[5] * 8 + 4);
                g_48871c[4] = *(u32 *)(norms + rec[7] * 8);
                g_48871c[5] = *(u32 *)(norms + rec[7] * 8 + 4);
            }
            if (lit) {
                k = (g_488720[0x1b] * (s32)v3->field_00 + g_488720[0x1c]) >> 12;
                if (k >= 0xfff)
                    k = 0xfff;
                if (k <= 0)
                    k = 0;
                g_48871c[8] = k;
                Func_4490c0();
                Func_44ce30(ot + ctx->depth, p);
                p->v[0].color = g_48871c[0x14];
                p->v[1].color = g_48871c[0x15];
                p->v[2].color = g_48871c[0x16];
                if ((mode & 2) && (mode & 4) && back) {
                    g_48871c[0] = *(u32 *)&neg[2].x;
                    g_48871c[1] = *(u32 *)&neg[2].z;
                    Func_448dd0();
                } else {
                    g_48871c[0] = *(u32 *)(norms + rec[6] * 8);
                    g_48871c[1] = *(u32 *)(norms + rec[6] * 8 + 4);
                    Func_448dd0();
                }
            } else {
                Func_449ba0();
                Func_44ce30(ot + ctx->depth, p);
                p->v[0].color = g_48871c[0x14];
                p->v[1].color = g_48871c[0x15];
                p->v[2].color = g_48871c[0x16];
                if ((mode & 2) && (mode & 4) && back) {
                    g_48871c[0] = *(u32 *)&neg[2].x;
                    g_48871c[1] = *(u32 *)&neg[2].z;
                } else {
                    g_48871c[0] = *(u32 *)(norms + rec[6] * 8);
                    g_48871c[1] = *(u32 *)(norms + rec[6] * 8 + 4);
                }
                Func_449960();
            }
            p->v[3].color = g_48871c[0x16];
        } else {
            p->v[0].color = col;
            p->v[1].color = col;
            p->v[2].color = col;
            p->v[3].color = col;
        }
    }
    ctx->out = (WIRETRI *)p;
    ctx->idx = rec;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_462e60_0[1], pad_462e60_1[1], pad_462e60_2[1], pad_462e60_3[1], pad_462e60_4[1],
    pad_462e60_5[1], pad_462e60_6[1], pad_462e60_7[1], pad_462e60_8[1], pad_462e60_9[1], pad_462e60_10[1],
    pad_462e60_11[1], pad_462e60_12[1], pad_462e60_13[1], pad_462e60_14[1];

/* Adds the front-facing gouraud-lit quads of a face list (four normals per
 * face) to the depth-sorted list. */
/* FUNCTION 0x00462e60 */
void MRDisplayMeshPolys_G4_462e60(u32 a, u8 *norms, u16 *idx, G4Z *p, DRAWCTX *ctx, s32 lit)
{
    s32 cd;
    u32 col;
    u32 shift;
    s32 cb;
    s32 cc;
    s32 k;
    u32 *ot;
    SCRVTX *v0;
    s32 near_z;
    SCRVTX *v1;
    SCRVTX *v2;
    SCRVTX *v3;
    s32 d;
    u32 count;
    s32 ca;
    u32 flags;
    s32 far_z;

    ot = ctx->ot;
    shift = ctx->shift;
    far_z = ctx->far_z;
    near_z = ctx->near_z;
    count = idx[-1];
    for (; count; p++, idx += 10, count--, ctx->left--) {
        v0 = &g_49b570[idx[0]];
        v1 = &g_49b570[idx[1]];
        v2 = &g_49b570[idx[2]];
        v3 = &g_49b570[idx[3]];
        if (v0->y * (v3->x - v1->x) + (v1->y - v3->y) * v0->x - v3->x * v1->y + v1->x * v3->y <= 0
            && v2->y * (v1->x - v3->x) + (v2->x - v1->x) * v3->y + (v3->x - v2->x) * v1->y < 0)
            continue;
        d = (v3->z + v2->z + v1->z + v0->z) >> 2;
        ctx->depth = d;
        d = ctx->bias + (d >> shift);
        ctx->depth = d;
        if (d < near_z || d >= far_z)
            continue;
        col = *(u32 *)(idx + 8);
        if (((u8 *)&col)[3])
            p->flags |= 0x40000;
        else
            p->flags &= ~0x40000;
        ((u8 *)&col)[3] = 0x80;
        g_48871c[6] = col;
        *(u32 *)&p->v[0].x = *(u32 *)&v0->x;
        *(u32 *)&p->v[1].x = *(u32 *)&v1->x;
        *(u32 *)&p->v[2].x = *(u32 *)&v3->x;
        *(u32 *)&p->v[3].x = *(u32 *)&v2->x;
        flags = p->flags & ~0x100;
        p->flags = flags;
        if (g_49a83c != 2) {
            ca = (p->v[0].x >= 0) + (p->v[1].x >= 0) + (p->v[2].x >= 0) + (p->v[3].x >= 0);
            if (!ca)
                continue;
            cb = (p->v[0].y >= 0) + (p->v[1].y >= 0) + (p->v[2].y >= 0) + (p->v[3].y >= 0);
            if (!cb)
                continue;
            cc = (p->v[0].x <= g_49a84c) + (p->v[1].x <= g_49a84c) + (p->v[2].x <= g_49a84c) + (p->v[3].x <= g_49a84c);
            if (!cc)
                continue;
            cd = (p->v[0].y <= g_49a858) + (p->v[1].y <= g_49a858) + (p->v[2].y <= g_49a858) + (p->v[3].y <= g_49a858);
            if (!cd)
                continue;
            if (ca + cb + cc + cd != 16)
                p->flags = flags | 0x100;
        }
        p->z[0] = v0->z;
        p->z[1] = v1->z;
        p->z[2] = v3->z;
        p->z[3] = v2->z;
        g_48871c[0] = *(u32 *)(norms + idx[5] * 8);
        g_48871c[1] = *(u32 *)(norms + idx[5] * 8 + 4);
        g_48871c[2] = *(u32 *)(norms + idx[4] * 8);
        g_48871c[3] = *(u32 *)(norms + idx[4] * 8 + 4);
        g_48871c[4] = *(u32 *)(norms + idx[7] * 8);
        g_48871c[5] = *(u32 *)(norms + idx[7] * 8 + 4);
        if (lit) {
            k = (g_488720[0x1b] * (s32)v3->field_00 + g_488720[0x1c]) >> 12;
            if (k >= 0xfff)
                k = 0xfff;
            if (k <= 0)
                k = 0;
            g_48871c[8] = k;
            Func_4490c0();
            p->v[1].color = g_48871c[0x14];
            p->v[0].color = g_48871c[0x15];
            p->v[2].color = g_48871c[0x16];
            g_48871c[0] = *(u32 *)(norms + idx[6] * 8);
            g_48871c[1] = *(u32 *)(norms + idx[6] * 8 + 4);
            Func_448dd0();
        } else {
            Func_449ba0();
            p->v[1].color = g_48871c[0x14];
            p->v[0].color = g_48871c[0x15];
            p->v[2].color = g_48871c[0x16];
            g_48871c[0] = *(u32 *)(norms + idx[6] * 8);
            g_48871c[1] = *(u32 *)(norms + idx[6] * 8 + 4);
            Func_449960();
        }
        p->v[3].color = g_48871c[0x16];
        Func_44ce30(ot + ctx->depth, p);
    }
    ctx->out = (WIRETRI *)p;
    ctx->idx = idx;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_463340_0[1], pad_463340_1[1], pad_463340_2[1], pad_463340_3[1], pad_463340_4[1],
    pad_463340_5[1], pad_463340_6[1], pad_463340_7[1], pad_463340_8[1];

/* Like MRDisplayMeshPolys_G3_463850 with draw flags: 2 draws back faces (4 also flips their
 * normals), 0x10 forces the 0x40000 packet flag, 0x20 skips lighting. */
/* FUNCTION 0x00463340 */
void MRSpecialDisplayMeshPolys_G3_463340(u32 a, u8 *norms, u16 *idx, GTRI3 *p, DRAWCTX *ctx, s32 lit, u32 mode)
{
    u32 shift;
    s32 d;
    s32 cb;
    u32 count;
    s32 face;
    s32 near_z;
    s32 ca;
    s32 k;
    s32 cc;
    u32 col;
    SCRVTX *v0;
    s16 neg[3][4];
    SCRVTX *v1;
    SCRVTX *v2;
    s32 far_z;
    u32 flags;
    u32 *ot;
    s32 cd;

    ot = ctx->ot;
    shift = ctx->shift;
    far_z = ctx->far_z;
    near_z = ctx->near_z;
    count = idx[-1];
    for (; count; p++, idx += 8, count--, ctx->left--) {
        v0 = &g_49b570[idx[0]];
        v1 = &g_49b570[idx[1]];
        v2 = &g_49b570[idx[2]];
        face = v0->y * (v2->x - v1->x) + v2->y * (v1->x - v0->x) + v1->y * (v0->x - v2->x);
        if (!(mode & 2) && face <= 0)
            continue;
        d = (v1->z + v2->z + v0->z) * 0x5555 >> 16;
        ctx->depth = d;
        d = ctx->bias + (d >> shift);
        ctx->depth = d;
        if (d < near_z || d >= far_z)
            continue;
        col = *(u32 *)(idx + 6);
        if (((mode & 0x10) >> 4) | ((u8 *)&col)[3])
            p->flags |= 0x40000;
        else
            p->flags &= ~0x40000;
        ((u8 *)&col)[3] = 0x80;
        g_48871c[6] = col;
        *(u32 *)&p->v[0].x = *(u32 *)&v0->x;
        *(u32 *)&p->v[1].x = *(u32 *)&v1->x;
        *(u32 *)&p->v[2].x = *(u32 *)&v2->x;
        flags = p->flags & ~0x100;
        p->flags = flags;
        if (g_49a83c != 2) {
            ca = (p->v[0].x >= 0) + (p->v[1].x >= 0) + (p->v[2].x >= 0);
            if (!ca)
                continue;
            cb = (p->v[0].y >= 0) + (p->v[1].y >= 0) + (p->v[2].y >= 0);
            if (!cb)
                continue;
            cc = (p->v[0].x <= g_49a84c) + (p->v[1].x <= g_49a84c) + (p->v[2].x <= g_49a84c);
            if (!cc)
                continue;
            cd = (p->v[0].y <= g_49a858) + (p->v[1].y <= g_49a858) + (p->v[2].y <= g_49a858);
            if (!cd)
                continue;
            if (ca + cb + cc + cd != 12)
                p->flags = flags | 0x100;
        }
        p->z[0] = v0->z;
        p->z[1] = v1->z;
        p->z[2] = v2->z;
        if (!(mode & 0x20)) {
            s16 *n;

            if ((mode & 2) && (mode & 4) && face <= 0) {
                n = (s16 *)(norms + idx[3] * 8);
                neg[0][0] = -n[0];
                neg[0][1] = -n[1];
                neg[0][2] = -n[2];
                n = (s16 *)(norms + idx[4] * 8);
                neg[1][0] = -n[0];
                neg[1][1] = -n[1];
                neg[1][2] = -n[2];
                n = (s16 *)(norms + idx[5] * 8);
                neg[2][0] = -n[0];
                neg[2][1] = -n[1];
                neg[2][2] = -n[2];
                g_48871c[0] = *(u32 *)&neg[0][0];
                g_48871c[1] = *(u32 *)&neg[0][2];
                g_48871c[2] = *(u32 *)&neg[1][0];
                g_48871c[3] = *(u32 *)&neg[1][2];
                g_48871c[4] = *(u32 *)&neg[2][0];
                g_48871c[5] = *(u32 *)&neg[2][2];
            } else {
                g_48871c[0] = *(u32 *)(norms + idx[3] * 8);
                g_48871c[1] = *(u32 *)(norms + idx[3] * 8 + 4);
                g_48871c[2] = *(u32 *)(norms + idx[4] * 8);
                g_48871c[3] = *(u32 *)(norms + idx[4] * 8 + 4);
                g_48871c[4] = *(u32 *)(norms + idx[5] * 8);
                g_48871c[5] = *(u32 *)(norms + idx[5] * 8 + 4);
            }
            if (lit) {
                k = (g_488720[0x1b] * (s32)v2->field_00 + g_488720[0x1c]) >> 12;
                if (k >= 0xfff)
                    k = 0xfff;
                if (k <= 0)
                    k = 0;
                g_48871c[8] = k;
                Func_4490c0();
            } else {
                Func_449ba0();
            }
            p->v[0].color = g_48871c[0x14];
            p->v[1].color = g_48871c[0x15];
            p->v[2].color = g_48871c[0x16];
        } else {
            p->v[0].color = col;
            p->v[1].color = col;
            p->v[2].color = col;
        }
        Func_44ce30(ot + ctx->depth, p);
    }
    ctx->out = (WIRETRI *)p;
    ctx->idx = idx;
}

/* Adds the front-facing gouraud-lit triangles of a face list (three normals
 * per face) to the depth-sorted list. */
/* FUNCTION 0x00463850 */
void MRDisplayMeshPolys_G3_463850(u32 a, u8 *norms, u16 *idx, GTRI3 *p, DRAWCTX *ctx, s32 lit)
{
    s32 cd;
    s32 far_z;
    SCRVTX *v2;
    s32 cb;
    u32 flags;
    u32 *ot;
    u32 shift;
    s32 near_z;
    u32 count;
    SCRVTX *v0;
    u32 col;
    s32 cc;
    s32 d;
    s32 ca;
    s32 k;
    SCRVTX *v1;

    ot = ctx->ot;
    shift = ctx->shift;
    far_z = ctx->far_z;
    near_z = ctx->near_z;
    count = idx[-1];
    for (; count; p++, idx += 8, count--, ctx->left--) {
        v0 = &g_49b570[idx[0]];
        v1 = &g_49b570[idx[1]];
        v2 = &g_49b570[idx[2]];
        if (v2->y * (v1->x - v0->x) + v1->y * (v0->x - v2->x) + v0->y * (v2->x - v1->x) <= 0)
            continue;
        d = (v1->z + v2->z + v0->z) * 0x5555 >> 16;
        ctx->depth = d;
        d = ctx->bias + (d >> shift);
        ctx->depth = d;
        if (d < near_z || d >= far_z)
            continue;
        col = *(u32 *)(idx + 6);
        if (((u8 *)&col)[3])
            p->flags |= 0x40000;
        else
            p->flags &= ~0x40000;
        ((u8 *)&col)[3] = 0x80;
        g_48871c[6] = col;
        *(u32 *)&p->v[0].x = *(u32 *)&v0->x;
        *(u32 *)&p->v[1].x = *(u32 *)&v1->x;
        *(u32 *)&p->v[2].x = *(u32 *)&v2->x;
        flags = p->flags & ~0x100;
        p->flags = flags;
        if (g_49a83c != 2) {
            ca = (p->v[0].x >= 0) + (p->v[1].x >= 0) + (p->v[2].x >= 0);
            if (!ca)
                continue;
            cb = (p->v[0].y >= 0) + (p->v[1].y >= 0) + (p->v[2].y >= 0);
            if (!cb)
                continue;
            cc = (p->v[0].x <= g_49a84c) + (p->v[1].x <= g_49a84c) + (p->v[2].x <= g_49a84c);
            if (!cc)
                continue;
            cd = (p->v[0].y <= g_49a858) + (p->v[1].y <= g_49a858) + (p->v[2].y <= g_49a858);
            if (!cd)
                continue;
            if (ca + cb + cc + cd != 12)
                p->flags = flags | 0x100;
        }
        p->z[0] = v0->z;
        p->z[1] = v1->z;
        p->z[2] = v2->z;
        g_48871c[0] = *(u32 *)(norms + idx[3] * 8);
        g_48871c[1] = *(u32 *)(norms + idx[3] * 8 + 4);
        g_48871c[2] = *(u32 *)(norms + idx[4] * 8);
        g_48871c[3] = *(u32 *)(norms + idx[4] * 8 + 4);
        g_48871c[4] = *(u32 *)(norms + idx[5] * 8);
        g_48871c[5] = *(u32 *)(norms + idx[5] * 8 + 4);
        if (lit) {
            k = (g_488720[0x1b] * (s32)v2->field_00 + g_488720[0x1c]) >> 12;
            if (k >= 0xfff)
                k = 0xfff;
            if (k <= 0)
                k = 0;
            g_48871c[8] = k;
            Func_4490c0();
        } else {
            Func_449ba0();
        }
        p->v[0].color = g_48871c[0x14];
        p->v[1].color = g_48871c[0x15];
        p->v[2].color = g_48871c[0x16];
        Func_44ce30(ot + ctx->depth, p);
    }
    ctx->out = (WIRETRI *)p;
    ctx->idx = idx;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_463c20_0[1], pad_463c20_1[1], pad_463c20_2[1], pad_463c20_3[1], pad_463c20_4[1],
    pad_463c20_5[1], pad_463c20_6[1], pad_463c20_7[1], pad_463c20_8[1], pad_463c20_9[1], pad_463c20_10[1],
    pad_463c20_11[1];

/* Textured quads with draw flags (see MRSpecialDisplayMeshPolys_G3_463340; 0x08 or 0x10 forces the
 * 0x40000 packet flag). */
/* FUNCTION 0x00463c20 */
void MRSpecialDisplayMeshPolys_FT4_463c20(u32 a, u8 *norms, u16 *idx, FTEXQUAD *p, DRAWCTX *ctx, s32 lit, u32 mode)
{
    s16 neg[4];
    s32 d;
    s32 cb;
    s32 back;
    u32 flags;
    s32 clip;
    s32 near_z;
    s16 *n;
    s32 far_z;
    s32 area;
    s32 ca;
    s32 cc;
    SCRVTX *v0;
    SCRVTX *v1;
    SCRVTX *v2;
    SCRVTX *v3;
    u32 *ot;
    u32 count;
    u32 col;
    u32 shift;
    s32 cd;

    ot = ctx->ot;
    shift = ctx->shift;
    far_z = ctx->far_z;
    near_z = ctx->near_z;
    count = idx[-1];
    for (; count--; p++, idx += 14, ctx->left--) {
        v0 = &g_49b570[idx[0]];
        v1 = &g_49b570[idx[1]];
        v2 = &g_49b570[idx[2]];
        v3 = &g_49b570[idx[3]];
        back = 0;
        area = v0->y * (v3->x - v1->x) + (v1->y - v3->y) * v0->x - v3->x * v1->y + v1->x * v3->y;
        if (area <= 0) {
            area = v2->y * (v1->x - v3->x) + (v2->x - v1->x) * v3->y + (v3->x - v2->x) * v1->y;
            if (area < 0)
                back = 1;
            if (!(mode & 2) && back)
                continue;
        }
        d = (v3->z + v2->z + v1->z + v0->z) >> 2;
        ctx->depth = d;
        d = ctx->bias + (d >> shift);
        ctx->depth = d;
        if (d < near_z || d >= far_z)
            continue;
        col = *(u32 *)(idx + 12);
        if (((mode & 0x18) != 0) | ((u8 *)&col)[3])
            p->flags |= 0x40000;
        else
            p->flags &= ~0x40000;
        ((u8 *)&col)[3] = 0x80;
        g_48871c[6] = col;
        *(u32 *)&p->v[0] = *(u32 *)&v0->x;
        *(u32 *)&p->v[1] = *(u32 *)&v1->x;
        *(u32 *)&p->v[2] = *(u32 *)&v3->x;
        *(u32 *)&p->v[3] = *(u32 *)&v2->x;
        flags = p->flags & ~0x100;
        p->flags = flags;
        if (g_49a83c != 2) {
            ca = (p->v[0].x >= 0) + (p->v[1].x >= 0) + (p->v[2].x >= 0) + (p->v[3].x >= 0);
            if (!ca)
                continue;
            cb = (p->v[0].y >= 0) + (p->v[1].y >= 0) + (p->v[2].y >= 0) + (p->v[3].y >= 0);
            if (!cb)
                continue;
            cc = (p->v[0].x <= g_49a84c) + (p->v[1].x <= g_49a84c) + (p->v[2].x <= g_49a84c) + (p->v[3].x <= g_49a84c);
            if (!cc)
                continue;
            cd = (p->v[0].y <= g_49a858) + (p->v[1].y <= g_49a858) + (p->v[2].y <= g_49a858) + (p->v[3].y <= g_49a858);
            if (!cd)
                continue;
            clip = ca + cb + cc + cd;
            if (clip != 16)
                p->flags = flags | 0x100;
        }
        p->v[0].z = v0->z;
        p->v[1].z = v1->z;
        p->v[2].z = v3->z;
        p->v[3].z = v2->z;
        if (!(mode & 0x20)) {
            if ((mode & 2) && (mode & 4) && back) {
                n = (s16 *)(norms + idx[4] * 8);
                neg[0] = -n[0];
                neg[1] = -n[1];
                neg[2] = -n[2];
                g_48871c[0] = *(u32 *)&neg[0];
                g_48871c[1] = *(u32 *)&neg[2];
            } else {
                g_48871c[0] = *(u32 *)(norms + idx[4] * 8);
                g_48871c[1] = *(u32 *)(norms + idx[4] * 8 + 4);
            }
            if (lit) {
                s32 k;

                k = (g_488720[0x1b] * (s32)v3->field_00 + g_488720[0x1c]) >> 12;
                if (k >= 0xfff)
                    k = 0xfff;
                if (k <= 0)
                    k = 0;
                g_48871c[8] = k;
                Func_448dd0();
            } else {
                Func_449960();
            }
            p->color = g_48871c[0x16];
        } else {
            p->color = col;
        }
        Func_44ce30(ot + ctx->depth, p);
    }
    ctx->out = (WIRETRI *)p;
    ctx->idx = idx;
}

/* Adds the front-facing lit textured quads of a face list to the depth-sorted
 * list; depth cueing only applies past depth g_49aa60. */
/* FUNCTION 0x004640e0 */
void MRDisplayMeshPolys_FT4_4640e0(u32 a, u8 *norms, u16 *idx, FTEXQUAD *p, DRAWCTX *ctx, s32 lit)
{
    SCRVTX *v3;
    s32 cc;
    s32 far_z;
    u32 count;
    s32 area;
    u32 shift;
    s32 near_z;
    s32 ca;
    s32 d;
    u32 col;
    s32 clip;
    u32 *ot;
    s32 cb;
    u32 flags;
    s32 k;
    SCRVTX *v0;
    SCRVTX *v1;
    SCRVTX *v2;
    s32 cd;

    ot = ctx->ot;
    shift = ctx->shift;
    far_z = ctx->far_z;
    near_z = ctx->near_z;
    count = idx[-1];
    for (; count--; p++, idx += 14, ctx->left--) {
        v0 = &g_49b570[idx[0]];
        v1 = &g_49b570[idx[1]];
        v2 = &g_49b570[idx[2]];
        v3 = &g_49b570[idx[3]];
        area = v0->y * (v3->x - v1->x) + (v1->y - v3->y) * v0->x - v3->x * v1->y + v1->x * v3->y;
        if (area <= 0
            && v2->y * (v1->x - v3->x) + (v2->x - v1->x) * v3->y + (v3->x - v2->x) * v1->y < 0)
            continue;
        d = (v3->z + v2->z + v1->z + v0->z) >> 2;
        ctx->depth = d;
        d = ctx->bias + (d >> shift);
        ctx->depth = d;
        if (d < near_z || d >= far_z)
            continue;
        col = *(u32 *)(idx + 12);
        if (((u8 *)&col)[3])
            p->flags |= 0x40000;
        else
            p->flags &= ~0x40000;
        ((u8 *)&col)[3] = 0x80;
        g_48871c[6] = col;
        *(u32 *)&p->v[0] = *(u32 *)&v0->x;
        *(u32 *)&p->v[1] = *(u32 *)&v1->x;
        *(u32 *)&p->v[2] = *(u32 *)&v3->x;
        *(u32 *)&p->v[3] = *(u32 *)&v2->x;
        flags = p->flags & ~0x100;
        p->flags = flags;
        if (g_49a83c != 2) {
            ca = (p->v[0].x >= 0) + (p->v[1].x >= 0) + (p->v[2].x >= 0) + (p->v[3].x >= 0);
            if (!ca)
                continue;
            cb = (p->v[0].y >= 0) + (p->v[1].y >= 0) + (p->v[2].y >= 0) + (p->v[3].y >= 0);
            if (!cb)
                continue;
            cc = (p->v[0].x <= g_49a84c) + (p->v[1].x <= g_49a84c) + (p->v[2].x <= g_49a84c) + (p->v[3].x <= g_49a84c);
            if (!cc)
                continue;
            cd = (p->v[0].y <= g_49a858) + (p->v[1].y <= g_49a858) + (p->v[2].y <= g_49a858) + (p->v[3].y <= g_49a858);
            if (!cd)
                continue;
            clip = ca + cb + cc + cd;
            if (clip != 16)
                p->flags = flags | 0x100;
        }
        p->v[0].z = v0->z;
        p->v[1].z = v1->z;
        p->v[2].z = v3->z;
        p->v[3].z = v2->z;
        g_48871c[0] = *(u32 *)(norms + idx[4] * 8);
        g_48871c[1] = *(u32 *)(norms + idx[4] * 8 + 4);
        if (lit && v1->z > (s16)g_49aa60) {
            k = (g_488720[0x1b] * (s32)v3->field_00 + g_488720[0x1c]) >> 12;
            if (k >= 0xfff)
                k = 0xfff;
            if (k <= 0)
                k = 0;
            g_48871c[8] = k;
            Func_448dd0();
        } else {
            Func_449960();
        }
        p->color = g_48871c[0x16];
        Func_44ce30(ot + ctx->depth, p);
    }
    ctx->out = (WIRETRI *)p;
    ctx->idx = idx;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_464500_0[1], pad_464500_1[1], pad_464500_2[1], pad_464500_3[1], pad_464500_4[1];

/* Textured triangles with draw flags (see MRSpecialDisplayMeshPolys_FT4_463c20). */
/* FUNCTION 0x00464500 */
void MRSpecialDisplayMeshPolys_FT3_464500(u32 a, u8 *norms, u16 *idx, TEXTRI *p, DRAWCTX *ctx, s32 lit, u32 mode)
{
    u32 col;
    s32 cb;
    u32 shift;
    u16 *rec;
    s32 far_z;
    s32 near_z;
    u32 count;
    SCRVTX *v0;
    SCRVTX *v1;
    SCRVTX *v2;
    s32 cc;
    s32 ca;
    u32 *ot;
    s32 face;
    s32 d;
    u32 flags;
    s16 neg[4];
    s16 *n;
    s32 cd;

    ot = ctx->ot;
    shift = ctx->shift;
    far_z = ctx->far_z;
    near_z = ctx->near_z;
    rec = idx;
    count = rec[-1];
    while (count--) {
        v0 = &g_49b570[rec[0]];
        v1 = &g_49b570[rec[1]];
        v2 = &g_49b570[rec[2]];
        face = v0->y * (v2->x - v1->x) + v2->y * (v1->x - v0->x) + v1->y * (v0->x - v2->x);
        if (!(mode & 2) && face <= 0)
            goto next;
        col = *(u32 *)(rec + 10);
        if (((mode & 0x18) != 0) | ((u8 *)&col)[3])
            p->flags |= 0x40000;
        else
            p->flags &= ~0x40000;
        ((u8 *)&col)[3] = 0x80;
        g_48871c[6] = col;
        d = (v1->z + v2->z + v0->z) * 0x5555 >> 16;
        ctx->depth = d;
        d = ctx->bias + (d >> shift);
        ctx->depth = d;
        if (d < near_z || d >= far_z)
            goto next;
        *(u32 *)&p->v[0] = *(u32 *)&v0->x;
        *(u32 *)&p->v[1] = *(u32 *)&v1->x;
        *(u32 *)&p->v[2] = *(u32 *)&v2->x;
        flags = p->flags & ~0x100;
        p->flags = flags;
        if (g_49a83c != 2) {
            ca = (p->v[0].x >= 0) + (p->v[1].x >= 0) + (p->v[2].x >= 0);
            if (!ca)
                goto next;
            cb = (p->v[0].y >= 0) + (p->v[1].y >= 0) + (p->v[2].y >= 0);
            if (!cb)
                goto next;
            cc = (p->v[0].x <= g_49a84c) + (p->v[1].x <= g_49a84c) + (p->v[2].x <= g_49a84c);
            if (!cc)
                goto next;
            cd = (p->v[0].y <= g_49a858) + (p->v[1].y <= g_49a858) + (p->v[2].y <= g_49a858);
            if (!cd)
                goto next;
            if (ca + cb + cc + cd != 12)
                p->flags = flags | 0x100;
        }
        p->v[0].z = v0->z;
        p->v[1].z = v1->z;
        p->v[2].z = v2->z;
        if (!(mode & 0x20)) {
            if ((mode & 2) && (mode & 4) && face <= 0) {
                n = (s16 *)(norms + rec[3] * 8);
                neg[0] = -n[0];
                neg[1] = -n[1];
                neg[2] = -n[2];
                g_48871c[0] = *(u32 *)&neg[0];
                g_48871c[1] = *(u32 *)&neg[2];
            } else {
                g_48871c[0] = *(u32 *)(norms + rec[3] * 8);
                g_48871c[1] = *(u32 *)(norms + rec[3] * 8 + 4);
            }
            if (lit) {
                s32 k;

                k = (g_488720[0x1b] * (s32)v2->field_00 + g_488720[0x1c]) >> 12;
                if (k >= 0xfff)
                    k = 0xfff;
                if (k <= 0)
                    k = 0;
                g_48871c[8] = k;
                Func_448dd0();
            } else {
                Func_449960();
            }
            p->color = g_48871c[0x16];
        } else {
            p->color = col;
        }
        Func_44ce30(ot + ctx->depth, p);
next:
        p++;
        rec += 12;
        ctx->left--;
    }
    ctx->out = (WIRETRI *)p;
    ctx->idx = rec;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_464920_0[1], pad_464920_1[1], pad_464920_2[1], pad_464920_3[1], pad_464920_4[1],
    pad_464920_5[1], pad_464920_6[1], pad_464920_7[1], pad_464920_8[1], pad_464920_9[1], pad_464920_10[1],
    pad_464920_11[1], pad_464920_12[1], pad_464920_13[1], pad_464920_14[1], pad_464920_15[1],
    pad_464920_16[1], pad_464920_17[1];

/* Like MRDisplayMeshPolys_F3_465960 for textured triangles (twelve-entry face records). */
/* FUNCTION 0x00464920 */
void MRDisplayMeshPolys_FT3_464920(u32 a, u8 *norms, u16 *idx, TEXTRI *p, DRAWCTX *ctx, s32 lit)
{
    u16 *rec;
    u32 count;
    u32 *ot;
    u32 shift;
    s32 far_z;
    SCRVTX *v0;
    s32 near_z;
    SCRVTX *v1;
    SCRVTX *v2;
    s32 d;
    u32 col;
    u32 flags;
    s32 ca;
    s32 cb;
    s32 cc;
    s32 cd;
    s32 k;

    ot = ctx->ot;
    shift = ctx->shift;
    far_z = ctx->far_z;
    near_z = ctx->near_z;
    rec = idx;
    count = rec[-1];
    for (; count--; p++, rec += 12, ctx->left--) {
        v0 = &g_49b570[rec[0]];
        v1 = &g_49b570[rec[1]];
        v2 = &g_49b570[rec[2]];
        if (v2->y * (v1->x - v0->x) + v1->y * (v0->x - v2->x) + v0->y * (v2->x - v1->x) <= 0)
            continue;
        d = (v1->z + v2->z + v0->z) * 0x5555 >> 16;
        ctx->depth = d;
        d = ctx->bias + (d >> shift);
        ctx->depth = d;
        if (d < near_z || d >= far_z)
            continue;
        col = *(u32 *)(rec + 10);
        if (((u8 *)&col)[3])
            p->flags |= 0x40000;
        else
            p->flags &= ~0x40000;
        ((u8 *)&col)[3] = 0x80;
        g_48871c[6] = col;
        *(u32 *)&p->v[0] = *(u32 *)&v0->x;
        *(u32 *)&p->v[1] = *(u32 *)&v1->x;
        *(u32 *)&p->v[2] = *(u32 *)&v2->x;
        flags = p->flags & ~0x100;
        p->flags = flags;
        if (g_49a83c != 2) {
            ca = (p->v[0].x >= 0) + (p->v[1].x >= 0) + (p->v[2].x >= 0);
            if (!ca)
                continue;
            cb = (p->v[0].y >= 0) + (p->v[1].y >= 0) + (p->v[2].y >= 0);
            if (!cb)
                continue;
            cc = (p->v[0].x <= g_49a84c) + (p->v[1].x <= g_49a84c) + (p->v[2].x <= g_49a84c);
            if (!cc)
                continue;
            cd = (p->v[0].y <= g_49a858) + (p->v[1].y <= g_49a858) + (p->v[2].y <= g_49a858);
            if (!cd)
                continue;
            if (ca + cb + cc + cd != 12)
                p->flags = flags | 0x100;
        }
        p->v[0].z = v0->z;
        p->v[1].z = v1->z;
        p->v[2].z = v2->z;
        g_48871c[0] = *(u32 *)(norms + rec[3] * 8);
        g_48871c[1] = *(u32 *)(norms + rec[3] * 8 + 4);
        if (lit) {
            k = (g_488720[0x1b] * (s32)v2->field_00 + g_488720[0x1c]) >> 12;
            if (k >= 0xfff)
                k = 0xfff;
            if (k <= 0)
                k = 0;
            g_48871c[8] = k;
            Func_448dd0();
        } else {
            Func_449960();
        }
        p->color = g_48871c[0x16];
        Func_44ce30(ot + ctx->depth, p);
    }
    ctx->out = (WIRETRI *)p;
    ctx->idx = rec;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_464ca0_0[1], pad_464ca0_1[1], pad_464ca0_2[1], pad_464ca0_3[1], pad_464ca0_4[1],
    pad_464ca0_5[1], pad_464ca0_6[1], pad_464ca0_7[1], pad_464ca0_8[1], pad_464ca0_9[1];

/* Flat quads with draw flags (see MRSpecialDisplayMeshPolys_G3_463340). */
/* FUNCTION 0x00464ca0 */
void MRSpecialDisplayMeshPolys_F4_464ca0(u32 a, u8 *norms, u16 *idx, QUAD4F *p, DRAWCTX *ctx, s32 lit, u32 mode)
{
    s32 back;
    u32 shift;
    s32 cc;
    s32 ca;
    s16 neg[4];
    s32 near_z;
    SCRVTX *v0;
    SCRVTX *v1;
    SCRVTX *v2;
    SCRVTX *v3;
    u32 col;
    u32 flags;
    u32 count;
    s32 d;
    s32 k;
    u32 *ot;
    s16 *n;
    s32 cb;
    s32 far_z;
    s32 cd;

    ot = ctx->ot;
    shift = ctx->shift;
    far_z = ctx->far_z;
    near_z = ctx->near_z;
    count = idx[-1];
    for (; count--; p++, idx += 8, ctx->left--) {
        v0 = &g_49b570[idx[0]];
        v1 = &g_49b570[idx[1]];
        v2 = &g_49b570[idx[2]];
        v3 = &g_49b570[idx[3]];
        back = 0;
        if (v0->y * (v3->x - v1->x) + (v1->y - v3->y) * v0->x - v3->x * v1->y + v1->x * v3->y <= 0) {
            if (v2->y * (v1->x - v3->x) + (v2->x - v1->x) * v3->y + (v3->x - v2->x) * v1->y < 0)
                back = 1;
            if (!(mode & 2) && back)
                continue;
        }
        d = (v3->z + v2->z + v1->z + v0->z) >> 2;
        ctx->depth = d;
        d = ctx->bias + (d >> shift);
        ctx->depth = d;
        if (d < near_z || d >= far_z)
            continue;
        col = *(u32 *)(idx + 6);
        if (((mode & 0x10) >> 4) | ((u8 *)&col)[3])
            p->flags |= 0x40000;
        else
            p->flags &= ~0x40000;
        ((u8 *)&col)[3] = 0x80;
        g_48871c[6] = col;
        *(u32 *)&p->v[0] = *(u32 *)&v0->x;
        *(u32 *)&p->v[1] = *(u32 *)&v1->x;
        *(u32 *)&p->v[2] = *(u32 *)&v3->x;
        *(u32 *)&p->v[3] = *(u32 *)&v2->x;
        flags = p->flags & ~0x100;
        p->flags = flags;
        if (g_49a83c != 2) {
            ca = (p->v[0].x >= 0) + (p->v[1].x >= 0) + (p->v[2].x >= 0) + (p->v[3].x >= 0);
            if (!ca)
                continue;
            cb = (p->v[0].y >= 0) + (p->v[1].y >= 0) + (p->v[2].y >= 0) + (p->v[3].y >= 0);
            if (!cb)
                continue;
            cc = (p->v[0].x <= g_49a84c) + (p->v[1].x <= g_49a84c) + (p->v[2].x <= g_49a84c) + (p->v[3].x <= g_49a84c);
            if (!cc)
                continue;
            cd = (p->v[0].y <= g_49a858) + (p->v[1].y <= g_49a858) + (p->v[2].y <= g_49a858) + (p->v[3].y <= g_49a858);
            if (!cd)
                continue;
            if (ca + cb + cc + cd != 16)
                p->flags = flags | 0x100;
        }
        p->z[0] = v0->z;
        p->z[1] = v1->z;
        p->z[2] = v3->z;
        p->z[3] = v2->z;
        if (!(mode & 0x20)) {
            if ((mode & 2) && (mode & 4) && back) {
                n = (s16 *)(norms + idx[4] * 8);
                neg[0] = -n[0];
                neg[1] = -n[1];
                neg[2] = -n[2];
                g_48871c[0] = *(u32 *)&neg[0];
                g_48871c[1] = *(u32 *)&neg[2];
            } else {
                g_48871c[0] = *(u32 *)(norms + idx[4] * 8);
                g_48871c[1] = *(u32 *)(norms + idx[4] * 8 + 4);
            }
            if (lit) {
                k = (g_488720[0x1b] * (s32)v3->field_00 + g_488720[0x1c]) >> 12;
                if (k >= 0xfff)
                    k = 0xfff;
                if (k <= 0)
                    k = 0;
                g_48871c[8] = k;
                Func_448dd0();
            } else {
                Func_449960();
            }
            p->color = g_48871c[0x16];
        } else {
            p->color = col;
        }
        Func_44ce30(ot + ctx->depth, p);
    }
    ctx->out = (WIRETRI *)p;
    ctx->idx = idx;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_465140_0[1], pad_465140_1[1], pad_465140_2[1];

/* Adds the front-facing lit quads of a face list to the depth-sorted list;
 * depth cueing only applies past depth g_49aa60. */
/* FUNCTION 0x00465140 */
void MRDisplayMeshPolys_F4_465140(u32 a, u8 *norms, u16 *idx, QUAD4F *p, DRAWCTX *ctx, s32 lit)
{
    s32 clip;
    s32 ca;
    s32 k;
    s32 near_z;
    u32 shift;
    SCRVTX *v0;
    SCRVTX *v1;
    SCRVTX *v2;
    SCRVTX *v3;
    u32 col;
    s32 far_z;
    s32 cc;
    QUAD4F *q;
    s32 cd;
    u32 *ot;
    u32 flags;
    s32 cb;
    u32 count;
    s32 area;
    s32 area2;

    ot = ctx->ot;
    shift = ctx->shift;
    far_z = ctx->far_z;
    near_z = ctx->near_z;
    q = p;
    count = idx[-1];
    for (; count--; q++, idx += 8, ctx->left--) {
        s32 d;

        v0 = &g_49b570[idx[0]];
        v1 = &g_49b570[idx[1]];
        v2 = &g_49b570[idx[2]];
        v3 = &g_49b570[idx[3]];
        area = v0->y * (v3->x - v1->x) + (v1->y - v3->y) * v0->x - v3->x * v1->y + v1->x * v3->y;
        if (area <= 0) {
            area2 = v2->y * (v1->x - v3->x) + (v2->x - v1->x) * v3->y + (v3->x - v2->x) * v1->y;
            if (area2 < 0)
                continue;
        }
        d = (v3->z + v2->z + v1->z + v0->z) >> 2;
        ctx->depth = d;
        d = ctx->bias + (d >> shift);
        ctx->depth = d;
        if (d < near_z || d >= far_z)
            continue;
        col = *(u32 *)(idx + 6);
        if (((u8 *)&col)[3])
            q->flags |= 0x40000;
        else
            q->flags &= ~0x40000;
        ((u8 *)&col)[3] = 0x80;
        g_48871c[6] = col;
        *(u32 *)&q->v[0] = *(u32 *)&v0->x;
        *(u32 *)&q->v[1] = *(u32 *)&v1->x;
        *(u32 *)&q->v[2] = *(u32 *)&v3->x;
        *(u32 *)&q->v[3] = *(u32 *)&v2->x;
        flags = q->flags & ~0x100;
        q->flags = flags;
        if (g_49a83c != 2) {
            ca = (q->v[0].x >= 0) + (q->v[1].x >= 0) + (q->v[2].x >= 0) + (q->v[3].x >= 0);
            if (!ca)
                continue;
            cb = (q->v[0].y >= 0) + (q->v[1].y >= 0) + (q->v[2].y >= 0) + (q->v[3].y >= 0);
            if (!cb)
                continue;
            cc = (q->v[0].x <= g_49a84c) + (q->v[1].x <= g_49a84c) + (q->v[2].x <= g_49a84c) + (q->v[3].x <= g_49a84c);
            if (!cc)
                continue;
            cd = (q->v[0].y <= g_49a858) + (q->v[1].y <= g_49a858) + (q->v[2].y <= g_49a858) + (q->v[3].y <= g_49a858);
            if (!cd)
                continue;
            clip = ca + cb + cc + cd;
            if (clip != 16)
                q->flags = flags | 0x100;
        }
        q->z[0] = v0->z;
        q->z[1] = v1->z;
        q->z[2] = v3->z;
        q->z[3] = v2->z;
        g_48871c[0] = *(u32 *)(norms + idx[4] * 8);
        g_48871c[1] = *(u32 *)(norms + idx[4] * 8 + 4);
        if (lit && v1->z > (s16)g_49aa60) {
            k = (g_488720[0x1b] * (s32)v3->field_00 + g_488720[0x1c]) >> 12;
            if (k >= 0xfff)
                k = 0xfff;
            if (k <= 0)
                k = 0;
            g_48871c[8] = k;
            Func_448dd0();
        } else {
            Func_449960();
        }
        q->color = g_48871c[0x16];
        Func_44ce30(ot + ctx->depth, q);
    }
    ctx->out = (WIRETRI *)q;
    ctx->idx = idx;
}

/* Like MRDisplayMeshPolys_F3_465960 with draw flags: 2 draws back faces (4 also flips their
 * normal), 0x10 forces the 0x40000 packet flag, 0x20 skips lighting. */
/* FUNCTION 0x00465540 */
void MRSpecialDisplayMeshPolys_F3_465540(u32 a, u8 *norms, u16 *idx, TRI3 *p, DRAWCTX *ctx, s32 lit, u32 mode)
{
    u32 count;
    u32 *ot;
    s32 cb;
    s32 face;
    s16 neg[4];
    s32 near_z;
    s32 far_z;
    u32 col;
    s32 cc;
    s32 d;
    s32 k;
    u16 *rec;
    u32 flags;
    s16 *n;
    s32 ca;
    u32 shift;
    SCRVTX *v0;
    SCRVTX *v1;
    SCRVTX *v2;
    s32 cd;

    ot = ctx->ot;
    shift = ctx->shift;
    far_z = ctx->far_z;
    near_z = ctx->near_z;
    rec = idx;
    count = rec[-1];
    for (; count--; p++, rec += 6, ctx->left--) {
        v0 = &g_49b570[rec[0]];
        v1 = &g_49b570[rec[1]];
        v2 = &g_49b570[rec[2]];
        face = v0->y * (v2->x - v1->x) + v2->y * (v1->x - v0->x) + v1->y * (v0->x - v2->x);
        if (!(mode & 2) && face <= 0)
            continue;
        col = *(u32 *)(rec + 4);
        if (((mode & 0x10) >> 4) | ((u8 *)&col)[3])
            p->flags |= 0x40000;
        else
            p->flags &= ~0x40000;
        ((u8 *)&col)[3] = 0x80;
        g_48871c[6] = col;
        d = (v1->z + v2->z + v0->z) * 0x5555 >> 16;
        ctx->depth = d;
        d = ctx->bias + (d >> shift);
        ctx->depth = d;
        if (d < near_z || d >= far_z)
            continue;
        *(u32 *)&p->v[0] = *(u32 *)&v0->x;
        *(u32 *)&p->v[1] = *(u32 *)&v1->x;
        *(u32 *)&p->v[2] = *(u32 *)&v2->x;
        flags = p->flags & ~0x100;
        p->flags = flags;
        if (g_49a83c != 2) {
            ca = (p->v[0].x >= 0) + (p->v[1].x >= 0) + (p->v[2].x >= 0);
            if (!ca)
                continue;
            cb = (p->v[0].y >= 0) + (p->v[1].y >= 0) + (p->v[2].y >= 0);
            if (!cb)
                continue;
            cc = (p->v[0].x <= g_49a84c) + (p->v[1].x <= g_49a84c) + (p->v[2].x <= g_49a84c);
            if (!cc)
                continue;
            cd = (p->v[0].y <= g_49a858) + (p->v[1].y <= g_49a858) + (p->v[2].y <= g_49a858);
            if (!cd)
                continue;
            if (ca + cb + cc + cd != 12)
                p->flags = flags | 0x100;
        }
        p->z[0] = v0->z;
        p->z[1] = v1->z;
        p->z[2] = v2->z;
        if (!(mode & 0x20)) {
            if ((mode & 2) && (mode & 4) && face <= 0) {
                n = (s16 *)(norms + rec[3] * 8);
                neg[0] = -n[0];
                neg[1] = -n[1];
                neg[2] = -n[2];
                g_48871c[0] = *(u32 *)&neg[0];
                g_48871c[1] = *(u32 *)&neg[2];
            } else {
                g_48871c[0] = *(u32 *)(norms + rec[3] * 8);
                g_48871c[1] = *(u32 *)(norms + rec[3] * 8 + 4);
            }
            if (lit) {
                k = (g_488720[0x1b] * (s32)v2->field_00 + g_488720[0x1c]) >> 12;
                if (k >= 0xfff)
                    k = 0xfff;
                if (k <= 0)
                    k = 0;
                g_48871c[8] = k;
                Func_448dd0();
            } else {
                Func_449960();
            }
            p->field_08 = g_48871c[0x16];
        } else {
            p->field_08 = col;
        }
        Func_44ce30(ot + ctx->depth, p);
    }
    ctx->out = (WIRETRI *)p;
    ctx->idx = rec;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_465960_0[1];

/* Adds the front-facing lit triangles of a face list to the depth-sorted list:
 * loads the face normals into the lighting registers and lights them, with
 * depth cueing when lit is set. */
/* FUNCTION 0x00465960 */
void MRDisplayMeshPolys_F3_465960(u32 a, u8 *norms, u16 *idx, TRI3 *p, DRAWCTX *ctx, s32 lit)
{
    SCRVTX *v0;
    SCRVTX *v1;
    u32 *ot;
    SCRVTX *v2;
    u32 count;
    u32 col;
    s32 ca;
    s32 cb;
    s32 cc;
    s32 k;
    s32 near_z;
    s32 cd;
    s32 d;
    s32 far_z;
    u16 *rec;
    u32 flags;
    TRI3 *q;
    u32 shift;

    ot = ctx->ot;
    shift = ctx->shift;
    far_z = ctx->far_z;
    near_z = ctx->near_z;
    q = p;
    rec = idx;
    count = rec[-1];
    for (; count--; q++, rec += 6, ctx->left--) {
        v0 = &g_49b570[rec[0]];
        v1 = &g_49b570[rec[1]];
        v2 = &g_49b570[rec[2]];
        if (v2->y * (v1->x - v0->x) + v1->y * (v0->x - v2->x) + v0->y * (v2->x - v1->x) <= 0)
            continue;
        col = *(u32 *)(rec + 4);
        if (((u8 *)&col)[3])
            q->flags |= 0x40000;
        else
            q->flags &= ~0x40000;
        ((u8 *)&col)[3] = 0x80;
        g_48871c[6] = col;
        d = (v1->z + v2->z + v0->z) * 0x5555 >> 16;
        ctx->depth = d;
        d = ctx->bias + (d >> shift);
        ctx->depth = d;
        if (d < near_z || d >= far_z)
            continue;
        *(u32 *)&q->v[0] = *(u32 *)&v0->x;
        *(u32 *)&q->v[1] = *(u32 *)&v1->x;
        *(u32 *)&q->v[2] = *(u32 *)&v2->x;
        flags = q->flags & ~0x100;
        q->flags = flags;
        if (g_49a83c != 2) {
            ca = (q->v[0].x >= 0) + (q->v[1].x >= 0) + (q->v[2].x >= 0);
            if (!ca)
                continue;
            cb = (q->v[0].y >= 0) + (q->v[1].y >= 0) + (q->v[2].y >= 0);
            if (!cb)
                continue;
            cc = (q->v[0].x <= g_49a84c) + (q->v[1].x <= g_49a84c) + (q->v[2].x <= g_49a84c);
            if (!cc)
                continue;
            cd = (q->v[0].y <= g_49a858) + (q->v[1].y <= g_49a858) + (q->v[2].y <= g_49a858);
            if (!cd)
                continue;
            if (ca + cb + cc + cd != 12)
                q->flags = flags | 0x100;
        }
        q->z[0] = v0->z;
        q->z[1] = v1->z;
        q->z[2] = v2->z;
        g_48871c[0] = *(u32 *)(norms + rec[3] * 8);
        g_48871c[1] = *(u32 *)(norms + rec[3] * 8 + 4);
        if (lit) {
            k = (g_488720[0x1b] * (s32)v2->field_00 + g_488720[0x1c]) >> 12;
            if (k >= 0xfff)
                k = 0xfff;
            if (k <= 0)
                k = 0;
            g_48871c[8] = k;
            Func_448dd0();
        } else {
            Func_449960();
        }
        q->field_08 = g_48871c[0x16];
        Func_44ce30(ot + ctx->depth, q);
    }
    ctx->out = (WIRETRI *)q;
    ctx->idx = rec;
}
