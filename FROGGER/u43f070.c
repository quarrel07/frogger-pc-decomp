/* FROGGER.EXE, functions 0x43f070 to 0x43fbb0. */
#include <stddef.h>
#include "frogger.h"

/* FUNCTION 0x0043F070 */
void InitialiseGrid_43f070(void)
{
}

typedef struct MAP_CELL {
    u8 count;
    u8 field_01;
    u16 poly;  /* 0x02 */
} MAP_CELL;
extern PTR32(MAP_CELL) g_48acc0;
extern s32 g_48acb4;



/* Unused names: they keep the next functions identical. */
typedef char pad_43f080_0[1], pad_43f080_1[1], pad_43f080_2[1], pad_43f080_3[1];

/* FUNCTION 0x0043F080 */
MAP_CELL *__fastcall GetGridStack_43f080(s32 x, s32 z)
{
    return g_48acc0 + (g_48acb4 * z + x);
}

typedef struct SVECTOR {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct POLY_F4 {
    u32 field_00;
    PTR32(u16) verts;  /* 0x04 */
} POLY_F4;

extern PTR32(SVECTOR) g_Map_vertices_496ff8;
extern s32 g_origin_x_48aca4;
extern s32 g_origin_z_48aca0;

/* FUNCTION 0x0043F0A0 */
void __fastcall GetGridSquareCentre_43f0a0(POLY_F4 *poly, SVECTOR *out)
{
    s32 x;
    s32 z;

    x = out->vx = (g_Map_vertices_496ff8[poly->verts[1]].vx + g_Map_vertices_496ff8[poly->verts[2]].vx +
         g_Map_vertices_496ff8[poly->verts[3]].vx + g_Map_vertices_496ff8[poly->verts[0]].vx) >> 2;
    z = out->vz = (g_Map_vertices_496ff8[poly->verts[1]].vz + g_Map_vertices_496ff8[poly->verts[2]].vz +
         g_Map_vertices_496ff8[poly->verts[3]].vz + g_Map_vertices_496ff8[poly->verts[0]].vz) >> 2;
    out->vx = ((x - g_origin_x_48aca4) & 0xff00) + g_origin_x_48aca4 + 0x80;
    out->vz = ((z - g_origin_z_48aca0) & 0xff00) + g_origin_z_48aca0 + 0x80;
    out->vy = (g_Map_vertices_496ff8[poly->verts[1]].vy + g_Map_vertices_496ff8[poly->verts[2]].vy +
               g_Map_vertices_496ff8[poly->verts[3]].vy + g_Map_vertices_496ff8[poly->verts[0]].vy) >> 2;
}

/* FUNCTION 0x0043F1C0 */
s32 __fastcall GetGridSquareHeight_43f1c0(POLY_F4 *poly)
{
    u16 *v = poly->verts;

    return (g_Map_vertices_496ff8[v[1]].vy + g_Map_vertices_496ff8[v[2]].vy +
            g_Map_vertices_496ff8[v[3]].vy + g_Map_vertices_496ff8[v[0]].vy) >> 2;
}

typedef struct VECTOR {
    s32 vx, vy, vz, pad;
} VECTOR;
void Func_447000(VECTOR *in, VECTOR *out);

void Func_4472c0(VECTOR *a, VECTOR *b, VECTOR *out);

/* FUNCTION 0x0043F210 */
void __fastcall GetGridSquareAverageNormal_43f210(POLY_F4 *poly, VECTOR *out)
{
    VECTOR a;
    VECTOR b;
    VECTOR n1;
    VECTOR n2;
    u16 *v = poly->verts;
    SVECTOR *p0, *p1, *p3, *p2;

    p0 = &g_Map_vertices_496ff8[v[0]];
    p1 = &g_Map_vertices_496ff8[v[1]];
    p2 = &g_Map_vertices_496ff8[v[2]];
    p3 = &g_Map_vertices_496ff8[v[3]];

    b.vx = (p1->vx - p0->vx) * 16;
    b.vy = (p1->vy - p0->vy) * 16;
    b.vz = (p1->vz - p0->vz) * 16;
    a.vx = (p2->vx - p0->vx) * 16;
    a.vy = (p2->vy - p0->vy) * 16;
    a.vz = (p2->vz - p0->vz) * 16;
    Func_4472c0(&a, &b, &n1);
    b.vx = (p1->vx - p3->vx) * 16;
    b.vy = (p1->vy - p3->vy) * 16;
    b.vz = (p1->vz - p3->vz) * 16;
    a.vx = (p2->vx - p3->vx) * 16;
    a.vy = (p2->vy - p3->vy) * 16;
    a.vz = (p2->vz - p3->vz) * 16;
    if (a.vx == 0 && a.vy == 0 && a.vz == 0) {
        Func_447000(&n1, out);
        return;
    }
    Func_447000(&n1, &n1);
    Func_4472c0(&b, &a, &n2);
    Func_447000(&n2, &n2);
    out->vx = (n2.vx + n1.vx) >> 1;
    out->vy = (n2.vy + n1.vy) >> 1;
    out->vz = (n2.vz + n1.vz) >> 1;
    Func_447000(out, out);
}

extern PTR32(POLY_F4) g_48ac9c;


/* Unused names: they keep the next functions identical. */
typedef char pad_43f3d0_4[1], pad_43f3d0_5[1], pad_43f3d0_6[1], pad_43f3d0_7[1], pad_43f3d0_8[1], pad_43f3d0_9[1];

/* FUNCTION 0x0043F3D0 */
s32 __fastcall GetHeightFromWorldXYZ_43f3d0(s32 x, s32 y, s32 z, POLY_F4 **out)
{
    s32 n;
    POLY_F4 *poly;
    s32 r;
    MAP_CELL *cell;
    u16 *v;
    s32 fz;
    s32 y0;

    cell = &g_48acc0[((z - g_origin_z_48aca0) >> 8) * g_48acb4 + ((x - g_origin_x_48aca4) >> 8)];
    if (cell->count == 0)
        return 0xbabe;
    poly = &g_48ac9c[cell->poly + cell->count];
    n = cell->count;
    while (n--) {
        poly--;
        v = poly->verts;
        if (g_Map_vertices_496ff8[v[0]].vy >= y || g_Map_vertices_496ff8[v[1]].vy >= y || g_Map_vertices_496ff8[v[2]].vy >= y || g_Map_vertices_496ff8[v[3]].vy >= y)
            break;
    }
    x &= 0xff;
    fz = z & 0xff;
    if (fz >= x) {
        v = poly->verts;
        y0 = g_Map_vertices_496ff8[v[0]].vy;
        fz = 0x100 - fz;
        r = (((g_Map_vertices_496ff8[v[1]].vy - y0) * x) >> 8) + (((g_Map_vertices_496ff8[v[2]].vy - y0) * fz) >> 8) + y0;
    } else {
        y0 = g_Map_vertices_496ff8[poly->verts[3]].vy;
        x = 0x100 - x;
        r = (((g_Map_vertices_496ff8[poly->verts[1]].vy - y0) * fz) >> 8) + (((g_Map_vertices_496ff8[poly->verts[2]].vy - y0) * x) >> 8) + y0;
    }
    if (out != NULL)
        *out = poly;
    return r;
}

typedef struct HEIGHT_INFO {
    s32 y;
    VECTOR normal_x;  /* 0x04 */
    VECTOR normal_z;  /* 0x14 */
} HEIGHT_INFO;

/* FUNCTION 0x0043F550 */
void __fastcall GetGridInfoFromWorldXZ_43f550(s32 x, s32 z, HEIGHT_INFO *out)
{
    VECTOR b;
    s32 y2;
    s32 y3;
    VECTOR a;
    s32 y1;
    s32 fx;
    s32 fz;
    s32 y0;
    POLY_F4 *poly;

    poly = &g_48ac9c[g_48acc0[((z - g_origin_z_48aca0) >> 8) * g_48acb4 + ((x - g_origin_x_48aca4) >> 8)].poly];
    fx = x & 0xff;
    fz = z & 0xff;
    a.vx = 0x100;
    a.vz = 0;
    b.vx = 0;
    b.vz = 0x100;
    if (fz >= fx) {
        y0 = g_Map_vertices_496ff8[poly->verts[0]].vy;
        y1 = g_Map_vertices_496ff8[poly->verts[1]].vy;
        y2 = g_Map_vertices_496ff8[poly->verts[2]].vy;
        fz = 0x100 - fz;
        out->y = (((y1 - y0) * fx) >> 8) + (((y2 - y0) * fz) >> 8) + y0;
        a.vy = y1 - y0;
        b.vy = y0 - y2;
    } else {
        y1 = g_Map_vertices_496ff8[poly->verts[1]].vy;
        y2 = g_Map_vertices_496ff8[poly->verts[2]].vy;
        y3 = g_Map_vertices_496ff8[poly->verts[3]].vy;
        fx = 0x100 - fx;
        out->y = (((y1 - y3) * fz) >> 8) + (((y2 - y3) * fx) >> 8) + y3;
        a.vy = y3 - y2;
        b.vy = y1 - y3;
    }
    Func_447000(&a, &out->normal_x);
    Func_447000(&b, &out->normal_z);
}

typedef struct POINT12 {
    s16 vx, vy, vz, pad;
    s32 field_08;
} POINT12;

typedef struct LINE_INFO {
    s16 field_00;
    s16 field_02;
    s16 field_04;
    s16 length;      /* 0x06 */
    VECTOR dir;      /* 0x08 */
    POINT12 start;   /* 0x18 */
    s32 field_24;
    s16 field_28;
    s16 field_2a;
} LINE_INFO;

s32 Func_446f60(s32 a);


/* FUNCTION 0x0043F6B0 */
void __fastcall GetNextGridLineIntersectionInit_43f6b0(POINT12 *from, SVECTOR *to, LINE_INFO *out)
{
    VECTOR *dir;
    s32 dz;
    s32 dy;
    s32 dx;

    ((s32 *)&out->start)[0] = ((s32 *)from)[0];
    ((s32 *)&out->start)[1] = ((s32 *)from)[1];
    out->start.field_08 = from->field_08;
    dir = &out->dir;
    dx = to->vx - from->vx;
    dir->vx = dx;
    dy = to->vy - from->vy;
    out->dir.vy = dy;
    dz = to->vz - from->vz;
    out->dir.vz = dz;
    out->field_04 = 0;
    out->length = Func_446f60(dx * dx + dy * dy + dz * dz) >> 8;
    if (out->length == 0)
        out->length = 1;
    Func_447000(dir, dir);
    out->dir.vx <<= 8;
    out->dir.vy <<= 8;
    out->dir.vz <<= 8;
    out->field_28 = (to->vx - g_origin_x_48aca4) >> 8;
    out->field_2a = (to->vz - g_origin_z_48aca0) >> 8;
    out->field_00 = 0;
}

/* Line walk state: same layout as LINE_INFO, seen as grid steps. */
typedef struct LINE_WALK {
    u16 state;
    s16 field_02;
    u16 step;      /* 0x04 */
    u16 count;     /* 0x06 */
    VECTOR dir;    /* 0x08 */
    SVECTOR pos;   /* 0x18 */
    s16 cx;        /* 0x20 */
    s16 cz;
    s16 px;        /* 0x24 */
    s16 pz;
    s16 ex;        /* 0x28 */
    s16 ez;
} LINE_WALK;

void Func_447080(SVECTOR *in, SVECTOR *out);
int abs(int);
#ifdef FROGGER_PORT   /* the definition's parameter types */
s32 __fastcall Does2DLineIntersectGridTile_43fa20(SVECTOR *from, SVECTOR *dir, s32 cx, s32 cz);
#else
s32 __fastcall Does2DLineIntersectGridTile_43fa20(SVECTOR *from, SVECTOR *dir, s16 cx, s16 cz);
#endif

/* FUNCTION 0x0043F780 */
s32 __fastcall GetNextTileInteresectingLine_43f780(LINE_WALK *w)
{
    SVECTOR d;
    s16 c;
    s16 px;
    s16 pz;

    switch (w->state) {
    case 0:
        w->cx = (w->pos.vx - g_origin_x_48aca4) >> 8;
        w->cz = (w->pos.vz - g_origin_z_48aca0) >> 8;
        w->px = w->cx;
        w->pz = w->cz;
        if (w->count == 1)
            w->state = 3;
        else
            w->state = 1;
        return *(s32 *)&w->cx;
    case 1:
    case 2:
        do {
            px = w->cx;
            pz = w->cz;
            w->px = px;
            w->pz = pz;
            if (w->state == 2) {
                w->cx = w->ex;
                w->cz = w->ez;
            } else {
                w->pos.vx += w->dir.vx >> 12;
                w->pos.vy += w->dir.vy >> 12;
                w->pos.vz += w->dir.vz >> 12;
                w->cx = (w->pos.vx - g_origin_x_48aca4) >> 8;
                w->cz = (w->pos.vz - g_origin_z_48aca0) >> 8;
            }
            c = w->cx;
            if (c == px && abs(w->cz - pz) > 1) {
                w->cz = (w->cz + w->pz) >> 1;
                return *(s32 *)&w->cx;
            }
            if (pz == w->cz && abs(c - px) > 1) {
                w->cx = (w->px + w->cx) >> 1;
                return *(s32 *)&w->cx;
            }
            if (c != px && pz != w->cz) {
                d.vx = w->dir.vx >> 8;
                d.vy = w->dir.vy >> 8;
                d.vz = w->dir.vz >> 8;
                if (Does2DLineIntersectGridTile_43fa20(&w->pos, &d, c, pz)) {
                    w->pos.vx -= w->dir.vx >> 12;
                    w->pos.vy -= w->dir.vy >> 12;
                    w->pos.vz -= w->dir.vz >> 12;
                    w->cz = w->pz;
                    w->px = w->cx;
                    return *(s32 *)&w->cx;
                }
                if (Does2DLineIntersectGridTile_43fa20(&w->pos, &d, w->px, w->cz)) {
                    w->pos.vx -= w->dir.vx >> 12;
                    w->pos.vy -= w->dir.vy >> 12;
                    w->pos.vz -= w->dir.vz >> 12;
                    w->cx = w->px;
                    w->pz = w->cz;
                    return *(s32 *)&w->cx;
                }
            }
            if (++w->step >= w->count) {
                if (w->ex == w->cx && w->ez == w->cz)
                    w->state = 3;
                else
                    w->state = 2;
                break;
            }
        } while (w->px == w->cx && w->pz == w->cz);
    }
    return *(s32 *)&w->cx;
}


/* FUNCTION 0x0043FA20 */
s32 __fastcall Does2DLineIntersectGridTile_43fa20(SVECTOR *from, SVECTOR *dir, s32 cx, s32 cz)
{
    SVECTOR p;
    SVECTOR d;
    s16 x0;
    s16 x1;
    s16 z0;
    s16 z1;
    s16 t;

    p.vx = from->vx;
    p.vz = from->vz;
    d.vy = 0;
    d.vx = dir->vx;
    d.vz = dir->vz;
    Func_447080(&d, &d);
    x0 = cx * 0x100 + g_origin_x_48aca4;
    x1 = (cx + 1) * 0x100 + g_origin_x_48aca4;
    z0 = cz * 0x100 + g_origin_z_48aca0;
    z1 = (cz + 1) * 0x100 + g_origin_z_48aca0;
    if (d.vx != 0) {
        t = ((((x0 - p.vx) * 0x1000) / d.vx) * d.vz >> 12) + p.vz;
        if (t >= z0 && t <= z1)
            return 1;
        t = ((((x1 - p.vx) * 0x1000) / d.vx) * d.vz >> 12) + p.vz;
        if (t >= z0 && t <= z1)
            return 1;
    }
    if (d.vz != 0) {
        t = ((((z0 - p.vz) * 0x1000) / d.vz) * d.vx >> 12) + p.vx;
        if (t >= x0 && t <= x1)
            return 1;
        t = ((((z1 - p.vz) * 0x1000) / d.vz) * d.vx >> 12) + p.vx;
        if (t >= x0 && t <= x1)
            return 1;
    }
    return 0;
}

/* FUNCTION 0x0043FBB0 */
s32 __fastcall GetGridStackHeight_43fbb0(u8 *p)
{
    return p[1] << 6;
}
/* ---- Variables ---- */
#ifndef FROGGER_PORT
PTR32(POLY_F4) g_48ac9c;
s32 g_origin_z_48aca0;
s32 g_origin_x_48aca4;
s32 g_48aca8;
u32 g_48acac;
u32 g_48acb0;
s32 g_48acb4;
s32 g_48acb8;
s32 g_48acbc;
PTR32(MAP_CELL) g_48acc0;
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u43f070.h"
u32 g_481478[184] = {
#include "481478.h"
};
u32 g_481758[160] = {
#include "481758.h"
};
u32 g_4819d8[304] = {
#include "4819d8.h"
};
u32 g_481e98[296] = {
#include "481e98.h"
};
u32 g_482338[528] = {
#include "482338.h"
};
u32 g_482b78[200] = {
#include "482b78.h"
};
u32 g_482e98[344] = {
#include "482e98.h"
};
u32 g_4833f8[224] = {
#include "4833f8.h"
};
u32 g_483778[464] = {
#include "483778.h"
};
u32 g_483eb8[240] = {
#include "483eb8.h"
};
#endif
