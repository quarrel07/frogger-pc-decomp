/* FROGGER.EXE, functions 0x4219d0 to 0x4231d0. */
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
void __fastcall PlayMovingSound_40e770(ENTITY *e, s32 b, s32 c, s32 d);

/* A vector of words. As a union, its members stay in memory with VC 4.2: 0x4226d0 needs
   that. Nothing else shows that the original had a union. */
typedef union VECTOR {
    struct {
        s32 x;
        s32 y;
        s32 z;
        s32 pad;
    };
    s32 v[4];
} VECTOR;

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

typedef struct SVEC3 {
    s16 x;
    s16 y;
    s16 z;
} SVEC3;

void Func_447170(SVEC3 *a, void *b);

typedef struct FORM_INST {
    u32 field_00;
    u16 form_id;
    u16 field_06;
    u32 field_08;
    PTR32(u8) field_0c;
} FORM_INST;
extern PTR32(u8) g_4984d8[];

typedef struct STATE_9F0 {
    PTR32(FORM_INST) target;
    SVEC3 rot;
    s16 field_0a;
    s16 limit;
    s16 pad_0e;
    u8 dir;
} STATE_9F0;

FORM_INST *__fastcall GetNextEntityWithUniqueId_42ae50(s16 id);
s32 Func_446f60(s32 a);
extern PTR32(PTR32(u8)) g_497028;
extern SVEC3 g_475230;
extern SVEC3 g_475240;
void Func_447400(MATRIX32 *m, SVEC3 *in, VECTOR *out);
void Func_447ab0(MATRIX32 *a, MATRIX32 *b);
extern u8 g_Game_map_theme_g_495118;

typedef struct STATE_BF0 {
    u32 field_00;
    u32 field_04;
    u32 field_08[4];
    u32 field_18;
    u32 field_1c[34];
    u32 field_a4;
    u32 field_a8;
    u8 field_ac[2];
    u8 field_ae;
    u8 field_af;
    PTR32(u8) field_b0;
    PTR32(void) field_b4;
} STATE_BF0;

extern u32 g_Gold_frogs_496d68;
extern s32 g_49476c;
extern u32 g_495124;
extern u8 g_476130[];
extern u8 g_473ac0[];
u8 *MRCreatePgen_44fb80(void *a, u8 *b, s32 c, SVEC3 *d);
void GameAddObjectToViewports_430fb0(u8 *a);
void *SetupHUDScript_413270(void *a, s32 b);

s32 AddFrogScore_411ba0(void *object, s32 a, void *b);

/* 0x2d4-byte player record. */
typedef struct PLAYER_6D0 {
    u32 field_00[34];
    PTR32(u8) field_88;
    u32 field_8c[24];
    PTR32(FORM_INST) field_ec;
    u32 field_f0[121];
} PLAYER_6D0;

extern PLAYER_6D0 g_players_498650[4];

void Func_447860(MATRIX32 *m, MATRIX32 *out);

typedef struct STATE_D20 {
    PTR32(u8) field_00;
    PTR32(u8) field_04;
    s32 field_08;
    s32 field_0c;
    s32 field_10;
    u32 field_14;
    s32 field_18;
    s32 field_1c;
    s32 field_20;
    u8 field_24[0x20];
    s32 field_44;
    s32 field_48;
    s32 field_4c;
    u32 field_50;
    s32 field_54;
    s32 field_58;
    s32 field_5c;
    u32 field_60;
    s32 field_64;
    s32 field_68;
    s32 field_6c;
    u32 field_70[12];
    s32 field_a0;
    u32 field_a4;
    s16 field_a8;
    u16 field_aa;
    u16 field_ac;
    u8 field_ae;
    u8 field_af;
    PTR32(u8) field_b0;
    PTR32(u8) field_b4;
} STATE_D20;

typedef struct OBJ_D20_18 {
    u8 field_00[0x20];
    s16 field_20;
} OBJ_D20_18;
typedef struct OBJ_D20 {
    u32 field_00;
    s16 field_04;
    u16 field_06;
    u8 field_08[0x10];
    OBJ_D20_18 field_18;
} OBJ_D20;

void __fastcall LiveEntitySetAction_42bb20(ENTITY *e, s32 a);
void Func_447c70(void *a, void *b, void *out);
void __fastcall FrogCollectGoldFrog_4086b0(void *players, u8 *obj);
void __fastcall LiveEntityInitPop_42bdd0(ENTITY *e);
void __fastcall LiveEntityStartPolyPiecePop_42be60(ENTITY *e);
void UpdateHUDScript_412460(void *p, u32 i);
extern u8 g_475eb0[];
extern u32 g_475fa0;

void KillHUDScript_4142f0(void *p);
void __fastcall ENTSTRKillDynamicMOF_42a740(ENTITY *e);
s32 MRSNDPlaySound_44c290(s32 id, s16 *pos, s32 a, s32 b);
void __fastcall ENTSTRCreateMovingMOF_42a780(ENTITY *e);

typedef struct STATE_4C {
    u32 field_00;
    u16 field_04;
    u16 field_06;
} STATE_4C;

extern PTR32(PTR32(FORM_INST)) g_496fdc;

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
void __fastcall FrogKill_408c50(MOVER *m, s32 state, s32 c);

void __fastcall SetLiveEntityScaleColours_42af80(ENTITY *e, s32 b, s32 c, s32 d);
void __fastcall SetLiveEntityCustomAmbient_42b110(ENTITY *e, s32 b, s32 c, s32 d);

typedef struct STATE_6D0 {
    PTR32(FORM_INST) target;
    u16 timer;
    u16 state;
    u16 count;
    u16 lift;
} STATE_6D0;
void __fastcall ENTSTRUpdateMovingMOF_42a920(ENTITY *e);
void __fastcall ResetPathRunner_41d3f0(u8 *obj);
void MRAnimEnvSingleSetAction_453e00(void *p, s32 frame);

