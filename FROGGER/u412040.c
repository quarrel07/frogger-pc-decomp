/* FROGGER.EXE, functions 0x412040 to 0x414800. */
#include <stddef.h>
#include "frogger.h"

typedef struct PLAYER {
    u32 flags;
    u8 field_04[0x84];
    PTR32(u8) field_88;
    u8 field_8c[0xa4];
    PTR32(void) field_130;
    u8 field_134[0x1a0];
} PLAYER;

typedef struct ITEM_413240 {
    u16 id;
    s16 x;
    s16 y;
    u16 flags;
    s16 field_08;
    s16 field_0a;
    s32 field_0c;
    s32 field_10[2];
    PTR32(void) field_18;
    s32 field_1c;
    PTR32(void) field_20;
    PTR32(void) field_24;
    PTR32(void) field_28;
} ITEM_413240;

typedef struct PLAYER_SLOT {
    s32 id;
    s32 value;
    s32 active;
} PLAYER_SLOT;

typedef struct SCORE_HOLDER {
    u8 field_00[0x130];
    PTR32(u8) field_130;
    s32 score;
    s32 last_score;
    u32 field_13c;
    s32 field_140;
    s32 next_bonus;
} SCORE_HOLDER;

typedef struct PAD_410970 {    /* an input slot: SLOT_499FC0 in u44fd00.c */
    u8 field_00[0x40];
    __int64 flags;
    __int64 field_48;
    u8 field_50[0x140];
} PAD_410970;

typedef struct HUD_OBJ_412460 {
    u8 field_00[0xc];
    u16 flags;
    u16 field_0e;
    s32 field_10;
    u32 field_14;
    PTR32(void) image;
    u8 field_1c[0x78];
    s16 x;
    s16 y;
} HUD_OBJ_412460;

typedef struct HUD_MOVE_412460 {
    s16 x0;
    s16 y0;
    s32 dx;
    s32 dy;
    s16 count;
    s16 field_0e;
    s16 timer;
    s16 state;
    s32 x;
    s32 y;
} HUD_MOVE_412460;

typedef struct ROW84 {        /* as in u43a3a0.c */
    u32 field_00;
    s32 field_04;
    u32 field_08[15];
    s32 field_44;
    u32 field_48[15];
} ROW84;

/* A 0x5c-byte goal slot, as in u41f490.c. */
typedef struct GOAL_SLOT {
    u8 field_00[8];
    u32 field_08;
    u8 field_0c[0xc];
    PTR32(u8) field_18;
    u8 field_1c[0x40];
} GOAL_SLOT;

extern s32 g_Checkpoint_last_collected_496d38;
extern u8 g_48e350[];
extern u32 g_4745f8[]; /* holds pointers; the element type is a placeholder */
extern PLAYER g_players_498650[4];
extern u8 g_48fcd0[];
extern s16 g_497d50[][0x15];
extern s32 g_474720;
extern s32 g_474724;
extern s32 g_multiplayer_494760;
extern s32 g_478568;
extern s32 g_478560;
extern u32 g_part_list_count_494764;
extern u32 g_player_count_495180;
extern s32 g_478564;
extern s32 g_47856c;
extern u8 g_497d20[10];
extern PTR32(void) g_473ba0[];
extern PTR32(void) g_47869c;
extern u8 g_4746f8[];
extern PTR32(u8) g_4745e0[];
extern ITEM_413240 g_4732a8[];
extern PTR32(void) g_473b70[];
extern ITEM_413240 g_4733b0[];
extern s32 g_497d30;
extern ITEM_413240 g_4736c8[];
extern ITEM_413240 g_4737d0[];
extern s32 g_Game_map_theme_g_495118;
extern PLAYER_SLOT g_498620[4];
extern s32 g_49519c;
extern s32 g_498610;
extern PTR32(u8) g_hud_polys_497e00[4][2];
extern u32 g_474678[]; /* holds pointers; the element type is a placeholder */
extern ITEM_413240 g_4731a0[];
extern u32 g_494790;
extern u32 g_Gold_frogs_496d68;
extern u32 g_Game_flags_494774;
extern s32 g_MRFrame_index_49aaa0;
extern ITEM_413240 g_4734b8[];
extern s32 g_49509c;
extern s32 g_495098;
extern PTR32(u8) g_4745c8[];
extern s32 g_495094;
extern u8 g_490370[];
extern PAD_410970 g_slots_499fc0[4];
extern s32 g_49830c;
extern s32 g_497d40[4]; /* guess: only element 0 is used; g_497d30 could be the bigger one instead */
extern PTR32(u8) g_484780[];
extern s32 g_4950c0;
extern PTR32(void) g_473f00[];
extern u32 g_Frog_control_methods_46f0b8[4][10];    /* rows of 10 button masks */
extern s32 g_48a99c;
extern ROW84 g_47d070[4];
extern PTR32(void) g_473f30[];
extern PTR32(u8) g_494780[4];
extern PTR32(u8) g_hud_polys_497e20[4][2];
extern u32 g_4746b8[]; /* holds pointers; the element type is a placeholder */
extern u32 g_474638[]; /* holds pointers; the element type is a placeholder */
extern GOAL_SLOT g_Checkpoint_data_496d70[5];
extern s32 g_4950c8;
extern s32 g_495198;
extern s32 g_Game_display_width_a_4951c8;
extern s32 g_flag_4950a4;
extern s32 g_474728;
extern PTR32(void) g_473b80[];
extern s32 g_Game_display_height_49512c;
extern ITEM_413240 g_473b18[];
extern u32 g_495124;
extern s32 g_497d2c;
extern s32 g_497e40;
extern PTR32(void) g_473b90[];
extern u32 g_474278[]; /* holds pointers; the element type is a placeholder */
extern u32 g_4742c8[]; /* holds pointers; the element type is a placeholder */
extern PTR32(u8) g_474330[];
extern s32 g_475944;
extern ITEM_413240 g_4735c0[];
extern PTR32(u8) g_474318[];
extern s32 g_47471c;
extern PTR32(PTR32(void)) g_473d58[];

void *MRAllocMem_446c60(u32 size, const char *name);
#ifdef FROGGER_PORT   /* the definition's parameter types */
struct ITEM_413240;
void UpdateHUDScript_412460(struct ITEM_413240 *p, s32 i);
#else
void UpdateHUDScript_412460(void *p, s32 i);
#endif
s32 MNIsNetGameRunning_41b2d0(void);
void MRSetFontColourTable_459670(void *p);
void *SetupHUDScript_413270(ITEM_413240 *items, u32 player);
#ifndef FROGGER_PORT   /* declared by the system headers */
void *memset(void *dst, int c, unsigned int n);
#endif
void ResetHUDScript_413240(ITEM_413240 *p);
void KillHUDScript_4142f0(ITEM_413240 *p);
void MRFreeMem_446e00(void *memory);
void MRBuildText_4599e0(void *a, void *b, s32 c);
s32 MRSNDPlaySound_44c290(s32 id, s16 *pos, s32 a, s32 b);
void DampenMusicVolumeTemporarily_40e800(void);
void MRChangeSprite_454160(void *o, void *data);
void Func_44ce30(u8 *list, u8 *poly);
#ifdef FROGGER_PORT   /* () declares no parameters in C++ */
void AddFrogPoints_411fb0(SCORE_HOLDER *h, s32 add);
#else
void AddFrogPoints_411fb0();
#endif
void HUDGetDigits_414570(u32 value, s32 *a, s32 *b, s32 *c);
void MRSetTextColour_45a7e0(void *o, s32 idx, u32 color);
void SetupABRChangeFT3_403250(void *, u32);
void *Func_40e410(s16, s16, void *, void *, void *);
void MRSetTextTranslucency_45a730(void *o, u16 idx, s16 on);
void Func_40e3f0(void *o);
u8 *MRCreate2DSprite_453f50(s16, s16, void *, u8 *, s32);
void *MRAllocateTextArea_459680(s32, void *, void *, s32, s16, s16, s16, s32);
void MRKill2DSprite_454080(void *p);
void MRFreeTextAreaPhysically_4599b0(void *p);
void DisplayHUDHelp_4144e0(s32, s32, s32, s32);

