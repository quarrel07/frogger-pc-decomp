/* FROGGER.EXE, functions 0x40cbc0 to 0x40d030. */
#include <stddef.h>
#include "frogger.h"

typedef struct MATRIX_40D {
    u32 m[4];
    u16 m8;
    u16 pad;
    s32 t[3];
} MATRIX_40D;
s32 MRSNDPlaySound_44c290(s32 id, s16 *pos, s32 a, s32 b);

typedef struct FROG_40C {
    u32 field_00;
    u32 field_04;
    u8 field_08[0x80];
    PTR32(MATRIX_40D) field_88;
    u8 field_8c[0x2d4 - 0x8c];
} FROG_40C;

typedef struct ENTITY_DEF_40C {
    u8 field_00[6];
    u16 field_06;
    u32 field_08;
    PTR32(u8) field_0c;
    u32 field_10[7];
    s32 field_2c;
    s32 field_30;
} ENTITY_DEF_40C;

typedef struct ENTITY_40C {
    u32 field_00[2];
    PTR32(ENTITY_DEF_40C) field_08;
    u32 field_0c;
    PTR32(MATRIX_40D) field_10;
    u32 field_14[15];
    PTR32(void) field_50;
} ENTITY_40C;

void __fastcall ENTSTRCreateMovingMOF_42a780(void *e);
void __fastcall StartScript_415f40(void *script, s32 index, void *base);

/* FUNCTION 0x0040cbc0 */
void __fastcall ENTSTRSubCreateTurtle_40cbc0(ENTITY_40C *e)
{
    ENTITY_DEF_40C *def = e->field_08;

    ENTSTRCreateMovingMOF_42a780(e);
    if (def->field_2c == 1)
        StartScript_415f40(e->field_50, 0x35, e);
}

extern FROG_40C g_players_498650[4];
extern s16 g_Fade_top_left_pos_496988[3];
extern s16 g_Fade_bottom_right_pos_a_496908[3];
/* Unused names: they keep the next functions identical. */
typedef char pad_49690c_d2[1];
typedef char pad_49698c_d2[1];
void __fastcall FrogKill_408c50(FROG_40C *frog, s32 mode, void *v);
void __fastcall SetLiveEntityScaleColours_42af80(ENTITY_40C *e, s32 r, s32 g, s32 b);
void __fastcall SetLiveEntityCustomAmbient_42b110(ENTITY_40C *e, s32 r, s32 g, s32 b);

/* FUNCTION 0x0040cbf0 */
void __fastcall ScriptCBDiveColourChange_40cbf0(ENTITY_40C *e)
{
    MATRIX_40D *m;
    ENTITY_DEF_40C *def = e->field_08;
    s32 r;
    FROG_40C *frog;
    s32 d;
    s32 a;
    u32 bit;
    s32 g;
    s32 i;

    if (def->field_06 & 2)
        return;
    if (def->field_0c != 0) {
        m = e->field_10;
        if (m->t[0] >= g_Fade_top_left_pos_496988[0] && m->t[0] <= g_Fade_bottom_right_pos_a_496908[0] && m->t[2] >= g_Fade_bottom_right_pos_a_496908[2] && m->t[2] <= g_Fade_top_left_pos_496988[2]) {
            e->field_0c |= 0x10000;
            d = *(s32 *)(def->field_0c + 0x34) - m->t[1];
            r = d + 0x80;
            g = (d >> 1) + 0x80;
            SetLiveEntityScaleColours_42af80(e, r, g, 0x7f - d);
            SetLiveEntityCustomAmbient_42b110(e, 0x40, 0x40, 0xc0);
        } else {
            e->field_0c &= ~0x10000;
        }
        if ((e->field_0c & 0x3c) && e->field_10->t[1] - *(s32 *)(e->field_08->field_0c + 0x34) >= 0x80) {
            i = 0;
            for (frog = g_players_498650; frog < &g_players_498650[4]; frog++, i++) {
                bit = 4 << i;
                if (e->field_0c & bit) {
                    FrogKill_408c50(frog, 8, 0);
                    if (frog->field_04 != 2)
                        MRSNDPlaySound_44c290(2, 0, 0, 0);
                    e->field_0c &= ~bit;
                }
            }
        }
    } else {
        d = (e->field_10->t[1] - def->field_30) >> 2;
        a = 0x40 - d;
        if (a <= 0)
            a = 0;
        d = 0x60 - d;
        if (d <= 0)
            d = 0;
        e->field_0c |= 0x10000;
        SetLiveEntityScaleColours_42af80(e, a, a, d);
        SetLiveEntityCustomAmbient_42b110(e, 0x20, 0xf0, 0xa0);
    }
}