/* Five-entry slot table. */
typedef struct SLOT {
    u32 flags;
    u32 field_04[2];
    u32 field_0c;
    u16 field_10;
    u16 field_12;
    u32 field_14;
    PTR32(u8) field_18;
    u32 field_1c[16];
} SLOT;

typedef struct SLOT_POS {
    u32 field_00;
    u16 field_04;
} SLOT_POS;

extern u32 g_Checkpoints_496d64;
extern SLOT g_Checkpoint_data_496d70[5];

typedef struct STATE3 {
    s32 field_00;
    s32 field_04;
    s32 field_08;
} STATE3;

typedef struct MATRIX16 {
    s16 m[9];
    s16 pad;
    s32 t[3];
} MATRIX16;

extern MATRIX16 g_MRRot_matrix_X_e_4ab6a0;
extern u32 g_475250[]; /* holds pointers; the element type is a placeholder */
void Func_4478f0(MATRIX32 *dst, MATRIX16 *src);
u8 *MRCreate3DSprite_4540a0(MATRIX32 *m, s32 flags, void *data);
void GameAddObjectToViewportsStoreInstances_430ff0(u8 *o, void *out);

typedef struct STATE_E10 {
    s32 timer;
    s32 state;
    s32 slot;
    s32 count;
} STATE_E10;

extern s32 g_multiplayer_494760;

void __fastcall ENTSTROrgCreateLogSnake_4219d0(ENTITY *e);
void __fastcall ENTSTROrgUpdateLogSnake_4219f0(ENTITY *e);
void __fastcall ENTSTROrgCreateBabyFrog_421bf0(ENTITY *e);
void __fastcall ENTSTROrgUpdateBabyFrog_421d20(ENTITY *e);
void __fastcall ENTSTROrgKillBabyFrog_422560(ENTITY *e);
void ScriptCBFrogTrafficSplat_422590(void);
void ScriptCBLogSplash_4225b0(void);
void ScriptCBHitTurtle_4225d0(void);
void __fastcall ENTSTROrgCreateBeaver_422600(ENTITY *e);
FORM_INST *__fastcall OrgCollideEntityWithPathEntities_422620(ENTITY *e, PTR32(s16) *list);
void __fastcall ENTSTROrgUpdateBeaver_4226d0(ENTITY *e);
s32 __fastcall ENTSTROrgChooseRandomCheckPoint_422a20(ENTITY *e, s32 *index, SLOT_POS *pos);
void __fastcall ENTSTROrgCreateBonusFly_422a90(ENTITY *e);
void __fastcall ENTSTROrgUpdateBonusFly_422b80(ENTITY *e);
void __fastcall ENTSTROrgKillBonusFly_422d20(ENTITY *e);
void __fastcall ENTSTROrgCreateCrocHead_422d50(ENTITY *e);
void __fastcall ENTSTROrgResetCrocHead_422da0(ENTITY *e, u8 *obj, STATE3 *s);
void __fastcall ENTSTROrgUpdateCrocHead_422e10(ENTITY *e);
void __fastcall ENTSTROrgKillCrocHead_423180(ENTITY *e);
s32 __fastcall OrgFlyCallBack_4231d0(ENTITY *e, s32 unused, s32 arg);

/* FUNCTION 0x004219d0 */
void __fastcall ENTSTROrgCreateLogSnake_4219d0(ENTITY *e)
{
    ENTSTRCreateDynamicMOF_42a6b0(e);
    *(u32 *)e->field_4c = 0;
}

/* FUNCTION 0x004219f0 */
void __fastcall ENTSTROrgUpdateLogSnake_4219f0(ENTITY *e)
{
    u8 *obj = e->field_08;
    STATE_9F0 *s = (STATE_9F0 *)e->field_4c;
    MOVE_DATA *d = (MOVE_DATA *)(obj + 0x18);
    s32 diff;
    VECTOR out;
    s16 *angle;
    MATRIX32 *m;

    if (s->target == NULL) {
        s->target = GetNextEntityWithUniqueId_42ae50(d->field_20);
        s->dir = 1;
        ((MATRIX32 *)e->field_10)->t[0] = *(s32 *)(s->target->field_0c + 0x30);
        ((MATRIX32 *)e->field_10)->t[1] = *(s32 *)(s->target->field_0c + 0x34);
        ((MATRIX32 *)e->field_10)->t[2] = *(s32 *)(s->target->field_0c + 0x38);
        diff = Func_446f60(*(s32 *)(g_4984d8[(*(u16 *)(obj + 4) & 0x9fff) >> 15] + (*(u16 *)(obj + 4) & 0x7fff) * 0x20 + 0x14)) -
               Func_446f60(*(s32 *)(g_4984d8[(s->target->form_id & 0x9fff) >> 15] + (s->target->form_id & 0x7fff) * 0x20 + 0x14));
        s->limit = abs(diff);
        s->rot.x = 0;
        s->rot.z = 0;
        s->rot.y = *(u16 *)(*(PTR32(u8) *)(g_497028[*(u16 *)s->target] + 0xc) + 2);
    }
    if (s->dir == 1) {
        angle = &s->rot.z;
        if (s->limit <= *angle) {
            s->dir = 0;
        }
    } else {
        angle = &s->rot.z;
        if (-s->limit >= *angle) {
            s->dir = 1;
        }
    }
    if (s->dir == 1) {
        *angle += (u16)d->frames >> 8;
        Func_447170(&g_475230, e->field_10);
    } else {
        *angle -= (u16)d->frames >> 8;
        Func_447170(&g_475240, e->field_10);
    }
    if (s->target->field_08 != 0) {
        m = *PTR_OF(PTR32(MATRIX32) *, (s->target->field_08 + 0x10));
        Func_447400(m, &s->rot, &out);
        ((MATRIX32 *)e->field_10)->t[0] = m->t[0] + out.x;
        ((MATRIX32 *)e->field_10)->t[1] = m->t[1] + out.y;
        ((MATRIX32 *)e->field_10)->t[2] = m->t[2] + out.z;
        Func_447ab0(m, (MATRIX32 *)e->field_10);
        *(u16 *)(**(PTR32(PTR32(u8)) *)(e->field_34 + 0x20) + 0xa) &= 0xffbf;
    } else {
        *(u16 *)(**(PTR32(PTR32(u8)) *)(e->field_34 + 0x20) + 0xa) |= 0x40;
    }
    if (e->field_54 == 0) {
        PlayMovingSound_40e770(e, 0x65, 0x200, 0x400);
    }
}

