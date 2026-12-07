/* FROGGER.EXE, functions 0x42f060 to 0x430080. */
#include <stddef.h>
#include "frogger.h"

/* One player record (0x2d4 bytes). Only the fields used here are named. */
typedef struct PLAYER_42F {
    u32 flags;
    s32 field_04;
    u32 field_08;
    u32 field_0c;
    s32 field_10;
    u8 pad_14[0x20 - 0x14];
    s32 field_20;
    s32 field_24;
    s32 field_28;
    u8 pad_2c[0x60 - 0x2c];
    s32 field_60;
    s32 field_64;
    u8 pad_68[4];
    s32 field_6c;
    u8 pad_70[0x88 - 0x70];
    PTR32(u8) field_88;
    u8 pad_8c[0xac - 0x8c];
    PTR32(u8) field_ac;
    u8 pad_b0[0xec - 0xb0];
    PTR32(void) field_ec;
    u8 pad_f0[0x134 - 0xf0];
    s32 field_134;
    s32 field_138;
    s32 field_13c;
    s32 field_140;
    s32 field_144;
    u8 pad_148[0x2b4 - 0x148];
    s32 field_2b4;
    u8 pad_2b8[0x2d4 - 0x2b8];
} PLAYER_42F;

/* 400-byte input slots (SLOT_499FC0 in u44fd00.c): 64 held bits at +0x40, then 64 bits seen this frame. */
typedef struct INPUT_42F {
    u16 state;
    s16 flags;
    u8 pad_04[0x3c];
    unsigned __int64 held;
    unsigned __int64 now;
    u8 pad_50[0x190 - 0x50];
} INPUT_42F;

/* A screen rectangle polygon (0x24 bytes). */
typedef struct POLY_42F {
    u32 field_00;
    u32 flags;
    u8 field_08;
    u8 field_09;
    u8 field_0a;
    u8 field_0b;
    s16 field_0c;
    s16 field_0e;
    s16 field_10;
    s16 field_12;
    s16 field_14;
    s16 field_16;
    s16 field_18;
    s16 field_1a;
    s16 field_1c;
    s16 field_1e;
    s16 field_20;
    s16 field_22;
} POLY_42F;

/* Model handle: the word at +0x68 is released separately. */
typedef struct MODEL_430 {
    u8 pad_00[0x68];
    PTR32(void) field_68;
} MODEL_430;

typedef struct RECT_4308 {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} RECT_4308;

/* Records of 0x5c bytes, first word an id; the list ends with id -1. */
typedef struct ENTRY_471CB8 {
    s32 id;
    u8 pad_04[0x58];
} ENTRY_471CB8;

extern PLAYER_42F g_players_498650[4];
extern s16 g_4951f0[8];
extern INPUT_42F g_slots_499fc0[4];
extern s32 g_478364;
extern s32 g_478368;
extern s32 g_47836c;
extern s32 g_Option_page_request_g_498500;
extern s32 g_48ab28;
extern s32 g_player_count_495180;
extern s32 g_Game_display_width_a_4951c8;
extern s32 g_Game_display_height_49512c;
extern PTR32(void) g_4985bc;
extern s32 g_495098;
extern s32 g_48a99c;
extern s32 g_478350;
extern s32 g_478354;
extern s32 g_478358;
extern s32 g_478360;
extern s32 g_47835c;
extern u32 g_Game_flags_494774;
extern s32 g_multiplayer_494760;
extern POLY_42F g_495210[2];
extern s32 g_flag_4950a4;
extern u32 g_part_list_count_494764;
extern PTR32(MODEL_430) g_4950b8;
extern s32 g_49830c;
extern s32 g_4951cc;
extern RECT_4308 g_view_4951a0;
extern u8 g_48cdf0[0x100];
extern u32 g_47d070;
extern s32 g_Frog_input_ports_46f198;
/* Text table: 0x172 entries per language. */
extern PTR32(void) g_484780[];
extern u8 g_495200;
extern PTR32(void) g_498510[9];
extern s32 g_4985e0;
extern s32 g_4786f0;
extern u8 g_497d1c;
extern s32 g_497ce0[15];
extern s32 g_475944;
extern PTR32(void) g_478340;
extern PTR32(void) g_478344;
extern PTR32(void) g_478348;
extern PTR32(void) g_47834c;
extern u8 g_4853dc;
extern PTR32(void) g_478338;
extern PTR32(u8) g_Option_viewport_ptr_b_4984e0;
extern s32 g_MRFrame_index_49aaa0;
extern u8 g_4951d0[][0xc];
extern PTR32(void) g_47833c;
extern s32 g_478370;
extern u8 g_48cdf0[];
extern PTR32(s32) g_478530;
extern PTR32(s32) g_478534;
extern PTR32(s32) g_478538;
extern PTR32(s32) g_47853c;
extern s32 g_478378[];
extern s32 g_4783c8[];
extern s32 g_478430[];
extern s32 g_4784b8[];
extern s32 g_47593c;
extern s16 g_497d50[][0x15];
extern ENTRY_471CB8 g_Sel_arcade_levels_471cb8[];
extern s32 g_478690;

