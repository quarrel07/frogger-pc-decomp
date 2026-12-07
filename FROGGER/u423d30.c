/* FROGGER.EXE, functions 0x423d30 to 0x424f90. */
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <io.h>
#include <fcntl.h>
#include "frogger.h"

/* Entity owner passed to the update callbacks. */
typedef struct ENTITY {
    u32 field_00;
    u32 field_04;
    PTR32(u8) field_08;
    u32 field_0c;
    PTR32(u8) field_10;
    u32 field_14[8];
    PTR32(u8) field_34;
    u32 field_38[5];
    PTR32(void) field_4c;
    u32 field_50;
    u32 field_54;
} ENTITY;

void __fastcall ENTSTRCreateDynamicMOF_42a6b0(ENTITY *e);

typedef struct MATRIX32 {
    u32 m0;
    u32 m1;
    u32 m2;
    u32 m3;
    u16 m4;
    u16 pad;
    u32 t[3];
} MATRIX32;

/* Data block at offset 0x18 of the map object: start matrix and move target. */
typedef struct MOVE_DATA {
    MATRIX32 matrix;
    s16 field_20;
    s16 frames;
    s16 target_x;
    s16 target_y;
    s16 target_z;
} MOVE_DATA;

typedef struct STATE_D30 {
    s32 field_00;
    s32 field_04;
    s32 field_08;
    u32 field_0c;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    u32 field_1c;
    s16 field_20;
    s8 field_22;
} STATE_D30;

/* FUNCTION 0x00423d30 */
void __fastcall ENTSTRSwpCreateSquirt_423d30(ENTITY *e)
{
    MOVE_DATA *d = (MOVE_DATA *)(e->field_08 + 0x18);
    STATE_D30 *s;

    ENTSTRCreateDynamicMOF_42a6b0(e);
    s = (STATE_D30 *)e->field_4c;
    s->field_20 = d->field_20;
    s->field_22 = 0;
    s->field_00 = 0;
    s->field_04 = 0;
    s->field_08 = 0;
    s->field_10 = 0;
    s->field_14 = 0;
    s->field_18 = 0;
    ((MATRIX32 *)e->field_10)->m0 = d->matrix.m0;
    ((MATRIX32 *)e->field_10)->m1 = d->matrix.m1;
    ((MATRIX32 *)e->field_10)->m2 = d->matrix.m2;
    ((MATRIX32 *)e->field_10)->m3 = d->matrix.m3;
    ((MATRIX32 *)e->field_10)->m4 = d->matrix.m4;
    ((MATRIX32 *)e->field_10)->t[0] = d->matrix.t[0];
    ((MATRIX32 *)e->field_10)->t[1] = d->matrix.t[1];
    ((MATRIX32 *)e->field_10)->t[2] = d->matrix.t[2];
}
s32 MRSNDPlaySound_44c290(s32 id, s16 *pos, s32 a, s32 b);

s32 __fastcall DistanceToFrogger_42b860(ENTITY *e, s32 b, s32 c);

/* FUNCTION 0x00423db0 */
void __fastcall ENTSTRSwpUpdateSquirt_423db0(ENTITY *e)
{
    STATE_D30 *s = (STATE_D30 *)e->field_4c;
    MOVE_DATA *d = (MOVE_DATA *)(e->field_08 + 0x18);

    switch (s->field_22) {
    case 0:
        if (s->field_20 > 0) {
            s->field_20--;
            return;
        }
        s->field_22 = 1;
        return;
    case 1:
        s->field_10 = ((MATRIX32 *)e->field_10)->t[0] << 16;
        s->field_14 = ((MATRIX32 *)e->field_10)->t[1] << 16;
        s->field_18 = ((MATRIX32 *)e->field_10)->t[2] << 16;
        s->field_00 = (d->target_x << 16) - s->field_10;
        s->field_04 = (d->target_y << 16) - s->field_14;
        s->field_08 = (d->target_z << 16) - s->field_18;
        s->field_00 /= d->frames;
        s->field_04 /= d->frames;
        s->field_08 /= d->frames;
        s->field_20 = d->frames;
        s->field_22 = 2;
        if (DistanceToFrogger_42b860(e, 0, 0) < 0x600) {
            MRSNDPlaySound_44c290(0x72, NULL, 0, 0);
        }
        return;
    case 2:
        ((MATRIX32 *)e->field_10)->t[0] += s->field_00 >> 16;
        ((MATRIX32 *)e->field_10)->t[1] += s->field_04 >> 16;
        ((MATRIX32 *)e->field_10)->t[2] += s->field_08 >> 16;
        if (s->field_20-- <= 0) {
            s->field_22 = 1;
            ((MATRIX32 *)e->field_10)->m0 = d->matrix.m0;
            ((MATRIX32 *)e->field_10)->m1 = d->matrix.m1;
            ((MATRIX32 *)e->field_10)->m2 = d->matrix.m2;
            ((MATRIX32 *)e->field_10)->m3 = d->matrix.m3;
            ((MATRIX32 *)e->field_10)->m4 = d->matrix.m4;
            ((MATRIX32 *)e->field_10)->t[0] = d->matrix.t[0];
            ((MATRIX32 *)e->field_10)->t[1] = d->matrix.t[1];
            ((MATRIX32 *)e->field_10)->t[2] = d->matrix.t[2];
        }
        return;
    }
}
void __fastcall PlayMovingSound_40e770(ENTITY *e, s32 b, s32 c, s32 d);