typedef struct ENTITY_40D {
    u32 field_00[2];
    PTR32(u8) field_08;
    u32 field_0c;
    PTR32(MATRIX_40D) field_10;
    u32 field_14[14];
    PTR32(u32) field_4c;
} ENTITY_40D;

/* FUNCTION 0x0040cd70 */
void __fastcall ENTSTRSubCreateDog_40cd70(ENTITY_40D *e)
{
    u8 *def = e->field_08;
    u32 *state;
    u8 *p;

    ENTSTRCreateMovingMOF_42a780(e);
    state = e->field_4c;
    state[4] = 0;
    state[3] = *(u32 *)(def + 0x24);
    p = *(PTR32(u8) *)(def + 0xc);
    *(u32 *)(p + 8) &= ~1;
}

typedef struct SVECTOR_40D {
    s16 vx, vy, vz, pad;
} SVECTOR_40D;
void Func_447480(MATRIX_40D *m, SVECTOR_40D *in, SVECTOR_40D *out);
void __fastcall ENTSTRUpdateMovingMOF_42a920(ENTITY_40D *e);

typedef struct BLINK_STATE_40C {
    u32 field_00[3];
    s32 counter;
    s32 mode;
    s32 timer;
} BLINK_STATE_40C;

typedef struct BLINK_SUB_40C {
    u32 field_00[3];
    s32 field_0c;
} BLINK_SUB_40C;

typedef struct BLINK_DEF_40C {
    u32 field_00[3];
    PTR32(u8) field_0c;
    u32 field_10[2];
    BLINK_SUB_40C field_18;
} BLINK_DEF_40C;

typedef struct BLINK_40C {
    u32 field_00[2];
    PTR32(BLINK_DEF_40C) field_08;
    u32 field_0c;
    PTR32(MATRIX_40D) field_10;
    u32 field_14[8];
    PTR32(void) field_34;
    u32 field_38[5];
    PTR32(BLINK_STATE_40C) field_4c;
} BLINK_40C;

s32 __fastcall DistanceToFrogger_42b860(BLINK_40C *e, s32 b, s32 c);
void MRAnimEnvSingleSetAction_453e00(void *p, s32 frame);
void Func_447170(SVECTOR_40D *rot, MATRIX_40D *out);
void Func_447c70(MATRIX_40D *a, MATRIX_40D *b, MATRIX_40D *out);
int rand(void);