/* FUNCTION 0x00421bf0 */
void __fastcall ENTSTROrgCreateBabyFrog_421bf0(ENTITY *e)
{
    STATE_BF0 *s = (STATE_BF0 *)e->field_4c;
    u8 *obj = e->field_08;
    SVEC3 v;

    if (*(s16 *)(obj + 4) == 0x18 && (g_Gold_frogs_496d68 & (1 << g_Game_map_theme_g_495118))) {
        *(u16 *)(obj + 6) |= 2;
    }
    ENTSTRCreateDynamicMOF_42a6b0(e);
    s->field_00 = 0;
    s->field_04 = 0;
    s->field_ae = 0;
    s->field_18 = 0;
    s->field_a4 = 0;
    s->field_af = 0;
    s->field_b0 = NULL;
    s->field_b4 = NULL;
    if ((*(u16 *)(e->field_08 + 6) & 2) == 0) {
        if (e->field_0c & 2) {
            *(u16 *)(e->field_34 + 8) |= 0x100;
        }
        if (*(s16 *)(obj + 4) == 0x18) {
            if (g_49476c == 1 && (g_495124 & 1)) {
                v.x = 0;
                v.y = -0x4b;
                v.z = 0x1e;
                s->field_b0 = MRCreatePgen_44fb80(g_476130, e->field_10, 0x80, &v);
                GameAddObjectToViewports_430fb0(s->field_b0);
                if (s->field_b0 != NULL) {
                    *(u16 *)(*(PTR32(u8) *)(s->field_b0 + 0x2c) + 2) |= 4;
                }
            } else {
                s->field_b0 = NULL;
            }
        }
        if (e->field_34 != NULL) {
            *(u16 *)(**(PTR32(PTR32(u8)) *)(e->field_34 + 0x20) + 10) |= 0x40;
        }
    }
    if (*(s16 *)(obj + 4) == 0x18) {
        s->field_b4 = SetupHUDScript_413270(g_473ac0, 0);
    }
}