typedef struct STATE_ANIM {
    u16 field_00;
    u16 field_02;
    u16 field_04;
    u16 field_06;
} STATE_ANIM;

/* FUNCTION 0x00423f40 */
void __fastcall ENTSTRSwpCreateCrusher_423f40(ENTITY *e)
{
    STATE_ANIM *s;
    u8 *obj;

    s = (STATE_ANIM *)e->field_4c;
    obj = e->field_08;

    ENTSTRCreateDynamicMOF_42a6b0(e);
    s->field_00 = 0;
    s->field_02 = *(u16 *)(obj + 0x3e);
    s->field_04 = 4;
    s->field_06 = 0;
    PlayMovingSound_40e770(e, 0x79, 0x300, 0x500);
}

/* Back and forth movement data at offset 0x18 of the map object. */
typedef struct SLIDE_DATA {
    u32 field_00[5];
    s32 x;
    s32 y;
    s32 z;
    s16 speed;
    s16 range;
    s16 mode;
} SLIDE_DATA;

/* FUNCTION 0x00423f90 */
void __fastcall ENTSTRSwpUpdateCrusher_423f90(ENTITY *e)
{
    STATE_ANIM *s = (STATE_ANIM *)e->field_4c;
    SLIDE_DATA *d = (SLIDE_DATA *)(e->field_08 + 0x18);

    if (s->field_06 != 0) {
        s->field_06--;
    }
    if (s->field_04 == 4) {
        if (s->field_02-- == 0) {
            s->field_04 = 5;
        }
        return;
    }
    switch (d->mode) {
    case 0:
        if (s->field_00 == 0) {
            *(s32 *)(e->field_10 + 0x1c) += d->speed >> 8;
            if (d->z + d->range < *(s32 *)(e->field_10 + 0x1c)) {
                s->field_00 = !s->field_00;
            }
        } else {
            *(s32 *)(e->field_10 + 0x1c) -= d->speed >> 8;
            if (*(s32 *)(e->field_10 + 0x1c) < d->z) {
                s->field_00 = !s->field_00;
            }
        }
        return;
    case 1:
        if (s->field_00 == 0) {
            *(s32 *)(e->field_10 + 0x14) += d->speed >> 8;
            if (d->x + d->range < *(s32 *)(e->field_10 + 0x14)) {
                s->field_00 = !s->field_00;
            }
        } else {
            *(s32 *)(e->field_10 + 0x14) -= d->speed >> 8;
            if (*(s32 *)(e->field_10 + 0x14) < d->x) {
                s->field_00 = !s->field_00;
            }
        }
        return;
    case 2:
        if (s->field_00 == 0) {
            *(s32 *)(e->field_10 + 0x1c) -= d->speed >> 8;
            if (d->z - d->range > *(s32 *)(e->field_10 + 0x1c)) {
                s->field_00 = !s->field_00;
            }
        } else {
            *(s32 *)(e->field_10 + 0x1c) += d->speed >> 8;
            if (*(s32 *)(e->field_10 + 0x1c) > d->z) {
                s->field_00 = !s->field_00;
            }
        }
        return;
    case 3:
        if (s->field_00 == 0) {
            *(s32 *)(e->field_10 + 0x14) -= d->speed >> 8;
            if (d->x - d->range > *(s32 *)(e->field_10 + 0x14)) {
                s->field_00 = !s->field_00;
            }
        } else {
            *(s32 *)(e->field_10 + 0x14) += d->speed >> 8;
            if (*(s32 *)(e->field_10 + 0x14) > d->x) {
                s->field_00 = !s->field_00;
            }
        }
        return;
    }
}

