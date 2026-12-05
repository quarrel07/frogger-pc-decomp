/* CL_FLAGS: /Ox /G5 */
/* FROGGER.EXE, functions 0x4485c0 to 0x44ba40: the software version of
 * the PlayStation's geometry coprocessor (GTE). */
#include <stddef.h>
#include "frogger.h"

typedef struct VEC {
    s32 vx;
    s32 vy;
    s32 vz;
} VEC;

typedef struct SVEC {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVEC;

typedef struct MATRIX {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

/* The data registers. */
typedef struct GTE_DATA {
    SVEC v[3];
    u8 rgb[4];
    u32 otz;
    s32 ir0;
    s32 ir1;
    s32 ir2;
    s32 ir3;
    s16 sx0;
    s16 sy0;
    s16 sx1;
    s16 sy1;
    s16 sx2;
    s16 sy2;
    s32 sxyp;
    u32 sz0;
    u32 sz1;
    u32 sz2;
    u32 sz3;
    u32 rgb0;
    u32 rgb1;
    u32 rgb2;
    u32 pad_5c;
    s32 mac0;
    s32 mac1;
    s32 mac2;
    s32 mac3;
} GTE_DATA;

/* The control registers. */
typedef struct GTE_CTRL {
    MATRIX rot;
    MATRIX light; /* t: the background color */
    MATRIX color; /* t: the far color */
    s32 ofx;
    s32 ofy;
    s32 h;
    s32 dqa;
    s32 dqb;
    s32 zsf3;
    s32 zsf4;
    s32 flag;
} GTE_CTRL;

/* Projected vertex: scale, screen position and depth. */
typedef struct PROJ {
    s32 q;
    s16 sx;
    s16 sy;
    u16 sz;
    u16 pad[3];
} PROJ;

/* Unused names: they keep the next functions identical. */
typedef char pad_4485c0_0[1], pad_4485c0_1[1], pad_4485c0_2[1], pad_4485c0_3[1],
    pad_4485c0_4[1], pad_4485c0_5[1], pad_4485c0_6[1], pad_4485c0_7[1],
    pad_4485c0_8[1], pad_4485c0_9[1], pad_4485c0_10[1], pad_4485c0_11[1];

/* These point into the registers. */
extern PTR32(GTE_CTRL) g_488720;
extern PTR32(GTE_DATA) g_48871c;
extern PTR32(VEC) g_488730;    /* translation */
extern PTR32(MATRIX) g_488724; /* rotation */
extern PTR32(MATRIX) g_488728; /* light directions */
extern PTR32(MATRIX) g_48872c; /* light colors */
extern PTR32(SVEC) g_488734;   /* vertex or normal 0 */
extern PTR32(SVEC) g_488738;   /* 1 */
extern PTR32(SVEC) g_48873c;   /* 2 */
extern PTR32(VEC) g_488740;    /* ir1 to ir3 */
extern PTR32(u8) g_488744;     /* primary color and code */
extern PTR32(u8) g_488748;     /* color output 0 */
extern PTR32(u8) g_48874c;     /* 1 */
extern PTR32(u8) g_488750;     /* 2 */

extern PROJ g_49b570[];
extern s32 g_4ab5f0;

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* dst = v, kept between lo and hi, through the local t. */
#define CLAMP(dst, v, lo, hi) \
    t = v;                    \
    t = MIN(t, hi);           \
    t = MAX(t, lo);           \
    dst = t

/* One row of a matrix times a vector. */
#define ROW(mat, i, x, y, z) \
    (((mat)->m[i][0] * (x) + (mat)->m[i][1] * (y) + (mat)->m[i][2] * (z)) >> 12)

/* Rotate and move a vertex. */
#define TRANSFORM(x, y, z, v)                                       \
    x = ROW(g_488724, 0, (v)->vx, (v)->vy, (v)->vz) + g_488730->vx; \
    y = ROW(g_488724, 1, (v)->vx, (v)->vy, (v)->vz) + g_488730->vy; \
    z = ROW(g_488724, 2, (v)->vx, (v)->vy, (v)->vz) + g_488730->vz

/* The perspective scale q = h / z with 16 fraction bits, 1 at most, then the
 * position on the screen, sx and sy. */
#define PROJECTION(q, z)                            \
    if (g_488720->h > (z))                          \
        q = 0x10000;                                \
    else                                            \
        q = (g_488720->h << 16) / (z);              \
    sx = (g_48871c->ir1 * q + g_488720->ofx) >> 16; \
    sy = (g_48871c->ir2 * q + g_488720->ofy) >> 16

/* l1 to l3: the light of the three light sources on a normal. */
#define LIGHT(v)                                                       \
    CLAMP(l1, ROW(g_488728, 0, (v)->vx, (v)->vy, (v)->vz), 0, 0x7fff); \
    CLAMP(l2, ROW(g_488728, 1, (v)->vx, (v)->vy, (v)->vz), 0, 0x7fff); \
    CLAMP(l3, ROW(g_488728, 2, (v)->vx, (v)->vy, (v)->vz), 0, 0x7fff)

/* One color of that light, with the background color. */
#define LIGHT_COLOR(i, x, y, z) (ROW(g_48872c, i, x, y, z) + g_488720->light.t[i])

/* Blend a color toward the far color by the depth ir0. */
#define DEPTH_CUE(d, c, i)                                               \
    CLAMP(d, ((g_488720->color.t[i] << 8) - (c)) >> 8, -0x8000, 0x7fff); \
    d = (((d * ir0) >> 4) + (c)) >> 12

/* Write a color. */
#define PUT_COLOR(out, r, g, b)  \
    CLAMP((out)[0], r, 0, 0xff); \
    CLAMP((out)[1], g, 0, 0xff); \
    CLAMP((out)[2], b, 0, 0xff); \
    (out)[3] = g_488744[3]

/* The newest color goes to rgb2. */
#define PUSH_COLORS()                \
    g_48871c->rgb0 = g_48871c->rgb1; \
    g_48871c->rgb1 = g_48871c->rgb2

/* Write a vector to mac1 to mac3 and, clamped, to ir1 to ir3. */
#define PUT_VECTOR(x, y, z)                   \
    g_48871c->mac1 = x;                       \
    g_48871c->mac2 = y;                       \
    g_48871c->mac3 = z;                       \
    CLAMP(g_48871c->ir1, x, -0x8000, 0x7fff); \
    CLAMP(g_48871c->ir2, y, -0x8000, 0x7fff); \
    CLAMP(g_48871c->ir3, z, -0x8000, 0x7fff)

/* One value of the matrix diagonal: these registers hold it in 32 bits. */
#define DIAG(i) (*(s32 *)&g_488720->rot.m[i][i])

/* Keep v between lo and hi. */
#define LIMIT(v, lo, hi) \
    v = MIN(v, hi);      \
    v = MAX(v, lo)

/* Set the projection and the depth scales. */
/* FUNCTION 0x004485c0 */
void Func_4485c0(void)
{
    g_488720->zsf3 = 0x555;
    g_488720->zsf4 = 0x400;
    g_488720->h = 0x3e8;
    g_488720->dqa = -0x1062;
    g_488720->dqb = 0x1400000;
}

/* RTPS: rotate, move and project a vertex. */
/* FUNCTION 0x00448600 */
void Func_448600(void)
{
    s32 x, y, z, sx, sy, p, q, t;

    TRANSFORM(x, y, z, g_488734);
    CLAMP(g_48871c->ir1, x, -0x8000, 0x7fff);
    CLAMP(g_48871c->ir2, y, -0x8000, 0x7fff);
    CLAMP(g_48871c->ir3, z, -0x8000, 0x7fff);
    g_48871c->sz0 = g_48871c->sz1;
    g_48871c->sz1 = g_48871c->sz2;
    g_48871c->sz2 = g_48871c->sz3;
    CLAMP(g_48871c->sz3, z, 0, 0xffff);
    PROJECTION(q, g_48871c->sz3);
    p = (g_488720->dqa * q + g_488720->dqb) >> 12;
    CLAMP(g_48871c->ir0, p, 0, 0xfff);
    *(s32 *)&g_48871c->sx0 = *(s32 *)&g_48871c->sx1;
    *(s32 *)&g_48871c->sx1 = *(s32 *)&g_48871c->sx2;
    CLAMP(g_48871c->sx2, sx, -0x400, 0x3ff);
    CLAMP(g_48871c->sy2, sy, -0x400, 0x3ff);
    g_48871c->mac0 = p;
    g_48871c->mac1 = x;
    g_48871c->mac2 = y;
    g_48871c->mac3 = z;
}

/* RTPT: rotate, move and project three vertices. vx, vy and vz are not used. */
/* FUNCTION 0x00448860 */
void Func_448860(void)
{
    s32 x, y, z, sx, sy, p, q, t, vx, vy, vz;

    g_48871c->sz0 = g_48871c->sz3;
    TRANSFORM(x, y, z, g_488734);
    CLAMP(g_48871c->ir1, x, -0x8000, 0x7fff);
    CLAMP(g_48871c->ir2, y, -0x8000, 0x7fff);
    CLAMP(g_48871c->sz1, z, 0, 0xffff);
    PROJECTION(q, g_48871c->sz1);
    CLAMP(g_48871c->sx0, sx, -0x400, 0x3ff);
    CLAMP(g_48871c->sy0, sy, -0x400, 0x3ff);

    TRANSFORM(x, y, z, g_488738);
    CLAMP(g_48871c->ir1, x, -0x8000, 0x7fff);
    CLAMP(g_48871c->ir2, y, -0x8000, 0x7fff);
    CLAMP(g_48871c->sz2, z, 0, 0xffff);
    PROJECTION(q, g_48871c->sz2);
    CLAMP(g_48871c->sx1, sx, -0x400, 0x3ff);
    CLAMP(g_48871c->sy1, sy, -0x400, 0x3ff);

    TRANSFORM(x, y, z, g_48873c);
    CLAMP(g_48871c->ir1, x, -0x8000, 0x7fff);
    CLAMP(g_48871c->ir2, y, -0x8000, 0x7fff);
    CLAMP(g_48871c->ir3, z, -0x8000, 0x7fff);
    CLAMP(g_48871c->sz3, z, 0, 0xffff);
    PROJECTION(q, g_48871c->sz3);
    p = (g_488720->dqa * q + g_488720->dqb) >> 12;
    CLAMP(g_48871c->ir0, p, 0, 0xfff);
    CLAMP(g_48871c->sx2, sx, -0x400, 0x3ff);
    CLAMP(g_48871c->sy2, sy, -0x400, 0x3ff);
    g_48871c->mac0 = p;
    g_48871c->mac1 = x;
    g_48871c->mac2 = y;
    g_48871c->mac3 = z;
    /* needs a readable rewrite: the unused locals vx, vy and vz */
}

/* NCDS: light a normal, with depth cueing. */
/* FUNCTION 0x00448dd0 */
void Func_448dd0(void)
{
    s32 r, g, b, ir0, l1, l2, l3, rr, gg, bb, t;

    LIGHT(g_488734);
    CLAMP(r, LIGHT_COLOR(0, l1, l2, l3), 0, 0x7fff);
    r = r * g_488744[0];
    CLAMP(g, LIGHT_COLOR(1, l1, l2, l3), 0, 0x7fff);
    g = g * g_488744[1];
    CLAMP(b, LIGHT_COLOR(2, l1, l2, l3), 0, 0x7fff);
    b = b * g_488744[2];
    ir0 = g_48871c->ir0;
    DEPTH_CUE(rr, r, 0);
    DEPTH_CUE(gg, g, 1);
    DEPTH_CUE(bb, b, 2);
    PUSH_COLORS();
    PUT_COLOR(g_488750, rr, gg, bb);
}

/* NCDT: light three normals, with depth cueing. */
/* FUNCTION 0x004490c0 */
void Func_4490c0(void)
{
    s32 l1, l2, l3, r, g, b, ir0, t, rr, gg, bb;

    LIGHT(g_488734);
    CLAMP(r, LIGHT_COLOR(0, l1, l2, l3), 0, 0x7fff);
    r = r * g_488744[0];
    CLAMP(g, LIGHT_COLOR(1, l1, l2, l3), 0, 0x7fff);
    g = g * g_488744[1];
    CLAMP(b, LIGHT_COLOR(2, l1, l2, l3), 0, 0x7fff);
    b = b * g_488744[2];
    ir0 = g_48871c->ir0;
    DEPTH_CUE(rr, r, 0);
    DEPTH_CUE(gg, g, 1);
    DEPTH_CUE(bb, b, 2);
    PUT_COLOR(g_488748, rr, gg, bb);

    LIGHT(g_488738);
    CLAMP(r, LIGHT_COLOR(0, l1, l2, l3), 0, 0x7fff);
    r = r * g_488744[0];
    CLAMP(g, LIGHT_COLOR(1, l1, l2, l3), 0, 0x7fff);
    g = g * g_488744[1];
    CLAMP(b, LIGHT_COLOR(2, l1, l2, l3), 0, 0x7fff);
    b = b * g_488744[2];
    ir0 = g_48871c->ir0;
    DEPTH_CUE(rr, r, 0);
    DEPTH_CUE(gg, g, 1);
    DEPTH_CUE(bb, b, 2);
    PUT_COLOR(g_48874c, rr, gg, bb);

    LIGHT(g_48873c);
    CLAMP(r, LIGHT_COLOR(0, l1, l2, l3), 0, 0x7fff);
    r = r * g_488744[0];
    CLAMP(g, LIGHT_COLOR(1, l1, l2, l3), 0, 0x7fff);
    g = g * g_488744[1];
    CLAMP(b, LIGHT_COLOR(2, l1, l2, l3), 0, 0x7fff);
    b = b * g_488744[2];
    ir0 = g_48871c->ir0;
    DEPTH_CUE(rr, r, 0);
    DEPTH_CUE(gg, g, 1);
    DEPTH_CUE(bb, b, 2);
    PUT_COLOR(g_488750, rr, gg, bb);
}

/* NCCS: light a normal. */
/* FUNCTION 0x00449960 */
void Func_449960(void)
{
    s32 g, b, l1, l2, l3, r, t;

    LIGHT(g_488734);
    CLAMP(r, LIGHT_COLOR(0, l1, l2, l3), 0, 0x7fff);
    r = (r * g_488744[0]) >> 12;
    CLAMP(g, LIGHT_COLOR(1, l1, l2, l3), 0, 0x7fff);
    g = (g * g_488744[1]) >> 12;
    CLAMP(b, LIGHT_COLOR(2, l1, l2, l3), 0, 0x7fff);
    b = (b * g_488744[2]) >> 12;
    PUSH_COLORS();
    PUT_COLOR(g_488750, r, g, b);
}

/* Unused names: they keep the next functions identical. */
typedef char pad_449ba0_0[1], pad_449ba0_1[1], pad_449ba0_2[1], pad_449ba0_3[1],
    pad_449ba0_4[1];

/* NCCT: light three normals. */
/* FUNCTION 0x00449ba0 */
void Func_449ba0(void)
{
    s32 r, g, b, t, l1, l2, l3;

    LIGHT(g_488734);
    CLAMP(r, LIGHT_COLOR(0, l1, l2, l3), 0, 0x7fff);
    r = (r * g_488744[0]) >> 12;
    CLAMP(g, LIGHT_COLOR(1, l1, l2, l3), 0, 0x7fff);
    g = (g * g_488744[1]) >> 12;
    CLAMP(b, LIGHT_COLOR(2, l1, l2, l3), 0, 0x7fff);
    b = (b * g_488744[2]) >> 12;
    PUT_COLOR(g_488748, r, g, b);

    LIGHT(g_488738);
    CLAMP(r, LIGHT_COLOR(0, l1, l2, l3), 0, 0x7fff);
    r = (r * g_488744[0]) >> 12;
    CLAMP(g, LIGHT_COLOR(1, l1, l2, l3), 0, 0x7fff);
    g = (g * g_488744[1]) >> 12;
    CLAMP(b, LIGHT_COLOR(2, l1, l2, l3), 0, 0x7fff);
    b = (b * g_488744[2]) >> 12;
    PUT_COLOR(g_48874c, r, g, b);

    LIGHT(g_48873c);
    CLAMP(r, LIGHT_COLOR(0, l1, l2, l3), 0, 0x7fff);
    r = (r * g_488744[0]) >> 12;
    CLAMP(g, LIGHT_COLOR(1, l1, l2, l3), 0, 0x7fff);
    g = (g * g_488744[1]) >> 12;
    CLAMP(b, LIGHT_COLOR(2, l1, l2, l3), 0, 0x7fff);
    b = (b * g_488744[2]) >> 12;
    PUT_COLOR(g_488750, r, g, b);
}

/* CDP: color from the light in ir1 to ir3, with depth cueing. */
/* FUNCTION 0x0044a210 */
void Func_44a210(void)
{
    s32 rr, gg, bb, r, g, b, ir0, t;

    CLAMP(r, LIGHT_COLOR(0, g_488740->vx, g_488740->vy, g_488740->vz), 0, 0x7fff);
    r = r * g_488744[0];
    CLAMP(g, LIGHT_COLOR(1, g_488740->vx, g_488740->vy, g_488740->vz), 0, 0x7fff);
    g = g * g_488744[1];
    CLAMP(b, LIGHT_COLOR(2, g_488740->vx, g_488740->vy, g_488740->vz), 0, 0x7fff);
    b = b * g_488744[2];
    ir0 = g_48871c->ir0;
    DEPTH_CUE(rr, r, 0);
    DEPTH_CUE(gg, g, 1);
    DEPTH_CUE(bb, b, 2);
    PUSH_COLORS();
    PUT_COLOR(g_488750, rr, gg, bb);
}

/* CC: color from the light in ir1 to ir3. l1, l2 and l3 are not used. */
/* FUNCTION 0x0044a460 */
void Func_44a460(void)
{
    s32 l1, l2, l3, r, g, b, t;

    CLAMP(r, LIGHT_COLOR(0, g_488740->vx, g_488740->vy, g_488740->vz), 0, 0x7fff);
    r = (r * g_488744[0]) >> 12;
    CLAMP(g, LIGHT_COLOR(1, g_488740->vx, g_488740->vy, g_488740->vz), 0, 0x7fff);
    g = (g * g_488744[1]) >> 12;
    CLAMP(b, LIGHT_COLOR(2, g_488740->vx, g_488740->vy, g_488740->vz), 0, 0x7fff);
    b = (b * g_488744[2]) >> 12;
    PUSH_COLORS();
    PUT_COLOR(g_488750, r, g, b);
    /* needs a readable rewrite: the unused locals l1, l2 and l3 */
}

/* NCS: light a normal, without the primary color. */
/* FUNCTION 0x0044a610 */
void Func_44a610(void)
{
    s32 l1, l2, l3, r, g, b, t;

    LIGHT(g_488734);
    r = LIGHT_COLOR(0, l1, l2, l3);
    g = LIGHT_COLOR(1, l1, l2, l3);
    b = LIGHT_COLOR(2, l1, l2, l3);
    PUSH_COLORS();
    PUT_COLOR(g_488750, r, g, b);
}

/* Unused names: they keep the next functions identical. */
typedef char pad_44a7e0_0[1], pad_44a7e0_1[1];

/* NCT: light three normals, without the primary color. */
/* FUNCTION 0x0044a7e0 */
void Func_44a7e0(void)
{
    s32 l1, l2, l3, r, g, b, t;

    LIGHT(g_488734);
    r = LIGHT_COLOR(0, l1, l2, l3);
    g = LIGHT_COLOR(1, l1, l2, l3);
    b = LIGHT_COLOR(2, l1, l2, l3);
    PUT_COLOR(g_488748, r, g, b);

    LIGHT(g_488738);
    r = LIGHT_COLOR(0, l1, l2, l3);
    g = LIGHT_COLOR(1, l1, l2, l3);
    b = LIGHT_COLOR(2, l1, l2, l3);
    PUT_COLOR(g_48874c, r, g, b);

    LIGHT(g_48873c);
    r = LIGHT_COLOR(0, l1, l2, l3);
    g = LIGHT_COLOR(1, l1, l2, l3);
    b = LIGHT_COLOR(2, l1, l2, l3);
    PUT_COLOR(g_488750, r, g, b);
}

/* DCPL: the primary color times the light, with depth cueing. */
/* FUNCTION 0x0044acf0 */
void Func_44acf0(void)
{
    s32 ir0, rr, gg, bb, r, g, b, t;

    r = g_488744[0] * g_488740->vx;
    g = g_488744[1] * g_488740->vy;
    b = g_488744[2] * g_488740->vz;
    ir0 = g_48871c->ir0;
    DEPTH_CUE(rr, r, 0);
    DEPTH_CUE(gg, g, 1);
    DEPTH_CUE(bb, b, 2);
    PUSH_COLORS();
    PUT_COLOR(g_488750, rr, gg, bb);
}

/* DPCS: depth cueing of the primary color. */
/* FUNCTION 0x0044ae60 */
void Func_44ae60(void)
{
    s32 ir0, rr, gg, bb, r, g, b, t;

    r = g_488744[0] << 12;
    g = g_488744[1] << 12;
    b = g_488744[2] << 12;
    ir0 = g_48871c->ir0;
    DEPTH_CUE(rr, r, 0);
    DEPTH_CUE(gg, g, 1);
    DEPTH_CUE(bb, b, 2);
    PUSH_COLORS();
    PUT_COLOR(g_488750, rr, gg, bb);
}

/* DPCT: depth cueing of the primary color, three times. */
/* FUNCTION 0x0044afb0 */
void Func_44afb0(void)
{
    s32 ir0, rr, gg, bb, r, g, b, t;

    r = g_488744[0] << 12;
    g = g_488744[1] << 12;
    b = g_488744[2] << 12;
    ir0 = g_48871c->ir0;
    DEPTH_CUE(rr, r, 0);
    DEPTH_CUE(gg, g, 1);
    DEPTH_CUE(bb, b, 2);
    PUT_COLOR(g_488748, rr, gg, bb);

    r = g_488744[0] << 12;
    g = g_488744[1] << 12;
    b = g_488744[2] << 12;
    ir0 = g_48871c->ir0;
    DEPTH_CUE(rr, r, 0);
    DEPTH_CUE(gg, g, 1);
    DEPTH_CUE(bb, b, 2);
    PUT_COLOR(g_48874c, rr, gg, bb);

    r = g_488744[0] << 12;
    g = g_488744[1] << 12;
    b = g_488744[2] << 12;
    ir0 = g_48871c->ir0;
    DEPTH_CUE(rr, r, 0);
    DEPTH_CUE(gg, g, 1);
    DEPTH_CUE(bb, b, 2);
    PUT_COLOR(g_488750, rr, gg, bb);
}

/* OP: outer product of a vector with the matrix diagonal. */
/* FUNCTION 0x0044b340 */
void Func_44b340(void)
{
    s32 x, y, z;

    x = DIAG(1) * g_488740->vz - DIAG(2) * g_488740->vy;
    y = DIAG(2) * g_488740->vx - DIAG(0) * g_488740->vz;
    z = DIAG(0) * g_488740->vy - DIAG(1) * g_488740->vx;
    g_48871c->mac1 = x;
    g_48871c->mac2 = y;
    g_48871c->mac3 = z;
    LIMIT(x, -0x8000, 0x7fff);
    g_48871c->ir1 = x;
    LIMIT(y, -0x8000, 0x7fff);
    g_48871c->ir2 = y;
    LIMIT(z, -0x8000, 0x7fff);
    g_48871c->ir3 = z;
}

/* OP, with a shift of 12. */
/* FUNCTION 0x0044b410 */
void Func_44b410(void)
{
    s32 x, y, z, t;

    x = ((__int64)(DIAG(1) * g_488740->vz) - DIAG(2) * g_488740->vy) >> 12;
    y = -(((__int64)(DIAG(0) * g_488740->vz) - DIAG(2) * g_488740->vx) >> 12);
    z = ((__int64)(DIAG(0) * g_488740->vy) - DIAG(1) * g_488740->vx) >> 12;
    PUT_VECTOR(x, y, z);
}

/* Rotate and move a vertex. */
/* FUNCTION 0x0044b540 */
void Func_44b540(void)
{
    s32 x, y, z, t;

    TRANSFORM(x, y, z, g_488734);
    PUT_VECTOR(x, y, z);
}

/* Rotate a vertex. */
/* FUNCTION 0x0044b660 */
void Func_44b660(void)
{
    s32 x, y, z, t;

    x = ROW(g_488724, 0, g_488734->vx, g_488734->vy, g_488734->vz);
    y = ROW(g_488724, 1, g_488734->vx, g_488734->vy, g_488734->vz);
    z = ROW(g_488724, 2, g_488734->vx, g_488734->vy, g_488734->vz);
    PUT_VECTOR(x, y, z);
}

/* Rotate, move and project n vertices. vx, vy, vz, x, y and z are not used. */
/* FUNCTION 0x0044b760 */
void __fastcall Func_44b760(SVEC *v, s32 n)
{
    s32 a, b, c, q, sx, sy, t;
    s32 ofx, ofy, h, hs;
    s16 m00, m01, m02, m10, m11, m12, m20, m21, m22;
    s32 tx, ty, tz;
    PROJ *out = g_49b570;
    s32 vx, vy, vz, x, y, z;

    m00 = g_488724->m[0][0];
    m01 = g_488724->m[0][1];
    m02 = g_488724->m[0][2];
    m10 = g_488724->m[1][0];
    m11 = g_488724->m[1][1];
    m12 = g_488724->m[1][2];
    m20 = g_488724->m[2][0];
    m21 = g_488724->m[2][1];
    m22 = g_488724->m[2][2];
    tx = g_488730->vx;
    ty = g_488730->vy;
    tz = g_488730->vz;
    ofx = g_488720->ofx;
    ofy = g_488720->ofy;
    h = g_488720->h;
    g_4ab5f0 = n;
    hs = h << 16;
    while (n != 0) {
        CLAMP(a, ((m00 * v->vx + m01 * v->vy + m02 * v->vz) >> 12) + tx, -0x8000, 0x7fff);
        CLAMP(b, ((m10 * v->vx + m11 * v->vy + m12 * v->vz) >> 12) + ty, -0x8000, 0x7fff);
        CLAMP(c, ((m20 * v->vx + m21 * v->vy + m22 * v->vz) >> 12) + tz, 0, 0xffff);
        if (h > c) {
            q = 0x10000;
            sx = (ofx >> 16) + a;
            sy = (ofy >> 16) + b;
        } else {
            q = hs / c;
            sx = (q * a + ofx) >> 16;
            sy = (q * b + ofy) >> 16;
        }
        CLAMP(out->sx, sx, -0x400, 0x3ff);
        CLAMP(out->sy, sy, -0x400, 0x3ff);
        out->sz = c;
        out->q = q;
        n--;
        v++;
        out++;
    }
    /* needs a readable rewrite: the unused locals vx to z */
}

extern PTR32(s16) g_488758;
extern PTR32(s16) g_48875c;
extern PTR32(s16) g_488754;

/* The port needs ordinary functions: C++ leaves out an unused inline one. */
#ifdef FROGGER_PORT
#define GTE_INLINE
#else
#define GTE_INLINE extern __inline
#endif

/* FUNCTION 0x0044b9e0 */
GTE_INLINE void Func_44b9e0(void)
{
    g_48871c->otz = (u32)(g_48871c->sz1 + g_48871c->sz2 + g_48871c->sz3) / 3;
}

/* FUNCTION 0x0044ba10 */
GTE_INLINE void Func_44ba10(void)
{
    g_48871c->otz = (u32)(g_48871c->sz0 + g_48871c->sz1 + g_48871c->sz2 + g_48871c->sz3) >> 2;
}

/* FUNCTION 0x0044ba40 */
GTE_INLINE void Func_44ba40(void)
{
    g_48871c->mac0 = (g_488758[1] - g_48875c[1]) * g_488754[0] +
                     (g_488754[1] - g_488758[1]) * g_48875c[0] +
                     (g_48875c[1] - g_488754[1]) * g_488758[0];
}
/* ---- Variables ---- */
#ifndef FROGGER_PORT
PROJ g_49b570[4104];
s32 g_4ab5f0;
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u4485c0.h"
PTR32(GTE_DATA) g_48871c = {
#include "48871c.h"
};
PTR32(GTE_CTRL) g_488720 = {
#include "488720.h"
};
PTR32(MATRIX) g_488724 = {
#include "488724.h"
};
PTR32(MATRIX) g_488728 = {
#include "488728.h"
};
PTR32(MATRIX) g_48872c = {
#include "48872c.h"
};
PTR32(VEC) g_488730 = {
#include "488730.h"
};
PTR32(SVEC) g_488734 = {
#include "488734.h"
};
PTR32(SVEC) g_488738 = {
#include "488738.h"
};
PTR32(SVEC) g_48873c = {
#include "48873c.h"
};
PTR32(VEC) g_488740 = {
#include "488740.h"
};
PTR32(u8) g_488744 = {
#include "488744.h"
};
PTR32(u8) g_488748 = {
#include "488748.h"
};
PTR32(u8) g_48874c = {
#include "48874c.h"
};
PTR32(u8) g_488750 = {
#include "488750.h"
};
PTR32(s16) g_488754 = {
#include "488754.h"
};
PTR32(s16) g_488758 = {
#include "488758.h"
};
PTR32(s16) g_48875c = {
#include "48875c.h"
};
#endif
