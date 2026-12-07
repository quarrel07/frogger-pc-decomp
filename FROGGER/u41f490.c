/* FROGGER.EXE, functions 0x41f490 to 0x421630. */
#include <stddef.h>
#include "frogger.h"

#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#define MAX(a, b) (((a) > (b)) ? (a) : (b))

typedef struct OBJ_41f490 {
    u8 pad0[4];
    s32 field_4;
    u32 field_8;
    u32 field_c;
    u8 pad10[0x58];
    s32 field_68;
} OBJ_41f490;

typedef struct POS_420db0 { u8 pad0[0x14]; s32 x; s32 y; s32 z; } POS_420db0;

/* One 0x128-byte record per object index. */
typedef struct REC_41F490 {
    PTR32(POS_420db0) pos;
    u8 pad4[8];
    u32 field_c;
    u8 pad10[0xe4];
    u32 field_f4[4];
    u8 rest[0x24];
} REC_41F490;

typedef struct SVEC4 {
    s16 vx, vy, vz, pad;
} SVEC4;

typedef struct VEC4 {
    s32 vx, vy, vz, pad;
} VEC4;

typedef struct CELL_41fb80 {
    u8 count;
    u8 pad1;
    u16 first;
} CELL_41fb80;

typedef struct POLY_F4 {
    u32 flags;
    PTR32(u16) verts;
} POLY_F4;

typedef struct OBJ_41f4d0 {
    u32 field_0;
    s32 field_4;
    u32 field_8;
    u32 field_c;
    u8 pad10[0x10];
    s32 field_20;
    s32 field_24;
    PTR32(POLY_F4) field_28;
    u8 pad2c[4];
    s32 x;            /* 0x30 */
    s32 y;            /* 0x34 */
    s32 z;            /* 0x38 */
    u8 pad3c[0x2c];
    s32 field_68;
    u8 pad6c[4];
    s32 dx;           /* 0x70 */
    s32 dy;           /* 0x74 */
    s32 dz;           /* 0x78 */
    u8 pad7c[4];
    s16 field_80;
    s16 field_82;
    s16 field_84;
    u8 pad86[2];
    PTR32(POS_420db0) field_88;
    u8 pad8c[0x15c - 0x8c];
    PTR32(void) field_15c;
} OBJ_41f4d0;

typedef struct OBJ_41fa00 {
    u32 field_0;
    s32 field_4;
    u8 pad8[4];
    s32 field_c;
    u8 pad10[0x18];
    PTR32(u32) model;       /* 0x28 */
    s32 field_2c;
    s32 x;            /* 0x30 */
    s32 y;            /* 0x34 */
    s32 z;            /* 0x38 */
    u8 pad3c[0x10];
    s32 field_4c;
    u8 pad50[0x18];
    s32 field_68;
    u8 pad6c[4];
    s32 dx;           /* 0x70 */
    s32 dy;           /* 0x74 */
    s32 dz;           /* 0x78 */
    u8 pad7c[4];
    s16 field_80;
    s16 field_82;
    s16 field_84;
    u8 pad86[2];
    PTR32(s16) field_88;
    u8 pad8c[0xec - 0x8c];
    PTR32(u16) field_ec;
} OBJ_41fa00;

typedef struct REC { s32 a; s32 b; s32 c; } REC;
typedef struct ENT2 { u16 count; u16 pad[5]; PTR32(REC) recs[1]; } ENT2;

typedef struct GRID_41fb80 {
    u8 pad0[2];
    s16 height;
    PTR32(u16) cells;
} GRID_41fb80;

typedef struct MAP_41fb80 {
    u8 pad0[4];
    s16 width;
    s16 depth;
    s16 origin_x;
    s16 origin_z;
    PTR32(GRID_41fb80) grid;
} MAP_41fb80;

typedef struct OBJ_41fb80 {
    u32 field_0;
    s32 field_4;
    u32 field_8;
    u32 field_c;
    u8 pad10[0x10];
    s32 field_20;
    s32 field_24;
    PTR32(void) field_28;
    u8 pad2c[4];
    s32 x;            /* 0x30 */
    s32 y;            /* 0x34 */
    s32 z;            /* 0x38 */
    u8 pad3c[0x2c];
    s32 field_68;
    u8 pad6c[4];
    s32 dx;           /* 0x70 */
    s32 dy;           /* 0x74 */
    s32 dz;           /* 0x78 */
    u8 pad7c[4];
    s16 field_80;
    s16 field_82;
    s16 field_84;
    u8 pad86[0xec - 0x86];
    PTR32(u16) field_ec;
    s32 field_f0;
    u8 padf4[4];
    s32 field_f8;
    u8 padfc[4];
    s32 field_100;
    s32 field_104;
    s32 field_108;
} OBJ_41fb80;

typedef struct OBJ_420080 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
    u8 pad14[0x180 - 0x14];
    u32 field_180;
} OBJ_420080;

typedef struct INPUT_SLOT {    /* SLOT_499FC0 in u44fd00.c */
    u8 field_00[0x40];
    __int64 flags;
    __int64 field_48;
    u8 rest[400 - 0x50];
} INPUT_SLOT;

typedef struct OBJ_4201c0 {
    u8 pad0[0x20];
    s32 field_20;
    s32 field_24;
    PTR32(void) model;      /* 0x28 */
    s32 field_2c;
    s32 x;            /* 0x30 */
    s32 y;            /* 0x34 */
    s32 z;            /* 0x38 */
    u8 pad3c[0x10];
    s32 field_4c;
    u8 pad50[0x18];
    s32 field_68;
    u8 pad6c[4];
    s32 dx;           /* 0x70 */
    s32 dy;           /* 0x74 */
    s32 dz;           /* 0x78 */
    u8 pad7c[4];
    s16 field_80;
    s16 field_82;
    s16 field_84;
    u8 pad86[0x184 - 0x86];
    s32 field_184;
    s32 field_188;
} OBJ_4201c0;

typedef struct OBJ_420340 {
    u8 pad0[0x28];
    PTR32(void) model;      /* 0x28 */
    u8 pad2c[4];
    s32 x;            /* 0x30 */
    s32 y;            /* 0x34 */
    s32 z;            /* 0x38 */
    u8 pad3c[0x14];
    s32 field_50;
    s32 field_54;
    s32 field_58;
    u8 pad5c[0x14];
    s32 dx;           /* 0x70 */
    s32 dy;           /* 0x74 */
    s32 dz;           /* 0x78 */
    u8 pad7c[0x150 - 0x7c];
    PTR32(u8) field_150;
    u8 pad154[8];
    PTR32(void) field_15c;
} OBJ_420340;

typedef struct ANIM_41fa00 { u8 pad0[0x12]; s16 id; } ANIM_41fa00;
typedef struct ANIMSET_41fa00 { u8 pad0[0x20]; PTR32(ANIM_41fa00) cur; } ANIMSET_41fa00;
typedef struct LINK_4203a0 { u8 pad0[8]; s16 kind; } LINK_4203a0;