typedef struct MOVER {
    u32 field_00;
    s32 field_04;
    u32 field_08;
    s32 field_0c;
    u32 field_10[4];
    s32 field_20;
    s32 field_24;
    PTR32(u32) field_28;
    s32 field_2c;
    s32 x;
    s32 y;
    s32 z;
    u32 field_3c[4];
    s32 field_4c;
    u32 field_50[6];
    s32 steps;
    u32 field_6c;
    s32 dx;
    s32 dy;
    s32 dz;
    u32 field_7c;
    s16 field_80;
    s16 field_82;
    s16 field_84;
    s16 field_86;
    PTR32(u8) field_88;
    u32 field_8c[21];
    s32 field_e0;
} MOVER;
extern u8 g_Game_map_theme_g_495118;

typedef struct MAP_CELL {
    u8 count;
    u8 field_01;
    u16 poly;
} MAP_CELL;

typedef struct POLY_F4 {
    u32 flags;
    PTR32(u16) verts;
} POLY_F4;

extern PTR32(POLY_F4) g_48ac9c;
extern s32 g_origin_x_48aca4;
extern s32 g_origin_z_48aca0;
MAP_CELL *__fastcall GetGridStack_43f080(s32 x, s32 z);
s32 __fastcall GetGridSquareHeight_43f1c0(POLY_F4 *poly);

typedef struct VECTOR {
    s32 x;
    s32 y;
    s32 z;
    s32 pad;
} VECTOR;
void __fastcall FrogKill_408c50(MOVER *m, s32 state, s32 c);

typedef struct SVEC3 {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} SVEC3;
extern PTR32(PTR32(u8)) g_497028;
void Func_447400(MATRIX32 *m, SVEC3 *in, VECTOR *out);
void Func_447860(MATRIX32 *m, MATRIX32 *out);