/* FUNCTION 0x0040cda0 */
void __fastcall ENTSTRSubUpdateDog_40cda0(BLINK_40C *e)
{
    BLINK_DEF_40C *def = e->field_08;
    BLINK_STATE_40C *st = e->field_4c;
    BLINK_SUB_40C *sub = &def->field_18;
    SVECTOR_40D v;
    SVECTOR_40D rot;
    MATRIX_40D m;
    PTR32(MATRIX_40D) *pm;
    s32 i;

    switch (st->mode) {
    case 0:
        if (st->counter-- == 0) {
            st->mode = 1;
            *(u32 *)(def->field_0c + 8) |= 1;
            if (DistanceToFrogger_42b860(e, 0, 0) < 0x400)
                MRSNDPlaySound_44c290(0x99, 0, 0, 0);
        }
        break;
    case 1:
        if (*(u32 *)(def->field_0c + 8) & 0x30000) {
            st->mode = 0;
            st->counter = sub->field_0c;
            *(u32 *)(def->field_0c + 8) &= ~1;
        }
        if (rand() % 500 == 1) {
            *(u32 *)(def->field_0c + 8) &= ~1;
            MRAnimEnvSingleSetAction_453e00(e->field_34, 1);
            st->counter = 0x32;
            st->mode = 2;
        }
        if (e->field_0c & 0x3c0) {
            *(u32 *)(def->field_0c + 8) &= ~1;
            MRAnimEnvSingleSetAction_453e00(e->field_34, 2);
            st->mode = 3;
        }
        break;
    case 2:
        if (--st->counter == 0) {
            *(u32 *)(def->field_0c + 8) |= 1;
            MRAnimEnvSingleSetAction_453e00(e->field_34, 0);
            st->mode = 1;
        }
        if (e->field_0c & 0x3c0) {
            *(u32 *)(def->field_0c + 8) &= ~1;
            MRAnimEnvSingleSetAction_453e00(e->field_34, 2);
            st->mode = 3;
        }
        break;
    }
    if (st->mode == 3) {
        if (e->field_0c & 0x3c0) {
            i = 0;
            st->timer = 0x32;
            v.vx = 0;
            v.vy = 0;
            v.vz = 0xc0;
            Func_447480(e->field_10, &v, &v);
            rot.vx = 0;
            rot.vz = 0;
            rot.vy = 0x400;
            Func_447170(&rot, &m);
            MRSNDPlaySound_44c290(0x9a, 0, 0, 0);
            for (pm = &g_players_498650[0].field_88; pm < &g_players_498650[4].field_88;
                 pm = (PTR32(MATRIX_40D) *)((u8 *)pm + sizeof(FROG_40C)), i++) {
                if (e->field_0c & (0x40 << i)) {
                    (*pm)->t[0] = e->field_10->t[0] + v.vx;
                    (*pm)->t[1] = e->field_10->t[1] + v.vy;
                    (*pm)->t[2] = e->field_10->t[2] + v.vz;
                    Func_447c70(e->field_10, &m, *pm);
                }
            }
        } else {
            st->timer--;
            if (st->timer == 0) {
                st->mode = 1;
                *(u32 *)(def->field_0c + 8) |= 1;
                MRAnimEnvSingleSetAction_453e00(e->field_34, 0);
            }
        }
    }
    ENTSTRUpdateMovingMOF_42a920((ENTITY_40D *)e);
}

/* Plays sound 15. */
/* FUNCTION 0x0040cff0 */
void ScriptCBSubLillyPad_40cff0(void)
{
    MRSNDPlaySound_44c290(0xf, 0, 0, 0);
}

/* FUNCTION 0x0040d010 */
void __fastcall ENTSTRSubCreateLawnmower_40d010(ENTITY_40D *e)
{
    ENTSTRCreateMovingMOF_42a780(e);
    *e->field_4c = 0;
}

void __fastcall PlayMovingSound_40e770(ENTITY_40D *e, s32 b, s32 c, s32 d);
/* Unused name: it keeps the next functions identical. */
typedef char pad_pl_40cbc0_0_0[1];



/* Unused names: they keep the next functions identical. */
typedef char pad_40d030_0[1], pad_40d030_1[1], pad_40d030_2[1], pad_40d030_3[1], pad_40d030_4[1], pad_40d030_5[1], pad_40d030_6[1];

/* FUNCTION 0x0040d030 */
void __fastcall ENTSTRSubUpdateLawnmower_40d030(ENTITY_40D *e)
{
    u32 *state = e->field_4c;
    SVECTOR_40D v;

    switch (*state) {
    case 0:
        PlayMovingSound_40e770(e, 0x9f, 0x200, 0x600);
        if (e->field_0c & 0x3c0) {
            *state = 1;
            MRSNDPlaySound_44c290(0x9c, 0, 0, 0);
        }
        break;
    case 1:
        v.vx = 0;
        v.vy = 0;
        v.vz = 0x80;
        Func_447480(e->field_10, &v, &v);
        g_players_498650[0].field_88->m[0] = e->field_10->m[0];
        g_players_498650[0].field_88->m[1] = e->field_10->m[1];
        g_players_498650[0].field_88->m[2] = e->field_10->m[2];
        g_players_498650[0].field_88->m[3] = e->field_10->m[3];
        g_players_498650[0].field_88->m8 = e->field_10->m8;
        g_players_498650[0].field_88->t[0] = e->field_10->t[0] + v.vx;
        g_players_498650[0].field_88->t[1] = e->field_10->t[1] + v.vy;
        g_players_498650[0].field_88->t[2] = e->field_10->t[2] + v.vz;
        *state = 2;
        break;
    }
    ENTSTRUpdateMovingMOF_42a920(e);
}