/* FUNCTION 0x00412040 */
void InitialiseHUD_412040(void)
{
    u32 i;

    g_497e40 = 100;
    g_497d30 = 7;
    MRSetFontColourTable_459670(g_4746f8);
    g_47471c = g_478560;
    g_474720 = g_478564;
    g_474724 = g_478568;
    g_474728 = g_47856c;
    if (MNIsNetGameRunning_41b2d0() != 0) {
        for (i = 0; g_player_count_495180 > i; i++) {
            if (g_498620[i].active == 1) {
                ResetHUDScript_413240(g_473b18);
                g_players_498650[i].field_130 = SetupHUDScript_413270(g_473b18, i);
                break;
            }
            if (g_players_498650[i].field_130 != 0) {
                KillHUDScript_4142f0(g_players_498650[i].field_130);
                g_players_498650[i].field_130 = 0;
            }
        }
    } else {
        if (g_495124 & 1) {
            g_hud_polys_497e20[0][0] = MRAllocMem_446c60(g_part_list_count_494764 * 0x48, "HUD score background polys");
            g_hud_polys_497e20[0][1] = g_hud_polys_497e20[0][0] + 0x24;
            for (i = 1; i < g_part_list_count_494764; i++) {
                g_hud_polys_497e20[i][0] = g_hud_polys_497e20[i - 1][1] + 0x24;
                g_hud_polys_497e20[i][1] = g_hud_polys_497e20[i][0] + 0x24;
            }
            g_hud_polys_497e00[0][0] = MRAllocMem_446c60(g_part_list_count_494764 * 0x18, "HUD score background polys");
            g_hud_polys_497e00[0][1] = g_hud_polys_497e00[0][0] + 0xc;
            for (i = 1; i < g_part_list_count_494764; i++) {
                g_hud_polys_497e00[i][0] = g_hud_polys_497e00[i - 1][1] + 0xc;
                g_hud_polys_497e00[i][1] = g_hud_polys_497e00[i][0] + 0xc;
            }
        }
        switch (g_part_list_count_494764) {
        case 1:
            ResetHUDScript_413240(g_4731a0);
            g_players_498650[0].field_130 = SetupHUDScript_413270(g_4731a0, 0);
            break;
        case 2:
            ResetHUDScript_413240(g_4732a8);
            ResetHUDScript_413240(g_4733b0);
            g_players_498650[0].field_130 = SetupHUDScript_413270(g_4732a8, 0);
            g_players_498650[1].field_130 = SetupHUDScript_413270(g_4733b0, 1);
            break;
        case 4:
            ResetHUDScript_413240(g_4737d0);
            g_players_498650[3].field_130 = SetupHUDScript_413270(g_4737d0, 3);
        case 3:
            ResetHUDScript_413240(g_4734b8);
            ResetHUDScript_413240(g_4735c0);
            ResetHUDScript_413240(g_4736c8);
            g_players_498650[0].field_130 = SetupHUDScript_413270(g_4734b8, 0);
            g_players_498650[1].field_130 = SetupHUDScript_413270(g_4735c0, 1);
            g_players_498650[2].field_130 = SetupHUDScript_413270(g_4736c8, 2);
        }
    }
    memset(g_497d50, 0, 0xa8);
}

/* FUNCTION 0x004122f0 */
void DeinitialiseHUD_4122f0(void)
{
    if (MNIsNetGameRunning_41b2d0() != 0) {
        if (g_players_498650[g_498610].field_130 != 0) {
            KillHUDScript_4142f0(g_players_498650[g_498610].field_130);
            g_players_498650[g_498610].field_130 = 0;
            return;
        }
    } else {
        switch (g_part_list_count_494764) {
        case 1:
            KillHUDScript_4142f0(g_players_498650[0].field_130);
            g_players_498650[0].field_130 = 0;
            break;
        case 2:
            KillHUDScript_4142f0(g_players_498650[0].field_130);
            KillHUDScript_4142f0(g_players_498650[1].field_130);
            g_players_498650[0].field_130 = 0;
            g_players_498650[1].field_130 = 0;
            break;
        case 4:
            KillHUDScript_4142f0(g_players_498650[3].field_130);
            g_players_498650[3].field_130 = 0;
        case 3:
            KillHUDScript_4142f0(g_players_498650[0].field_130);
            KillHUDScript_4142f0(g_players_498650[1].field_130);
            KillHUDScript_4142f0(g_players_498650[2].field_130);
            g_players_498650[0].field_130 = 0;
            g_players_498650[1].field_130 = 0;
            g_players_498650[2].field_130 = 0;
        }
        if (g_495124 & 1) {
            MRFreeMem_446e00(g_hud_polys_497e20[0][0]);
            MRFreeMem_446e00(g_hud_polys_497e00[0][0]);
        }
    }
}

/* FUNCTION 0x00412420 */
void UpdateHUD_412420(void)
{
    u32 i;

    for (i = 0; i < g_player_count_495180; i++) {
        if (g_players_498650[i].field_130 != 0)
            UpdateHUDScript_412460(g_players_498650[i].field_130, i);
    }
}
#ifdef FROGGER_PORT   /* C++ allows one type per name: the same storage under the type used from here */
extern s32 g_495124_2 __asm__("_g_495124");
#define g_495124 g_495124_2
#else
extern s32 g_495124;
#endif

