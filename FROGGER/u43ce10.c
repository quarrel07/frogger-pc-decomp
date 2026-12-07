/* FROGGER.EXE, functions 0x43ce10 to 0x43d060. */
#include <stddef.h>
#include "frogger.h"

/* Unused name: it keeps the next functions identical. */
typedef char pad_43ce10_0[1];

/* Fog range: near and far distance values. */
typedef struct FOG4 {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
} FOG4;

typedef struct FOGSRC {
    u8 pad_00[0x20];
    s32 field_20;
    s32 field_24;
    s32 field_28;
} FOGSRC;

typedef struct OBJ_43CE10 {
    u8 pad_00[0x8];
    PTR32(u8) field_08;
    u8 pad_0c[0x40];
    PTR32(FOG4) field_4c;
} OBJ_43CE10;

void __fastcall ENTSTRCreateStationaryMOF_42a610(void *e);
extern s32 g_Cav_light_switch_48cd5c;
extern u32 g_Map_light_max_r2_497a10;
extern u32 g_Map_light_min_r2_a_497a60;

/* FUNCTION 0x0043ce10 */
void __fastcall ENTSTRCavCreateFroggerLight_43ce10(OBJ_43CE10 *o)
{
    FOGSRC *s = (FOGSRC *)(o->field_08 + 0x18);
    FOG4 *f = o->field_4c;

    g_Cav_light_switch_48cd5c = 1;
    ENTSTRCreateStationaryMOF_42a610(o);
    f->field_00 = (s->field_20 * s->field_20) << 16;
    f->field_04 = (s->field_24 * s->field_24) << 16;
    f->field_08 = s->field_28 << 8;
    f->field_08 = f->field_08 / 30;
    f->field_08 = f->field_08 * f->field_08;
    f->field_08 = f->field_08 >> 8;
    f->field_0c = 0;
    g_Map_light_max_r2_497a10 = f->field_04;
    g_Map_light_min_r2_a_497a60 = f->field_04 - 0x100000;
    if (g_Map_light_min_r2_a_497a60 > g_Map_light_max_r2_497a10)
        g_Map_light_min_r2_a_497a60 = 1;
}
extern s32 g_46f1c0;

/* FUNCTION 0x0043ce90 */
void __fastcall ENTSTRCavUpdateFroggerLight_43ce90(OBJ_43CE10 *o)
{
    FOG4 *f;

    if (g_Cav_light_switch_48cd5c) {
        f = o->field_4c;
        if (!g_46f1c0 && g_Map_light_max_r2_497a10 > f->field_04) {
            g_Map_light_max_r2_497a10 = f->field_04;
            g_Map_light_min_r2_a_497a60 = f->field_04 - 0x100000;
            if (g_Map_light_min_r2_a_497a60 > g_Map_light_max_r2_497a10)
                g_Map_light_min_r2_a_497a60 = 1;
        }
        if (f->field_00 < g_Map_light_max_r2_497a10) {
            g_Map_light_max_r2_497a10 -= f->field_08;
            g_Map_light_min_r2_a_497a60 = g_Map_light_max_r2_497a10 - 0x100000;
            if (g_Map_light_min_r2_a_497a60 > g_Map_light_max_r2_497a10)
                g_Map_light_min_r2_a_497a60 = 1;
        }
    }
}

typedef struct SUB_43CF20 {
    u8 pad_00[0x24];
    s32 field_24;
} SUB_43CF20;

typedef struct OBJ_43CF20B {
    u8 pad_00[0x4c];
    PTR32(SUB_43CF20) field_4c;
} OBJ_43CF20B;

typedef struct OBJ_43CF20 {
    u8 pad_00[0x184];
    s32 field_184;
    PTR32(OBJ_43CF20B) field_188;
} OBJ_43CF20;

void __fastcall SetFrogUserMode_405960(void *object, s32 state);

/* FUNCTION 0x0043cf20 */
void __fastcall CavBounceWebCallback_43cf20(OBJ_43CF20 *a, OBJ_43CF20B *b, s32 c)
{
    if (b->field_4c->field_24 == 0) {
        a->field_188 = b;
        a->field_184 = c;
        SetFrogUserMode_405960(a, 0x105);
    }
}

extern s32 g_49509c;

typedef struct MAT_43CF50 {
    s32 field_00;
    s32 field_04;
    s32 field_08;
    s32 field_0c;
    s16 field_10;
    s16 field_12;
    s32 field_14;
    s32 field_18;
    s32 field_1c;
} MAT_43CF50;