/* FUNCTION 0x004241c0 */
void __fastcall SwpCrusherCallback_4241c0(void *player, void *entity, s32 unused)
{
    MOVER *m = PORT_CAST(MOVER *) player;
    ENTITY *e = PORT_CAST(ENTITY *) entity;
    u8 *obj = e->field_08;
    s32 dx;
    s32 dz;
    s32 vz;
    s32 dir;
    u8 *st = (u8 *)e->field_4c;
    s32 x;
    s32 z;
    MAP_CELL *cell;
    POLY_F4 *p;
    u32 n;
    u8 *mat7;
    s32 k;
    s32 s;
    s32 dy;
    u8 *pm;
    VECTOR out;
    SVEC3 d;
    MATRIX32 mat;
    s32 w;
    s32 x0;
    s32 z0;
    s32 xl;
    s32 zl;

    if (*(s32 *)&g_Game_map_theme_g_495118 == 7) {
        if (*(s16 *)(st + 6) != 0) {
            return;
        }
        *(s16 *)(st + 6) = 5;
        mat7 = m->field_88;
        x = (*(s32 *)(mat7 + 0x14) - g_origin_x_48aca4) >> 8;
        z = (*(s32 *)(mat7 + 0x1c) - g_origin_z_48aca0) >> 8;
        dir = m->dx;
        if (dir == 0 && m->dz == 0) {
            goto grid;
        }
        vz = m->dz;
        if (abs(dir) > abs(vz)) {
            if (dir > 0) {
                dx = -1;
                dz = 0;
                dir = 3;
            } else {
                dx = 1;
                dz = 0;
                dir = 1;
            }
        } else if (vz > 0) {
            dx = 0;
            dz = -1;
            dir = 2;
        } else {
            dx = 0;
            dz = 1;
            dir = 0;
        }
    } else {
grid:
        x = m->field_20;
        z = m->field_24;
        dir = m->field_0c;
        switch (dir) {
        case 0:
            dx = 0;
            dz = -1;
            dir = 2;
            break;
        case 1:
            dx = -1;
            dz = 0;
            dir = 3;
            break;
        case 2:
            dx = 0;
            dz = 1;
            dir = 0;
            break;
        case 3:
            dx = 1;
            dz = 0;
            dir = 1;
            break;
        default:
            dx = 0;
            dz = 0;
            break;
        }
    }
    x += dx;
    z += dz;
    cell = GetGridStack_43f080(x, z);
    n = cell->count;
    if (n != 0) {
        p = g_48ac9c + cell->poly;
        while (n--) {
            if (p->flags & 1) {
                GetGridSquareHeight_43f1c0(p);
                if ((u32)m->field_04 >= 0x100) {
                    m->steps = 6;
                    m->field_20 = x;
                    m->field_24 = z;
                    m->field_28 = (u32 *)p;
                    m->field_80 = (m->field_20 << 8) + (s16)g_origin_x_48aca4 + 0x80;
                    m->field_82 = GetGridSquareHeight_43f1c0(p);
                    m->field_84 = (m->field_24 << 8) + (s16)g_origin_z_48aca0 + 0x80;
                    m->dx = ((m->field_80 << 16) - m->x) / m->steps;
                    m->dy = ((m->field_82 << 16) - m->y) / m->steps;
                    m->dz = ((m->field_84 << 16) - m->z) / m->steps;
                    *(s16 *)(st + 6) = 4;
                } else {
                    m->field_00 |= 0x10040;
                    m->field_20 = x;
                    m->field_24 = z;
                    m->field_28 = (u32 *)p;
                    m->field_0c = dir;
                    m->field_80 = (m->field_20 << 8) + (s16)g_origin_x_48aca4 + 0x80;
                    m->field_84 = (m->field_24 << 8) + (s16)g_origin_z_48aca0 + 0x80;
                    m->field_04 = 1;
                    *(PTR32(u8) *)((u8 *)m + 0x12c) = e->field_08;
                    m->steps = 6;
                    m->field_4c = m->field_2c;
                    s = m->steps;
                    k = s + 1;
                    dy = ((m->field_2c - *(s32 *)(m->field_88 + 0x18)) << 16) / k - ((k << 20) >> 1);
                    m->dx = ((m->field_80 << 16) - m->x) / s;
                    m->dy = dy;
                    m->dz = ((m->field_84 << 16) - m->z) / m->steps;
                    pm = m->field_88;
                    *(s32 *)(pm + 0x14) += m->dx >> 15;
                    pm = m->field_88;
                    *(s32 *)(pm + 0x1c) += m->dz >> 15;
                    break;
                }
            }
        }
    }
    if (*(s32 *)&g_Game_map_theme_g_495118 == 7) {
        u8 *rec = g_497028[*(u16 *)obj];

        if (*(s16 *)rec != 0) {
            u8 *grid = *(PTR32(u8) *)(rec + 0xc);

            d.x = (s16)*(s32 *)(m->field_88 + 0x14) - *(s16 *)((u8 *)e->field_10 + 0x14);
            d.y = (s16)*(s32 *)(m->field_88 + 0x18) - *(s16 *)((u8 *)e->field_10 + 0x18);
            d.z = (s16)*(s32 *)(m->field_88 + 0x1c) - *(s16 *)((u8 *)e->field_10 + 0x1c);
            Func_447860((MATRIX32 *)e->field_10, &mat);
            Func_447400(&mat, &d, &out);
            w = *(s16 *)(rec + 4);
            z0 = *(s16 *)(rec + 0xa);
            x0 = *(s16 *)(rec + 8);
            xl = (w << 8) + x0;
            zl = (*(s16 *)(rec + 6) << 8) + z0;
            if (x0 < out.x && out.x < xl && z0 < out.z && out.z < zl
                && *(s16 *)(grid + 2) <= out.y && *(s16 *)(rec + 2) >= out.y
                && (*(u8 *)(*(PTR32(u8) *)(grid + 4) + (((out.z - z0) & ~0x80) >> 7) * w + (((out.x - x0) & ~0x80) >> 7)) & 4)) {
                FrogKill_408c50((MOVER *)m, 2, 0);
            }
        }
    }
}

/* FUNCTION 0x00424620 */
void __fastcall ENTSTRSwpCreatePress_424620(ENTITY *e)
{
    STATE_ANIM *s = (STATE_ANIM *)e->field_4c;
    u8 *obj = e->field_08;

    ENTSTRCreateDynamicMOF_42a6b0(e);
    s->field_00 = 0;
    s->field_02 = *(u16 *)(obj + 0x3e);
    s->field_04 = 2;
    PlayMovingSound_40e770(e, 0x7c, 0x300, 0x500);
}

/* Up and down movement data at offset 0x18 of the map object. */
typedef struct BOB_DATA {
    u32 field_00[6];
    s32 y;
    u32 field_1c;
    s16 speed;
    s16 range;
    s16 mode;
} BOB_DATA;