s32 MRSNDPlaySound_44c290(s32 id, s16 *pos, s32 a, s32 b);
void MRKill2DSprite_454080(void *p);
void *Func_40e410(s16 x, s16 y, void *c, void *d, s32 e);
void InitialiseHiddenMenu_42f940(void);
void InitialiseHiddenQuitMenu_42fa20(void);
void DeInitialiseHiddenMenu_42fb00(void);
void GameCheatModeCheck_42fda0(void);
void Func_430110(void);
void Func_430140(void);
void MRSNDKillAllSounds_44c720(void);
s32 MNHost_41b300(void);
void MRUpdateViewportRenderMatrices_44e9c0(void);

#ifndef FROGGER_PORT   /* declared by the system headers */
void *memset(void *d, int c, unsigned int n);
#endif

void SendGenericMessage_438a50(u32 a);
void MRChangeViewport_44d710(void *a, RECT_4308 *r);

#ifndef FROGGER_PORT   /* declared by the system headers */
void *memset(void *dst, int value, unsigned int size);
#endif

void GamePause_42f200(void);
void OptionClearSpcores_40d3d0(void);
void OptionUpdateSpcores_40d400(void);
void Func_40e490(void);
void __fastcall LiveEntityChangeVolume_42bd60(u8 a, s32 b);
void Func_434dc0(s32 a, s32 b, s16 c, s16 d);
void Func_44ce30(void *list, void *poly);
void SetupABRChangeFT3_403250(void *item, u32 value);
void GameCheatModeToggleInfiniteLives_42fea0(void);
void GameCheatModeUnlockAllZones_42ff00(void);
void GameCheatModeUnlockAllLevels_42ffe0(void);
void Func_430040(void);
void DisplayHUDHelp_4144e0(s32 player, s32 slot, s32 force, s32 value);
void SelectSetLevelFlags_40eaa0(s32 id, s32 flags);
void GameCheatModeUnlockLevelZone_430080(s32 id);
u32 SelectGetLevelFlags_40eb10(s32 id);

/* FUNCTION 0x0042F060 */
void GameSelectReset_42f060(void)
{
    PLAYER_42F *p = g_players_498650;
    s32 n = g_player_count_495180;
    unsigned __int64 f;

    switch (g_478364) {
    case 0:
        while (n--) {
            if (g_slots_499fc0[p->field_10].held & 0x2000) {
                g_478364 = 1;
                g_478368 = p->field_10;
                g_47836c = 0x3c;
            }
            p++;
        }
        return;
    case 1:
        if (g_slots_499fc0[g_478368].now & 0x2000) {
            if (g_slots_499fc0[g_478368].held & 0x1000) {
                g_478364 = 2;
                MRSNDPlaySound_44c290(6, 0, 0, 0);
            }
        } else {
            g_478364 = 0;
        }
        return;
    case 2:
        f = g_slots_499fc0[g_478368].now;
        if ((f & 0x1000) && (f & 0x2000)) {
            if (g_47836c-- == 0) {
                g_Option_page_request_g_498500 = 0x12;
                g_48ab28 = 2;
            }
        } else {
            g_478364 = 0;
        }
        return;
    }
}