typedef struct OBJ_4203a0 {
    u32 field_0;
    s32 field_4;
    u32 field_8;
    s32 field_c;
    u32 field_10;
    PTR32(u32) field_14;
    u8 pad18[0x10];
    PTR32(void) model;      /* 0x28 */
    u8 pad2c[0x44];
    s32 dx;           /* 0x70 */
    s32 dy;           /* 0x74 */
    s32 dz;           /* 0x78 */
    u8 pad7c[0xc];
    PTR32(u32) field_88;
    u8 pad8c[0x20];
    PTR32(ANIMSET_41fa00) field_ac;
    u8 padb0[0x10];
    s32 field_c0;
    u8 padc4[0x154 - 0xc4];
    PTR32(LINK_4203a0) field_154;
} OBJ_4203a0;

typedef struct MATRIX_4207c0 {
    s16 m[9];
    s16 pad;
    s32 t[3];         /* 0x14 */
} MATRIX_4207c0;

typedef struct GROUND_4207c0 {
    s32 height;
    VEC4 a;
    VEC4 b;
} GROUND_4207c0;

typedef struct NODE_420db0 { u8 pad0[0x10]; PTR32(POS_420db0) pos; } NODE_420db0;
typedef struct TARGET_420db0 { u8 pad0[8]; PTR32(NODE_420db0) node; } TARGET_420db0;
typedef struct GOAL_SLOT { u8 pad0[0x18]; PTR32(TARGET_420db0) target; u8 pad1c[0x40]; } GOAL_SLOT;

typedef struct OBJ_420db0 {
    u8 pad0[8];
    u32 field_8;
    u8 padc[0x24];
    s32 x;            /* 0x30 */
    s32 y;
    s32 z;            /* 0x38 */
    u8 pad3c[0x4c];
    PTR32(POS_420db0) field_88;
    u8 pad8c[0x180 - 0x8c];
    s32 field_180;
    PTR32(TARGET_420db0) field_184;
    u8 pad188[0xc];
    s32 field_194;
    s32 field_198;
    s32 field_19c;
    u8 pad1a0[0x14];
    s32 field_1b4;
    u8 pad1b8[4];
    s16 field_1bc;
} OBJ_420db0;