/* FUNCTION 0x00424660 */
void __fastcall ENTSTRSwpUpdatePress_424660(ENTITY *e)
{
    STATE_ANIM *s = (STATE_ANIM *)e->field_4c;
    BOB_DATA *d = (BOB_DATA *)(e->field_08 + 0x18);

    if (s->field_04 == 2) {
        if (s->field_02-- == 0) {
            s->field_04 = 3;
        }
        return;
    }
    switch (d->mode) {
    case 0:
        if (s->field_00 == 0) {
            *(s32 *)(e->field_10 + 0x18) -= d->speed >> 8;
            if (d->y - d->range > *(s32 *)(e->field_10 + 0x18)) {
                s->field_00 = !s->field_00;
            }
        } else {
            *(s32 *)(e->field_10 + 0x18) += d->speed >> 8;
            if (*(s32 *)(e->field_10 + 0x18) > d->y) {
                s->field_00 = !s->field_00;
                if (e->field_0c & 0x3c) {
                    MRSNDPlaySound_44c290(0x7b, NULL, 0, 0);
                } else if (DistanceToFrogger_42b860(e, 0, 0) < 0x600) {
                    MRSNDPlaySound_44c290(0x69, NULL, 0, 0);
                }
            }
        }
        return;
    case 1:
        if (s->field_00 == 0) {
            *(s32 *)(e->field_10 + 0x18) += d->speed >> 8;
            if (d->y + d->range < *(s32 *)(e->field_10 + 0x18)) {
                s->field_00 = !s->field_00;
            }
        } else {
            *(s32 *)(e->field_10 + 0x18) -= d->speed >> 8;
            if (*(s32 *)(e->field_10 + 0x18) < d->y) {
                s->field_00 = !s->field_00;
                if (e->field_0c & 0x3c) {
                    MRSNDPlaySound_44c290(0x7b, NULL, 0, 0);
                } else if (DistanceToFrogger_42b860(e, 0, 0) < 0x600) {
                    MRSNDPlaySound_44c290(0x69, NULL, 0, 0);
                }
            }
        }
        return;
    }
}

/* FUNCTION 0x00424800 */
void ScriptCBSwpOilDrum_424800(void)
{
    MRSNDPlaySound_44c290(0x6c, NULL, 0, 0);
}

/* FUNCTION 0x00424820 */
void ScriptCBSwpPallet_424820(void)
{
    MRSNDPlaySound_44c290(0xf, NULL, 0, 0);
}

/* FUNCTION 0x00424840 */
void ScriptCBSwpRaccoon_424840(void)
{
    MRSNDPlaySound_44c290(0x6d, NULL, 0, 0);
    MRSNDPlaySound_44c290(0x13, NULL, 0, 0);
}

/* FUNCTION 0x00424870 */
void ScriptCBSwpSunkCar_424870(void)
{
    MRSNDPlaySound_44c290(0xe, NULL, 0, 0);
}

/* FUNCTION 0x00424890 */
void ScriptCBSwpStatPipe_424890(void)
{
    MRSNDPlaySound_44c290(0x6c, NULL, 0, 0);
}

/* FUNCTION 0x004248b0 */
void ScriptCBSwpStatPipeBigStr_4248b0(void)
{
    MRSNDPlaySound_44c290(0x6c, NULL, 0, 0);
}
s32 Func_446f60(s32 a);

typedef struct SVECTOR {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} SVECTOR;

/* Three-segment path at offset 0x18 of the map object. */
typedef struct PATH_DATA {
    u32 field_00[8];
    s16 field_20;
    s16 field_22;
    SVECTOR pts[4];
} PATH_DATA;

typedef struct STATE_PATH {
    u16 field_00;
    u16 field_02;
    s32 field_04;
    s32 field_08;
    s32 len0;
    s32 len1;
    s32 len2;
    s32 flat0;
    s32 flat2;
    s32 step0;
    s32 step2;
    u32 field_28[2];
    VECTOR vel0;
    VECTOR vel1;
    VECTOR vel2;
    VECTOR pos;
    s32 field_70;
} STATE_PATH;


/* Unused names: they keep the next functions identical. */
typedef char pad_4248d0_0[1], pad_4248d0_1[1], pad_4248d0_2[1], pad_4248d0_3[1], pad_4248d0_4[1], pad_4248d0_5[1], pad_4248d0_6[1], pad_4248d0_7[1], pad_4248d0_8[1], pad_4248d0_9[1], pad_4248d0_10[1];