/* FUNCTION 0x00412460 */
void UpdateHUDScript_412460(ITEM_413240 *p, s32 i)
{
    s32 x;
    u16 fl;
    s32 d1;
    s32 n;
    s8 c;
    s32 tens;
    PLAYER *pl;
    u8 *q;
    s32 k;
    s32 units;
    PTR32(HUD_OBJ_412460) *list;
    u32 *row;
    s32 d0;
    HUD_OBJ_412460 *o;
    s32 done;
    u32 t;
    s32 d2;
    HUD_MOVE_412460 *m;
    s32 empty;

    pl = &g_players_498650[i];
    while (p->id != 0) {
        fl = p->flags;
        if (!(fl & 0x80)) {
            u8 *poly;
            s16 sx;

            switch (p->id) {
            case 1:
                if (g_Game_flags_494774 & 1) {
                    if ((fl & 0x20) && g_49830c == 0) {
                        p->flags = fl & ~0x20;
                        g_497d40[0] = *(s32 *)&pl->field_134[0];
                        x = g_part_list_count_494764 > 1 ? g_498620[i].id + 9 : 0;
                        if (g_part_list_count_494764 > 1 && !(i & 1))
                            MRBuildText_4599e0(p->field_24, g_473ba0, x);
                        else
                            MRBuildText_4599e0(p->field_24, g_473b80, x);
                    }
                    if (g_495124 & 1) {
                        Func_44ce30(*(PTR32(u8) *)(PTR_OF(u8 *, g_495094) + 0x64) + *(s32 *)(PTR_OF(u8 *, g_495094) + 0x50) * 4 - 4,
                                    g_hud_polys_497e20[i][g_MRFrame_index_49aaa0]);
                        Func_44ce30(*(PTR32(u8) *)(PTR_OF(u8 *, g_495094) + 0x64) + *(s32 *)(PTR_OF(u8 *, g_495094) + 0x50) * 4 - 4,
                                    g_hud_polys_497e00[i][g_MRFrame_index_49aaa0]);
                    }
                }
                break;
            case 2:
                if (g_Game_flags_494774 & 2) {
                    k = (g_4950c0 + 0x1d) / 0x1e;
                    if (k <= 10 && !(g_4950c8 & 1) && g_4950c8 != 0 && g_4950c8 != 4) {
                        MRChangeSprite_454160(p->field_20, g_473f00[k / 10]);
                        MRChangeSprite_454160(p->field_24, g_473f00[k % 10]);
                        ((HUD_OBJ_412460 *)p->field_20)->flags &= ~1;
                        ((HUD_OBJ_412460 *)p->field_24)->flags &= ~1;
                        x = g_4950c0 % 0x1e * 3;
                        *(s8 *)&((HUD_OBJ_412460 *)p->field_20)->field_10 = (s8)x;
                        *(s8 *)&((HUD_OBJ_412460 *)p->field_24)->field_10 = (s8)x;
                        if (g_flag_4950a4 == 0 && g_4950c0 <= 0x12c) {
                            if (g_4950c0 == 0x37) {
                                MRSNDPlaySound_44c290(10, 0, 0, 0);
                                DampenMusicVolumeTemporarily_40e800();
                            }
                            t = g_4950c0 / 0xf;
                            if (t != g_494790) {
                                if (t & 1)
                                    MRSNDPlaySound_44c290(0x18, 0, 0, 0);
                                else if (t != 0)
                                    MRSNDPlaySound_44c290(0x19, 0, 0, 0);
                                g_494790 = t;
                            }
                        }
                    } else {
                        ((HUD_OBJ_412460 *)p->field_20)->flags |= 1;
                        ((HUD_OBJ_412460 *)p->field_24)->flags |= 1;
                    }
                    poly = ((PTR32(u8) *)&p->field_18)[g_MRFrame_index_49aaa0];
                    q = poly + 0xc;
                    Func_44ce30(*(PTR32(u8) *)(PTR_OF(u8 *, g_495094) + 0x64) + 8, q);
                    Func_44ce30(*(PTR32(u8) *)(PTR_OF(u8 *, g_495094) + 0x64) + 8, poly);
                    q += 0x24;
                    poly = q + 0xc;
                    Func_44ce30(*(PTR32(u8) *)(PTR_OF(u8 *, g_495094) + 0x64) + 4, q);
                    Func_44ce30(*(PTR32(u8) *)(PTR_OF(u8 *, g_495094) + 0x64) + 4, poly);
                    sx = p->x + 1 + (s16)((g_497e40 - 2) * g_4950c0 / 0xb9a);
                    *(s16 *)(poly + 0x14) = sx;
                    *(s16 *)(poly + 0x24) = sx;
                    c = (s8)(g_4950c0 * 0xc0 / 0xb9a);
                    poly[0x11] = c + 0x20;
                    poly[0x21] = c + 0x20;
                    poly[0x10] = -0x20 - c;
                    poly[0x20] = -0x20 - c;
                }
                break;
            case 3:
                if (g_Game_flags_494774 & 4) {
                    if (p->flags & 2) {
                        ((HUD_OBJ_412460 *)p->field_20)->field_10 = 1;
                        MRSetTextColour_45a7e0(p->field_20, g_MRFrame_index_49aaa0, (0x10 - (u16)p->field_08) * 0x80808);
                        if (p->field_24) {
                            ((HUD_OBJ_412460 *)p->field_24)->field_10 = 1;
                            MRSetTextColour_45a7e0(p->field_24, g_MRFrame_index_49aaa0, (0x10 - (u16)p->field_08) * 0x80808);
                        }
                        if (--p->field_08 == 0) {
                            p->flags &= ~2;
                            p->flags |= 4;
                            p->field_08 = 0x18;
                        }
                    } else if (p->flags & 8) {
                        MRSetTextColour_45a7e0(p->field_20, g_MRFrame_index_49aaa0, (u16)p->field_08 * 0x80808);
                        if (p->field_24)
                            MRSetTextColour_45a7e0(p->field_24, g_MRFrame_index_49aaa0, (u16)p->field_08 * 0x80808);
                        if (--p->field_08 == 0) {
                            p->flags &= ~8;
                            ((HUD_OBJ_412460 *)p->field_20)->field_10 = 0;
                            if (p->field_24)
                                ((HUD_OBJ_412460 *)p->field_24)->field_10 = 0;
                        }
                    } else if (p->flags & 4) {
                        if ((u16)p->field_08 > 0x16) {
                            MRSetTextColour_45a7e0(p->field_20, g_MRFrame_index_49aaa0, 0x808080);
                            if (p->field_24)
                                MRSetTextColour_45a7e0(p->field_24, g_MRFrame_index_49aaa0, 0x808080);
                        }
                        if (--p->field_08 == 0) {
                            p->flags &= ~4;
                            p->flags |= 8;
                            p->field_08 = 0x10;
                        }
                    } else if ((p->flags & 0x10) && --p->field_08 == 0) {
                        p->flags &= ~0x10;
                        p->flags |= 2;
                        p->field_08 = 0x10;
                    }
                }
                break;
            case 4:
                if (g_Game_flags_494774 & 8) {
                    row = &g_Checkpoint_data_496d70[0].field_08;
                    x = p->x;
                    for (n = 0; n < 5; row += 0x17, n++) {
                        list = (PTR32(HUD_OBJ_412460) *)p->field_20 + n;
                        if (*row == i && !(row[-2] & 0x20)) {
                            if (p->flags & 1)
                                x -= g_475944 * 0x10;
                            (*list)->flags &= ~1;
                            (*list)->x = x;
                            if (!(p->flags & 1))
                                x += g_475944 * 0x10;
                        } else {
                            (*list)->flags |= 1;
                        }
                    }
                }
                break;
            case 5:
                if ((g_Game_flags_494774 & 0x10) && (fl & 0x20)) {
                    p->flags = fl & ~0x20;
                    list = p->field_20;
                    k = *(s32 *)&pl->field_134[0xc] - 1;
                    x = p->x;
                    if (k <= 0)
                        k = 0;
                    if (k >= 10)
                        k = 10;
                    if (k != 0) {
                        tens = (k - 1) / 3;
                        units = (k - 1) % 3 + 1;
                    } else {
                        tens = 0;
                        units = 0;
                    }
                    empty = 5 - units - tens;
                    while (tens-- != 0) {
                        (*list)->flags &= ~1;
                        if (g_49509c == 1) {
                            if ((*list)->image != (u8 *)g_4746b8)
                                MRChangeSprite_454160(*list, (u8 *)g_4746b8);
                            if (p->flags & 1)
                                x -= 0x3c;
                        } else {
                            if ((*list)->image != (u8 *)g_474638)
                                MRChangeSprite_454160(*list, (u8 *)g_474638);
                            if (p->flags & 1)
                                x -= 0x1e;
                        }
                        (*list)->x = x;
                        if (g_49509c == 1) {
                            (*list)->y = p->y - 0x32;
                            if (!(p->flags & 1))
                                x += 0x3c;
                        } else {
                            (*list)->y = p->y - 0x20;
                            if (!(p->flags & 1))
                                x += 0x1e;
                        }
                        list++;
                    }
                    x = p->x;
                    while (units-- != 0) {
                        (*list)->flags &= ~1;
                        if (g_49509c == 1) {
                            if ((*list)->image != (u8 *)g_474678)
                                MRChangeSprite_454160(*list, (u8 *)g_474678);
                            if (p->flags & 1)
                                x -= 0x30;
                        } else {
                            if ((*list)->image != (u8 *)g_4745f8)
                                MRChangeSprite_454160(*list, (u8 *)g_4745f8);
                            if (p->flags & 1)
                                x -= 0x18;
                        }
                        (*list)->x = x;
                        (*list)->y = p->y - 0xe;
                        if (!(p->flags & 1))
                            x += g_475944 * 0x18;
                        list++;
                    }
                    while (empty-- != 0)
                        (*list++)->flags |= 1;
                }
                break;
            case 6:
            case 8:
                m = PTR_OF(HUD_MOVE_412460 *, p->field_0c);
                done = 1;
                for (n = 0; n < 5; m++, n++) {
                    o = ((PTR32(HUD_OBJ_412460) *)p->field_20)[n];
                    switch (m->state) {
                    case 0:
                        if (m->timer-- == 0) {
                            m->timer = m->count;
                            m->state = 1;
                        }
                        done = 0;
                        o->flags &= ~1;
                        break;
                    case 1:
                        o->flags &= ~1;
                        if (m->timer-- != 0) {
                            done = 0;
                            m->x += m->dx;
                            m->y += m->dy;
                            o->x = m->x >> 16;
                            o->y = m->y >> 16;
                        } else {
                            m->state = 2;
                        }
                        break;
                    }
                }
                if (done) {
                    for (n = 0; n < 5; n++)
                        ((PTR32(HUD_OBJ_412460) *)p->field_20)[n]->flags |= 1;
                    p->flags |= 0xc0;
                    if (p->id == 6) {
                        p[1].flags &= 0xff7f;
                        p[2].flags &= 0xff7f;
                        p[3].flags &= 0xff7f;
                    }
                }
                break;
            case 7:
                ((HUD_OBJ_412460 *)p->field_20)->flags &= ~1;
                ((HUD_OBJ_412460 *)p->field_24)->flags &= ~1;
                ((HUD_OBJ_412460 *)p->field_28)->flags &= ~1;
                if (g_4950c0 > g_495198 * 0x1e) {
                    p->flags |= 0xc0;
                    g_4950c0 = g_495198 * 0x1e;
                } else {
                    g_4950c0 += 0x1e;
                }
                break;
            case 9:
                m = PTR_OF(HUD_MOVE_412460 *, p->field_0c);
                o = p->field_20;
                o->flags &= ~1;
                k = g_47d070[0].field_44;
                if (m->count != 0) {
                    if (g_Frog_control_methods_46f0b8[k][7] & g_slots_499fc0[k].flags) {
                        g_slots_499fc0[k].flags &= ~g_Frog_control_methods_46f0b8[k][7];
                        while (m->count > 1) {
                            m->x += m->dx;
                            m->y += m->dy;
                            m->count--;
                        }
                    }
                    m->x += m->dx;
                    m->y += m->dy;
                    o->x = m->x >> 16;
                    o->y = m->y >> 16;
                    if (--m->count == 0) {
                        o->flags |= 1;
                        p->flags |= 0x40;
                        p[1].flags &= 0xff7f;
                        p[2].flags &= 0xff7f;
                        p[3].flags &= 0xff7f;
                    }
                }
                break;
            case 10:
                m = PTR_OF(HUD_MOVE_412460 *, p->field_0c);
                o = p->field_20;
                o->flags &= ~1;
                p[-4].flags |= 0x80;
                k = g_47d070[0].field_44;
                if (m->count != 0) {
                    if (g_Frog_control_methods_46f0b8[k][7] & g_slots_499fc0[k].flags) {
                        g_slots_499fc0[k].flags &= ~g_Frog_control_methods_46f0b8[k][7];
                        while (m->count > 1) {
                            m->x += m->dx;
                            m->y += m->dy;
                            m->count--;
                        }
                    }
                    m->x += m->dx;
                    m->y += m->dy;
                    o->x = m->x >> 16;
                    o->y = m->y >> 16;
                    if (--m->count == 0) {
                        o->flags |= 1;
                        p->flags |= 0xc0;
                    }
                }
                break;
            case 0xb:
                ((HUD_OBJ_412460 *)p->field_20)->flags &= ~1;
                p->flags |= 0x40;
                break;
            case 0xc:
                list = (PTR32(HUD_OBJ_412460) *)p->field_20 + 4;
                k = g_47d070[0].field_44;
                if (g_Frog_control_methods_46f0b8[k][7] & g_slots_499fc0[k].flags) {
                    g_slots_499fc0[k].flags &= ~g_Frog_control_methods_46f0b8[k][7];
                    MRSNDPlaySound_44c290(3, 0, 0, 0);
                    p->field_08 = 1;
                    while (g_4950c0 != 0) {
                        k = g_4950c0 - 0x1e;
                        if (k < 0) {
                            g_4950c0 = 0;
                        } else {
                            g_4950c0 = k;
                            g_497d2c += 100;
                        }
                    }
                    HUDGetDigits_414570(g_497d2c, &d2, &d1, &d0);
                    for (n = 0; n < 5; n++) {
                        MRChangeSprite_454160(*list, g_473f30[g_497d20[9 - n]]);
                        (*list)->flags &= ~1;
                        list--;
                    }
                }
                switch ((u16)p->field_08) {
                case 0:
                    if (g_4950c0 != 0) {
                        if (g_4950c0 % 0x1e == 0) {
                            g_497d2c += 100;
                            MRSNDPlaySound_44c290(0x18, 0, 0, 0);
                        }
                        k = g_4950c0;
                        g_4950c0 = 0;
                        if (k - 10 >= 0)
                            g_4950c0 = k - 10;
                        HUDGetDigits_414570(g_497d2c, &d2, &d1, &d0);
                        for (n = 0; n < 5; n++) {
                            MRChangeSprite_454160(*list, g_473f30[g_497d20[9 - n]]);
                            (*list)->flags &= ~1;
                            list--;
                        }
                    } else {
                        p->field_08 = 1;
                    }
                    break;
                case 1:
                    AddFrogPoints_411fb0((SCORE_HOLDER *)g_players_498650, g_497d2c);
                    p->flags |= 0xc0;
                    p[1].flags &= 0xff7f;
                    p[-3].flags |= 0x80;
                    break;
                }
                break;
            case 0xe:
                ((HUD_OBJ_412460 *)p->field_20)->flags &= ~1;
                ((HUD_OBJ_412460 *)p->field_24)->flags &= ~1;
                ((HUD_OBJ_412460 *)p->field_28)->flags &= ~1;
                p->flags |= 0x40;
                break;
            case 0xf:
                m = PTR_OF(HUD_MOVE_412460 *, p->field_0c);
                o = p->field_20;
                if (m->count != 0) {
                    m->x += m->dx;
                    m->y += m->dy;
                    o->x = m->x >> 16;
                    o->y = m->y >> 16;
                    m->count--;
                }
                break;
            }
        }
        p++;
    }
}