/* FUNCTION 0x0042F200 */
void GamePause_42f200(void)
{
    PLAYER_42F *p;
    u32 n;
    POLY_42F *q;
    s32 k;
    void *t;

    switch (g_478354) {
    case 0:
        if (g_flag_4950a4 == 0 && !(g_Game_flags_494774 & 0x8000)) {
            p = g_players_498650;
            n = g_player_count_495180;
            while (n--) {
                if ((p->flags & 1)
                    && ((g_48cdf0[0x01] & 2) || (g_47d070 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198].held & 0x1000)))) {
                    if (g_multiplayer_494760 == 0)
                        g_Game_flags_494774 |= 0x100;
                    else
                        g_Game_flags_494774 |= 0x10000;
                    g_478354 = 1;
                    g_478350 = p->field_10;
                    MRSNDKillAllSounds_44c720();
                    MRSNDPlaySound_44c290(6, 0, 0, 0);
                }
                p++;
            }
        }
        break;
    case 1:
        t = (g_484780 + 5)[g_495098 * 0x172 + g_48a99c];
        g_47833c = Func_40e410(g_Game_display_width_a_4951c8 >> 1, g_Game_display_height_49512c >> 1, g_4985bc, t, 0);
        g_4951cc = 0;
        g_478354 = 2;
        g_495200 = g_4853dc;
        OptionClearSpcores_40d3d0();
        g_498510[0] = g_47833c;
        g_498510[1] = 0;
        g_4985e0 = g_4951cc;
        Func_430110();
        Func_434dc0(0, 0, (s16)g_Game_display_width_a_4951c8, (s16)g_Game_display_height_49512c);
        g_4786f0 = 1;
        break;
    case 2:
        q = g_495210;
        k = 2;
        do {
            q->field_08 += 0x10;
            q->field_09 += 0x10;
            q->field_0a += 0x10;
            q++;
        } while (--k);
        if (g_495200 < 1)
            g_495200 = 0;
        else
            g_495200--;
        LiveEntityChangeVolume_42bd60(g_495200, 0);
        if (g_495210[0].field_08 == 0x80)
            g_478354 = 3;
        break;
    case 3:
        if (g_part_list_count_494764 == 1) {
            Func_40e490();
            MRUpdateViewportRenderMatrices_44e9c0();
            MRChangeViewport_44d710(g_4950b8, &g_view_4951a0);
        }
        if ((g_48cdf0[0x01] & 2) || (g_47d070 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198].held & 0x1000))) {
            g_4951cc = 0;
            g_478354 = 4;
            MRSNDPlaySound_44c290(6, 0, 0, 0);
            OptionUpdateSpcores_40d400();
            break;
        }
        if (g_49830c == 0)
            GameCheatModeCheck_42fda0();
        switch (g_478358) {
        case 0:
            InitialiseHiddenMenu_42f940();
            MRSNDPlaySound_44c290(3, 0, 0, 0);
            OptionUpdateSpcores_40d400();
            break;
        case 1:
            if (((g_48cdf0[0xd0] & 2) || (g_47d070 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198].held & 8))) && g_47835c < 1) {
                g_47835c++;
                MRSNDPlaySound_44c290(6, 0, 0, 0);
            }
            if (((g_48cdf0[0xc8] & 2) || (g_47d070 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198].held & 4))) && g_47835c > 0) {
                g_47835c--;
                MRSNDPlaySound_44c290(6, 0, 0, 0);
            }
            if ((g_48cdf0[0x1c] & 2) || (g_47d070 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198].held & 0x10))) {
                switch (g_47835c) {
                case 0:
                    g_4951cc = 0;
                    g_478354 = 4;
                    MRSNDPlaySound_44c290(3, 0, 0, 0);
                    break;
                case 1:
                    g_478358 = 2;
                    InitialiseHiddenQuitMenu_42fa20();
                    MRSNDPlaySound_44c290(3, 0, 0, 0);
                    break;
                }
            }
            g_4985e0 = g_47835c + 1;
            OptionUpdateSpcores_40d400();
            break;
        case 2:
            if (((g_48cdf0[0xcb] & 2) || (g_47d070 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198].held & 1))) && g_478360 < 1) {
                g_478360++;
                MRSNDPlaySound_44c290(6, 0, 0, 0);
            }
            if (((g_48cdf0[0xcd] & 2) || (g_47d070 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198].held & 2))) && g_478360 > 0) {
                g_478360--;
                MRSNDPlaySound_44c290(6, 0, 0, 0);
            }
            if ((g_48cdf0[0x1c] & 2) || (g_47d070 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198].held & 0x10))) {
                switch (g_478360) {
                case 0:
                    g_497d1c = 0;
                    g_4951cc = 1;
                    g_48ab28 = 2;
                    memset(g_497ce0, 0, sizeof(g_497ce0));
                    MRSNDPlaySound_44c290(3, 0, 0, 0);
                    MRKill2DSprite_454080(g_47833c);
                    g_47833c = 0;
                    Func_430140();
                    OptionClearSpcores_40d3d0();
                    DeInitialiseHiddenMenu_42fb00();
                    g_478354 = 6;
                    g_4786f0 = 0;
                    break;
                case 1:
                    g_4951cc = 0;
                    g_478354 = 4;
                    MRSNDPlaySound_44c290(3, 0, 0, 0);
                    break;
                }
            }
            g_4985e0 = g_478360 + 3;
            OptionUpdateSpcores_40d400();
            break;
        default:
            OptionUpdateSpcores_40d400();
            break;
        }
        break;
    case 4:
        MRKill2DSprite_454080(g_47833c);
        g_47833c = 0;
        DeInitialiseHiddenMenu_42fb00();
        g_478354 = 5;
        OptionClearSpcores_40d3d0();
        Func_430140();
        g_4786f0 = 0;
        break;
    case 5:
        q = g_495210;
        k = 2;
        do {
            q->field_08 -= 0x10;
            q->field_09 -= 0x10;
            q->field_0a -= 0x10;
            q++;
        } while (--k);
        if (g_4853dc <= g_495200)
            g_495200 = g_4853dc;
        else
            g_495200++;
        LiveEntityChangeVolume_42bd60(g_495200, 1);
        if (g_495210[0].field_08 == 0)
            g_478354 = 6;
        break;
    case 6:
        if (g_4951cc == 1) {
            g_Option_page_request_g_498500 = 0x12;
            g_4951cc = 0xff;
            p = g_players_498650;
            n = g_player_count_495180;
            while (n--) {
                p->flags &= ~0x800;
                p++;
            }
            if (g_multiplayer_494760 != 0 && MNHost_41b300() == 0)
                SendGenericMessage_438a50(0x4a2);
        } else {
            g_4951cc = 0;
        }
        g_478354 = 0;
        g_478350 = -1;
        g_Game_flags_494774 &= ~0x100;
        g_Game_flags_494774 &= ~0x10000;
        break;
    }
}

