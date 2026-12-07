/* FROGGER.EXE, functions 0x428950 to 0x4290d0. */
#include <stddef.h>
#include "frogger.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct SVEC {
    s16 x, y, z, pad;
} SVEC;

typedef struct VECTOR {
    s32 x, y, z, pad;
} VECTOR;

/* A rotation matrix with a translation (as on the PlayStation). */
typedef struct MATRIX {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct VIEW_ENTRY {
    PTR32(MATRIX) m;
    u8 field_4[0x124];
} VIEW_ENTRY;

extern PTR32(MATRIX) g_488720;
extern s32 g_multiplayer_494760;
extern u32 g_part_list_count_494764;
extern s32 g_4950bc;
extern u32 g_player_count_495180;

extern s32 g_496a00;
extern s16 g_496a08[3];
extern s32 g_496a10;
extern s32 g_496a14;
extern VECTOR g_496a20[4];
extern s32 g_496a60[];
extern SVEC g_496b60[];
extern s32 g_496be0[];
extern VECTOR g_496ce0[5];
extern s32 g_496d30;
extern VIEW_ENTRY g_Cameras_497120[];
extern s16 g_4975f0[][0x81];
extern s32 g_498610;

void __cdecl Func_447660(SVEC *in, s32 *out);
void __cdecl Func_447000(s32 *in, s32 *out);
void MapViewDrawPicture_4290d0(void);
void __cdecl MapViewDrawLine_428e80(s32 x0, s32 z0, s32 x1, s32 z1);
int __cdecl abs(int);

#pragma intrinsic(abs)

void InitialiseMapView_428950(void);
void CreateMapViewList_4289f0(u32 idx);

/* Unused names: they keep the next functions identical. */
typedef char pad_428950_0[1], pad_428950_1[1];

/* FUNCTION 0x00428950 */
void InitialiseMapView_428950(void)
{
    s32 i;
    s32 n = g_part_list_count_494764;
    if (n != 0) {
        s16 z = (s16)g_4950bc;
        SVEC *p = &g_496b60[1];
        s32 k = n;
        do {
            s32 w;
            s32 h;
            if (n == 2) {
                w = 0x50;
                h = 0x78;
            } else {
                w = 0xa0;
                h = 0x78;
            }
            p[0].x = -w;
            p[0].y = -h;
            p[0].z = z;
            p[1].x = w;
            p[1].y = -h;
            p[1].z = z;
            p[2].x = w;
            p[2].y = h;
            p[2].z = z;
            p[-1].x = -w;
            p[-1].y = h;
            p[-1].z = z;
            p += 4;
        } while (--k);
    }
    for (i = 0; i < 5; i++)
        g_496ce0[i].y = 0;
}

/* FUNCTION 0x004289f0 */
void CreateMapViewList_4289f0(u32 idx)
{
    s32 x;
    s32 lo;
    s32 hi;
    s32 s;
    VECTOR q[5];
    s32 xe;
    s32 i;
    MATRIX *m;
    VECTOR e;
    VECTOR *v;
    VECTOR d;
    s32 count;
    s16 *out = g_4975f0[idx];
    if (g_multiplayer_494760)
        m = g_Cameras_497120[g_498610].m;
    else
        m = g_Cameras_497120[idx].m;
    ((u32 *)g_488720)[0] = ((u32 *)m)[0];
    ((u32 *)g_488720)[1] = ((u32 *)m)[1];
    ((u32 *)g_488720)[2] = ((u32 *)m)[2];
    ((u32 *)g_488720)[3] = ((u32 *)m)[3];
    ((u32 *)g_488720)[4] = ((u32 *)m)[4];
    for (i = 0, v = g_496a20; v < &g_496a20[4]; i++, v++) {
        Func_447660(&g_496b60[i + idx * 4], &v->x);
        v->x += m->t[0];
        v->y += m->t[1];
        v->z += m->t[2];
    }
    for (i = 0; i < 4; i++) {
        d.x = g_496a20[i].x - m->t[0];
        d.y = g_496a20[i].y - m->t[1];
        d.z = g_496a20[i].z - m->t[2];
        if (d.y <= 0) {
            d.y = 0;
            Func_447000(&d.x, &d.x);
            g_496ce0[i].x = m->t[0] + d.x * 4;
            g_496ce0[i].z = m->t[2] + d.z * 4;
        } else {
            s = -((m->t[1] << 8) / d.y);
            g_496ce0[i].x = ((d.x * s) >> 8) + m->t[0];
            g_496ce0[i].z = ((d.z * s) >> 8) + m->t[2];
        }
    }
    g_496ce0[4].x = m->t[0];
    g_496ce0[4].z = m->t[2];
    d.x = (g_496ce0[3].x + g_496ce0[2].x + g_496ce0[1].x + g_496ce0[0].x) >> 2;
    d.z = (g_496ce0[3].z + g_496ce0[2].z + g_496ce0[1].z + g_496ce0[0].z) >> 2;
    for (i = 0; i < 4; i++) {
        e.x = g_496ce0[i].x - d.x;
        e.y = g_496ce0[i].y - d.y;
        e.z = g_496ce0[i].z - d.z;
        Func_447000(&e.x, &e.x);
        if (g_player_count_495180 == 1) {
            g_496ce0[i].x += (e.x << 8) * 3 >> 12;
            g_496ce0[i].z += (e.z << 8) * 3 >> 12;
        } else {
            g_496ce0[i].x += (e.x << 9) * 3 >> 12;
            g_496ce0[i].z += (e.z << 9) * 3 >> 12;
        }
    }
    for (i = 0; i < g_496d30; i++) {
        g_496be0[i] = 0x7fffffff;
        g_496a60[i] = 0x80000001;
    }
    for (i = 0; i < 5; i++) {
        q[i].x = g_496ce0[i].x - g_496a08[0];
        q[i].z = g_496ce0[i].z - g_496a08[2];
    }
    MapViewDrawLine_428e80(q[0].x, q[0].z, q[1].x, q[1].z);
    MapViewDrawLine_428e80(q[1].x, q[1].z, q[2].x, q[2].z);
    MapViewDrawLine_428e80(q[2].x, q[2].z, q[3].x, q[3].z);
    MapViewDrawLine_428e80(q[3].x, q[3].z, q[4].x, q[4].z);
    MapViewDrawLine_428e80(q[4].x, q[4].z, q[0].x, q[0].z);
    MapViewDrawLine_428e80(q[3].x, q[3].z, q[0].x, q[0].z);
    for (v = q; v < &q[5]; v++) {
        v->x /= g_496a14;
        v->z /= g_496a00;
    }
    count = 0;
    d.y = 0;
    lo = MAX(q[1].z, q[0].z);
    lo = MAX(lo, q[2].z);
    lo = MAX(lo, q[3].z);
    lo = MAX(lo, q[4].z);
    lo = MIN(lo, g_496d30 - 1);
    hi = lo;
    lo = MIN(q[1].z, q[0].z);
    lo = MIN(lo, q[2].z);
    lo = MIN(lo, q[3].z);
    lo = MIN(lo, q[4].z);
    lo = MAX(lo, 0);
    for (; lo <= hi; lo++) {
        xe = MIN(g_496a60[lo], g_496a10 - 1);
        for (x = MAX(g_496be0[lo], 0); x <= xe; x++) {
            *out++ = g_496a10 * lo + x;
            if (++count >= 0x80)
                goto done;
        }
    }
done:
    *out = -1;
    MapViewDrawPicture_4290d0();
}

/* FUNCTION 0x00428e80 */
void __cdecl MapViewDrawLine_428e80(s32 x0, s32 z0, s32 x1, s32 z1)
{
    s32 row;
    s32 lo;
    s32 hi;
    s32 end;
    s32 z;
    s32 d;
    s32 x;
    lo = x0 / g_496a14;
    hi = lo;
    row = z0 / g_496a00;
    end = z1 / g_496a00;
    z = z0;
    if (z1 > z0)
        z = (row + 1) * g_496a00;
    else if (z1 < z0)
        z = g_496a00 * row;
    while (end != row) {
        if (row >= 0 && row < g_496d30) {
            if (z1 > z0) {
                if (!(z < z1))
                    break;
            } else if (z1 < z0) {
                if (!(z > z1))
                    break;
            }
            d = z1 - z0;
            if (abs(d) >= 16)
                x = ((x1 - x0) >> 2) * ((z - z0) >> 2) / (d >> 4) + x0;
            else
                x = (z0 + z1) >> 1;
            if (x1 >= x0) {
                hi = x / g_496a14;
                g_496be0[row] = g_496be0[row] < lo ? g_496be0[row] : lo;
                g_496a60[row] = g_496a60[row] > hi ? g_496a60[row] : hi;
                lo = hi;
            } else {
                lo = x / g_496a14;
                g_496be0[row] = g_496be0[row] < lo ? g_496be0[row] : lo;
                g_496a60[row] = g_496a60[row] > hi ? g_496a60[row] : hi;
                hi = lo;
            }
        } else if ((row < 0 && z1 <= z0) || (row >= g_496d30 && z1 >= z0)) {
            return;
        }
        if (z1 > z0) {
            row++;
            z += g_496a00;
        } else {
            row--;
            z -= g_496a00;
        }
    }
    if (row >= 0 && row < g_496d30) {
        if (x1 >= x0) {
            g_496be0[row] = g_496be0[row] < lo ? g_496be0[row] : lo;
            g_496a60[row] = x1 / g_496a14 > g_496a60[row] ? x1 / g_496a14 : g_496a60[row];
        } else {
            g_496be0[row] = x1 / g_496a14 < g_496be0[row] ? x1 / g_496a14 : g_496be0[row];
            g_496a60[row] = g_496a60[row] > hi ? g_496a60[row] : hi;
        }
    }
}

/* FUNCTION 0x004290d0 */
void MapViewDrawPicture_4290d0(void)
{
}

/* ---- Variables ---- */
#ifndef FROGGER_PORT
s32 g_496a00;
s16 g_496a08[3];
s32 g_496a10;
s32 g_496a14;
VECTOR g_496a20[4];
s32 g_496a60[64];
SVEC g_496b60[16];
s32 g_496be0[64];
VECTOR g_496ce0[5];
s32 g_496d30;
u32 g_event_bits_496d34;
#endif