/* FUNCTION 0x00413240 */
void ResetHUDScript_413240(ITEM_413240 *p)
{
    while (p->id != 0) {
        p->field_20 = 0;
        p->field_24 = 0;
        p->field_0c = 0;
        p->field_18 = 0;
        p->field_1c = 0;
        p->field_08 = 0;
        p++;
    }
}

/* Unused names: they keep the next functions identical. */
typedef char pad_413270_0[1], pad_413270_1[1], pad_413270_2[1], pad_413270_3[1], pad_413270_4[1], pad_413270_5[1],
    pad_413270_6[1], pad_413270_7[1], pad_413270_8[1];

/* FUNCTION 0x00413270 */
void *SetupHUDScript_413270(ITEM_413240 *p, u32 i)
{
    HUD_MOVE_412460 *m;
    u8 *poly;
    u8 *z;
    s32 left;
    u8 *img;
    s32 x;
    HUD_OBJ_412460 *o;
    ITEM_413240 *q;
    s32 secs;
    s32 n;
    s32 off;
    s32 time;
    PTR32(HUD_OBJ_412460) *list;
    ITEM_413240 *head;
    s32 step;

    head = p;
    step = 0x10 + (g_49509c == 1 ? 0x10 : 0);
    while (p->id != 0) {
        switch (p->id) {
        case 1:
            if (g_Game_flags_494774 & 1) {
                p->flags |= 0x20;
                if (g_player_count_495180 == 1) {
                    p->field_20 = MRAllocateTextArea_459680(0, g_47869c, PTR_OF(void *, g_495094), 0x14, p->x, p->y, 0x40, 8);
                    p->field_24 = MRAllocateTextArea_459680(0, g_47869c, PTR_OF(void *, g_495094), 0x14, p->x, p->y + 8, 0x40, 8);
                } else {
                    p->field_20 = MRAllocateTextArea_459680(0, g_47869c, PTR_OF(void *, g_495094), 0x14, p->x, p->y, 0x20, 8);
                    p->field_24 = MRAllocateTextArea_459680(0, g_47869c, PTR_OF(void *, g_495094), 0x14, p->x, p->y + 8, 0x40, 8);
                }
                ((HUD_OBJ_412460 *)p->field_20)->field_10 = 1;
                ((HUD_OBJ_412460 *)p->field_24)->field_10 = 1;
                g_497d40[0] = i + 1;
                off = g_part_list_count_494764 > 1 ? g_498620[i].id + 9 : 0;
                if (g_part_list_count_494764 > 1 && !(i & 1))
                    MRBuildText_4599e0(p->field_20, g_473b90, off);
                else
                    MRBuildText_4599e0(p->field_20, g_473b70, off);
                if (g_495124 & 1) {
                    for (n = 0; n < 2; n++) {
                        *(u32 *)(g_hud_polys_497e20[i][n] + 4) = 1;
                        *(u16 *)(g_hud_polys_497e20[i][n] + 0x1c) = 1;
                        *(u16 *)(g_hud_polys_497e20[i][n] + 0x1e) = 1;
                        *(u16 *)(g_hud_polys_497e20[i][n] + 0x20) = 1;
                        *(u16 *)(g_hud_polys_497e20[i][n] + 0x22) = 1;
                        g_hud_polys_497e20[i][n][8] = 0x40;
                        g_hud_polys_497e20[i][n][9] = 0x40;
                        g_hud_polys_497e20[i][n][10] = 0x40;
                        g_hud_polys_497e20[i][n][0xb] = 0x80;
                        *(u32 *)(g_hud_polys_497e20[i][n] + 4) |= 0x40000;
                        if (g_player_count_495180 == 1) {
                            *(s16 *)(g_hud_polys_497e20[i][n] + 0xc) = p->x - 5;
                            *(s16 *)(g_hud_polys_497e20[i][n] + 0xe) = p->y - 5;
                            *(s16 *)(g_hud_polys_497e20[i][n] + 0x10) = p->x + 0x45;
                            *(s16 *)(g_hud_polys_497e20[i][n] + 0x16) = p->y + 0x15;
                        } else {
                            *(s16 *)(g_hud_polys_497e20[i][n] + 0xc) = p->x - 5;
                            *(s16 *)(g_hud_polys_497e20[i][n] + 0xe) = p->y - 5;
                            *(s16 *)(g_hud_polys_497e20[i][n] + 0x10) = p->x + 0x25;
                            *(s16 *)(g_hud_polys_497e20[i][n] + 0x16) = p->y + 0xd;
                        }
                        *(s16 *)(g_hud_polys_497e20[i][n] + 0x12) = *(s16 *)(g_hud_polys_497e20[i][n] + 0xe);
                        *(s16 *)(g_hud_polys_497e20[i][n] + 0x14) = *(s16 *)(g_hud_polys_497e20[i][n] + 0xc);
                        *(s16 *)(g_hud_polys_497e20[i][n] + 0x18) = *(s16 *)(g_hud_polys_497e20[i][n] + 0x10);
                        *(s16 *)(g_hud_polys_497e20[i][n] + 0x1a) = *(s16 *)(g_hud_polys_497e20[i][n] + 0x16);
                        SetupABRChangeFT3_403250(g_hud_polys_497e00[i][n], 0);
                    }
                }
            }
            break;
        case 2:
            if (g_Game_flags_494774 & 2) {
                o = (HUD_OBJ_412460 *)MRCreate2DSprite_453f50(p->x + (s16)(g_497e40 / 2) - 0x20, p->y - 0x22, PTR_OF(void *, g_495094), g_490370, 0);
                p->field_20 = o;
                o = (HUD_OBJ_412460 *)MRCreate2DSprite_453f50(p->x + (s16)(g_497e40 / 2), p->y - 0x22, PTR_OF(void *, g_495094), g_490370, 0);
                p->field_24 = o;
                ((u8 *)p->field_20)[0x10] = 0;
                ((u8 *)p->field_20)[0x11] = 0;
                ((u8 *)p->field_20)[0x12] = 0;
                ((u8 *)p->field_24)[0x10] = 0;
                ((u8 *)p->field_24)[0x11] = 0;
                ((u8 *)p->field_24)[0x12] = 0;
                poly = (u8 *)MRAllocMem_446c60(0xd8, "HUD TIMER BAR POLYS");
                p->field_18 = poly;
                p->field_1c = (s32)ADDR32((poly + 0x6c));
                poly = p->field_18;
                for (n = 0; n < 2; n++) {
                    SetupABRChangeFT3_403250(poly, 0);
                    poly += 0xc;
                    *(u32 *)(poly + 0x4) = 1;
                    *(u16 *)(poly + 0x1c) = 1;
                    *(u16 *)(poly + 0x1e) = 1;
                    *(u16 *)(poly + 0x20) = 1;
                    *(u16 *)(poly + 0x22) = 1;
                    *(u32 *)(poly + 0x4) |= 0x40000;
                    poly[0x8] = 0x40;
                    poly[0x9] = 0x40;
                    poly[0xa] = 0x40;
                    poly[0xb] = 0x80;
                    *(s16 *)(poly + 0xc) = p->x;
                    *(s16 *)(poly + 0x10) = p->x + (s16)g_497e40;
                    *(s16 *)(poly + 0x14) = p->x;
                    *(s16 *)(poly + 0x18) = p->x + (s16)g_497e40;
                    *(s16 *)(poly + 0xe) = p->y;
                    *(s16 *)(poly + 0x12) = p->y;
                    *(s16 *)(poly + 0x16) = p->y + (s16)g_497d30;
                    *(s16 *)(poly + 0x1a) = p->y + (s16)g_497d30;
                    poly += 0x24;
                    SetupABRChangeFT3_403250(poly, 1);
                    poly += 0xc;
                    *(u32 *)(poly + 0x4) = 0x10005;
                    *(u16 *)(poly + 0x28) = 1;
                    *(u16 *)(poly + 0x2a) = 1;
                    *(u16 *)(poly + 0x2c) = 1;
                    *(u16 *)(poly + 0x2e) = 1;
                    poly[0x8] = 0xe0;
                    poly[0x9] = 0x20;
                    poly[0xa] = 0x20;
                    poly[0xb] = 0x80;
                    poly[0x18] = 0xe0;
                    poly[0x19] = 0x20;
                    poly[0x1a] = 0x20;
                    poly[0x1b] = 0x80;
                    poly[0x10] = 0x20;
                    poly[0x11] = 0xe0;
                    poly[0x12] = 0x20;
                    poly[0x13] = 0x80;
                    poly[0x20] = 0x20;
                    poly[0x21] = 0xe0;
                    poly[0x22] = 0x20;
                    poly[0x23] = 0x80;
                    *(s16 *)(poly + 0xc) = p->x;
                    *(s16 *)(poly + 0x14) = p->x + (s16)g_497e40 - 1;
                    *(s16 *)(poly + 0x1c) = p->x + 1;
                    *(s16 *)(poly + 0x24) = p->x + (s16)g_497e40 - 1;
                    *(s16 *)(poly + 0xe) = p->y + 1;
                    *(s16 *)(poly + 0x16) = p->y + 1;
                    *(s16 *)(poly + 0x1e) = p->y + (s16)g_497d30 - 1;
                    *(s16 *)(poly + 0x26) = p->y + (s16)g_497d30 - 1;
                    poly += 0x30;
                }
            }
            break;
        case 3:
            if (g_Game_flags_494774 & 4) {
                o = (HUD_OBJ_412460 *)MRAllocateTextArea_459680(0, g_47869c, PTR_OF(void *, g_495094), 0x14, p->x, p->y, 0xa0, 0x18);
                p->field_20 = o;
                p->field_24 = 0;
                ((HUD_OBJ_412460 *)p->field_20)->field_10 = 0;
                MRSetTextTranslucency_45a730(p->field_20, 0, 1);
                MRSetTextTranslucency_45a730(p->field_20, 1, 1);
            }
            break;
        case 4:
            if (g_Game_flags_494774 & 8) {
            p->field_20 = MRAllocMem_446c60(0x14, "HUD CHECKPOINT 2DSPRITE PTRS");
            list = p->field_20;
                for (n = 0; n < 5; n++) {
                    if (g_49830c == 0) {
                        if (g_49509c == 1)
                            *list = (HUD_OBJ_412460 *)MRCreate2DSprite_453f50(0, p->y, PTR_OF(void *, g_495094), g_474330[n], 0);
                        else
                            *list = (HUD_OBJ_412460 *)MRCreate2DSprite_453f50(0, p->y, PTR_OF(void *, g_495094), g_474318[n], 0);
                    } else {
                        if (g_49509c == 1)
                            *list = (HUD_OBJ_412460 *)MRCreate2DSprite_453f50(0, p->y, PTR_OF(void *, g_495094), g_4745e0[n], 0);
                        else
                            *list = (HUD_OBJ_412460 *)MRCreate2DSprite_453f50(0, p->y, PTR_OF(void *, g_495094), g_4745c8[n], 0);
                    }
                    list++;
                }
            }
            break;
        case 5:
            if (g_Game_flags_494774 & 0x10) {
            p->field_20 = MRAllocMem_446c60(0x14, "HUD LIVES 2DSPRITE PTRS");
            list = p->field_20;
                for (n = 0; n < 5; n++) {
                    if (g_49509c == 1)
                        *list = (HUD_OBJ_412460 *)MRCreate2DSprite_453f50(0, 0, PTR_OF(void *, g_495094), (u8 *)g_474678, 0);
                    else
                        *list = (HUD_OBJ_412460 *)MRCreate2DSprite_453f50(0, 0, PTR_OF(void *, g_495094), (u8 *)g_4745f8, 0);
                    list++;
                }
            }
            break;
        case 6:
            p->field_20 = MRAllocMem_446c60(0x14, "HUD CHECKPOINT 2DSPRITE PTRS");
            list = p->field_20;
            m = PTR_OF(HUD_MOVE_412460 *, p->field_0c);
            for (n = 0; n < 5; n++) {
                if (g_49830c == 0) {
                    if (g_49509c == 1)
                        *list = (HUD_OBJ_412460 *)MRCreate2DSprite_453f50(0, p->y, PTR_OF(void *, g_495094), g_474330[n], 0);
                    else
                        *list = (HUD_OBJ_412460 *)MRCreate2DSprite_453f50(0, p->y, PTR_OF(void *, g_495094), g_474318[n], 0);
                } else {
                    if (g_49509c == 1)
                        *list = (HUD_OBJ_412460 *)MRCreate2DSprite_453f50(0, p->y, PTR_OF(void *, g_495094), g_4745e0[n], 0);
                    else
                        *list = (HUD_OBJ_412460 *)MRCreate2DSprite_453f50(0, p->y, PTR_OF(void *, g_495094), g_4745c8[n], 0);
                }
                o = *list;
                o->x = m->x0 + n * 0x30 - 0x50;
                o->y = m->y0 + 0x28;
                m->timer = m->field_0e;
                m->state = 0;
                m->x = o->x << 16;
                m->y = o->y << 16;
                list++;
                m++;
            }
            m = PTR_OF(HUD_MOVE_412460 *, p->field_0c);
            m->dx = (s32)(step * 0x10000 - (m->x & 0xffff0000)) / m->count;
            m->dy = (s32)((g_Game_display_height_49512c - 0x2c) * 0x10000 - (m->y & 0xffff0000)) / m->count;
            m++;
            m->dx = (s32)(step * 0x20000 - (m->x & 0xffff0000)) / m->count;
            m->dy = (s32)((g_Game_display_height_49512c - 0x2c) * 0x10000 - (m->y & 0xffff0000)) / m->count;
            m++;
            m->dx = (s32)(step * 0x30000 - (m->x & 0xffff0000)) / m->count;
            m->dy = (s32)((g_Game_display_height_49512c - 0x2c) * 0x10000 - (m->y & 0xffff0000)) / m->count;
            m++;
            m->dx = (s32)(step * 0x40000 - (m->x & 0xffff0000)) / m->count;
            m->dy = (s32)((g_Game_display_height_49512c - 0x2c) * 0x10000 - (m->y & 0xffff0000)) / m->count;
            m++;
            m->dx = (s32)(step * 0x50000 - (m->x & 0xffff0000)) / m->count;
            m->dy = (s32)((g_Game_display_height_49512c - 0x2c) * 0x10000 - (m->y & 0xffff0000)) / m->count;
            p->flags &= ~0x40;
            p->flags &= ~0x80;
            break;
        case 7:
            p->flags &= ~0x40;
            p->flags |= 0x80;
            p->field_20 = MRCreate2DSprite_453f50(p->x - 0x20, p->y - 0x22, PTR_OF(void *, g_495094), g_490370, 0);
            p->field_24 = MRCreate2DSprite_453f50(p->x, p->y - 0x22, PTR_OF(void *, g_495094), g_490370, 0);
            img = (g_484780 + 325)[g_495098 * 0x172 + g_48a99c];
            p->field_28 = MRCreate2DSprite_453f50(p->x + 0x20, p->y - 0x12, PTR_OF(void *, g_495094), img, 0);
            Func_40e3f0(p->field_28);
            time = (g_4950c0 + 0x1d) / 0x1e;
            MRChangeSprite_454160(p->field_20, g_473f00[time / 10]);
            MRChangeSprite_454160(p->field_24, g_473f00[time % 10]);
            ((HUD_OBJ_412460 *)p->field_20)->flags |= 1;
            ((HUD_OBJ_412460 *)p->field_24)->flags |= 1;
            ((HUD_OBJ_412460 *)p->field_28)->flags |= 1;
            break;
        case 8:
            p->field_20 = MRAllocMem_446c60(0x14, "HUD CHECKPOINT 2DSPRITE PTRS");
            list = p->field_20;
            m = PTR_OF(HUD_MOVE_412460 *, p->field_0c);
            for (n = 0; n < 5; n++) {
                if (g_49830c == 0) {
                    if (g_49509c == 1)
                        *list = (HUD_OBJ_412460 *)MRCreate2DSprite_453f50(0, p->y, PTR_OF(void *, g_495094), g_474330[n], 0);
                    else
                        *list = (HUD_OBJ_412460 *)MRCreate2DSprite_453f50(0, p->y, PTR_OF(void *, g_495094), g_474318[n], 0);
                } else {
                    if (g_49509c == 1)
                        *list = (HUD_OBJ_412460 *)MRCreate2DSprite_453f50(0, p->y, PTR_OF(void *, g_495094), g_4745e0[n], 0);
                    else
                        *list = (HUD_OBJ_412460 *)MRCreate2DSprite_453f50(0, p->y, PTR_OF(void *, g_495094), g_4745c8[n], 0);
                }
                o = *list;
                o->x = (s16)g_475944 * 0x10 + n * (s16)step;
                o->y = (s16)g_Game_display_height_49512c - 0x30;
                (*list)->flags |= 1;
                m->timer = 0;
                m->state = 0;
                m->x = o->x << 16;
                m->y = o->y << 16;
                list++;
                m++;
            }
            p->flags &= ~0x40;
            p->flags |= 0x80;
            break;
        case 9:
            if (g_49830c == 0) {
                if (g_49509c == 1)
                    p->field_20 = MRCreate2DSprite_453f50(0, 0, PTR_OF(void *, g_495094), g_474330[g_Checkpoint_last_collected_496d38], 0);
                else
                    p->field_20 = MRCreate2DSprite_453f50(0, 0, PTR_OF(void *, g_495094), g_474318[g_Checkpoint_last_collected_496d38], 0);
            } else {
                if (g_49509c == 1)
                    p->field_20 = MRCreate2DSprite_453f50(0, 0, PTR_OF(void *, g_495094), g_4745e0[g_Checkpoint_last_collected_496d38], 0);
                else
                    p->field_20 = MRCreate2DSprite_453f50(0, 0, PTR_OF(void *, g_495094), g_4745c8[g_Checkpoint_last_collected_496d38], 0);
            }
            o = p->field_20;
            m = PTR_OF(HUD_MOVE_412460 *, p->field_0c);
            m->x0 = (s16)(g_Game_display_width_a_4951c8 >> 1) - (s16)g_475944 * 0x10 - 0x46;
            m->y0 = -0x14;
            m->count = 0x1f;
            m->dx = 0;
            m->dy = (((g_Game_display_height_49512c >> 1) - m->y0) - g_475944 * 0x10 - 9) * 0x10000 / 0x1e;
            m->x = m->x0 << 16;
            m->y = m->y0 << 16;
            m->timer = 0;
            m->state = 0;
            if (g_49830c != 0 && g_Checkpoint_data_496d70[g_Checkpoint_last_collected_496d38].field_18 != 0
                && (z = *(PTR32(u8) *)(g_Checkpoint_data_496d70[g_Checkpoint_last_collected_496d38].field_18 + 8)) != 0)
                (*(PTR32(u8) *)(z + 0x34))[10] |= 0x40;
            o->x = m->x0;
            o->y = m->y0;
            o->flags |= 1;
            p->flags &= ~0x40;
            p->flags &= ~0x80;
            break;
        case 10:
            for (q = head; q->id != 0; q++) {
                if (q->id == 9) {
                    p->field_20 = q->field_20;
                    break;
                }
            }
            m = PTR_OF(HUD_MOVE_412460 *, p->field_0c);
            x = 0x10;
            for (n = 0; n < g_Checkpoint_last_collected_496d38; n++) {
                if (((s32 *)g_Checkpoint_data_496d70)[n * 0x17 + 2] == (s32)i)
                    x += 0x10;
            }
            m->x0 = (s16)(g_Game_display_width_a_4951c8 >> 1) - 0x46;
            m->y0 = (s16)(g_Game_display_height_49512c >> 1) - 0x19;
            m->count = 0x1f;
            m->dx = (x - m->x0) * 0x10000 / 0x1e;
            m->dy = ((g_Game_display_height_49512c - m->y0) - 0x2c) * 0x10000 / 0x1e;
            m->x = m->x0 << 16;
            m->y = m->y0 << 16;
            m->timer = 0;
            m->state = 0;
            p->flags &= ~0x40;
            p->flags |= 0x80;
            break;
        case 0xb:
            p->field_20 = Func_40e410(p->x, p->y, PTR_OF(void *, g_495094), PTR_OF(void *, p->field_10[0]), 0);
            ((HUD_OBJ_412460 *)p->field_20)->flags |= 1;
            p->flags &= ~0x40;
            p->flags |= 0x80;
            break;
        case 0xc:
            g_497d2c = 0;
            while (g_4950c0 != 0 && g_4950c0 % 0x1e != 0)
                g_4950c0--;
            p->flags &= ~0x40;
            p->flags |= 0x80;
            p->field_08 = 0;
            p->field_20 = MRAllocMem_446c60(0x14, "HUD BONUS POINTS 2DSPRITE PTRS");
            list = p->field_20;
            left = p->x + (g_497e40 >> 1);
            for (n = 0; n < 5; n++) {
                *list = (HUD_OBJ_412460 *)MRCreate2DSprite_453f50((s16)left, p->y, PTR_OF(void *, g_495094), g_490370, 0);
                Func_40e3f0(*list);
                (*list)->flags |= 1;
                left += g_475944 * 0xd;
                list++;
            }
            break;
        case 0xe:
            p->flags &= ~0x40;
            p->flags |= 0x80;
            p->field_20 = MRCreate2DSprite_453f50(p->x + (s16)(g_497e40 / 2), p->y, PTR_OF(void *, g_495094), g_490370, 0);
            Func_40e3f0(p->field_20);
            p->field_24 = MRCreate2DSprite_453f50((s16)(g_497e40 / 2) + (s16)g_475944 * 0xd + p->x, p->y, PTR_OF(void *, g_495094), g_490370, 0);
            Func_40e3f0(p->field_24);
            img = (g_484780 + 330)[g_495098 * 0x172 + g_48a99c];
            p->field_28 = MRCreate2DSprite_453f50((s16)(g_497e40 / 2) + (s16)g_475944 * 0x1c + p->x, p->y, PTR_OF(void *, g_495094),
                                      img, 0);
            Func_40e3f0(p->field_28);
            while (g_49519c != 0 && g_49519c % 0x1e != 0)
                g_49519c++;
            secs = g_49519c / 0x1e;
            if (secs > 99)
                secs = 99;
            MRChangeSprite_454160(p->field_20, g_473f30[secs / 10]);
            MRChangeSprite_454160(p->field_24, g_473f30[secs % 10]);
            ((HUD_OBJ_412460 *)p->field_20)->flags |= 1;
            ((HUD_OBJ_412460 *)p->field_24)->flags |= 1;
            ((HUD_OBJ_412460 *)p->field_28)->flags |= 1;
            break;
        case 0xf:
            if (g_49509c == 1)
                p->field_20 = MRCreate2DSprite_453f50(0, 0, PTR_OF(void *, g_495094), (u8 *)g_4742c8, 0);
            else
                p->field_20 = MRCreate2DSprite_453f50(0, 0, PTR_OF(void *, g_495094), (u8 *)g_474278, 0);
            o = p->field_20;
            m = PTR_OF(HUD_MOVE_412460 *, p->field_0c);
            if (!(g_Gold_frogs_496d68 & (1 << g_Game_map_theme_g_495118))) {
                m->x0 = (s16)step * 5 + 0x10;
                m->y0 = -0x28;
                m->count = 0x1e;
                m->dx = 0;
                m->dy = ((g_Game_display_height_49512c - m->y0) - 0x2c) * 0x10000 / 0x1e;
            } else {
                m->x0 = (s16)step * 5 + 0x10;
                m->y0 = (s16)g_Game_display_height_49512c - 0x2c;
                m->count = 0;
                m->dx = 0;
                m->dy = 0;
            }
            m->x = m->x0 << 16;
            m->y = m->y0 << 16;
            o->x = m->x0;
            o->y = m->y0;
            p->flags |= 0x80;
            break;
        }
        p++;
    }
    return head;
}