/* FUNCTION 0x00421d20 */
void __fastcall ENTSTROrgUpdateBabyFrog_421d20(ENTITY *e)
{
    s32 dx;
    s32 dz;
    s32 nx;
    s32 nz;
    OBJ_D20 *obj = (OBJ_D20 *)e->field_08;
    s32 h0;
    s32 dy;
    u8 *frog;
    STATE_D20 *s = (STATE_D20 *)e->field_4c;
    u8 *g;
    FORM_INST *f;
    s32 i;
    s32 y;
    VECTOR out;
    MATRIX32 mat;
    u8 *rec;
    SVEC3 d;
    MATRIX32 *m = NULL;
    OBJ_D20_18 *sub = &obj->field_18;
    u32 dir;
    s32 form;

    if (obj->field_06 & 2) {
        return;
    }
    switch (s->field_ae) {
    case 0:
        if (s->field_00 == NULL && (f = GetNextEntityWithUniqueId_42ae50(sub->field_20))->field_08 != 0) {
            if (++s->field_af >= 2) {
                s->field_af = 0;
                s->field_00 = (u8 *)f;
                s->field_1c = 0;
                s->field_20 = 0;
                s->field_ac = 0;
                s->field_aa = 0;
                s->field_a8 = 0x1e;
                s->field_54 = 0;
                s->field_58 = 0;
                s->field_5c = 0;
                if (obj->field_04 != 0x18) {
                    LiveEntitySetAction_42bb20(e, 1);
                }
                form = (s32)g_497028[*(u16 *)s->field_00];
                h0 = *(s16 *)(*PTR_OF(PTR32(u8) *, (form + 0xc)) + 2);
                s->field_ae = 1;
                s->field_ae = 1;
                *(u32 *)(e->field_10 + 0) = 0x1000;
                *(u32 *)(e->field_10 + 4) = 0;
                *(u32 *)(e->field_10 + 8) = 0x1000;
                *(u32 *)(e->field_10 + 0xc) = 0;
                *(u16 *)(e->field_10 + 0x10) = 0x1000;
                y = (h0 - 0x1e) << 16;
                s->field_08 = 0;
                s->field_0c = y;
                s->field_10 = 0;
                Func_447860(*(PTR32(MATRIX32) *)(*(PTR32(u8) *)(s->field_00 + 8) + 0x10), &mat);
                Func_447c70(e->field_10, &mat, s->field_24);
                s->field_08 = (*PTR_OF(s16 *, (form + 8)) + (s->field_1c << 8) + 0x80) << 16;
                s->field_0c = y;
                s->field_10 = (*PTR_OF(s16 *, (form + 0xa)) + (s->field_20 << 8) + 0x80) << 16;
                if (e->field_34 != NULL) {
                    *(u16 *)(**(PTR32(PTR32(u8)) *)(e->field_34 + 0x20) + 0xa) &= ~0x40;
                }
                if (s->field_b0 != NULL) {
                    *(u16 *)(*(PTR32(u8) *)(s->field_b0 + 0x2c) + 2) &= ~4;
                }
                s->field_a0 = 0;
            } else {
                s->field_ae = 5;
            }
        }
        break;
    case 1:
        if (((FORM_INST *)s->field_00)->field_08 == 0) {
            s->field_ae = 0;
            s->field_00 = NULL;
            s->field_04 = NULL;
            s->field_a8 = 0;
            s->field_af = 0;
        } else if (s->field_a8-- == 0) {
            for (;;) {
                rec = g_497028[*(u16 *)s->field_00];
                dir = (s->field_ac + s->field_18) & 3;
                s->field_ac = dir;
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
                s->field_54 = 0x1000000;
                s->field_58 = 0;
                s->field_5c = 0x1000000;
                nx = dx + s->field_1c;
                nz = dz + s->field_20;
                if (nx >= 0 && nx < *(s16 *)(rec + 4) && nz >= 0 && nz < *(s16 *)(rec + 6)) {
                    break;
                }
                switch (s->field_ac) {
                case 0:
                    s->field_ac = 2;
                    break;
                case 1:
                    s->field_ac = 3;
                    break;
                case 2:
                    s->field_ac = 0;
                    break;
                case 3:
                    s->field_ac = 1;
                    break;
                }
            }
            s->field_1c = nx;
            s->field_20 = nz;
            g = *(PTR32(u8) *)(rec + 0xc);
            form = *(s16 *)(g + 2);
            if (*(u8 *)(*(PTR32(u8) *)(g + 4) + (*(s16 *)(rec + 4) * nz + s->field_1c) * 2) & 1) {
                s->field_44 = *(s16 *)(rec + 8) + (s->field_1c << 8) + 0x80;
                s->field_48 = form - 0x1e;
                s->field_4c = *(s16 *)(rec + 0xa) + (s->field_20 << 8) + 0x80;
                s->field_aa = 6;
            }
            dy = s->field_aa + 1;
            s->field_54 = ((s->field_44 << 16) - s->field_08) / s->field_aa;
            s->field_58 = -((dy << 20) >> 1);
            s->field_5c = ((s->field_4c << 16) - s->field_10) / s->field_aa;
            s->field_ae = 2;
            if (obj->field_04 != 0x18) {
                LiveEntitySetAction_42bb20(e, 0);
            } else {
                LiveEntitySetAction_42bb20(e, 0);
                *(u16 *)(e->field_34 + 8) |= 0x500;
            }
            if (*(u32 *)((u8 *)e + 0x54) == 0) {
                PlayMovingSound_40e770(e, 0x1b, 0x300, 0x600);
            }
        }
        break;
    case 2:
        if (--s->field_aa == 0) {
            s->field_08 = s->field_44 << 16;
            s->field_0c = s->field_48 << 16;
            s->field_10 = s->field_4c << 16;
            s->field_54 = 0;
            s->field_58 = 0;
            s->field_5c = 0;
            s->field_ae = 1;
            s->field_ae = 1;
            s->field_a8 = 0x1e;
            if (obj->field_04 != 0x18) {
                LiveEntitySetAction_42bb20(e, 1);
            }
        } else {
            s->field_08 += s->field_54;
            s->field_0c += s->field_58;
            s->field_10 += s->field_5c;
        }
        break;
    case 3:
        frog = s->field_04;
        s->field_ac = 0;
        if (s->field_a0 != 0) {
            s->field_a0--;
        }
        if (*(s32 *)(frog + 4) == 2 && !(s->field_a4 & 2)) {
            if (e->field_34 != NULL) {
                *(u16 *)(e->field_34 + 8) &= ~0x1000;
            }
            s->field_a4 |= 2;
            if (g_495124 & 1) {
                u8 *fx = MRCreatePgen_44fb80(g_475eb0, e->field_10, 0x80, NULL);

                *(u32 *)(*(PTR32(u8) *)(fx + 0x2c) + 0x30) = g_475fa0;
                GameAddObjectToViewports_430fb0(fx);
            }
            s->field_ae = 4;
        }
        if (*(s32 *)(frog + 4) == 4 && !(s->field_a4 & 1)) {
            AddFrogScore_411ba0(frog, 9, e->field_10);
            s->field_ae = 4;
            s->field_a4 |= 1;
            return;
        }
        if (*(s32 *)(frog + 4) == 1 && s->field_a0 == 0) {
            if (obj->field_04 != 0x18) {
                LiveEntitySetAction_42bb20(e, 0);
            }
            s->field_a0 = 6;
        }
        break;
    case 4:
        if (e->field_34 != NULL) {
            *(u16 *)(**(PTR32(PTR32(u8)) *)(e->field_34 + 0x20) + 0xa) |= 0x40;
        }
        goto done;
    case 5:
        if (s->field_00 == NULL && GetNextEntityWithUniqueId_42ae50(sub->field_20)->field_08 == 0) {
            s->field_ae = 0;
        }
        if (e->field_34 != NULL) {
            *(u16 *)(**(PTR32(PTR32(u8)) *)(e->field_34 + 0x20) + 0xa) |= 0x40;
        }
        if (s->field_b0 != NULL) {
            *(u16 *)(*(PTR32(u8) *)(s->field_b0 + 0x2c) + 2) |= 4;
        }
        break;
    }
    if (obj->field_04 == 0x18) {
        if (s->field_ae != 3 && (e->field_0c & 0x3c0)) {
            s->field_ae = 4;
            FrogCollectGoldFrog_4086b0(g_players_498650, (u8 *)obj);
            LiveEntityInitPop_42bdd0(e);
            LiveEntityStartPolyPiecePop_42be60(e);
            if (s->field_b0 != NULL) {
                *(u16 *)(s->field_b0 + 0xa) |= 0x100;
                s->field_b0 = NULL;
            }
            goto done;
        }
    } else if (s->field_ae != 3 && (e->field_0c & 0x3c0)) {
        s->field_08 = 0;
        s->field_0c = -0x140000;
        s->field_10 = -0x140000;
        s->field_04 = NULL;
        for (i = 0; i < 4; i++) {
            if (e->field_0c & (0x40 << i)) {
                s->field_04 = (u8 *)&g_players_498650[i];
                s->field_00 = NULL;
                break;
            }
        }
        s->field_ae = 3;
        if (obj->field_04 != 0x18) {
            LiveEntitySetAction_42bb20(e, 0);
        }
        *(u32 *)(e->field_10 + 0) = 0x1000;
        *(u32 *)(e->field_10 + 4) = 0;
        *(u32 *)(e->field_10 + 8) = 0x1000;
        *(u32 *)(e->field_10 + 0xc) = 0;
        *(u16 *)(e->field_10 + 0x10) = 0x1000;
    }
    if (s->field_00 != NULL) {
        if (((FORM_INST *)s->field_00)->field_08 != 0) {
            m = *PTR_OF(PTR32(MATRIX32) *, (((FORM_INST *)s->field_00)->field_08 + 0x10));
        }
    } else if (s->field_04 != NULL) {
        m = *(PTR32(MATRIX32) *)(s->field_04 + 0x88);
    }
    if (m != NULL) {
        Func_447170((SVEC3 *)((u8 *)&g_475230 + s->field_ac * 8), e->field_10);
        d.x = s->field_08 >> 16;
        d.y = s->field_0c >> 16;
        d.z = s->field_10 >> 16;
        Func_447400(m, &d, &out);
        s->field_64 = (m->t[0] + out.x) << 16;
        s->field_68 = (m->t[1] + out.y) << 16;
        s->field_6c = (m->t[2] + out.z) << 16;
        ((MATRIX32 *)e->field_10)->t[0] = s->field_64 >> 16;
        ((MATRIX32 *)e->field_10)->t[1] = s->field_68 >> 16;
        ((MATRIX32 *)e->field_10)->t[2] = s->field_6c >> 16;
        Func_447ab0(m, (MATRIX32 *)e->field_10);
        *(u16 *)(**(PTR32(PTR32(u8)) *)(e->field_34 + 0x20) + 0xa) &= ~0x40;
    } else {
        *(u16 *)(**(PTR32(PTR32(u8)) *)(e->field_34 + 0x20) + 0xa) |= 0x40;
    }
done:
    if (s->field_b4 != NULL) {
        if (g_Gold_frogs_496d68 & (1 << g_Game_map_theme_g_495118)) {
            *(u16 *)(s->field_b4 + 6) &= ~0x80;
        }
        UpdateHUDScript_412460(s->field_b4, 0);
    }
    /* needs a readable rewrite: field_ae = 1 is stored twice in cases 0 and 2; which two stores the original repeats is not known */
}