typedef struct MOVER {
    u32 field_00;
    s32 field_04;
    u32 field_08;
    s32 field_0c;
    u32 field_10[4];
    s32 field_20;
    s32 field_24;
    PTR32(POLY_F4) field_28;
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

typedef struct OBJ_421330 {
    u32 field_00;
    u32 field_04;
    s32 index;
    s32 field_0c;
} OBJ_421330;

extern REC_41F490 g_Cameras_497120[];
extern PTR32(POLY_F4) g_48ac9c;
extern s32 g_48acb4;
extern s32 g_origin_x_48aca4;
extern s32 g_origin_z_48aca0;
extern s32 g_Game_map_theme_g_495118;
extern PTR32(CELL_41fb80) g_48acc0;
extern s32 g_475208[];
extern s32 g_4751e0[];
extern VEC4 g_Frog_fixed_vectors_46f158[];
extern PTR32(PTR32(ENT2)) g_497028;
extern INPUT_SLOT g_slots_499fc0[4];
extern PTR32(u32) g_488720;
extern s32 g_48acb8;
extern u32 g_Checkpoint_last_collected_496d38;
extern GOAL_SLOT g_Checkpoint_data_496d70[5];

void JumpFrog_405980(void *obj, u32 a, s32 b, s32 c, s32 d);
void __fastcall FrogRequestAnimation_429160(void *, s32, s32, s32);
void __fastcall GetGridSquareAverageNormal_43f210(void *model, VEC4 *out);
CELL_41fb80 *__fastcall GetGridStack_43f080(s32 x, s32 z);
s32 __fastcall GetGridSquareHeight_43f1c0(void *model);
void *CreateParticleEffect_404860(void *object, s32 kind, void *position);
void __fastcall FrogPlayLoopingSound_409910(void *obj, s32 a);
int abs(int);
void Func_447400(void *m, SVEC4 *in, VEC4 *out);
void __fastcall FrogModeControlStationary_4066c0(void *obj);
void __fastcall FrogKillLoopingSound_409940(void *obj);
void Func_447000(VEC4 *in, VEC4 *out);
void Func_4472c0(VEC4 *a, VEC4 *b, VEC4 *out);
void __fastcall FrogLandedOnLand_407930(void *obj);
s32 __fastcall FrogGetNearestTongueTarget_407e60(void *obj);
void StartTongue_4036d0(void *a, void *b);
void DisplayHUDHelp_4144e0(u32, s32, s32, s32);
void MRSNDPlaySound_44c290(s32, s16 *, s32, s32);
void Func_447660(SVEC4 *in, VEC4 *out);
void __fastcall FrogKill_408c50(void *obj, s32 a, u32 *b);
void __fastcall GetGridInfoFromWorldXZ_43f550(s32, s32, GROUND_4207c0 *);
void __fastcall SetFrogUserMode_405960(void *obj, s32 a);
void __fastcall FROG_FALL_409970(void *obj);

/* FUNCTION 0x0041f490 */
void __fastcall FroguserThrowSetup_41f490(OBJ_41f490 *o)
{
    REC_41F490 *r = &g_Cameras_497120[o->field_8];
    JumpFrog_405980(o, o->field_c - r->field_f4[0], 0, 2, 10);
}

/* FUNCTION 0x0041f4c0 */
void __fastcall FroguserThermalSetup_41f4c0(OBJ_41f490 *o)
{
    o->field_68 = 60;
}

/* FUNCTION 0x0041f4d0 */
void __fastcall FroguserSlippingLandGridSetup_41f4d0(OBJ_41f4d0 *o)
{
    POLY_F4 *old_link;
    s32 sz;
    s32 old_x;
    s32 old_z;
    SVEC4 s;
    VEC4 v;
    VEC4 w;
    CELL_41fb80 *c;
    POLY_F4 *e;
    u32 n;
    s32 sx;
    u32 dir;
    s32 steps;
    s32 x;
    s32 z;

    old_x = o->field_20;
    old_z = o->field_24;
    old_link = o->field_28;
    s.vx = 0;
    s.vy = 0;
    s.vz = 0x19;
    Func_447400(o->field_88, &s, &v);
    o->field_20 = (o->field_88->x - g_origin_x_48aca4 + v.vx) >> 8;
    o->field_24 = (o->field_88->z - g_origin_z_48aca0 + v.vz) >> 8;
    o->field_28 = NULL;
    c = &g_48acc0[g_48acb4 * o->field_24 + o->field_20];
    n = c->count;
    if (n != 0) {
        e = &g_48ac9c[c->first];
        while (n--) {
            if (e->flags & 1) {
                s32 h;

                h = GetGridSquareHeight_43f1c0(e);
                if (abs(o->field_88->y - h) <= 0x1c0) {
                    o->field_28 = e;
                    break;
                }
            }
            e++;
        }
    }
    if (o->field_28 == NULL) {
        o->field_20 = old_x;
        o->field_24 = old_z;
        o->field_28 = old_link;
    }
    GetGridSquareAverageNormal_43f210(o->field_28, &w);
    sx = w.vx > 0x100 ? 1 : (w.vx < -0x100 ? -1 : 0);
    sz = w.vz > 0x100 ? 1 : (w.vz < -0x100 ? -1 : 0);
    w.vy = -w.vy;
    dir = o->field_c;
    if (sx == 0 && sz == 0) {
        steps = 10;
        if (o->dx != 0) {
            if (o->dx < 0) {
                sx = -1;
                sz = 0;
            } else {
                sx = 1;
                sz = 0;
            }
        } else if (o->dz != 0) {
            if (o->dz < 0) {
                sx = 0;
                sz = -1;
            } else {
                sx = 0;
                sz = 1;
            }
        } else {
            switch (dir) {
            case 0:
                sx = 0;
                sz = 1;
                break;
            case 1:
                sx = 1;
                sz = 0;
                break;
            case 2:
                sx = 0;
                sz = -1;
                break;
            case 3:
                sx = -1;
                sz = 0;
                break;
            default:
                sx = 0;
                sz = 0;
                break;
            }
        }
    } else {
        switch (dir) {
        case 0:
            if (sz != 0) {
                if (w.vz >= 0) {
                    steps = g_4751e0[MAX(w.vy >> 9, 0)];
                } else {
                    sz = -1;
                    steps = g_475208[MAX(w.vy >> 9, 0)];
                }
            } else {
                steps = g_4751e0[MAX(w.vy >> 9, 0)];
            }
            break;
        case 1:
            if (sx != 0) {
                if (w.vx >= 0) {
                    steps = g_4751e0[MAX(w.vy >> 9, 0)];
                } else {
                    sx = -1;
                    steps = g_475208[MAX(w.vy >> 9, 0)];
                }
            } else {
                steps = g_4751e0[MAX(w.vy >> 9, 0)];
            }
            break;
        case 2:
            if (sz != 0) {
                if (w.vz <= 0) {
                    steps = g_4751e0[MAX(w.vy >> 9, 0)];
                } else {
                    sz = 1;
                    steps = g_475208[MAX(w.vy >> 9, 0)];
                }
            } else {
                steps = g_4751e0[MAX(w.vy >> 9, 0)];
            }
            break;
        case 3:
            if (sx != 0) {
                if (w.vx <= 0) {
                    steps = g_4751e0[MAX(w.vy >> 9, 0)];
                } else {
                    sx = 1;
                    steps = g_475208[MAX(w.vy >> 9, 0)];
                }
            } else {
                steps = g_4751e0[MAX(w.vy >> 9, 0)];
            }
            break;
        default:
            steps = 10;
            break;
        }
    }
    x = sx + o->field_20;
    z = o->field_24 + sz;
    c = GetGridStack_43f080(x, z);
    n = c->count;
    if (n != 0) {
        e = &g_48ac9c[c->first];
        while (n--) {
            if (e->flags & 1) {
                s32 h;
                s32 y;

                h = GetGridSquareHeight_43f1c0(e);
                y = o->field_88->y;
                if (y >= h && y - h <= 0x1f0)
                    goto found;
                if (y <= h && h - y <= 0x100)
                    goto found;
            }
            e++;
        }
    }
    o->field_0 &= 0xfffebe09;
    o->field_68 = 0;
    o->field_4 = 0;
    o->field_80 = o->x >> 16;
    o->field_82 = o->y >> 16;
    o->field_84 = o->z >> 16;
    o->dx = 0;
    o->dy = 0;
    o->dz = 0;
    return;
found:
    o->field_0 &= ~0x42;
    o->field_20 = x;
    o->field_24 = z;
    o->field_28 = e;
    o->field_c = dir;
    o->field_80 = (x << 8) + g_origin_x_48aca4 + 0x80;
    o->field_82 = GetGridSquareHeight_43f1c0(e);
    o->field_84 = (o->field_24 << 8) + g_origin_z_48aca0 + 0x80;
    o->field_68 = steps;
    o->dx = ((o->field_80 << 16) - o->x) / steps;
    o->dy = ((o->field_82 << 16) - o->y) / steps;
    o->dz = ((o->field_84 << 16) - o->z) / steps;
    FrogRequestAnimation_429160(o, 0x16, 0, 0);
    if (g_Game_map_theme_g_495118 == 7)
        FrogPlayLoopingSound_409910(o, 0x74);
    if (o->field_15c == NULL)
        o->field_15c = CreateParticleEffect_404860(o, 0, NULL);
}
/* FUNCTION 0x0041f9f0 */
void __fastcall FroguserSlippingLandGridControl_41f9f0(void *o)
{
    FrogModeControlStationary_4066c0(o);
}
/* FUNCTION 0x0041fa00 */
s32 __fastcall FroguserSlippingLandGridMovement_41fa00(OBJ_41fa00 *o, s32 unused, u32 *out)
{
    VEC4 a;
    VEC4 b;
    VEC4 c;
    s32 ret;
    if (o->field_68 == 0) {
        o->x = o->field_80 << 16;
        o->y = o->field_82 << 16;
        o->z = o->field_84 << 16;
        o->field_4c = o->field_2c = o->y >> 16;
        o->field_4 = 0;
        FrogKillLoopingSound_409940(o);
        FrogRequestAnimation_429160(o, 14, 0, 0);
        *out = *o->model;
        ret = 7;
    } else {
        o->x += o->dx;
        o->y += o->dy;
        o->z += o->dz;
        o->field_68--;
        ret = 1;
    }
    GetGridSquareAverageNormal_43f210(o->model, &b);
    {
        VEC4 *r = &g_Frog_fixed_vectors_46f158[o->field_c];
        Func_4472c0(r, &b, &a);
    }
    Func_447000(&a, &a);
    Func_4472c0(&b, &a, &c);
    o->field_88[0] = (s16)a.vx;
    o->field_88[3] = (s16)a.vy;
    o->field_88[6] = (s16)a.vz;
    o->field_88[1] = -(s16)b.vx;
    o->field_88[4] = -(s16)b.vy;
    o->field_88[7] = -(s16)b.vz;
    o->field_88[2] = (s16)c.vx;
    o->field_88[5] = (s16)c.vy;
    o->field_88[8] = (s16)c.vz;
    return ret;
}

/* FUNCTION 0x0041fb80 */
void __fastcall FroguserSlippingEntitySetup_41fb80(OBJ_41fb80 *o)
{
    s32 x;
    REC_41F490 *rec;
    s32 dir;
    s32 dz;

    rec = &g_Cameras_497120[o->field_8];
    if (o->field_0 & 4) {
        s32 z;
        POLY_F4 *e;
        s32 i;
        s32 h;
        MAP_41fb80 *m;
        s32 dx;
        CELL_41fb80 *c;
        u32 n;

        m = (MAP_41fb80 *)g_497028[*o->field_ec];
        dir = (o->field_100 + o->field_c) & 3;
        o->field_c = dir;
        switch (dir) {
        case 0:
            dz = 1;
            dx = 0;
            break;
        case 1:
            dx = 1;
            dz = 0;
            break;
        case 2:
            dz = -1;
            dx = 0;
            break;
        case 3:
            dx = -1;
            dz = 0;
            break;
        default:
            dx = 0;
            dz = 0;
            break;
        }
        x = o->field_104 + dx;
        z = o->field_108 + dz;
        o->field_104 = x;
        o->field_108 = z;
        if (x >= 0 && x < m->width && z >= 0 && z < m->depth) {
            GRID_41fb80 *g;

            g = m->grid;
            i = m->width;
            h = g->height;
            i = i * z;
            i = i + x;
            if (g->cells[i] & 1) {
                o->field_0 |= 0x12;
                o->field_20 = x;
                o->field_24 = z;
                o->field_c = dir;
                o->field_28 = NULL;
                o->field_80 = (x << 8) + m->origin_x + 0x80;
                o->field_82 = h;
                o->field_84 = (z << 8) + m->origin_z + 0x80;
                o->field_68 = 10;
                o->dx = ((o->field_80 << 16) - o->field_f0) / 10;
                o->dy = dir;
                o->dz = ((o->field_84 << 16) - o->field_f8) / 10;
                return;
            }
        }
        o->field_0 &= ~2;
        o->field_0 |= 0x10;
        dir = (dir - rec->field_f4[0]) & 3;
        switch (dir) {
        case 0:
            dz = 1;
            dx = 0;
            break;
        case 1:
            dx = 1;
            dz = 0;
            break;
        case 2:
            dz = -1;
            dx = 0;
            break;
        case 3:
            dx = -1;
            dz = 0;
            break;
        }
        x = o->field_20 + dx;
        z = o->field_24 + dz;
            c = GetGridStack_43f080(x, z);
            n = c->count;
            if (n != 0) {
                e = &g_48ac9c[c->first];
                while (n--) {
                    if (e->flags & 1) {
                        o->field_20 = x;
                        o->field_0 &= ~0x42;
                        o->field_24 = z;
                        o->field_28 = e;
                        o->field_c = dir;
                        o->field_80 = (x << 8) + g_origin_x_48aca4 + 0x80;
                        o->field_82 = o->y >> 16;
                        o->field_84 = (z << 8) + g_origin_z_48aca0 + 0x80;
                        o->field_68 = 10;
                        o->dx = ((o->field_80 << 16) - o->x) / 10;
                        o->dy = ((o->field_82 << 16) - o->y) / 10;
                        o->dz = ((o->field_84 << 16) - o->z) / 10;
                        return;
                    }
                    e++;
                }
            }
    }
    o->field_4 = 0;
}

/* Missing from the function list (entry in the table at 0x47517c); bytes are a single jmp. */
/* FUNCTION 0x0041fea0 */
void __fastcall FroguserSlippingEntityControl_41fea0(void *o)
{
    FrogModeControlStationary_4066c0(o);
}

/* FUNCTION 0x0041feb0 */
s32 __fastcall FroguserSlippingEntityMovement_41feb0(OBJ_41fa00 *o, s32 unused, u32 *out)
{
    VEC4 a;
    VEC4 b;
    VEC4 c;
    s32 ret;
    if (o->field_68 == 0) {
        o->x = o->field_80 << 16;
        o->y = o->field_82 << 16;
        o->z = o->field_84 << 16;
        o->field_4 = 0;
        o->field_0 &= ~4;
        ret = 5;
    } else {
        ENT2 *e = g_497028[*o->field_ec];
        s32 y;
        y = ((s16 *)PORT_CAST(REC *)e->recs[0])[1];
        o->x += o->dx;
        o->y += o->dy;
        o->z += o->dz;
        o->y = y << 16;
        ret = 1;
        o->field_68--;
    }
    a.vx = -o->field_88[1];
    a.vy = -o->field_88[4];
    a.vz = -o->field_88[7];
    Func_447000(&a, &a);
    {
        VEC4 *r = &g_Frog_fixed_vectors_46f158[o->field_c];
        Func_4472c0(r, &a, &b);
    }
    Func_447000(&b, &b);
    Func_4472c0(&a, &b, &c);
    o->field_88[0] = (s16)b.vx;
    o->field_88[3] = (s16)b.vy;
    o->field_88[6] = (s16)b.vz;
    o->field_88[1] = -(s16)a.vx;
    o->field_88[4] = -(s16)a.vy;
    o->field_88[7] = -(s16)a.vz;
    o->field_88[2] = (s16)c.vx;
    o->field_88[5] = (s16)c.vy;
    o->field_88[8] = (s16)c.vz;
    return ret;
}
/* FUNCTION 0x00420060 */
void __fastcall FroguserCobwebSetup_420060(OBJ_420080 *o)
{
    if (o->field_4 != 0x104)
        o->field_180 = 0;
}
/* FUNCTION 0x00420080 */
void __fastcall FroguserCobwebControl_420080(OBJ_420080 *o)
{
    __int64 f = g_slots_499fc0[o->field_10].flags;
    if (f & 4)
        o->field_180 += 4;
    else if (f & 2)
        o->field_180 += 4;
    else if (f & 8)
        o->field_180 += 4;
    else if (f & 1)
        o->field_180 += 4;
    else if (o->field_180 != 0)
        o->field_180--;
    if (o->field_180 > 50) {
        u32 dir = 0;
        s32 d = o->field_c - g_Cameras_497120[o->field_8].field_f4[0];
        switch (d) {
        case 0:
            dir = 2;
            break;
        case 1:
            dir = 3;
            break;
        case 3:
            dir = 1;
            break;
        }
        JumpFrog_405980(o, dir, 0, 2, 15);
        o->field_4 = 0;
    }
}

/* FUNCTION 0x004201b0 */
s32 __fastcall FroguserCobwebMovement_4201b0(void *o, s32 unused, u32 *out)
{
    return 0;
}
/* FUNCTION 0x004201c0 */
void __fastcall FroguserBouncyCobwebSetup_4201c0(OBJ_4201c0 *o)
{
    s32 x = (o->field_184 << 8) + g_origin_x_48aca4 + 0x80;
    s32 z = (o->field_188 << 8) + g_origin_z_48aca0 + 0x80;
    s32 n;
    o->field_80 = (o->field_20 << 8) + g_origin_x_48aca4 + 0x80;
    o->field_84 = (o->field_24 << 8) + g_origin_z_48aca0 + 0x80;
    o->field_68 = 6;
    o->field_2c = GetGridSquareHeight_43f1c0(o->model);
    n = o->field_68;
    o->dx = ((x << 16) - o->x) / n;
    o->dy = ((o->field_2c - o->field_4c) << 16) / (n + 1) - (((n + 1) << 20) >> 1);
    o->dz = ((z << 16) - o->z) / n;
    FrogRequestAnimation_429160(o, 16, 0, 0);
}

/* Missing from the function list (entry in the table at 0x475184); bytes are a single ret. */
/* FUNCTION 0x00420290 */
void __fastcall FroguserBouncyCobwebControl_420290(void *o)
{
}
/* FUNCTION 0x004202a0 */
s32 __fastcall FroguserBouncyCobwebMovement_4202a0(OBJ_41fa00 *o, s32 unused, u32 *out)
{
    s32 ret = 0;
    if (o->field_68 != 0) {
        if (--o->field_68 == 0) {
            o->x = o->field_80 << 16;
            o->z = o->field_84 << 16;
            FrogLandedOnLand_407930(o);
            *out = *o->model;
            ret = 7;
        } else {
            if (o->field_68 == 3) {
                o->dx = -o->dx;
                o->dz = -o->dz;
            }
            o->dy += 0x100000;
            o->x += o->dx;
            o->y += o->dy;
            o->z += o->dz;
            ret = 1;
        }
    }
    return ret | 8;
}
/* FUNCTION 0x00420340 */
void __fastcall FroguserSlippingLandNonGridSetup_420340(OBJ_420340 *o)
{
    GetGridSquareHeight_43f1c0(o->model);
    o->dy = 0;
    o->dx = o->x - o->field_50;
    o->dz = o->z - o->field_58;
    if (o->field_150 != NULL)
        o->field_150[8] |= 4;
    if (o->field_15c == NULL)
        o->field_15c = CreateParticleEffect_404860(o, 0, NULL);
}

/* FUNCTION 0x004203a0 */
void __fastcall FroguserSlippingLandNonGridControl_4203a0(OBJ_4203a0 *o)
{
    s32 c;
    u32 dir;
    REC_41F490 *rec;
    u32 *p;
    SVEC4 s;
    VEC4 v;
    VEC4 w;
    __int64 f;

    rec = &g_Cameras_497120[o->field_8];
    dir = 0x80;
    f = g_slots_499fc0[o->field_10].field_48;
    p = o->field_14;
    if (p[0] & f)
        dir = 0;
    else if (p[1] & f)
        dir = 1;
    else if (p[2] & f)
        dir = 2;
    else if (p[3] & f)
        dir = 3;
    else if (p[6] & f && o->field_154 != NULL && o->field_154->kind == 6) {
        void *r;

        o->field_c0 = 0;
        r = PTR_OF(void *, FrogGetNearestTongueTarget_407e60(o));
        if (r != NULL)
            StartTongue_4036d0(o->field_154, r);
        else
            StartTongue_4036d0(o->field_154, NULL);
        DisplayHUDHelp_4144e0(o->field_8, 1, 0, 1);
        MRSNDPlaySound_44c290(0x14, NULL, 0, 0);
    }
    if (dir != 0x80) {
        c = (rec->field_f4[dir & 3] - o->field_c) & 3;
        g_488720[0] = o->field_88[0];
        g_488720[1] = o->field_88[1];
        g_488720[2] = o->field_88[2];
        g_488720[3] = o->field_88[3];
        g_488720[4] = o->field_88[4];
        switch (c) {
        case 0:
            s.vx = 0;
            s.vy = 0;
            s.vz = 10;
            Func_447660(&s, &v);
            GetGridSquareAverageNormal_43f210(o->model, &w);
            if ((v.vx > 0 && w.vx < 0) || (v.vx < 0 && w.vx > 0))
                v.vx = 0;
            if ((v.vz > 0 && w.vz < 0) || (v.vz < 0 && w.vz > 0))
                v.vz = 0;
            o->dx += v.vx << 14;
            o->dz += v.vz << 14;
            return;
        case 1:
            s.vy = 0;
            s.vz = 0;
            s.vx = 15;
            Func_447660(&s, &v);
            o->dx += v.vx << 14;
            o->dz += v.vz << 14;
            if (o->field_ac->cur->id != 0x18) {
                FrogRequestAnimation_429160(o, 0x18, 0, 0);
                if (g_Game_map_theme_g_495118 == 7)
                    FrogPlayLoopingSound_409910(o, 0x74);
            }
            return;
        case 2:
            s.vx = 0;
            s.vy = 0;
            s.vz = -15;
            Func_447660(&s, &v);
            if (v.vx != 0) {
                if (o->dx > 0) {
                    o->dx += v.vx << 13;
                    if (o->dx < 0)
                        o->dx = 0;
                } else {
                    o->dx += v.vx << 13;
                    if (o->dx > 0)
                        o->dx = 0;
                }
            }
            if (v.vz != 0) {
                if (o->dz > 0) {
                    o->dz += v.vz << 13;
                    if (o->dz < 0)
                        o->dz = 0;
                } else {
                    o->dz += v.vz << 13;
                    if (o->dz > 0)
                        o->dz = 0;
                }
            }
            return;
        case 3:
            s.vy = 0;
            s.vz = 0;
            s.vx = -15;
            Func_447660(&s, &v);
            o->dx += v.vx << 14;
            o->dz += v.vz << 14;
            if (o->field_ac->cur->id != 0x19) {
                FrogRequestAnimation_429160(o, 0x19, 0, 0);
                if (g_Game_map_theme_g_495118 == 7)
                    FrogPlayLoopingSound_409910(o, 0x74);
            }
            return;
        }
    }
}
typedef struct OBJ_4207c0 {
    u32 field_0;
    s32 field_4;
    u32 field_8;
    u32 field_c;
    u8 pad10[0x10];
    s32 field_20;
    s32 field_24;
    PTR32(POLY_F4) field_28;
    s32 field_2c;
    s32 x;            /* 0x30 */
    s32 y;            /* 0x34 */
    s32 z;            /* 0x38 */
    u8 pad3c[0x10];
    s32 field_4c;
    s32 field_50;
    s32 field_54;
    s32 field_58;
    u8 pad5c[0xc];
    s32 field_68;
    u8 pad6c[4];
    s32 dx;           /* 0x70 */
    s32 dy;           /* 0x74 */
    s32 dz;           /* 0x78 */
    u8 pad7c[0xc];
    PTR32(MATRIX_4207c0) field_88;
    u8 pad8c[0x150 - 0x8c];
    PTR32(u8) field_150;
    u8 pad154[8];
    PTR32(u8) field_15c;
} OBJ_4207c0;

/* Unused names: they keep the next functions identical. */
typedef char pad_4207c0_0[1], pad_4207c0_1[1], pad_4207c0_2[1];

/* FUNCTION 0x004207c0 */
s32 __fastcall FroguserSlippingLandNonGridMovement_4207c0(OBJ_4207c0 *o, s32 unused, u32 *out)
{
    s32 ret = 3;
    CELL_41fb80 *c;
    POLY_F4 *e;
    VEC4 d;
    u32 k;
    VEC4 b;
    VEC4 a;
    s32 cz;
    s32 cx;
    GROUND_4207c0 g;
    VEC4 e3;
    if (o->field_20 < 0 || g_48acb4 <= o->field_20 || o->field_24 < 0 || g_48acb8 <= o->field_24) {
        FrogKill_408c50(o, 2, NULL);
        return 3;
    }
    cx = (o->field_88->t[0] - g_origin_x_48aca4) >> 8;
    cz = (o->field_88->t[2] - g_origin_z_48aca0) >> 8;
    c = &g_48acc0[cz * g_48acb4 + cx];
    if (c->count == 0) {
        if (!(o->field_0 & 0x80)) {
            o->field_68 = 0x7ffffff;
            o->field_28 = NULL;
            o->field_0 |= 0x2080;
        }
        if (o->field_15c != NULL) {
            o->field_15c[0xb] |= 1;
            o->field_15c = NULL;
        }
        o->field_4 = 1;
        return 3;
    }
    GetGridSquareAverageNormal_43f210(o->field_28, &a);
    GetGridInfoFromWorldXZ_43f550(o->field_88->t[0], o->field_88->t[2], &g);
    Func_4472c0(&g.a, &g.b, &d);
    if (o->dx > 0) {
        if (g.a.vy < -0xdac)
            o->dx /= 3;
    } else if (o->dx < 0 && g.a.vy > 0xdac)
        o->dx /= 3;
    if (o->dz > 0) {
        if (g.b.vy < -0xdac)
            o->dz /= 3;
    } else if (o->dz < 0 && g.b.vy > 0xdac)
        o->dz /= 3;
    if (o->dx > 0)
        o->dx = MIN(o->dx + d.vx * 8, 0x500000);
    else
        o->dx = MAX(o->dx + d.vx * 8, -0x500000);
    if (o->dz > 0)
        o->dz = MIN(o->dz + d.vz * 8, 0x500000);
    else
        o->dz = MAX(o->dz + d.vz * 8, -0x500000);
    o->dy += 0x80000;
    a.vx = -o->field_88->m[1];
    a.vy = -o->field_88->m[4];
    a.vz = -o->field_88->m[7];
    Func_447000(&a, &a);
    {
        VEC4 *r = &g_Frog_fixed_vectors_46f158[o->field_c];
        Func_4472c0(r, &a, &b);
    }
    Func_447000(&b, &b);
    Func_4472c0(&a, &b, &e3);
    o->field_88->m[0] = (s16)b.vx;
    o->field_88->m[3] = (s16)b.vy;
    o->field_88->m[6] = (s16)b.vz;
    o->field_88->m[1] = -(s16)a.vx;
    o->field_88->m[4] = -(s16)a.vy;
    o->field_88->m[7] = -(s16)a.vz;
    o->field_88->m[2] = (s16)e3.vx;
    o->field_88->m[5] = (s16)e3.vy;
    o->field_88->m[8] = (s16)e3.vz;
    if (abs(o->dz) < abs(o->dx)) {
        if (o->dx > 0) {
            if (o->field_c != 1) {
                o->field_c = 1;
                ret = 0xb;
            }
        } else if (o->field_c != 3) {
            o->field_c = 3;
            ret = 0xb;
        }
    } else if (o->dz > 0) {
        if (o->field_c != 0) {
            o->field_c = 0;
            ret = 0xb;
        }
    } else if (o->field_c != 2) {
        o->field_c = 2;
        ret = 0xb;
    }
    o->x += o->dx;
    o->y += o->dy;
    o->z += o->dz;
    if (o->y > g.height << 16) {
        o->dy = 0;
        o->y = g.height << 16;
    }
    k = c->count;
    if (k != 0) {
        e = &g_48ac9c[c->first];
        while (k--) {
            if (e->flags & 1) {
                s32 h = GetGridSquareHeight_43f1c0(e);
                u32 f = e->flags;
                if (f & 0x1000 && abs(o->field_88->t[1] - h) < 0xc4) {
                    o->x = o->field_50;
                    o->y = o->field_54;
                    o->z = o->field_58;
                    FrogKill_408c50(o, 2, NULL);
                    return ret;
                }
                if (f & 4) {
                    if (f & 0x80) {
                        if (o->field_88->t[1] - h > 0xc4) {
                            o->x = o->field_50;
                            o->y = o->field_54;
                            o->z = o->field_58;
                            FrogKill_408c50(o, 2, NULL);
                            return ret;
                        }
                    } else if (abs(o->field_88->t[1] - h) < 0x80) {
                        o->x = o->field_50;
                        o->y = o->field_54;
                        o->z = o->field_58;
                        FrogKill_408c50(o, 2, NULL);
                        return ret;
                    }
                }
                if (f & 0x800) {
                    if (o->field_15c != NULL) {
                        o->field_15c[0xb] |= 1;
                        o->field_15c = NULL;
                    }
                    SetFrogUserMode_405960(o, 0x10d);
                    return ret;
                }
                if (o->field_88->t[1] - h < 0x200) {
                    o->field_88->t[1] = h;
                    o->field_28 = e;
                    o->field_20 = cx;
                    o->field_24 = cz;
                    if (!(e->flags & 0x80)) {
                        o->field_2c = o->y >> 16;
                        o->field_4c = o->y >> 16;
                        if (o->field_150 != NULL)
                            *(u16 *)(o->field_150 + 8) &= ~4;
                        if (o->field_15c != NULL) {
                            o->field_15c[0xb] |= 1;
                            o->field_15c = NULL;
                        }
                        o->field_4 = 0;
                    }
                    return ret;
                }
                if (f & 0x80) {
                    FrogKill_408c50(o, 2, NULL);
                    return ret;
                }
            }
            e++;
        }
    }
    o->field_2c = o->y >> 16;
    o->field_4c = o->y >> 16;
    if (!(o->field_0 & 0x80)) {
        o->field_68 = 0x7ffffff;
        o->field_0 |= 0x2080;
    }
    if (o->field_15c != NULL) {
        o->field_15c[0xb] |= 1;
        o->field_15c = NULL;
    }
    o->field_4 = 0;
    return ret;
}

/* FUNCTION 0x00420da0 */
s32 __fastcall FroguserMoveFroggerToTargetAndBackMovement_420da0(void *o, s32 unused, u32 *out)
{
    return 0;
}
/* FUNCTION 0x00420db0 */
void __fastcall FroguserCheckpointCollectedSetup_420db0(OBJ_420db0 *o)
{
    TARGET_420db0 *t;
    s32 dy;
    NODE_420db0 *n;
    g_Cameras_497120[o->field_8].field_c |= 2;
    t = g_Checkpoint_data_496d70[g_Checkpoint_last_collected_496d38].target;
    o->field_1b4 = 0;
    o->field_184 = t;
    n = t->node;
    o->field_1bc = 6;
    dy = ((o->field_88->y - n->pos->y - 0x100) << 16) / 7 - 0x380000;
    o->field_194 = (o->x - (n->pos->x << 16)) / 6;
    o->field_198 = dy;
    o->field_19c = (o->z - (n->pos->z << 16)) / 6;
}
/* FUNCTION 0x00420e70 */
s32 __fastcall FroguserCheckpointCollectedMovement_420e70(OBJ_420db0 *o, s32 unused, u32 *out)
{
    NODE_420db0 *n = o->field_184->node;
    o->field_180 = 0;
    switch (o->field_1b4) {
    case 0:
        if (o->field_1bc--) {
            o->field_198 += 0x100000;
            if (n != NULL) {
                n->pos->x += o->field_194 >> 16;
                n->pos->y += o->field_198 >> 16;
                n->pos->z += o->field_19c >> 16;
            }
        } else {
            o->field_1b4 = 1;
        }
        break;
    case 1:
        o->field_1b4 = 2;
        o->field_1bc = 30;
        break;
    case 2:
        if (!o->field_1bc--) {
            FrogRequestAnimation_429160(o, 1, 0, 0);
            o->field_1b4 = 3;
        }
        break;
    case 3: {
        s32 *y = &o->field_88->y;
        s32 v = *y;
        if (g_Cameras_497120[0].pos->y - 100 < v) {
            *y = v - 100;
            if (n != NULL)
                n->pos->y -= 100;
        } else {
            o->field_1b4 = 4;
            o->field_1bc = 10;
        }
        break;
    }
    case 4:
        if (!o->field_1bc--)
            o->field_1b4 = 5;
        break;
    case 5:
        o->field_180 = 1;
        break;
    }
    return 0;
}

/* FUNCTION 0x00421030 */
void __fastcall FroguserLevelStartBounceSetup_421030(MOVER *m)
{
    m->dx = 0;
    m->dy = 0;
    m->dz = 0;
}

/* FUNCTION 0x00421040 */
s32 __fastcall FroguserLevelStartBounceMovement_421040(MOVER *m, s32 unused, u32 *out)
{
    if ((*(s32 *)(m->field_88 + 0x18) << 16) > m->field_e0) {
        m->dy = m->dy * 2 / -3;
        m->field_00 |= 0x8000;
        if (m->dy > -0x100000) {
            m->dy = 0;
            SetFrogUserMode_405960(m, 0x10a);
            return 9;
        }
    }
    m->dy += 0x100000;
    m->x += m->dx;
    m->y += m->dy;
    m->z += m->dz;
    return 9;
}

/* FUNCTION 0x004210d0 */
void __fastcall FroguserLevelStartComeToRestSetup_4210d0(MOVER *m)
{
    m->dx = 0;
    m->dy = 0;
    m->dz = 0;
}

/* FUNCTION 0x004210e0 */
s32 __fastcall FroguserLevelStartComeToRestMovement_4210e0(MOVER *m, s32 unused, u32 *out)
{
    if ((*(s32 *)(m->field_88 + 0x18) << 16) >= m->field_e0) {
        m->y = m->field_e0;
        m->dx = 0;
        m->dy = 0;
        m->dz = 0;
        return 9;
    }
    m->dy += 0x100000;
    m->x += m->dx;
    m->y += m->dy;
    m->z += m->dz;
    return 9;
}

/* FUNCTION 0x00421150 */
void __fastcall FroguserSlippingSimpleLandGridSetup_421150(MOVER *m)
{
    s32 dir;
    s32 dx;
    s32 dz;
    s32 z;
    CELL_41fb80 *cell;
    POLY_F4 *p;
    u32 n;
    s32 x;

    dir = m->field_0c;
    switch (dir) {
    case 0:
        dx = 0;
        dz = 1;
        break;
    case 1:
        dx = 1;
        dz = 0;
        break;
    case 2:
        dx = 0;
        dz = -1;
        break;
    case 3:
        dx = -1;
        dz = 0;
        break;
    default:
        dx = 0;
        dz = 0;
        break;
    }
    x = dx + m->field_20;
    z = m->field_24 + dz;
    cell = GetGridStack_43f080(x, z);
    n = cell->count;
    if (n != 0) {
        p = g_48ac9c + cell->first;
        while (n--) {
            if (p->flags & 1) {
                s32 y;
                s32 h;

                h = GetGridSquareHeight_43f1c0(p);
                y = *(s32 *)(m->field_88 + 0x18);
                if (y >= h && y - h <= 0x1c0) {
                    goto found;
                }
                if (y <= h && h - y <= 0x100) {
                    goto found;
                }
            }
            p++;
        }
    }
    m->steps = 0;
    m->field_04 = 0;
    m->field_80 = m->x >> 16;
    m->field_82 = m->y >> 16;
    m->field_84 = m->z >> 16;
    return;
found:
    m->field_00 &= ~0x42;
    m->field_20 = x;
    m->field_24 = z;
    m->field_28 = p;
    m->field_0c = dir;
    m->field_80 = (x << 8) + (s16)g_origin_x_48aca4 + 0x80;
    m->field_82 = GetGridSquareHeight_43f1c0(p);
    m->field_84 = (m->field_24 << 8) + (s16)g_origin_z_48aca0 + 0x80;
    m->steps = 10;
    m->dx = ((m->field_80 << 16) - m->x) / 10;
    m->dy = ((m->field_82 << 16) - m->y) / 10;
    m->dz = ((m->field_84 << 16) - m->z) / 10;
    FrogRequestAnimation_429160(m, 0x16, 0, 0);
    if (g_Game_map_theme_g_495118 == 7) {
        FrogPlayLoopingSound_409910(m, 0x74);
    }
}

/* FUNCTION 0x00421330 */
void __fastcall FroguserBounceSetup_421330(OBJ_421330 *o)
{
    REC_41F490 *r = &g_Cameras_497120[o->index];
    JumpFrog_405980(o, o->field_0c - r->field_f4[0], 2, 2, 0xf);
}

/* FUNCTION 0x00421360 */
void FroguserBounceControl_421360(void)
{
}

/* FUNCTION 0x00421370 */
s32 __fastcall FroguserBounceMovement_421370(MOVER *m, s32 unused, u32 *out)
{
    if (m->steps == 0) {
        m->x = m->field_80 << 16;
        m->y = m->field_82 << 16;
        m->z = m->field_84 << 16;
        m->field_4c = m->field_2c = m->y >> 16;
        m->field_04 = 0;
        FrogRequestAnimation_429160(m, 0xe, 0, 0);
        *out = m->field_28->flags;
        return 7;
    }
    m->x += m->dx;
    m->y += m->dy;
    m->z += m->dz;
    m->steps--;
    return 1;
}

/* FUNCTION 0x00421410 */
void __fastcall FroguserCliffRollSetup_421410(MOVER *m)
{
    VEC4 v;
    s32 dx, dz;
    s32 x, z;
    CELL_41fb80 *cell;
    POLY_F4 *p;
    u32 n;

    GetGridSquareAverageNormal_43f210(m->field_28, &v);
    if (abs(v.vz) < abs(v.vx)) {
        if (v.vx > 0x100) {
            dx = 1;
            dz = 0;
            m->field_0c = 1;
        } else if (v.vx < -0x100) {
            dx = -1;
            dz = 0;
            m->field_0c = 3;
        } else {
            dx = 0;
            dz = 0;
        }
    } else {
        if (v.vz > 0x100) {
            m->field_0c = 0;
            dz = 1;
        } else if (v.vz < -0x100) {
            m->field_0c = 2;
            dz = -1;
        } else {
            dz = 0;
        }
        dx = 0;
    }
    if (dx + dz == 0) {
        FrogKill_408c50(m, 2, NULL);
        return;
    }
    x = m->field_20 + dx;
    z = m->field_24 + dz;
    cell = GetGridStack_43f080(x, z);
    n = cell->count;
    if (n != 0) {
        p = g_48ac9c + cell->first;
        while (n--) {
            if (p->flags & 1) {
                s32 h;

                if (p->flags == 1) {
                    m->field_28 = NULL;
                    return;
                }
                h = GetGridSquareHeight_43f1c0(p);
                if (*(s32 *)(m->field_88 + 0x18) < h) {
                    goto found;
                }
            }
            p++;
        }
        FrogKill_408c50(m, 2, NULL);
        return;
found:
        m->field_00 &= ~0x42;
        m->field_20 = x;
        m->field_24 = z;
        m->field_28 = p;
        m->field_80 = (x << 8) + (s16)g_origin_x_48aca4 + 0x80;
        m->field_82 = GetGridSquareHeight_43f1c0(p);
        m->field_84 = (m->field_24 << 8) + (s16)g_origin_z_48aca0 + 0x80;
        m->field_00 &= ~8;
        m->field_04 = 0x10d;
        m->steps = 0x14;
        m->dx = ((m->field_80 << 16) - m->x) / 0x14;
        m->dy = ((m->field_82 << 16) - m->y) / 0x14;
        m->dz = ((m->field_84 << 16) - m->z) / 0x14;
        FrogRequestAnimation_429160(m, 0x22, 0, 0);
        return;
    }
    m->field_28 = NULL;
}

/* FUNCTION 0x00421630 */
s32 __fastcall FroguserCliffRollMovement_421630(MOVER *m, s32 unused, u32 *out)
{
    VEC4 v;
    VEC4 a;
    VEC4 c;
    GROUND_4207c0 g;
    s32 dx, dz;
    s32 x, z;
    CELL_41fb80 *cell;
    POLY_F4 *p;
    u32 n;
    VEC4 *dir;

    if (m->field_28 == NULL) {
        FROG_FALL_409970(m);
        m->field_00 |= 0x80;
        FrogRequestAnimation_429160(m, 6, 0, 0);
        return 0;
    }
    if (m->steps == 0) {
        m->x = m->field_80 << 16;
        m->y = m->field_82 << 16;
        m->z = m->field_84 << 16;
        m->field_4c = m->field_2c = m->y >> 16;
        if (!(m->field_28->flags & 0x800)) {
            FrogKill_408c50(m, 2, NULL);
            return 0;
        }
        GetGridSquareAverageNormal_43f210(m->field_28, &v);
        if (abs(v.vz) < abs(v.vx)) {
            if (v.vx > 0x100) {
                dx = 1;
                dz = 0;
                m->field_0c = 1;
            } else if (v.vx < -0x100) {
                dx = -1;
                dz = 0;
                m->field_0c = 3;
            } else {
                dx = 0;
                dz = 0;
            }
        } else {
            if (v.vz > 0x100) {
                m->field_0c = 0;
                dz = 1;
            } else if (v.vz < -0x100) {
                m->field_0c = 2;
                dz = -1;
            } else {
                dz = 0;
            }
            dx = 0;
        }
        if (dx + dz == 0) {
            FrogKill_408c50(m, 2, NULL);
            return 0;
        }
        x = m->field_20 + dx;
        z = m->field_24 + dz;
        cell = GetGridStack_43f080(x, z);
        n = cell->count;
        if (n != 0) {
            p = g_48ac9c + cell->first;
            while (n--) {
                if (p->flags & 1) {
                    s32 h = GetGridSquareHeight_43f1c0(p);

                    if (*(s32 *)(m->field_88 + 0x18) - h < 0) {
                        goto found;
                    }
                    p++;
                }
            }
        }
        FrogKill_408c50(m, 2, NULL);
        return 0;
found:
        m->field_00 &= ~0x42;
        m->field_20 = x;
        m->field_24 = z;
        m->field_28 = p;
        m->field_80 = (x << 8) + (s16)g_origin_x_48aca4 + 0x80;
        m->field_82 = GetGridSquareHeight_43f1c0(p);
        m->field_84 = (m->field_24 << 8) + (s16)g_origin_z_48aca0 + 0x80;
        m->steps = 0x14;
        m->dx = ((m->field_80 << 16) - m->x) / 0x14;
        m->dy = ((m->field_82 << 16) - m->y) / 0x14;
        m->dz = ((m->field_84 << 16) - m->z) / 0x14;
        return 0;
    }
    m->x += m->dx;
    m->y += m->dy;
    m->z += m->dz;
    m->steps--;
    GetGridSquareAverageNormal_43f210(m->field_28, &v);
    dir = &g_Frog_fixed_vectors_46f158[m->field_0c];
    Func_4472c0(dir, &v, &a);
    Func_447000(&a, &a);
    Func_4472c0(&v, &a, &c);
    ((s16 *)m->field_88)[0] = (s16)a.vx;
    ((s16 *)m->field_88)[3] = (s16)a.vy;
    ((s16 *)m->field_88)[6] = (s16)a.vz;
    ((s16 *)m->field_88)[1] = -(s16)v.vx;
    ((s16 *)m->field_88)[4] = -(s16)v.vy;
    ((s16 *)m->field_88)[7] = -(s16)v.vz;
    ((s16 *)m->field_88)[2] = (s16)c.vx;
    ((s16 *)m->field_88)[5] = (s16)c.vy;
    ((s16 *)m->field_88)[8] = (s16)c.vz;
    GetGridInfoFromWorldXZ_43f550(*(s32 *)(m->field_88 + 0x14), *(s32 *)(m->field_88 + 0x1c), &g);
    *(s32 *)(m->field_88 + 0x18) = g.height - 0x1e;
    return 1;
}
/* ---- Variables ---- */
#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u41f490.h"
u32 g_state_handlers_475138[14] = {
#include "475138.h"
};
u32 g_handlers_475170[14] = {
#include "475170.h"
};
u32 g_update_handlers_4751a8[14] = {
#include "4751a8.h"
};
s32 g_4751e0[10] = {
#include "4751e0.h"
};
s32 g_475208[10] = {
#include "475208.h"
};
#endif