/* FUNCTION 0x004142f0 */
void KillHUDScript_4142f0(ITEM_413240 *p)
{
    s32 n;

    while (p->id != 0) {
        switch (p->id) {
            PTR32(void) *list;

        case 1:
            if (g_Game_flags_494774 & 1) {
                MRFreeTextAreaPhysically_4599b0(p->field_20);
                MRFreeTextAreaPhysically_4599b0(p->field_24);
            }
            break;
        case 2:
            if (g_Game_flags_494774 & 2) {
                MRKill2DSprite_454080(p->field_20);
                MRKill2DSprite_454080(p->field_24);
                MRFreeMem_446e00(p->field_18);
            }
            break;
        case 3:
            if (g_Game_flags_494774 & 4)
                MRFreeTextAreaPhysically_4599b0(p->field_20);
            break;
        case 4:
            if (g_Game_flags_494774 & 8) {
                list = p->field_20;
                for (n = 0; n < 5; n++, list++)
                    MRKill2DSprite_454080(*list);
                MRFreeMem_446e00(p->field_20);
            }
            break;
        case 5:
            if (g_Game_flags_494774 & 0x10) {
                list = p->field_20;
                for (n = 0; n < 5; n++, list++)
                    MRKill2DSprite_454080(*list);
                MRFreeMem_446e00(p->field_20);
            }
            break;
        case 6:
        case 8:
            list = p->field_20;
            for (n = 0; n < 5; n++)
                MRKill2DSprite_454080(list[n]);
            MRFreeMem_446e00(p->field_20);
            break;
        case 7:
            MRKill2DSprite_454080(p->field_20);
            MRKill2DSprite_454080(p->field_24);
            MRKill2DSprite_454080(p->field_28);
            break;
        case 0xc:
            list = p->field_20;
            for (n = 0; n < 5; n++)
                MRKill2DSprite_454080(list[n]);
            MRFreeMem_446e00(p->field_20);
            break;
        case 0xe:
            MRKill2DSprite_454080(p->field_20);
            MRKill2DSprite_454080(p->field_24);
            MRKill2DSprite_454080(p->field_28);
            break;
        case 9:
            MRKill2DSprite_454080(p->field_20);
            break;
        case 0xb:
            MRKill2DSprite_454080(p->field_20);
            break;
        case 0xf:
            MRKill2DSprite_454080(p->field_20);
            break;
        }
        p++;
    }
}