/* FUNCTION 0x0042F940 */
void InitialiseHiddenMenu_42f940(void)
{
    void *t;

    t = (g_484780 + 40)[g_495098 * 0x172 + g_48a99c + 255];
    g_478340 = Func_40e410(g_Game_display_width_a_4951c8 >> 1, (g_Game_display_height_49512c >> 1) + g_475944 * 0x20, g_4985bc, t, 0);
    t = (g_484780 + 40)[g_495098 * 0x172 + g_48a99c - 20];
    g_478344 = Func_40e410(g_Game_display_width_a_4951c8 >> 1, (g_Game_display_height_49512c >> 1) + g_475944 * 0x30, g_4985bc, t, 0);
    g_478358 = 1;
    g_498510[1] = g_478340;
    g_47835c = 0;
    g_498510[2] = g_478344;
    g_498510[3] = 0;
}

/* FUNCTION 0x0042FA20 */
void InitialiseHiddenQuitMenu_42fa20(void)
{
    void *t;

    t = (g_484780 + 40)[g_495098 * 0x172 + g_48a99c + 75];
    g_478348 = Func_40e410((g_Game_display_width_a_4951c8 >> 1) + 0x30, (g_Game_display_height_49512c >> 1) + g_475944 * 0x40, g_4985bc, t, 0);
    t = (g_484780 + 40)[g_495098 * 0x172 + g_48a99c + 80];
    g_47834c = Func_40e410((g_Game_display_width_a_4951c8 >> 1) - 0x30, (g_Game_display_height_49512c >> 1) + g_475944 * 0x40, g_4985bc, t, 0);
    g_478360 = 1;
    g_498510[3] = g_478348;
    g_498510[4] = g_47834c;
    g_498510[5] = 0;
}

/* FUNCTION 0x0042FB00 */
void DeInitialiseHiddenMenu_42fb00(void)
{
    if (g_478340 != 0) {
        MRKill2DSprite_454080(g_478340);
        g_478340 = 0;
    }
    if (g_478344 != 0) {
        MRKill2DSprite_454080(g_478344);
        g_478344 = 0;
    }
    if (g_478348 != 0) {
        MRKill2DSprite_454080(g_478348);
        g_478348 = 0;
    }
    if (g_47834c != 0) {
        MRKill2DSprite_454080(g_47834c);
        g_47834c = 0;
    }
    g_478358 = 0;
}

/* FUNCTION 0x0042FB80 */
void UpdateControllerInputFlags_42fb80(void)
{
    s32 i;

    for (i = 0; i < 8; i++)
        g_4951f0[i] = g_slots_499fc0[i].flags;
}