/* FUNCTION 0x004248d0 */
void __fastcall ENTSTRSwpCreateRat_4248d0(ENTITY *e)
{
    STATE_PATH *s;
    PATH_DATA *d;
    s32 yy, xx, zz;
    s32 len;

    ENTSTRCreateDynamicMOF_42a6b0(e);
    s = (STATE_PATH *)e->field_4c;
    d = (PATH_DATA *)(e->field_08 + 0x18);
    s->field_04 = (s16)(d->field_20 / (s16)30);
    ((MATRIX32 *)e->field_10)->t[0] = d->pts[0].x;
    ((MATRIX32 *)e->field_10)->t[1] = d->pts[0].y;
    ((MATRIX32 *)e->field_10)->t[2] = d->pts[0].z;
    s->field_08 = ((MATRIX32 *)e->field_10)->t[1];
    xx = (d->pts[1].x - d->pts[0].x) * (d->pts[1].x - d->pts[0].x);
    yy = (d->pts[1].y - d->pts[0].y) * (d->pts[1].y - d->pts[0].y);
    zz = (d->pts[1].z - d->pts[0].z) * (d->pts[1].z - d->pts[0].z);
    len = Func_446f60(xx + yy + zz) / 30;
    s->len0 = len;
    s->vel0.x = ((d->pts[1].x - d->pts[0].x) << 4) / len;
    s->vel0.y = ((d->pts[1].y - d->pts[0].y) << 4) / s->len0;
    s->vel0.z = ((d->pts[1].z - d->pts[0].z) << 4) / s->len0;
    s->flat0 = Func_446f60(xx + zz);
    s->step0 = 0x800 / s->len0;
    xx = (d->pts[2].x - d->pts[1].x) * (d->pts[2].x - d->pts[1].x);
    yy = (d->pts[2].y - d->pts[1].y) * (d->pts[2].y - d->pts[1].y);
    zz = (d->pts[2].z - d->pts[1].z) * (d->pts[2].z - d->pts[1].z);
    len = Func_446f60(xx + yy + zz) / s->field_04;
    s->len1 = len;
    s->vel1.x = ((d->pts[2].x - d->pts[1].x) << 4) / len;
    s->vel1.y = ((d->pts[2].y - d->pts[1].y) << 4) / s->len1;
    s->vel1.z = ((d->pts[2].z - d->pts[1].z) << 4) / s->len1;
    xx = (d->pts[3].x - d->pts[2].x) * (d->pts[3].x - d->pts[2].x);
    yy = (d->pts[3].y - d->pts[2].y) * (d->pts[3].y - d->pts[2].y);
    zz = (d->pts[3].z - d->pts[2].z) * (d->pts[3].z - d->pts[2].z);
    len = Func_446f60(xx + yy + zz) / 30;
    s->len2 = len;
    s->vel2.x = ((d->pts[3].x - d->pts[2].x) << 4) / len;
    s->vel2.y = ((d->pts[3].y - d->pts[2].y) << 4) / s->len2;
    s->vel2.z = ((d->pts[3].z - d->pts[2].z) << 4) / s->len2;
    s->flat2 = Func_446f60(xx + zz);
    s->step2 = 0x800 / s->len2;
    s->field_00 = 6;
    s->pos.x = ((MATRIX32 *)e->field_10)->t[0];
    s->pos.y = ((MATRIX32 *)e->field_10)->t[1];
    s->pos.z = ((MATRIX32 *)e->field_10)->t[2];
    s->pos.x <<= 4;
    s->pos.y <<= 4;
    s->pos.z <<= 4;
}
void GameAddObjectToViewports_430fb0(u8 *a);

void __fastcall SetLiveEntityScaleColours_42af80(ENTITY *e, s32 b, s32 c, s32 d);
void __fastcall SetLiveEntityCustomAmbient_42b110(ENTITY *e, s32 b, s32 c, s32 d);
void MRAnimEnvSingleSetAction_453e00(void *p, s32 frame);
u8 *MRCreate3DSprite_4540a0(MATRIX32 *m, s32 flags, void *data);

/* Matrix words written as 32-bit values. */
typedef struct MATRIX_W {
    s32 w[4];
    s16 m22;
    s16 pad;
    s32 t[3];
} MATRIX_W;

extern MATRIX_W g_496f60;
extern char g_46f2d8[];
s32 Func_446ee0(s32 angle);