typedef struct SRC_43CF50 {
    u8 pad_00[0x14];
    s32 field_14;
    s32 field_18;
    s32 field_1c;
} SRC_43CF50;

typedef struct OBJ_43CF50 {
    u8 pad_00[0x8];
    PTR32(u8) field_08;
    u8 pad_0c[0x4];
    PTR32(MAT_43CF50) field_10;
    MAT_43CF50 field_14;
    PTR32(void) field_34;
    u8 pad_38[0x4];
    PTR32(void) field_3c;
} OBJ_43CF50;
extern s32 g_476a2c;
extern s32 g_4769dc;
extern s32 g_475e44;
extern u8 g_475e20[];
void *MRCreatePgen_44fb80(void *a, void *b, s32 c, void *d);
void GameAddObjectToViewportsStoreInstances_430ff0(void *a, PTR32(void) *out);

/* FUNCTION 0x0043cf50 */
void __fastcall ENTSTRCavCreateFatFireFly_43cf50(OBJ_43CF50 *o)
{
    SRC_43CF50 *s;

    o->field_10 = &o->field_14;
    s = (SRC_43CF50 *)(o->field_08 + 0x18);
    o->field_10->field_00 = 0x1000;
    o->field_10->field_04 = 0;
    o->field_10->field_08 = 0x1000;
    o->field_10->field_0c = 0;
    o->field_10->field_10 = 0x1000;
    o->field_10->field_14 = s->field_14;
    o->field_10->field_18 = s->field_18;
    o->field_10->field_1c = s->field_1c;
    if (g_49509c == 1)
        g_475e44 = g_476a2c;
    else
        g_475e44 = g_4769dc;
    o->field_34 = MRCreatePgen_44fb80(g_475e20, o->field_10, 0x80, 0);
    GameAddObjectToViewportsStoreInstances_430ff0(o->field_34, &o->field_3c);
}
extern u32 g_MRFrame_number_l_49aa98;

typedef struct DEF_43CFF0 {
    u16 field_00;
    u16 field_02;
    u16 field_04;
    u16 field_06;
    u8 pad_08[0x28];
    s32 field_30;
} DEF_43CFF0;

typedef struct OBJ_43CFF0 {
    u8 pad_00[0x8];
    PTR32(DEF_43CFF0) field_08;
    u8 pad_0c[0x4];
    PTR32(MAT_43CF50) field_10;
} OBJ_43CFF0;

#ifdef FROGGER_PORT   /* C++ allows one type per name: the same storage under the type used from here */
extern s32 g_49aa98_2 __asm__("_g_MRFrame_number_l_49aa98");
#define g_MRFrame_number_l_49aa98 g_49aa98_2
#else
extern s32 g_MRFrame_number_l_49aa98;
#endif
s32 Func_446ee0(s32 angle);
s32 rand(void);
void __fastcall PlaySoundDistance_40e620(void *owner, u32 id, s32 range);

/* FUNCTION 0x0043cff0 */
void __fastcall ENTSTRCavUpdateFatFireFly_43cff0(OBJ_43CFF0 *o)
{
    DEF_43CFF0 *d = o->field_08;

    if (!(d->field_06 & 4)) {
        o->field_10->field_18 = d->field_30 + (Func_446ee0((((d->field_02 & 7) + g_MRFrame_number_l_49aa98 * 2) & 0x1f) << 7) >> 5);
        if (rand() % 20 == 1)
            PlaySoundDistance_40e620(o, 0, 20);
    }
}

typedef struct SUB_43D050 {
    u8 pad_00[0xb];
    u8 field_0b;
} SUB_43D050;

typedef struct OBJ_43D050 {
    u8 pad_00[0x34];
    PTR32(SUB_43D050) field_34;
} OBJ_43D050;

/* FUNCTION 0x0043d050 */
void __fastcall ENTSTRCavKillFatFireFly_43d050(OBJ_43D050 *o)
{
    o->field_34->field_0b |= 1;
}

void AddFrogScore_411ba0(void *object, s32 a, s32 b);

/* FUNCTION 0x0043d060 */
void __fastcall CavFireFlyCallBack_43d060(void *o, s32 unused, s32 c)
{
    AddFrogScore_411ba0(o, 8, 0);
    g_Map_light_max_r2_497a10 += 8;
    g_Map_light_min_r2_a_497a60 += 8;
}
/* ---- Variables ---- */
#ifndef FROGGER_PORT
s32 g_Cav_light_switch_48cd5c;
#endif