/* FUNCTION 0x0042FBB0 */
void CheckJoyPadStillPresent_42fbb0(void)
{
    PLAYER_42F *p = g_players_498650;
    u32 n = g_player_count_495180;
    s32 changed = 0;
    void *t;

    while (n--) {
        if (g_slots_499fc0[p->field_10].flags != g_4951f0[p->field_10]) {
            changed = 1;
            if (!(g_Game_flags_494774 & 0x100)) {
                if (g_multiplayer_494760 == 0)
                    g_Game_flags_494774 |= 0x100;
                else
                    g_Game_flags_494774 |= 0x10000;
                g_478354 = 1;
                g_478350 = p->field_10;
            }
        }
        p++;
    }
    if (changed == 1) {
        if (g_478338 == 0) {
            t = (g_484780 + 40)[g_495098 * 0x172 + g_48a99c + 55];
            g_478338 = Func_40e410(g_Game_display_width_a_4951c8 >> 1, (g_Game_display_height_49512c >> 1) - 0x30, g_4985bc, t, 0);
        }
    } else if (g_478338 != 0) {
        MRKill2DSprite_454080(g_478338);
        g_478338 = 0;
    }
}

/* FUNCTION 0x0042FCB0 */
void GamePauseAddPrim_42fcb0(void)
{
    Func_44ce30(*(PTR32(u8) *)(g_Option_viewport_ptr_b_4984e0 + 100) + 8, g_4951d0[g_MRFrame_index_49aaa0]);
    Func_44ce30(*(PTR32(u8) *)(g_Option_viewport_ptr_b_4984e0 + 100) + 8, &g_495210[g_MRFrame_index_49aaa0]);
}

/* FUNCTION 0x0042FD00 */
void GamePauseCreateFadePoly_42fd00(void)
{
    s32 n = 2;
    POLY_42F *p = g_495210;

    do {
        p->flags = 1;
        p->field_1c = 1;
        p->field_1e = 1;
        p->field_20 = 1;
        p->field_22 = 1;
        p->flags |= 0x40000;
        p->field_0c = 0;
        p->field_0e = 0;
        p->field_10 = (s16)g_Game_display_width_a_4951c8;
        p->field_12 = 0;
        p->field_14 = 0;
        p->field_16 = (s16)g_Game_display_height_49512c;
        p->field_18 = (s16)g_Game_display_width_a_4951c8;
        p->field_1a = (s16)g_Game_display_height_49512c;
        p->field_08 = 0;
        p->field_09 = 0;
        p->field_0a = 0;
        p++;
    } while (--n);
    SetupABRChangeFT3_403250(g_4951d0[0], 1);
    SetupABRChangeFT3_403250(g_4951d0[1], 1);
}

/* FUNCTION 0x0042FDA0 */
void GameCheatModeCheck_42fda0(void)
{
    if (g_478370 == 0)
        return;
    if (!(g_48cdf0[*g_478530] & 1) && !(g_48cdf0[*g_478530] & 2)) {
        g_478530 = g_478378;
    } else if (*++g_478530 == -1) {
        GameCheatModeToggleInfiniteLives_42fea0();
        g_478530 = g_478378;
    }
    if (!(g_48cdf0[*g_478534] & 1) && !(g_48cdf0[*g_478534] & 2)) {
        g_478534 = g_4783c8;
    } else if (*++g_478534 == -1) {
        GameCheatModeUnlockAllZones_42ff00();
        g_478534 = g_4783c8;
    }
    if (!(g_48cdf0[*g_478538] & 1) && !(g_48cdf0[*g_478538] & 2)) {
        g_478538 = g_478430;
    } else if (*++g_478538 == -1) {
        GameCheatModeUnlockAllLevels_42ffe0();
        g_478538 = g_478430;
    }
    if (!(g_48cdf0[*g_47853c] & 1) && !(g_48cdf0[*g_47853c] & 2)) {
        g_47853c = g_4784b8;
    } else if (*++g_47853c == -1) {
        Func_430040();
        g_47853c = g_4784b8;
    }
    g_478370 = 0;
}

/* FUNCTION 0x0042FEA0 */
void GameCheatModeToggleInfiniteLives_42fea0(void)
{
    MRSNDPlaySound_44c290(3, 0, 0, 0);
    if (g_47593c == 1) {
        DisplayHUDHelp_4144e0(0, 8, 0, 1);
        g_47593c = 0;
        g_497d50[0][8] = 0;
    } else {
        DisplayHUDHelp_4144e0(0, 7, 0, 1);
        g_47593c = 1;
        g_497d50[0][7] = 0;
    }
}