/* FUNCTION 0x004144e0 */
void DisplayHUDHelp_4144e0(s32 player, s32 slot, s32 force, s32 value)
{
    s16 *cell;
    u8 *p;
    u8 *q;

    if (g_multiplayer_494760 == 0) {
        cell = &g_497d50[player][slot];
        if (*cell == 0 && (g_Game_flags_494774 & 4)) {
            p = g_players_498650[player].field_130;
            q = *(PTR32(u8) *)(p + 0x78);
            p += 0x58;
            if (*(s32 *)(q + 0x10) != 1 || force != 0) {
                MRBuildText_4599e0(q, g_473d58[slot * 5 + g_48a99c], 0);
                *(s16 *)(p + 8) = 0x10;
                p[6] |= 2;
                *cell = (s16)value;
            }
        }
    }
}

/* FUNCTION 0x00414570 */
void HUDGetDigits_414570(u32 value, s32 *a, s32 *b, s32 *c)
{
    u8 *d = &g_497d20[9];
    s32 n = 10;

    do {
        *d = (u8)(value % 10);
        value /= 10;
        d--;
    } while (--n);
}

/* FUNCTION 0x004145b0 */
void InitialiseMultiplayerHUDbackgrounds_4145b0(void)
{
    u8 *image = g_48e350;

    if (g_49509c != 1)
        image = g_48fcd0;
    switch (g_part_list_count_494764) {
    case 2:
        g_494780[0] = MRCreate2DSprite_453f50((s16)(g_Game_display_width_a_4951c8 / 4) - (u16)(image[2] >> 1),
                                  (s16)(g_Game_display_height_49512c / 2) - (u16)(image[3] >> 1), PTR_OF(void *, g_495094), image, 0);
        *(u16 *)(g_494780[0] + 0xc) |= 1;
        g_494780[1] = MRCreate2DSprite_453f50((s16)(g_Game_display_width_a_4951c8 * 3 / 4) - (u16)(image[2] >> 1),
                                  (s16)(g_Game_display_height_49512c / 2) - (u16)(image[3] >> 1), PTR_OF(void *, g_495094), image, 0);
        *(u16 *)(g_494780[1] + 0xc) |= 1;
        break;
    case 3:
    case 4:
        g_494780[0] = MRCreate2DSprite_453f50((s16)(g_Game_display_width_a_4951c8 / 4) - (u16)(image[2] >> 1),
                                  (s16)(g_Game_display_height_49512c / 4) - (u16)(image[3] >> 1), PTR_OF(void *, g_495094), image, 0);
        *(u16 *)(g_494780[0] + 0xc) |= 1;
        g_494780[1] = MRCreate2DSprite_453f50((s16)(g_Game_display_width_a_4951c8 * 3 / 4) - (u16)(image[2] >> 1),
                                  (s16)(g_Game_display_height_49512c / 4) - (u16)(image[3] >> 1), PTR_OF(void *, g_495094), image, 0);
        *(u16 *)(g_494780[1] + 0xc) |= 1;
        g_494780[2] = MRCreate2DSprite_453f50((s16)(g_Game_display_width_a_4951c8 / 4) - (u16)(image[2] >> 1),
                                  (s16)(g_Game_display_height_49512c * 3 / 4) - (u16)(image[3] >> 1), PTR_OF(void *, g_495094), image, 0);
        *(u16 *)(g_494780[2] + 0xc) |= 1;
        g_494780[3] = MRCreate2DSprite_453f50((s16)(g_Game_display_width_a_4951c8 * 3 / 4) - (u16)(image[2] >> 1),
                                  (s16)(g_Game_display_height_49512c * 3 / 4) - (u16)(image[3] >> 1), PTR_OF(void *, g_495094), image, 0);
        if (g_part_list_count_494764 == 4)
            *(u16 *)(g_494780[3] + 0xc) |= 1;
        break;
    }
}