/* FUNCTION 0x00424b20 */
void __fastcall ENTSTRSwpUpdateRat_424b20(ENTITY *e)
{
    STATE_PATH *s = (STATE_PATH *)e->field_4c;
    PATH_DATA *d = (PATH_DATA *)(e->field_08 + 0x18);
    u8 *fx;

    switch (s->field_00) {
    case 0:
        MRAnimEnvSingleSetAction_453e00(e->field_34, 1);
        *(u16 *)(e->field_34 + 8) |= 0x100;
        s->field_02 = 0;
        s->field_28[0] = 0;
        s->field_28[1] = 0;
        s->field_08 = s->pos.y;
        s->field_00 = 1;
        break;
    case 1:
        s->pos.x += s->vel0.x;
        s->pos.y = s->vel0.y + s->field_08;
        s->pos.z += s->vel0.z;
        s->field_08 = s->pos.y;
        s->pos.y -= ((Func_446ee0(s->field_28[0]) * 0xfa) >> 12) << 4;
        s->field_28[0] += s->step0;
        if (s->len0 == ++s->field_02) {
            s->field_00 = 2;
        }
        break;
    case 2:
        MRAnimEnvSingleSetAction_453e00(e->field_34, 2);
        *(u16 *)(e->field_34 + 8) |= 0x100;
        s->field_02 = 0;
        s->field_00 = 3;
        break;
    case 3:
        if (++s->field_02 == 0x18) {
            MRAnimEnvSingleSetAction_453e00(e->field_34, 0);
            *(u16 *)(e->field_34 + 8) &= 0xfeff;
            s->field_02 = 0;
            s->field_00 = 4;
        }
        break;
    case 4:
        s->pos.x += s->vel1.x;
        s->pos.y += s->vel1.y;
        s->pos.z += s->vel1.z;
        if (s->len1 == ++s->field_02) {
            MRAnimEnvSingleSetAction_453e00(e->field_34, 1);
            *(u16 *)(e->field_34 + 8) |= 0x100;
            s->field_02 = 0;
            s->field_08 = s->pos.y;
            s->field_00 = 5;
        }
        break;
    case 5:
        s->pos.x += s->vel2.x;
        s->pos.y = s->vel2.y + s->field_08;
        s->pos.z += s->vel2.z;
        s->field_08 = s->pos.y;
        s->pos.y -= ((Func_446ee0(s->field_28[1]) * 0xfa) >> 12) << 4;
        if (((s->pos.y >> 4) > -0x100) & (s->field_70 == 0)) {
            s->field_70 = 1;
            g_496f60.w[1] = 0;
            g_496f60.w[3] = 0;
            g_496f60.m22 = 0x1000;
            g_496f60.w[0] = 0x1000;
            g_496f60.w[2] = 0x1000;
            g_496f60.t[0] = s->pos.x;
            g_496f60.t[1] = s->pos.y;
            g_496f60.t[2] = s->pos.z;
            g_496f60.t[0] >>= 4;
            g_496f60.t[1] >>= 4;
            g_496f60.t[2] >>= 4;
            fx = MRCreate3DSprite_4540a0((MATRIX32 *)&g_496f60, 0x80, g_46f2d8);
            *(u16 *)(*(PTR32(u8) *)(fx + 0x2c) + 0xc) |= 0x1000;
            *(u16 *)(*(PTR32(u8) *)(fx + 0x2c) + 0xe) = 0xfff0;
            GameAddObjectToViewports_430fb0(fx);
            SetLiveEntityScaleColours_42af80(e, 0x80, 0x80, 0x80);
            SetLiveEntityCustomAmbient_42b110(e, 0xff, 0, 0xff);
        }
        s->field_28[1] += s->step2;
        if (s->len2 == ++s->field_02) {
            s->field_00 = 6;
        }
        break;
    case 6:
        s->pos.x = d->pts[0].x << 4;
        s->pos.y = d->pts[0].y << 4;
        s->pos.z = d->pts[0].z << 4;
        SetLiveEntityScaleColours_42af80(e, 0x80, 0x80, 0x80);
        SetLiveEntityCustomAmbient_42b110(e, 0xff, 0xff, 0xff);
        s->field_08 = s->pos.y;
        s->field_70 = 0;
        s->field_00 = 0;
        break;
    }
    ((MATRIX32 *)e->field_10)->t[0] = s->pos.x;
    ((MATRIX32 *)e->field_10)->t[1] = s->pos.y;
    ((MATRIX32 *)e->field_10)->t[2] = s->pos.z;
    ((MATRIX_W *)e->field_10)->t[0] >>= 4;
    ((MATRIX_W *)e->field_10)->t[1] >>= 4;
    ((MATRIX_W *)e->field_10)->t[2] >>= 4;
}