/* FUNCTION 0x00422560 */
void __fastcall ENTSTROrgKillBabyFrog_422560(ENTITY *e)
{
    STATE_BF0 *s = (STATE_BF0 *)e->field_4c;

    if (s->field_b0 != NULL) {
        *(u16 *)(s->field_b0 + 0xa) |= 0x100;
    }
    if (s->field_b4 != NULL) {
        KillHUDScript_4142f0(s->field_b4);
    }
    ENTSTRKillDynamicMOF_42a740(e);
}

/* FUNCTION 0x00422590 */
void ScriptCBFrogTrafficSplat_422590(void)
{
    MRSNDPlaySound_44c290(0xd, NULL, 0, 0);
}

/* FUNCTION 0x004225b0 */
void ScriptCBLogSplash_4225b0(void)
{
    MRSNDPlaySound_44c290(0x13, NULL, 0, 0);
}

/* FUNCTION 0x004225d0 */
void ScriptCBHitTurtle_4225d0(void)
{
    MRSNDPlaySound_44c290(0xe, NULL, 0, 0);
    MRSNDPlaySound_44c290(0xf, NULL, 0, 0);
}

/* FUNCTION 0x00422600 */
void __fastcall ENTSTROrgCreateBeaver_422600(ENTITY *e)
{
    STATE_4C *s;

    ENTSTRCreateMovingMOF_42a780(e);
    s = (STATE_4C *)e->field_4c;
    s->field_00 = 0;
    s->field_06 = 1;
}
/* FUNCTION 0x00422620 */
FORM_INST *__fastcall OrgCollideEntityWithPathEntities_422620(ENTITY *e, PTR32(s16) *list)
{
    s16 dy;
    u8 *m;
    u8 *pos;
    s16 dx;
    s16 dz;
    s16 *p = *list;
    FORM_INST *f;

    while (*p != -1) {
        f = g_496fdc[*p];
        if (f != (FORM_INST *)e->field_08) {
            pos = f->field_0c;
            m = e->field_10;
            dx = *(s32 *)(m + 0x14) - *(s16 *)(pos + 0x30);
            dy = *(s32 *)(m + 0x18) - *(s16 *)(pos + 0x34);
            dz = *(s32 *)(m + 0x1c) - *(s16 *)(pos + 0x38);
            if (dx * dx + dy * dy + dz * dz <
                *(s32 *)(*(PTR32(u8) *)((u8 *)g_4984d8 + ((f->form_id & 0x9fff) >> 13)) + (f->form_id & 0x7fff) * 0x20 + 0x14) + 1000) {
                return f;
            }
        }
        p++;
    }
    return 0;
}
/* FUNCTION 0x004226d0 */
void __fastcall ENTSTROrgUpdateBeaver_4226d0(ENTITY *e)
{
    u8 *obj = e->field_08;
    STATE_6D0 *s = (STATE_6D0 *)e->field_4c;
    u8 *d = obj + 0x18;
    u8 *def = *(PTR32(u8) *)(obj + 0xc);
    VECTOR v;
    FORM_INST *f;
    PLAYER_6D0 *p;
    s32 r, b, g, h;

    switch (s->state) {
    case 0:
        ENTSTRUpdateMovingMOF_42a920(e);
        *(u16 *)(e->field_34 + 8) |= 0x1000;
        if (s->target->field_08 != 0) {
            f = OrgCollideEntityWithPathEntities_422620(e, *(PTR32(PTR32(s16)) *)(def + 0x54));
            if (f != NULL && s->target == f) {
                s->state = 5;
                s->timer = 0x1e;
                for (p = g_players_498650; p < &g_players_498650[4]; p++) {
                    if (p->field_ec != NULL && s->target == p->field_ec) {
                        v.x = *(s32 *)(p->field_88 + 0x14) - ((MATRIX32 *)e->field_10)->t[0];
                        v.y = *(s32 *)(p->field_88 + 0x18) - ((MATRIX32 *)e->field_10)->t[1];
                        v.z = *(s32 *)(p->field_88 + 0x1c) - ((MATRIX32 *)e->field_10)->t[2];
                        if (Func_446f60(v.x * v.x + v.y * v.y + v.z * v.z) < 0x106) {
                            MRAnimEnvSingleSetAction_453e00(e->field_34, 1);
                            *(u16 *)(e->field_34 + 8) |= 0x100;
                            FrogKill_408c50((MOVER *)p, 10, 0);
                            s->count = 0x14;
                            s->state = 4;
                            break;
                        }
                    }
                }
                if (s->state != 4) {
                    s->state = 5;
                    s->timer = 0x1e;
                    s->lift = 0;
                }
            }
        } else {
            s->state = 1;
            ResetPathRunner_41d3f0(obj);
            ENTSTRUpdateMovingMOF_42a920(e);
        }
        return;
    case 1:
        *(u32 *)(def + 8) &= ~1;
        *(u16 *)(e->field_34 + 8) &= 0xefff;
        f = OrgCollideEntityWithPathEntities_422620(e, *(PTR32(PTR32(s16)) *)(def + 0x54));
        if (f == NULL) {
            return;
        }
        s->target = f;
        s->state = 2;
        return;
    case 2:
        if (OrgCollideEntityWithPathEntities_422620(e, *(PTR32(PTR32(s16)) *)(def + 0x54)) != NULL) {
            return;
        }
        s->timer = *(u16 *)(d + 0xc);
        s->state = 3;
        return;
    case 3:
        if (s->timer-- != 0) {
            f = OrgCollideEntityWithPathEntities_422620(e, *(PTR32(PTR32(s16)) *)(def + 0x54));
            if (f == NULL || s->target == f) {
                return;
            }
            s->state = 1;
            return;
        }
        s->state = 0;
        *(u16 *)(e->field_34 + 8) &= 0xfeff;
        MRAnimEnvSingleSetAction_453e00(e->field_34, 0);
        *(u32 *)(def + 8) |= 1;
        if (e->field_54 == 0) {
            PlayMovingSound_40e770(e, 0x13, 0x400, 0x800);
        }
        return;
    case 4:
        ENTSTRUpdateMovingMOF_42a920(e);
        if (--s->count == 0) {
            s->state = 1;
            ResetPathRunner_41d3f0(obj);
            ENTSTRUpdateMovingMOF_42a920(e);
        }
        return;
    case 5:
        ENTSTRUpdateMovingMOF_42a920(e);
        if (s->timer-- == 0) {
            s->state = 1;
            ResetPathRunner_41d3f0(obj);
            ENTSTRUpdateMovingMOF_42a920(e);
            e->field_0c &= ~0x10000;
            return;
        }
        s->lift += 4;
        ((MATRIX32 *)e->field_10)->t[1] += s->lift;
        h = *(s32 *)(*(PTR32(u8) *)(e->field_08 + 0xc) + 0x34) - ((MATRIX32 *)e->field_10)->t[1];
        r = h + 0x80;
        if (r <= 0) {
            r = 0;
        }
        g = 0x80 - (h >> 1);
        if (g <= 0) {
            g = 0;
        }
        b = (0x40 - h) * 2;
        if (b <= 0) {
            b = 0;
        }
        e->field_0c |= 0x10000;
        SetLiveEntityScaleColours_42af80(e, r, g, b);
        SetLiveEntityCustomAmbient_42b110(e, 0x40, 0x40, 0xc0);
        return;
    }
}

