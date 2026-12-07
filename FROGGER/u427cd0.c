/* FROGGER.EXE, functions 0x427cd0 to 0x4287c0. */
#include <stddef.h>
#include "frogger.h"

/* A rotation matrix with a translation (as on the PlayStation). */
typedef struct MATRIX {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

/* An entry of the table at 0x496d70 (0x5c bytes). */
typedef struct ENT5C {
    u32 field_0;
    u32 field_4;
    s32 field_8;
    u16 field_c;
    u16 field_e;
    u16 field_10;
    u16 field_12;
    u32 field_14;
    PTR32(u8) field_18;
    u32 field_1c;
    s32 field_20;
    u32 field_24;
    MATRIX mat;             /* +0x28 */
    s32 field_48[4];
    u32 field_58;
} ENT5C;

/* A 0x20-byte object type entry. */
typedef struct TYPE_ENTRY {
    s32 kind;
    u8 field_4[0x1c];
} TYPE_ENTRY;

/* 0x24 bytes at most (the next variable is 0x496d64). Its fields are those of a slot record (0x496d70) from +4, up to
 * the matrix; FrogGetNearestCheckpoint_408b60 tests it after the five slots in the same way. */
typedef struct EXTRA_GOAL {
    u32 field_00;
    s32 owner;                  /* +0x04: a player index, or -1 */
    s16 x;                      /* +0x08 */
    s16 y;
    s16 z;
    s16 field_0e;
    u32 field_10;
    PTR32(void) target;  /* +0x14 */
    u32 field_18[3];
} EXTRA_GOAL;

/* Unused names: they keep the next functions identical. */
/* 0x2d4-byte player record. Only the field used here is named. */
typedef struct PLAYER {
    u8 field_00[0x88];
    PTR32(MATRIX) matrix;   /* +0x88 */
    u8 field_8c[0x248];
} PLAYER;

typedef struct SVEC {
    s16 x, y, z, pad;
} SVEC;

typedef struct VECTOR {
    s32 x, y, z, pad;
} VECTOR;

typedef struct OBJ_428390 {
    u32 flags;
    s32 state;
    u8 pad8[0x28];
    s32 x, y, z;            /* +0x30 */
    u8 pad3c[0x14];
    s32 old_x, old_y, old_z; /* +0x50 */
    u8 pad5c[0xc];
    s32 steps;              /* +0x68 */
    u8 pad6c[4];
    s32 dx, dy, dz;         /* +0x70 */
    u8 pad7c[0xc];
    PTR32(MATRIX) matrix;   /* +0x88 */
    u8 pad8c[0x60];
    PTR32(u16) field_ec;
    s32 field_f0;
    u8 padf4[4];
    s32 field_f8;
    u8 padfc[8];
    s32 field_104;
    s32 field_108;
} OBJ_428390;

/* State block at +0x4c of the object handled at 0x428670. */
typedef struct PULSE_STATE {
    s32 state;
    PTR32(s16) field_4;
    PTR32(u8) field_8;
    u8 field_c[0x10];
    u8 level;               /* +0x1c */
    s8 step;                /* +0x1d */
} PULSE_STATE;

/* A map grid cell: polygon count and first polygon index. */
typedef struct MAP_CELL {
    u8 count;
    u8 field_1;
    u16 poly;               /* +0x2 */
} MAP_CELL;

typedef struct MAP_POLY {
    u32 flags;
    PTR32(u16) verts;             /* +0x4 */
} MAP_POLY;

void __fastcall PlayMovingSound_40e770(u8 *obj, s32 a, s32 b, s32 c);
u8 *__cdecl MRCreatePgen_44fb80(void *def, void *pos, s32 a, void *b);
void __cdecl GameAddObjectToViewportsStoreInstances_430ff0(u8 *o, void *p);
int __cdecl rand(void);
s32 __cdecl Func_446ee0(s32 angle);
void __cdecl MRSNDPitchBend_44c5d0(s32 id, s32 v);
void __fastcall ENTSTRCreateStationaryMOF_42a610(u8 *obj);
void __cdecl MRAnimEnvFlipbookSetAction_451510(void *a, s32 b);
void __fastcall ENTSTRKillStationaryMOF_42a670(void *obj);
void __cdecl Func_447400(MATRIX *m, SVEC *v, VECTOR *out);
void __fastcall FrogKill_408c50(u32 *obj, s32 a, s32 b);
void __fastcall UpdateFrogPositionalInfo_4058d0(u32 *obj);
void __cdecl Func_447860(MATRIX *in, MATRIX *out);
void __cdecl AddFrogScore_411ba0(void *a, s32 b, s32 c);
void __fastcall LiveEntitySetAction_42bb20(u8 *obj, s32 mode);
void __cdecl GameAddObjectToViewports_430fb0(u8 *h);
s16 *__cdecl SetupHUDScript_413270(void *def, s32 a);
void __fastcall LiveEntityInitPop_42bdd0(u8 *obj);
void __fastcall LiveEntityStartPolyPiecePop_42be60(u8 *obj);
void __fastcall LiveEntityFreePop_42c020(u8 *obj);
void __fastcall SetLiveEntityScaleColours_42af80(u8 *obj, s32 r, s32 g, s32 b);
void __fastcall SetLiveEntityCustomAmbient_42b110(u8 *obj, s32 r, s32 g, s32 b);
void __cdecl UpdateHUDScript_412460(s16 *p, s32 a);
void __cdecl KillHUDScript_4142f0(s16 *p);
void __fastcall FROG_FALL_409970(u32 *obj);

extern u8 g_473ac0[];
extern u8 g_475e20[];
extern PTR32(void) g_475e44;
extern u8 g_476130[];
extern PTR32(void) g_4769b8[];
extern PTR32(void) g_476a08[];
extern PTR32(void) g_476a58[];
extern PTR32(MAP_POLY) g_48ac9c;
extern s32 g_origin_z_48aca0;
extern s32 g_origin_x_48aca4;
extern s32 g_48acb4;
extern PTR32(MAP_CELL) g_48acc0;
extern u32 g_part_list_count_494764;
extern s32 g_49476c;
extern s32 g_49509c;
extern s32 g_Game_map_theme_g_495118;
extern u32 g_495124;
extern s16 g_Fade_bottom_right_pos_a_496908[3];
extern s16 g_Fade_top_left_pos_496988[3];
extern EXTRA_GOAL g_496d40;
extern u32 g_Checkpoints_496d64;
extern u32 g_Gold_frogs_496d68;
extern ENT5C g_Checkpoint_data_496d70[];
extern PTR32(PTR32(u8)) g_496fdc;
extern PTR32(PTR32(u8)) g_497028;
extern PTR32(u8) g_49702c;
extern PTR32(TYPE_ENTRY) g_4984d8[];
extern PLAYER g_players_498650[4];
extern s32 g_MRFrame_number_l_49aa98;

#pragma intrinsic(abs)

void __fastcall ENTSTRGenCreateBonusFly_427cd0(u8 *obj);
void __fastcall ENTSTRGenUpdateBonusFly_427dd0(u8 *obj);
void __fastcall ENTSTRGenKillBonusFly_427e60(u8 *obj);
void InitialiseCheckPoints_427e70(void);
void __fastcall ENTSTRGenCreateCheckPoint_427fe0(u8 *obj);
void __fastcall ENTSTRGenUpdateCheckPoint_4280f0(u8 *obj);
void __fastcall ENTSTRGenKillCheckPoint_428240(u8 *obj);
void __fastcall ENTSTRGenCreateMultiPoint_428270(u8 *obj);
void __fastcall ENTSTRGenKillMultiPoint_428360(u8 *obj);
void __fastcall GenBlockCollPrimCallback_428390(void *p, s32 unused, s32 arg);
void __fastcall GenButterFlyCallBack_4284e0(void *a, u8 *b, s32 unused);
void __fastcall ENTSTRGenCreateTopLeft_428500(u8 *obj);
void __fastcall ENTSTRGenCreateBottomRight_428530(u8 *obj);
void __fastcall ENTSTRGenCreateGoldFrog_428560(u8 *obj);
void __fastcall ENTSTRGenUpdateGoldFrog_428670(u8 *obj);
void __fastcall ENTSTRGenKillGoldFrog_428760(u8 *obj);
void __fastcall GenBlockWaterFallCollPrimCallback_4287a0(u32 *obj, s32 unused, s32 arg);
void __fastcall GenBlockFallCollPrimCallback_4287c0(void *p0, void *b0, s32 unused);

/* FUNCTION 0x00427cd0 */
void __fastcall ENTSTRGenCreateBonusFly_427cd0(u8 *obj)
{
    u8 *src;
    u16 *id;
    *(PTR32(MATRIX) *)(obj + 0x10) = (MATRIX *)(obj + 0x14);
    src = *(PTR32(u8) *)(obj + 8) + 0x18;
    *(u32 *)&(*(PTR32(MATRIX) *)(obj + 0x10))->m[0][0] = 0x1000;
    *(u32 *)&(*(PTR32(MATRIX) *)(obj + 0x10))->m[0][2] = 0;
    *(u32 *)&(*(PTR32(MATRIX) *)(obj + 0x10))->m[1][1] = 0x1000;
    *(u32 *)&(*(PTR32(MATRIX) *)(obj + 0x10))->m[2][0] = 0;
    (*(PTR32(MATRIX) *)(obj + 0x10))->m[2][2] = 0x1000;
    (*(PTR32(MATRIX) *)(obj + 0x10))->t[0] = *(s32 *)(src + 0x14);
    (*(PTR32(MATRIX) *)(obj + 0x10))->t[1] = *(s32 *)(src + 0x18);
    (*(PTR32(MATRIX) *)(obj + 0x10))->t[2] = *(s32 *)(src + 0x1c);
    if (g_49509c == 1) {
        id = (u16 *)(src + 0x20);
        g_475e44 = g_476a08[*id];
    } else {
        id = (u16 *)(src + 0x20);
        g_475e44 = g_4769b8[*id];
    }
    *(PTR32(u8) *)(obj + 0x34) = MRCreatePgen_44fb80(g_475e20, *(PTR32(MATRIX) *)(obj + 0x10), 0x80, 0);
    GameAddObjectToViewportsStoreInstances_430ff0(*(PTR32(u8) *)(obj + 0x34), obj + 0x3c);
    *(u32 *)(obj + 0xc) |= 0x8000;
    *(u32 *)(obj + 0xc) &= ~0x400;
    if (*(s32 *)(obj + 0x54) == 0) {
        if (*id == 8)
            PlayMovingSound_40e770(obj, 0x2c, 0x100, 0x300);
        else
            PlayMovingSound_40e770(obj, 0x15, 0x100, 0x300);
    }
}

/* FUNCTION 0x00427dd0 */
void __fastcall ENTSTRGenUpdateBonusFly_427dd0(u8 *obj)
{
    u8 *e = *(PTR32(u8) *)(obj + 8);
    if (!(*(u16 *)(e + 6) & 4)) {
        u8 *m;
        *(s32 *)(*(PTR32(u8) *)(obj + 0x10) + 0x18) = (Func_446ee0(((g_MRFrame_number_l_49aa98 + (*(u16 *)(e + 2) & 7) * 2) & 0x3f) << 6) >> 6) + *(s32 *)(e + 0x30) + 0x40;
        m = *(PTR32(u8) *)(obj + 0x54);
        if (m != 0) {
            s32 id = *(s32 *)(m + 0x24);
            if (id != -1) {
                s32 k = 0x40 - (rand() & 0xf);
                k += (rand() & 3) * 8;
                MRSNDPitchBend_44c5d0(id, k - (Func_446ee0(g_MRFrame_number_l_49aa98 << 8) >> 8));
            }
        }
    }
}

/* FUNCTION 0x00427e60 */
void __fastcall ENTSTRGenKillBonusFly_427e60(u8 *obj)
{
    (*(PTR32(u8) *)(obj + 0x34))[0xb] |= 1;
}

/* FUNCTION 0x00427e70 */
void InitialiseCheckPoints_427e70(void)
{
    PTR32(u8) *pp;
    u32 i;
    ENT5C *t;
    u32 n;
    u16 id;
    u32 j;
    u8 *e;
    u16 x;
    s32 k;
    t = g_Checkpoint_data_496d70;
    i = 5;
    g_Checkpoints_496d64 = 0;
    while (i--) {
        t->field_8 = -1;
        t->field_14 = 0;
        t->field_18 = 0;
        t->field_20 = 0;
        t->field_24 = 0;
        t->field_48[0] = 4;
        t->field_48[1] = 4;
        t->field_48[2] = 4;
        t->field_48[3] = 4;
        t++;
    }
    pp = g_496fdc;
    n = *(u16 *)(g_49702c + 8);
    while (n--) {
        e = *pp;
        x = *(u16 *)(e + 4);
        id = x & 0x7fff;
        k = g_4984d8[(x & 0x9fff) >> 15][id].kind;
        if (k == 2 || k == 0x1a) {
            *(u16 *)(e + 0x38) = id;
            if (id > 4)
                *(u16 *)(e + 0x38) = id - 0xb;
            j = *(u16 *)(e + 0x38);
            g_Checkpoint_data_496d70[j].field_18 = e;
            g_Checkpoint_data_496d70[j].field_4 = j;
            g_Checkpoint_data_496d70[j].field_c = (u16)*(s32 *)(e + 0x2c);
            g_Checkpoint_data_496d70[j].field_e = (u16)*(s32 *)(e + 0x30);
            g_Checkpoint_data_496d70[j].field_10 = (u16)*(s32 *)(e + 0x34);
            *(u32 *)&g_Checkpoint_data_496d70[j].mat.m[0][0] = *(u32 *)(e + 0x18);
            *(u32 *)&g_Checkpoint_data_496d70[j].mat.m[0][2] = *(u32 *)(e + 0x1c);
            *(u32 *)&g_Checkpoint_data_496d70[j].mat.m[1][1] = *(u32 *)(e + 0x20);
            *(u32 *)&g_Checkpoint_data_496d70[j].mat.m[2][0] = *(u32 *)(e + 0x24);
            g_Checkpoint_data_496d70[j].mat.m[2][2] = *(s16 *)(e + 0x28);
            g_Checkpoint_data_496d70[j].mat.t[0] = *(s32 *)(e + 0x2c);
            g_Checkpoint_data_496d70[j].mat.t[1] = *(s32 *)(e + 0x30);
            g_Checkpoint_data_496d70[j].mat.t[2] = *(s32 *)(e + 0x34);
            g_Checkpoint_data_496d70[j].field_1c = 0;
            g_Checkpoint_data_496d70[j].field_0 = 0;
        }
        pp++;
    }
    g_496d40.owner = -1;
    g_496d40.target = 0;
}

/* FUNCTION 0x00427fe0 */
void __fastcall ENTSTRGenCreateCheckPoint_427fe0(u8 *obj)
{
    ENT5C *t;
    u32 n;
    u32 i;
    u8 *e;

    e = *(PTR32(u8) *)(obj + 8);
    t = &g_Checkpoint_data_496d70[*(u16 *)(e + 0x38)];
    if (t->field_8 == -1) {
        PTR32(u8) *q;
        *(u16 *)(e + 6) &= ~8;
        *(u16 *)(e + 6) &= ~2;
        *(u16 *)(e + 6) &= ~1;
        ENTSTRCreateStationaryMOF_42a610(obj);
        if (*(u32 *)(obj + 0xc) & 2)
            MRAnimEnvFlipbookSetAction_451510(*(PTR32(void) *)(obj + 0x34), 0);
        t->field_c = (u16)(*(PTR32(MATRIX) *)(obj + 0x10))->t[0];
        t->field_e = (u16)(*(PTR32(MATRIX) *)(obj + 0x10))->t[1];
        t->field_10 = (u16)(*(PTR32(MATRIX) *)(obj + 0x10))->t[2];
        t->field_18 = *(PTR32(u8) *)(obj + 8);
        for (i = 0; i < g_part_list_count_494764; i++) {
            u8 *m = ((PTR32(u8) *)(obj + 0x3c))[i];
            if (m != 0) {
                q = *(PTR32(PTR32(u8)) *)(m + 0x14);
                n = *(u16 *)(m + 0x10);
                while (n--) {
                    u16 f;
                    m = *q++;
                    f = *(u16 *)(m + 0x1e) | 1;
                    *(u16 *)(m + 0x1e) = f;
                    f &= ~2;
                    *(u16 *)(m + 0x1e) = f;
                    *(u32 *)(m + 0x14) = 0xa0a0a0;
                }
            }
        }
    } else {
        t->field_18 = 0;
        *(u16 *)(e + 6) |= 8;
        *(u16 *)(e + 6) |= 2;
        *(u16 *)(e + 6) |= 1;
    }
}

/* FUNCTION 0x004280f0 */
void __fastcall ENTSTRGenUpdateCheckPoint_4280f0(u8 *obj)
{
    if (*(u32 *)(obj + 0xc) & 2) {
        ENT5C *t = &g_Checkpoint_data_496d70[*(u16 *)(*(PTR32(u8) *)(obj + 8) + 0x38)];
        switch (t->field_20) {
        case 0:
            if (*(s16 *)(*(PTR32(u8) *)(*(PTR32(u8) *)(obj + 0x34) + 0x20) + 0xc) == 0) {
                MATRIX *m = *(PTR32(MATRIX) *)(obj + 0x10);
                if ((u32)((g_players_498650[0].matrix->t[0] - m->t[0]) * (g_players_498650[0].matrix->t[0] - m->t[0])
                          + (g_players_498650[0].matrix->t[1] - m->t[1]) * (g_players_498650[0].matrix->t[1] - m->t[1])
                          + (g_players_498650[0].matrix->t[2] - m->t[2]) * (g_players_498650[0].matrix->t[2] - m->t[2])) < 0x40000 && rand() % 10 == 1) {
                    MRAnimEnvFlipbookSetAction_451510(*(PTR32(void) *)(obj + 0x34), 2);
                    t->field_20 = 3;
                    return;
                }
            }
            break;
        case 1:
            if (*(s16 *)(*(PTR32(u8) *)(*(PTR32(u8) *)(obj + 0x34) + 0x20) + 0xc) == 0) {
                MRAnimEnvFlipbookSetAction_451510(*(PTR32(void) *)(obj + 0x34), 1);
                t->field_20 = 2;
                return;
            }
            break;
        case 2:
            if (*(s16 *)(*(PTR32(u8) *)(*(PTR32(u8) *)(obj + 0x34) + 0x20) + 6) - 1 <= *(s16 *)(*(PTR32(u8) *)(*(PTR32(u8) *)(obj + 0x34) + 0x20) + 0xc)) {
                MRAnimEnvFlipbookSetAction_451510(*(PTR32(void) *)(obj + 0x34), 0);
                t->field_20 = 0;
                return;
            }
            break;
        case 3:
            if (*(s16 *)(*(PTR32(u8) *)(*(PTR32(u8) *)(obj + 0x34) + 0x20) + 6) - 1 <= *(s16 *)(*(PTR32(u8) *)(*(PTR32(u8) *)(obj + 0x34) + 0x20) + 0xc)) {
                MRAnimEnvFlipbookSetAction_451510(*(PTR32(void) *)(obj + 0x34), 0);
                t->field_20 = 0;
            }
            break;
        }
    }
}

/* FUNCTION 0x00428240 */
void __fastcall ENTSTRGenKillCheckPoint_428240(u8 *obj)
{
    if (g_Checkpoint_data_496d70[*(u16 *)(*(PTR32(u8) *)(obj + 8) + 0x38)].field_18 != 0)
        ENTSTRKillStationaryMOF_42a670(obj);
}

/* FUNCTION 0x00428270 */
void __fastcall ENTSTRGenCreateMultiPoint_428270(u8 *obj)
{
    u8 *e = *(PTR32(u8) *)(obj + 8);
    ENT5C *t = &g_Checkpoint_data_496d70[*(u16 *)(e + 0x38)];
    if (t->field_8 == -1) {
        t->field_18 = e;
        *(u16 *)(e + 6) &= ~8;
        *(u16 *)(e + 6) &= ~2;
        *(u16 *)(e + 6) &= ~1;
        ENTSTRCreateStationaryMOF_42a610(obj);
        *(u32 *)&((MATRIX *)(t->field_18 + 0x18))->m[0][0] = *(u32 *)&t->mat.m[0][0];
        *(u32 *)&((MATRIX *)(t->field_18 + 0x18))->m[0][2] = *(u32 *)&t->mat.m[0][2];
        *(u32 *)&((MATRIX *)(t->field_18 + 0x18))->m[1][1] = *(u32 *)&t->mat.m[1][1];
        *(u32 *)&((MATRIX *)(t->field_18 + 0x18))->m[2][0] = *(u32 *)&t->mat.m[2][0];
        ((MATRIX *)(t->field_18 + 0x18))->m[2][2] = t->mat.m[2][2];
        ((MATRIX *)(t->field_18 + 0x18))->t[0] = t->mat.t[0];
        ((MATRIX *)(t->field_18 + 0x18))->t[1] = t->mat.t[1];
        ((MATRIX *)(t->field_18 + 0x18))->t[2] = t->mat.t[2];
        t->field_c = (u16)(*(PTR32(MATRIX) *)(obj + 0x10))->t[0];
        t->field_e = (u16)(*(PTR32(MATRIX) *)(obj + 0x10))->t[1];
        t->field_10 = (u16)(*(PTR32(MATRIX) *)(obj + 0x10))->t[2];
        *(u16 *)(**(PTR32(PTR32(u8)) *)(*(PTR32(u8) *)(obj + 0x34) + 0x20) + 0xa) &= ~0x40;
    } else {
        t->field_18 = 0;
        *(u16 *)(e + 6) |= 8;
        *(u16 *)(e + 6) |= 2;
        *(u16 *)(e + 6) |= 1;
    }
}

/* FUNCTION 0x00428360 */
void __fastcall ENTSTRGenKillMultiPoint_428360(u8 *obj)
{
    if (g_Checkpoint_data_496d70[*(u16 *)(*(PTR32(u8) *)(obj + 8) + 0x38)].field_18 != 0)
        ENTSTRKillStationaryMOF_42a670(obj);
}

/* FUNCTION 0x00428390 */
void __fastcall GenBlockCollPrimCallback_428390(void *p, s32 unused, s32 arg)
{
    OBJ_428390 *o = PORT_CAST(OBJ_428390 *) p;
    if (o->state != 0) {
        FrogKill_408c50((u32 *)o, 2, 0);
        o->steps = 0;
        o->dx = 0;
        o->dy = 0;
        o->dz = 0;
        return;
    }
    if (o->flags & 1) {
        if (o->field_ec != NULL) {
            u8 *t;
            SVEC v;
            VECTOR out;
            MATRIX m;
            u8 *q;
            o->x = o->old_x;
            o->y = o->old_y;
            o->z = o->old_z;
            UpdateFrogPositionalInfo_4058d0((u32 *)o);
            q = (u8 *)&v;
            t = *(PTR32(u8) *)((u8 *)o->field_ec + 8);
            ((SVEC *)q)->x = (s16)o->matrix->t[0] - (s16)(*(PTR32(MATRIX) *)(t + 0x10))->t[0];
            ((SVEC *)q)->y = (s16)o->matrix->t[1] - (s16)(*(PTR32(MATRIX) *)(t + 0x10))->t[1];
            ((SVEC *)q)->z = (s16)o->matrix->t[2] - (s16)(*(PTR32(MATRIX) *)(t + 0x10))->t[2];
            Func_447860(*(PTR32(MATRIX) *)(t + 0x10), &m);
            Func_447400(&m, &v, &out);
            o->field_f0 = out.x << 16;
            o->field_f8 = out.z << 16;
            q = g_497028[*o->field_ec];
            o->field_104 = (out.x - *(s16 *)(q + 8)) >> 8;
            o->field_108 = (out.z - *(s16 *)(q + 0xa)) >> 8;
        } else {
            o->x = o->old_x;
            o->y = o->old_y;
            o->z = o->old_z;
            UpdateFrogPositionalInfo_4058d0((u32 *)o);
        }
        o->flags |= 2;
        o->flags |= 0x10;
        o->steps = 1;
    }
}

/* FUNCTION 0x004284e0 */
void __fastcall GenButterFlyCallBack_4284e0(void *a, u8 *b, s32 unused)
{
    AddFrogScore_411ba0(a, (s32)g_476a58[*(u16 *)(b + 0x24)], 0);
}

/* FUNCTION 0x00428500 */
void __fastcall ENTSTRGenCreateTopLeft_428500(u8 *obj)
{
    *(PTR32(MATRIX) *)(obj + 0x10) = (MATRIX *)(*(PTR32(u8) *)(obj + 8) + 0x18);
    g_Fade_top_left_pos_496988[0] = (s16)(*(PTR32(MATRIX) *)(obj + 0x10))->t[0];
    g_Fade_top_left_pos_496988[1] = (s16)(*(PTR32(MATRIX) *)(obj + 0x10))->t[1];
    g_Fade_top_left_pos_496988[2] = (s16)(*(PTR32(MATRIX) *)(obj + 0x10))->t[2];
}

/* FUNCTION 0x00428530 */
void __fastcall ENTSTRGenCreateBottomRight_428530(u8 *obj)
{
    *(PTR32(MATRIX) *)(obj + 0x10) = (MATRIX *)(*(PTR32(u8) *)(obj + 8) + 0x18);
    g_Fade_bottom_right_pos_a_496908[0] = (s16)(*(PTR32(MATRIX) *)(obj + 0x10))->t[0];
    g_Fade_bottom_right_pos_a_496908[1] = (s16)(*(PTR32(MATRIX) *)(obj + 0x10))->t[1];
    g_Fade_bottom_right_pos_a_496908[2] = (s16)(*(PTR32(MATRIX) *)(obj + 0x10))->t[2];
}

/* FUNCTION 0x00428560 */
void __fastcall ENTSTRGenCreateGoldFrog_428560(u8 *obj)
{
    PULSE_STATE *s = *(PTR32(PULSE_STATE) *)(obj + 0x4c);
    s->state = 0;
    s->field_8 = 0;
    if (!(g_Gold_frogs_496d68 & (1 << g_Game_map_theme_g_495118))) {
        ENTSTRCreateStationaryMOF_42a610(obj);
        if (*(u32 *)(obj + 0xc) & 2)
            MRAnimEnvFlipbookSetAction_451510(*(PTR32(void) *)(obj + 0x34), 0);
        g_496d40.x = (s16)(*(PTR32(MATRIX) *)(obj + 0x10))->t[0];
        g_496d40.y = (s16)(*(PTR32(MATRIX) *)(obj + 0x10))->t[1];
        g_496d40.z = (s16)(*(PTR32(MATRIX) *)(obj + 0x10))->t[2];
        g_496d40.target = *(PTR32(void) *)(obj + 8);
        g_496d40.owner = -1;
        LiveEntitySetAction_42bb20(obj, 2);
        if (g_49476c == 1 && (g_495124 & 1)) {
            s->field_8 = MRCreatePgen_44fb80(g_476130, *(PTR32(void) *)(obj + 0x10), 0x80, 0);
            GameAddObjectToViewports_430fb0(s->field_8);
        } else {
            s->field_8 = 0;
            s->level = 0x20;
            s->step = 1;
            *(u32 *)(obj + 0xc) |= 0x4000;
        }
    } else {
        g_496d40.target = 0;
    }
    s->field_4 = SetupHUDScript_413270(g_473ac0, 0);
}

/* FUNCTION 0x00428670 */
void __fastcall ENTSTRGenUpdateGoldFrog_428670(u8 *obj)
{
    PULSE_STATE *s = *(PTR32(PULSE_STATE) *)(obj + 0x4c);
    switch (s->state) {
    case 0:
        if (*(u32 *)(obj + 0xc) & 0x3c0) {
            LiveEntityInitPop_42bdd0(obj);
            LiveEntityStartPolyPiecePop_42be60(obj);
            s->state = 1;
            if (s->field_8 != 0) {
                s->field_8[0xb] |= 1;
                s->field_8 = 0;
            }
        }
        break;
    case 1:
        if (*(PTR32(u8) *)(obj + 0x58) != 0 && *(s32 *)(*(PTR32(u8) *)(obj + 0x58) + 8) == 0) {
            LiveEntityFreePop_42c020(obj);
            s->state = 2;
        }
        break;
    }
    if (s->field_8 == 0) {
        if (s->step > 0) {
            if (++s->level >= 0x40)
                s->step = -1;
        } else {
            if (--s->level == 0)
                s->step = 1;
        }
        SetLiveEntityScaleColours_42af80(obj, 0xff, 0xff, 0x20);
        SetLiveEntityCustomAmbient_42b110(obj, 0xff, 0xff, s->level);
    }
    if (g_Gold_frogs_496d68 & (1 << g_Game_map_theme_g_495118))
        *(u16 *)((u8 *)s->field_4 + 6) &= ~0x80;
    UpdateHUDScript_412460(s->field_4, 0);
}

/* FUNCTION 0x00428760 */
void __fastcall ENTSTRGenKillGoldFrog_428760(u8 *obj)
{
    u8 *a;
    s16 *b;
    u8 *sub = *(PTR32(u8) *)(obj + 0x4c);
    a = *(PTR32(u8) *)(sub + 8);
    if (a != 0)
        a[0xb] |= 1;
    b = *(PTR32(s16) *)(sub + 4);
    if (b != 0)
        KillHUDScript_4142f0(b);
    if (g_496d40.target != 0)
        ENTSTRKillStationaryMOF_42a670(obj);
}

/* FUNCTION 0x004287a0 */
void __fastcall GenBlockWaterFallCollPrimCallback_4287a0(u32 *obj, s32 unused, s32 arg)
{
    if ((obj[0] & 1) && *(s32 *)((u8 *)obj + 0xec) != 0)
        FROG_FALL_409970(obj);
}

/* FUNCTION 0x004287c0 */
void __fastcall GenBlockFallCollPrimCallback_4287c0(void *p0, void *b0, s32 unused)
{
    s32 *o = PORT_CAST(s32 *) p0;
    u8 *b = PORT_CAST(u8 *) b0;
    if (*(u32 *)o & 1) {
        if (g_Game_map_theme_g_495118 == 1) {
            MATRIX *m = *(PTR32(MATRIX) *)(o + 0x22);
            s32 z = (m->t[2] - g_origin_z_48aca0) >> 8;
            s32 x = (m->t[0] - g_origin_x_48aca4) >> 8;
            MAP_CELL *cell = &g_48acc0[g_48acb4 * z + x];
            u32 n = cell->count;
            if (n != 0) {
                MAP_POLY *p = &g_48ac9c[cell->poly];
                while (n--) {
                    if (p->flags & 4) {
                        o[0x3b] = 0;
                        o[8] = z;
                        o[9] = z;
                        o[0xa] = (s32)ADDR32(p);
                        o[1] = 1;
                        o[0] &= 0xfffebe09;
                        o[0x1a] = 0xffff;
                        o[0x4b] = *(s32 *)(b + 8);
                        o[0x1c] >>= 1;
                        o[0x1e] >>= 1;
                        o[0] |= 0x10080;
                        o[0] |= 0x80;
                        return;
                    }
                    p++;
                }
            }
        } else {
            MAP_CELL *cell;
            u32 n;
            FROG_FALL_409970((u32 *)o);
            o[8] = ((*(PTR32(MATRIX) *)(o + 0x22))->t[0] - g_origin_x_48aca4) >> 8;
            o[9] = ((*(PTR32(MATRIX) *)(o + 0x22))->t[2] - g_origin_z_48aca0) >> 8;
            o[0xa] = 0;
            cell = &g_48acc0[o[9] * g_48acb4 + o[8]];
            n = cell->count;
            if (n != 0) {
                MAP_POLY *p = &g_48ac9c[cell->poly];
                while (n--) {
                    if (p->flags & 1) {
                        o[0xa] = (s32)ADDR32(p);
                        o[0] |= 0x80;
                        return;
                    }
                    p++;
                }
            }
        }
    }
}

/* ---- Variables ---- */
#ifndef FROGGER_PORT
u32 g_Checkpoint_last_collected_496d38;
EXTRA_GOAL g_496d40;
u32 g_Checkpoints_496d64;
u32 g_Gold_frogs_496d68;
ENT5C g_Checkpoint_data_496d70[5];
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u427cd0.h"
u32 g_476648[6] = {
#include "476648.h"
};
u32 g_476660[6] = {
#include "476660.h"
};
u32 g_476678[6] = {
#include "476678.h"
};
u32 g_476690[6] = {
#include "476690.h"
};
u32 g_4766a8[6] = {
#include "4766a8.h"
};
u32 g_4766c0[6] = {
#include "4766c0.h"
};
u32 g_4766d8[6] = {
#include "4766d8.h"
};
u32 g_4766f0[6] = {
#include "4766f0.h"
};
u32 g_476708[6] = {
#include "476708.h"
};
u32 g_476720[6] = {
#include "476720.h"
};
u32 g_476738[6] = {
#include "476738.h"
};
u32 g_476750[6] = {
#include "476750.h"
};
u32 g_476768[6] = {
#include "476768.h"
};
u32 g_476780[6] = {
#include "476780.h"
};
u32 g_476798[6] = {
#include "476798.h"
};
u32 g_4767b0[6] = {
#include "4767b0.h"
};
u32 g_4767c8[6] = {
#include "4767c8.h"
};
u32 g_4767e0[6] = {
#include "4767e0.h"
};
u32 g_4767f8[6] = {
#include "4767f8.h"
};
u32 g_476810[6] = {
#include "476810.h"
};
u32 g_476828[6] = {
#include "476828.h"
};
u32 g_476840[6] = {
#include "476840.h"
};
u32 g_476858[6] = {
#include "476858.h"
};
u32 g_476870[6] = {
#include "476870.h"
};
u32 g_476888[6] = {
#include "476888.h"
};
u32 g_4768a0[6] = {
#include "4768a0.h"
};
u32 g_4768b8[6] = {
#include "4768b8.h"
};
u32 g_4768d0[6] = {
#include "4768d0.h"
};
u32 g_4768e8[6] = {
#include "4768e8.h"
};
u32 g_476900[6] = {
#include "476900.h"
};
u32 g_476918[4] = {
#include "476918.h"
};
u32 g_476928[4] = {
#include "476928.h"
};
u32 g_476938[4] = {
#include "476938.h"
};
u32 g_476948[4] = {
#include "476948.h"
};
u32 g_476958[4] = {
#include "476958.h"
};
u32 g_476968[4] = {
#include "476968.h"
};
u32 g_476978[8] = {
#include "476978.h"
};
u32 g_476998[8] = {
#include "476998.h"
};
PTR32(void) g_4769b8[9] = {
#include "4769b8.h"
};
s32 g_4769dc = {
#include "4769dc.h"
};
u32 g_4769e0[10] = {
#include "4769e0.h"
};
PTR32(void) g_476a08[9] = {
#include "476a08.h"
};
s32 g_476a2c = {
#include "476a2c.h"
};
u32 g_476a30[10] = {
#include "476a30.h"
};
PTR32(void) g_476a58[20] = {
#include "476a58.h"
};
#endif