/* FUNCTION 0x00424ed0 */
void __fastcall ScriptCBSwpMutantFish_424ed0(ENTITY *e)
{
    if (!(*(u16 *)(e->field_08 + 6) & 2)) {
        if (*(s32 *)(*(PTR32(u8) *)(e->field_08 + 0xc) + 0x34) == 0) {
            SetLiveEntityScaleColours_42af80(e, 0x40, 0xa0, 0x60);
            SetLiveEntityCustomAmbient_42b110(e, 0x40, 0x40, 0x40);
        } else {
            SetLiveEntityScaleColours_42af80(e, 0x80, 0x80, 0x80);
            SetLiveEntityCustomAmbient_42b110(e, 0x40, 0xd0, 0x40);
        }
        e->field_0c |= 0x6000;
    }
}
void __fastcall ENTSTRCreateMovingMOF_42a780(ENTITY *e);

void MRAnimEnvFlipbookSetAction_451510(u8 *a, s32 b);

/* FUNCTION 0x00424f40 */
void __fastcall ENTSTRSwpCreateSlug_424f40(ENTITY *e)
{
    ENTSTRCreateMovingMOF_42a780(e);
    if (*(s32 *)(e->field_08 + 0x24) == 1) {
        MRAnimEnvFlipbookSetAction_451510(e->field_34, 1);
    }
}

/* FUNCTION 0x00424f70 */
void ScriptCBSwpPelicanCall_424f70(void)
{
    MRSNDPlaySound_44c290(0x78, NULL, 0, 0);
}

void Func_447170(SVEC3 *a, void *b);

/* FUNCTION 0x00424f90 */
void __fastcall ENTSTRSwpCreateWeir_424f90(ENTITY *e)
{
    SVEC3 v;
    u8 *p = e->field_08 + 0x18;

    v.x = 0;
    v.y = 0;
    v.z = 0x400;
    Func_447170(&v, p);
    ENTSTRCreateDynamicMOF_42a6b0(e);
}
/* ---- Variables ---- */
#ifndef FROGGER_PORT
MATRIX_W g_496f60;
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u423d30.h"
u32 g_475a18[8] = {
#include "475a18.h"
};
u32 g_475a38[16] = {
#include "475a38.h"
};
u32 g_475a78[14] = {
#include "475a78.h"
};
u32 g_475ab0[10] = {
#include "475ab0.h"
};
u32 g_475ad8[6] = {
#include "475ad8.h"
};
u32 g_475af0[34] = {
#include "475af0.h"
};
u32 g_475b78[6] = {
#include "475b78.h"
};
u32 g_475b90[6] = {
#include "475b90.h"
};
u32 g_475ba8[6] = {
#include "475ba8.h"
};
u32 g_475bc0[6] = {
#include "475bc0.h"
};
u32 g_475bd8[6] = {
#include "475bd8.h"
};
u32 g_475bf0[6] = {
#include "475bf0.h"
};
u32 g_475c08[2] = {
#include "475c08.h"
};
u32 g_475c10[12] = {
#include "475c10.h"
};
u32 g_475c40[12] = {
#include "475c40.h"
};
u32 g_475c70[12] = {
#include "475c70.h"
};
u32 g_475ca0[14] = {
#include "475ca0.h"
};
u32 g_475cd8[8] = {
#include "475cd8.h"
};
u32 g_475cf8[6] = {
#include "475cf8.h"
};
u32 g_475d10[24] = {
#include "475d10.h"
};
u32 g_475d70[8] = {
#include "475d70.h"
};
u32 g_475d90[12] = {
#include "475d90.h"
};
u32 g_475dc0[12] = {
#include "475dc0.h"
};
u32 g_475df0[12] = {
#include "475df0.h"
};
u32 g_475e20[9] = {
#include "475e20.h"
};
PTR32(void) g_475e44 = {
#include "475e44.h"
};
u32 g_475e48[26] = {
#include "475e48.h"
};
u32 g_475eb0[12] = {
#include "475eb0.h"
};
u32 g_475ee0[12] = {
#include "475ee0.h"
};
u32 g_475f10[8] = {
#include "475f10.h"
};
u32 g_475f30[12] = {
#include "475f30.h"
};
u32 g_475f60[12] = {
#include "475f60.h"
};
u32 g_475f90[4] = {
#include "475f90.h"
};
u32 g_475fa0 = {
#include "475fa0.h"
};
#endif