/* FUNCTION 0x00414800 */
void DeinitialiseMultiplayerHUDbackgrounds_414800(void)
{
    PTR32(u8) *p;

    switch (g_part_list_count_494764) {
    case 2:
        for (p = g_494780; p < &g_494780[2]; p++)
            MRKill2DSprite_454080(*p);
        return;
    case 3:
    case 4:
        for (p = g_494780; p < &g_494780[4]; p++)
            MRKill2DSprite_454080(*p);
        break;
    }
}
/* ---- Variables ---- */
#ifndef FROGGER_PORT
u8 g_497d20[10];
s32 g_497d2c;
s32 g_497d30;
s32 g_497d40[4];
s16 g_497d50[4][0x15];
PTR32(u8) g_hud_polys_497e00[4][2];
PTR32(u8) g_hud_polys_497e20[4][2];
s32 g_497e40;
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u412040.h"
u32 g_473000[36] = {
#include "473000.h"
};
u32 g_473090[36] = {
#include "473090.h"
};
u32 g_473120[8] = {
#include "473120.h"
};
u32 g_473140[8] = {
#include "473140.h"
};
u32 g_473160[8] = {
#include "473160.h"
};
u32 g_473180[8] = {
#include "473180.h"
};
ITEM_413240 g_4731a0[6] = {
#include "4731a0.h"
};
ITEM_413240 g_4732a8[6] = {
#include "4732a8.h"
};
ITEM_413240 g_4733b0[6] = {
#include "4733b0.h"
};
ITEM_413240 g_4734b8[6] = {
#include "4734b8.h"
};
ITEM_413240 g_4735c0[6] = {
#include "4735c0.h"
};
ITEM_413240 g_4736c8[6] = {
#include "4736c8.h"
};
ITEM_413240 g_4737d0[6] = {
#include "4737d0.h"
};
u32 g_4738d8[37] = {
#include "4738d8.h"
};
s32 g_47396c = {
#include "47396c.h"
};
u32 g_473970[18] = {
#include "473970.h"
};
u32 g_4739b8[26] = {
#include "4739b8.h"
};
s32 g_473a20 = {
#include "473a20.h"
};
u32 g_473a24[1] = {
#include "473a24.h"
};
u32 g_473a28[38] = {
#include "473a28.h"
};
u32 g_473ac0[22] = {
#include "473ac0.h"
};
ITEM_413240 g_473b18[2] = {
#include "473b18.h"
};
PTR32(void) g_473b70[4] = {
#include "473b70.h"
};
PTR32(void) g_473b80[4] = {
#include "473b80.h"
};
PTR32(void) g_473b90[4] = {
#include "473b90.h"
};
PTR32(void) g_473ba0[4] = {
#include "473ba0.h"
};
u32 g_473bb0[2] = {
#include "473bb0.h"
};
u32 g_473bb8[2] = {
#include "473bb8.h"
};
u32 g_473bc0[2] = {
#include "473bc0.h"
};
u32 g_473bc8[2] = {
#include "473bc8.h"
};
u32 g_473bd0[2] = {
#include "473bd0.h"
};
u32 g_473bd8[2] = {
#include "473bd8.h"
};
u32 g_473be0[2] = {
#include "473be0.h"
};
u32 g_473be8[2] = {
#include "473be8.h"
};
u32 g_473bf0[2] = {
#include "473bf0.h"
};
u32 g_473bf8[2] = {
#include "473bf8.h"
};
u32 g_473c00[2] = {
#include "473c00.h"
};
u32 g_473c08[2] = {
#include "473c08.h"
};
u32 g_473c10[2] = {
#include "473c10.h"
};
u32 g_473c18[2] = {
#include "473c18.h"
};
u32 g_473c20[2] = {
#include "473c20.h"
};
u32 g_473c28[2] = {
#include "473c28.h"
};
u32 g_473c30[2] = {
#include "473c30.h"
};
u32 g_473c38[2] = {
#include "473c38.h"
};
u32 g_473c40[2] = {
#include "473c40.h"
};
u32 g_473c48[2] = {
#include "473c48.h"
};
u32 g_473c50[2] = {
#include "473c50.h"
};
u32 g_473c58[2] = {
#include "473c58.h"
};
u32 g_473c60[2] = {
#include "473c60.h"
};
u32 g_473c68[2] = {
#include "473c68.h"
};
u32 g_473c70[2] = {
#include "473c70.h"
};
u32 g_473c78[2] = {
#include "473c78.h"
};
u32 g_473c80[2] = {
#include "473c80.h"
};
u32 g_473c88[2] = {
#include "473c88.h"
};
u32 g_473c90[2] = {
#include "473c90.h"
};
u32 g_473c98[2] = {
#include "473c98.h"
};
u32 g_473ca0[2] = {
#include "473ca0.h"
};
u32 g_473ca8[2] = {
#include "473ca8.h"
};
u32 g_473cb0[2] = {
#include "473cb0.h"
};
u32 g_473cb8[2] = {
#include "473cb8.h"
};
u32 g_473cc0[2] = {
#include "473cc0.h"
};
u32 g_473cc8[2] = {
#include "473cc8.h"
};
u32 g_473cd0[2] = {
#include "473cd0.h"
};
u32 g_473cd8[2] = {
#include "473cd8.h"
};
u32 g_473ce0[2] = {
#include "473ce0.h"
};
u32 g_473ce8[2] = {
#include "473ce8.h"
};
u32 g_473cf0[2] = {
#include "473cf0.h"
};
u32 g_473cf8[2] = {
#include "473cf8.h"
};
u32 g_473d00[2] = {
#include "473d00.h"
};
u32 g_473d08[2] = {
#include "473d08.h"
};
u32 g_473d10[2] = {
#include "473d10.h"
};
u32 g_473d18[2] = {
#include "473d18.h"
};
u32 g_473d20[2] = {
#include "473d20.h"
};
u32 g_473d28[2] = {
#include "473d28.h"
};
u32 g_473d30[2] = {
#include "473d30.h"
};
u32 g_473d38[2] = {
#include "473d38.h"
};
u32 g_473d40[2] = {
#include "473d40.h"
};
u32 g_473d48[2] = {
#include "473d48.h"
};
u32 g_473d50[2] = {
#include "473d50.h"
};
PTR32(PTR32(void)) g_473d58[106] = {
#include "473d58.h"
};
PTR32(void) g_473f00[12] = {
#include "473f00.h"
};
PTR32(void) g_473f30[10] = {
#include "473f30.h"
};
u32 g_473f58[20] = {
#include "473f58.h"
};
u32 g_473fa8[20] = {
#include "473fa8.h"
};
u32 g_473ff8[20] = {
#include "473ff8.h"
};
u32 g_474048[20] = {
#include "474048.h"
};
u32 g_474098[20] = {
#include "474098.h"
};
u32 g_4740e8[20] = {
#include "4740e8.h"
};
u32 g_474138[20] = {
#include "474138.h"
};
u32 g_474188[20] = {
#include "474188.h"
};
u32 g_4741d8[20] = {
#include "4741d8.h"
};
u32 g_474228[20] = {
#include "474228.h"
};
u32 g_474278[20] = {
#include "474278.h"
};
u32 g_4742c8[20] = {
#include "4742c8.h"
};
PTR32(u8) g_474318[6] = {
#include "474318.h"
};
PTR32(u8) g_474330[6] = {
#include "474330.h"
};
u32 g_474348[16] = {
#include "474348.h"
};
u32 g_474388[16] = {
#include "474388.h"
};
u32 g_4743c8[16] = {
#include "4743c8.h"
};
u32 g_474408[16] = {
#include "474408.h"
};
u32 g_474448[16] = {
#include "474448.h"
};
u32 g_474488[16] = {
#include "474488.h"
};
u32 g_4744c8[16] = {
#include "4744c8.h"
};
u32 g_474508[16] = {
#include "474508.h"
};
u32 g_474548[16] = {
#include "474548.h"
};
u32 g_474588[16] = {
#include "474588.h"
};
PTR32(u8) g_4745c8[6] = {
#include "4745c8.h"
};
PTR32(u8) g_4745e0[6] = {
#include "4745e0.h"
};
u32 g_4745f8[16] = {
#include "4745f8.h"
};
u32 g_474638[16] = {
#include "474638.h"
};
u32 g_474678[16] = {
#include "474678.h"
};
u32 g_4746b8[16] = {
#include "4746b8.h"
};
u8 g_4746f8[36] = {
#include "4746f8.h"
};
s32 g_47471c = {
#include "47471c.h"
};
s32 g_474720 = {
#include "474720.h"
};
s32 g_474724 = {
#include "474724.h"
};
s32 g_474728 = {
#include "474728.h"
};
u32 g_47472c[1] = {
#include "47472c.h"
};
u32 g_474730[1] = {
#include "474730.h"
};
#endif