/* FUNCTION 0x00422a20 */
s32 __fastcall ENTSTROrgChooseRandomCheckPoint_422a20(ENTITY *e, s32 *index, SLOT_POS *pos)
{
    s32 i = rand() % 5;

    if ((g_Checkpoints_496d64 & (1 << i)) == 0 && (g_Checkpoint_data_496d70[i].flags & 1) == 0) {
        pos->field_00 = g_Checkpoint_data_496d70[i].field_0c;
        pos->field_04 = g_Checkpoint_data_496d70[i].field_10;
        *index = i;
        return 1;
    }
    return 0;
}

/* FUNCTION 0x00422a90 */
void __fastcall ENTSTROrgCreateBonusFly_422a90(ENTITY *e)
{
    MOVE_DATA *d = (MOVE_DATA *)(e->field_08 + 0x18);
    STATE3 *s = (STATE3 *)e->field_4c;

    e->field_10 = (u8 *)e->field_14;
    ((MATRIX32 *)e->field_10)->m0 = 0x1000;
    ((MATRIX32 *)e->field_10)->m1 = 0;
    ((MATRIX32 *)e->field_10)->m2 = 0x1000;
    ((MATRIX32 *)e->field_10)->m3 = 0;
    ((MATRIX32 *)e->field_10)->m4 = 0x1000;
    g_MRRot_matrix_X_e_4ab6a0.m[7] = -0x1000;
    g_MRRot_matrix_X_e_4ab6a0.m[4] = 0;
    g_MRRot_matrix_X_e_4ab6a0.m[5] = 0x1000;
    g_MRRot_matrix_X_e_4ab6a0.m[8] = 0;
    Func_4478f0((MATRIX32 *)e->field_10, &g_MRRot_matrix_X_e_4ab6a0);
    ((MATRIX32 *)e->field_10)->t[0] = d->matrix.t[0];
    ((MATRIX32 *)e->field_10)->t[1] = d->matrix.t[1];
    ((MATRIX32 *)e->field_10)->t[2] = d->matrix.t[2];
    e->field_34 = MRCreate3DSprite_4540a0((MATRIX32 *)e->field_10, 0x80, (u8 *)g_475250);
    *(u16 *)(*(PTR32(u8) *)(e->field_34 + 0x2c) + 0xe) = 0;
    *(u16 *)(e->field_34 + 0xa) &= 0xfff8;
    *(u16 *)(e->field_34 + 0xa) |= 0x40;
    GameAddObjectToViewportsStoreInstances_430ff0(e->field_34, &e->field_38[1]);
    *(u16 *)(e->field_08 + 6) |= 1;
    *(u16 *)(e->field_08 + 6) |= 8;
    s->field_04 = 0;
    s->field_00 = 0x3c;
    s->field_08 = -1;
    d->field_20 = 0;
}