/* FUNCTION 0x0042FF00 */
void GameCheatModeUnlockAllZones_42ff00(void)
{
    MRSNDPlaySound_44c290(3, 0, 0, 0);
    DisplayHUDHelp_4144e0(0, 0xb, 0, 1);
    SelectSetLevelFlags_40eaa0(0, 6);
    GameCheatModeUnlockLevelZone_430080(2);
    GameCheatModeUnlockLevelZone_430080(3);
    SelectSetLevelFlags_40eaa0(0x2a, 6);
    GameCheatModeUnlockLevelZone_430080(0x2b);
    GameCheatModeUnlockLevelZone_430080(0x2c);
    GameCheatModeUnlockLevelZone_430080(0x2d);
    SelectSetLevelFlags_40eaa0(0x24, 6);
    GameCheatModeUnlockLevelZone_430080(0x25);
    GameCheatModeUnlockLevelZone_430080(0x26);
    GameCheatModeUnlockLevelZone_430080(0x27);
    GameCheatModeUnlockLevelZone_430080(0x28);
    SelectSetLevelFlags_40eaa0(6, 6);
    GameCheatModeUnlockLevelZone_430080(7);
    GameCheatModeUnlockLevelZone_430080(8);
    GameCheatModeUnlockLevelZone_430080(9);
    GameCheatModeUnlockLevelZone_430080(10);
    SelectSetLevelFlags_40eaa0(0x12, 6);
}

/* FUNCTION 0x0042FFE0 */
void GameCheatModeUnlockAllLevels_42ffe0(void)
{
    ENTRY_471CB8 *p;
    u32 f;

    MRSNDPlaySound_44c290(3, 0, 0, 0);
    DisplayHUDHelp_4144e0(0, 10, 0, 1);
    p = g_Sel_arcade_levels_471cb8;
    while (p->id != -1) {
        f = SelectGetLevelFlags_40eb10(p->id);
        SelectSetLevelFlags_40eaa0(p->id, f | 6);
        p++;
    }
}

/* FUNCTION 0x00430040 */
void Func_430040(void)
{
    if (g_478690 == 1) {
        g_478690 = 0;
        DisplayHUDHelp_4144e0(0, 0x14, 0, 1);
    } else {
        g_478690 = 1;
        DisplayHUDHelp_4144e0(0, 0x13, 0, 1);
    }
}

/* FUNCTION 0x00430080 */
void GameCheatModeUnlockLevelZone_430080(s32 id)
{
    if (!(SelectGetLevelFlags_40eb10(id) & 2))
        SelectSetLevelFlags_40eaa0(id, 4);
}

/* ---- Variables ---- */
#ifndef FROGGER_PORT
s32 g_Game_display_width_a_4951c8;
s32 g_4951cc;
u8 g_4951d0[2][0xc];
s16 g_4951f0[8];
u8 g_495200;
POLY_42F g_495210[2];
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u42f060.h"
PTR32(void) g_478338 = {
#include "478338.h"
};
PTR32(void) g_47833c = {
#include "47833c.h"
};
PTR32(void) g_478340 = {
#include "478340.h"
};
PTR32(void) g_478344 = {
#include "478344.h"
};
PTR32(void) g_478348 = {
#include "478348.h"
};
PTR32(void) g_47834c = {
#include "47834c.h"
};
s32 g_478350 = {
#include "478350.h"
};
s32 g_478354 = {
#include "478354.h"
};
s32 g_478358 = {
#include "478358.h"
};
s32 g_47835c = {
#include "47835c.h"
};
s32 g_478360 = {
#include "478360.h"
};
s32 g_478364 = {
#include "478364.h"
};
s32 g_478368 = {
#include "478368.h"
};
s32 g_47836c = {
#include "47836c.h"
};
s32 g_478370 = {
#include "478370.h"
};
s32 g_478378[20] = {
#include "478378.h"
};
s32 g_4783c8[26] = {
#include "4783c8.h"
};
s32 g_478430[34] = {
#include "478430.h"
};
s32 g_4784b8[30] = {
#include "4784b8.h"
};
PTR32(s32) g_478530 = {
#include "478530.h"
};
PTR32(s32) g_478534 = {
#include "478534.h"
};
PTR32(s32) g_478538 = {
#include "478538.h"
};
PTR32(s32) g_47853c = {
#include "47853c.h"
};
#endif