/* FUNCTION 0x00422b80 */
void __fastcall ENTSTROrgUpdateBonusFly_422b80(ENTITY *e)
{
    STATE3 *s = (STATE3 *)e->field_4c;
    SVEC3 v;

    switch (s->field_04) {
    case 0:
        *(u16 *)(e->field_34 + 0xa) |= 0x40;
        if (s->field_00-- == 0) {
            if (ENTSTROrgChooseRandomCheckPoint_422a20(e, &s->field_08, (SLOT_POS *)&v)) {
                v.y -= 0x100;
                v.z -= 0x32;
                ((MATRIX32 *)e->field_10)->t[0] = v.x;
                ((MATRIX32 *)e->field_10)->t[1] = v.y;
                ((MATRIX32 *)e->field_10)->t[2] = v.z;
                g_Checkpoint_data_496d70[s->field_08].flags |= 1;
                *(u16 *)(e->field_08 + 6) &= 0xfffe;
                *(u16 *)(e->field_08 + 6) &= 0xfff7;
                *(u16 *)(e->field_34 + 0xa) &= 0xffbf;
                s->field_04 = 1;
                s->field_00 = 0x78;
            } else {
                s->field_04 = 0;
                s->field_00 = 0x3c;
                s->field_08 = -1;
            }
        }
        return;
    case 1:
        if (s->field_00-- != 0) {
            if (*(u16 *)(e->field_08 + 6) & 1) {
                MRSNDPlaySound_44c290(5, NULL, 0, 0);
                e->field_0c &= ~0x400;
                *(u16 *)(e->field_08 + 6) |= 1;
                *(u16 *)(e->field_08 + 6) |= 8;
                s->field_04 = 0;
                s->field_00 = 0x3c;
                if (s->field_08 != -1) {
                    g_Checkpoint_data_496d70[s->field_08].flags &= ~1;
                    s->field_08 = -1;
                }
                e->field_0c &= ~0x400;
            }
        } else {
            *(u16 *)(e->field_08 + 6) |= 1;
            *(u16 *)(e->field_08 + 6) |= 8;
            s->field_04 = 0;
            s->field_00 = 0x3c;
            if (s->field_08 != -1) {
                g_Checkpoint_data_496d70[s->field_08].flags &= ~1;
                s->field_08 = -1;
            }
            e->field_0c &= ~0x400;
        }
        return;
    }
}

/* FUNCTION 0x00422d20 */
void __fastcall ENTSTROrgKillBonusFly_422d20(ENTITY *e)
{
    STATE3 *s = (STATE3 *)e->field_4c;

    if (s->field_08 != -1) {
        g_Checkpoint_data_496d70[s->field_08].flags &= ~1;
    }
    *(u16 *)(e->field_34 + 0xa) |= 0x100;
}

/* FUNCTION 0x00422d50 */
void __fastcall ENTSTROrgCreateCrocHead_422d50(ENTITY *e)
{
    u8 *obj;
    STATE3 *s;

    ENTSTRCreateDynamicMOF_42a6b0(e);
    obj = e->field_08;
    s = (STATE3 *)e->field_4c;
    *(u16 *)(obj + 6) |= 1;
    *(u16 *)(obj + 6) |= 8;
    *(u16 *)(e->field_34 + 8) &= 0xefff;
    s->field_04 = 0;
    s->field_00 = 0x3c;
    *(u16 *)(obj + 0x38) = 0;
    s->field_08 = -1;
}

/* FUNCTION 0x00422da0 */
void __fastcall ENTSTROrgResetCrocHead_422da0(ENTITY *e, u8 *obj, STATE3 *s)
{
    *(u16 *)(obj + 6) |= 1;
    *(u16 *)(obj + 6) |= 8;
    s->field_04 = 0;
    s->field_00 = 0x3c;
    *(u16 *)(e->field_34 + 8) &= 0xefff;
    g_Checkpoint_data_496d70[s->field_08].flags &= ~1;
    if (g_Checkpoint_data_496d70[s->field_08].field_18 != NULL) {
        *(u16 *)(g_Checkpoint_data_496d70[s->field_08].field_18 + 6) &= 0xfff7;
        s->field_08 = -1;
    }
}

/* FUNCTION 0x00422e10 */
void __fastcall ENTSTROrgUpdateCrocHead_422e10(ENTITY *e)
{
    u8 *obj = e->field_08;
    STATE_E10 *s = (STATE_E10 *)e->field_4c;
    PLAYER_6D0 *p;
    SVEC3 r;
    SVEC3 pos;
    u32 i;

    switch (s->state) {
    case 0:
        if (g_multiplayer_494760 == 0) {
            *(u16 *)(obj + 6) |= 8;
            if (s->timer-- == 0) {
                if (ENTSTROrgChooseRandomCheckPoint_422a20(e, &s->slot, (SLOT_POS *)&pos) != 0) {
                    pos.z += 0x32;
                    pos.y -= 100;
                    ((MATRIX32 *)e->field_10)->t[0] = pos.x;
                    ((MATRIX32 *)e->field_10)->t[1] = pos.y;
                    ((MATRIX32 *)e->field_10)->t[2] = pos.z;
                    g_Checkpoint_data_496d70[s->slot].flags |= 1;
                    *(u16 *)(obj + 6) &= 0xfffe;
                    *(u16 *)(e->field_34 + 8) |= 0x1000;
                    MRAnimEnvSingleSetAction_453e00(e->field_34, 0);
                    s->state = 1;
                    s->timer = 0x3c;
                    s->count = 0x14;
                    r.x = 0;
                    r.z = 0;
                    r.y = 0x800;
                    Func_447170(&r, e->field_10);
                    ((s16 *)e->field_10)[0] = ((s16 *)e->field_10)[0] / 4 * 3;
                    ((s16 *)e->field_10)[1] = ((s16 *)e->field_10)[1] / 4 * 3;
                    ((s16 *)e->field_10)[2] = ((s16 *)e->field_10)[2] / 4 * 3;
                    ((s16 *)e->field_10)[3] = ((s16 *)e->field_10)[3] / 4 * 3;
                    ((s16 *)e->field_10)[4] = ((s16 *)e->field_10)[4] / 4 * 3;
                    ((s16 *)e->field_10)[5] = ((s16 *)e->field_10)[5] / 4 * 3;
                    ((s16 *)e->field_10)[6] = ((s16 *)e->field_10)[6] / 4 * 3;
                    ((s16 *)e->field_10)[7] = ((s16 *)e->field_10)[7] / 4 * 3;
                    ((s16 *)e->field_10)[8] = ((s16 *)e->field_10)[8] / 4 * 3;
                    return;
                }
                s->state = 0;
                s->timer = 0x3c;
                return;
            }
        }
        break;
    case 1:
        {
            PLAYER_6D0 *q;

            s->timer--;
            for (q = g_players_498650; q < &g_players_498650[4]; q++) {
                if (q->field_00[1] == 4 && (q->field_00[0] & 1) != 0) {
                    ENTSTROrgResetCrocHead_422da0(e, obj, (STATE3 *)s);
                    break;
                }
            }
            if (s->timer == 0) {
                r.x = 0;
                r.z = 0;
                r.y = 0x800;
                Func_447170(&r, e->field_10);
                ((MATRIX32 *)e->field_10)->t[2] -= 100;
                *(u16 *)(obj + 6) &= 0xfff7;
                if (g_Checkpoint_data_496d70[s->slot].field_18 != NULL) {
                    *(u16 *)(g_Checkpoint_data_496d70[s->slot].field_18 + 6) |= 8;
                }
                s->state = 2;
                s->timer = 0x78;
                return;
            }
        }
        return;
    case 2:
        if (s->timer-- != 0) {
            if (--s->count == 0) {
                s->count = 0x14;
                if (e->field_54 == 0) {
                    PlayMovingSound_40e770(e, 0x62, 0x200, 0x600);
                }
            }
            if ((e->field_0c & 0x3c0) != 0) {
                for (i = 0, p = g_players_498650; p < &g_players_498650[4]; p++, i++) {
                    if ((e->field_0c & (0x40 << i)) != 0) {
                        FrogKill_408c50((MOVER *)p, 10, 0);
                        MRSNDPlaySound_44c290(99, NULL, 0, 0);
                        break;
                    }
                }
                s->state = 3;
                s->timer = 0x3c;
                return;
            }
            return;
        }
        ENTSTROrgResetCrocHead_422da0(e, obj, (STATE3 *)s);
        return;
    case 3:
        if (--s->timer == 0) {
            ENTSTROrgResetCrocHead_422da0(e, obj, (STATE3 *)s);
        }
        return;
    }
}

/* FUNCTION 0x00423180 */
void __fastcall ENTSTROrgKillCrocHead_423180(ENTITY *e)
{
    STATE3 *s = (STATE3 *)e->field_4c;

    if (s->field_08 != -1) {
        g_Checkpoint_data_496d70[s->field_08].flags &= ~1;
        if (g_Checkpoint_data_496d70[s->field_08].field_18 != NULL) {
            *(u16 *)(g_Checkpoint_data_496d70[s->field_08].field_18 + 6) &= 0xfff7;
        }
    }
    ENTSTRKillDynamicMOF_42a740(e);
}

/* FUNCTION 0x004231d0 */
s32 __fastcall OrgFlyCallBack_4231d0(ENTITY *e, s32 unused, s32 arg)
{
    return AddFrogScore_411ba0(e, 8, 0);
}

/* ---- Variables ---- */
#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u4219d0.h"
SVEC3 g_475230 = {
#include "475230.h"
};
u32 g_475238[2] = {
#include "475238.h"
};
SVEC3 g_475240 = {
#include "475240.h"
};
u32 g_475248[2] = {
#include "475248.h"
};
u32 g_475250[12] = {
#include "475250.h"
};
u32 g_475280[20] = {
#include "475280.h"
};
u32 g_4752d0[8] = {
#include "4752d0.h"
};
u32 g_4752f0[20] = {
#include "4752f0.h"
};
u32 g_475340[8] = {
#include "475340.h"
};
u32 g_475360[20] = {
#include "475360.h"
};
u32 g_4753b0[8] = {
#include "4753b0.h"
};
u32 g_4753d0[20] = {
#include "4753d0.h"
};
u32 g_475420[8] = {
#include "475420.h"
};
u32 g_475440[20] = {
#include "475440.h"
};
u32 g_475490[8] = {
#include "475490.h"
};
u32 g_4754b0[6] = {
#include "4754b0.h"
};
u32 g_4754c8[12] = {
#include "4754c8.h"
};
u32 g_4754f8[12] = {
#include "4754f8.h"
};
u32 g_475528[22] = {
#include "475528.h"
};
u32 g_475580[6] = {
#include "475580.h"
};
u32 g_475598[6] = {
#include "475598.h"
};
u32 g_4755b0[28] = {
#include "4755b0.h"
};
u32 g_475620[66] = {
#include "475620.h"
};
#endif
