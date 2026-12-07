/* FROGGER.EXE, functions 0x42c050 to 0x42ee70. */
#include <stddef.h>
#include "frogger.h"

/* Displayed object (mesh or sprite instance). */
typedef struct OBJECT {
    u32 field_00[2];
    u16 field_08;
    u16 flags;
    u16 field_0c;
    s16 field_0e;
    u32 field_10[4];
    PTR32(s16) field_20;
} OBJECT;

extern s32 g_48abe0;
extern PTR32(void) g_495490;
extern PTR32(void) g_495494;
extern s32 g_4773e4;
extern PTR32(void) g_4782d8;
void MRSetDisplayClearColour_44d4f0(s32 a, s32 b, s32 c);
extern PTR32(u8) g_484780[];
extern s32 g_495098;
extern s32 g_48a99c;
extern s32 g_4983d0;
extern s32 g_475944;
extern s32 g_498498;
extern s32 g_4968dc;
void Func_40e3f0(void *o);
extern s32 g_4773e8;
/* One of the 0x128-byte camera records at 0x497120 (one for each player). */
typedef struct CAMERA {
    u32 field_00[2];
    s32 mode;               /* +0x08 */
    u32 field_0c[3];
    s32 count;              /* +0x18 */
    s16 off[4];             /* +0x1c */
    s16 look[4];            /* +0x24 */
    u8 field_2c[0xfc];
} CAMERA;
extern CAMERA g_Cameras_497120[];

extern s32 g_497ecc;
extern s32 g_4985bc;
extern s32 g_49549c;
extern s32 g_495588;
extern s32 g_498494;
extern s32 g_497f10;
extern s32 g_Game_display_height_49512c;
extern s32 g_Game_display_width_a_4951c8;
extern u8 g_491290[];
void LoadOptionsResources_445a70(void);
void Func_43ecd0(s32 a);
void PlayOptionsMusic_446450(void);
void HSInitialiseScrollyHighScore_42dd20(void);
void *Func_40e410(s16 x, s32 a, void *b, u8 *rec, s32 c);
void *SelectGetLevelPointer_40ebb0(s32 id);
void SelectLevelStartup_40ec10(void);
void *MRCreate2DSprite_453f50(s16 x, s16 y, void *a, void *b, s32 c);
void Func_40d320(void);

void HSUpdateWater_42d8c0(void);
void HSDeinitialiseWater_42dce0(void);

void HSInitialiseWater_42d5a0(u8 *tex, u8 *bed);

/* Unused names: they keep the next functions identical. */
typedef char pad_42c050_0[1], pad_42c050_1[1], pad_42c050_2[1];

/* FUNCTION 0x0042c050 */
void HSViewStartup_42c050(void)
{
    u8 *rec;
    LoadOptionsResources_445a70();
    Func_43ecd0(0);
    PlayOptionsMusic_446450();
    switch (g_4773e4) {
    case 0:
        HSInitialiseScrollyHighScore_42dd20();
        if (g_4773e8 == 0) {
            g_Cameras_497120[0].off[1] = -0xc80;
            g_Cameras_497120[0].off[2] = -200;
            g_Cameras_497120[0].look[1] = 0x400;
            g_Cameras_497120[0].look[2] = 0x32;
            g_Cameras_497120[0].off[0] = 0;
            g_Cameras_497120[0].look[0] = 0;
        }
        if (g_48abe0 == 1) {
            rec = (g_484780 + 65)[g_495098 * 0x172 + g_48a99c];
            g_4782d8 = Func_40e410((s16)g_498498 - (s16)g_475944 * 16 + (s16)g_4983d0, g_497ecc, PTR_OF(void *, g_4985bc), rec, 0);
        } else {
            rec = (g_484780 + 300)[g_495098 * 0x172 + g_48a99c];
            g_4782d8 = Func_40e410((s16)g_498498 - (s16)g_475944 * 0x30 + (s16)g_4983d0, g_497ecc, PTR_OF(void *, g_4985bc), rec, 0);
        }
        MRSetDisplayClearColour_44d4f0(0, 0, 0);
        g_49549c = 0;
        break;
    case 1:
        g_498494 = (s32)ADDR32(SelectGetLevelPointer_40ebb0(0x18));
        g_497f10 = (s32)ADDR32(SelectGetLevelPointer_40ebb0(0x1d));
        g_495588 = 0;
        SelectLevelStartup_40ec10();
        break;
    }
    if (g_48abe0 == 1) {
        g_495490 = MRCreate2DSprite_453f50(0x20, (g_Game_display_height_49512c >> 1) - 0x10, PTR_OF(void *, g_4985bc), g_491290, 0);
        Func_40e3f0(g_495490);
        ((OBJECT *)g_495490)->field_0c |= 0x4000;
        g_495494 = MRCreate2DSprite_453f50(g_Game_display_width_a_4951c8 - 0x40, (g_Game_display_height_49512c >> 1) - 0x10, PTR_OF(void *, g_4985bc), g_491290, 0);
        Func_40e3f0(g_495494);
        if (g_4773e4 == 0)
            ((OBJECT *)g_495490)->field_0c |= 1;
        else
            ((OBJECT *)g_495494)->field_0c |= 1;
    }
    g_4968dc = 0x78;
    Func_40d320();
}
extern s32 g_4773e0;
extern s32 g_4773f8;
extern s32 g_485460;
extern s32 g_Option_page_request_g_498500;
void Func_40d2f0(void);
void OptionKill3DSprites_40d6a0(void);
void SelectLevelShutdown_40f260(void);
void MRKill2DSprite_454080(void *p);
void HSDeinitialiseScrollyHighScore_42e500(void);

/* FUNCTION 0x0042c260 */
void HSViewShutdown_42c260(void)
{
    Func_40d2f0();
    if (g_48abe0 == 1) {
        MRKill2DSprite_454080(g_495490);
        MRKill2DSprite_454080(g_495494);
    }
    switch (g_4773e4) {
    case 0:
        MRSetDisplayClearColour_44d4f0(0, 0, 0);
        if (g_4782d8 != 0) {
            MRKill2DSprite_454080(g_4782d8);
            g_4782d8 = 0;
        }
        HSDeinitialiseScrollyHighScore_42e500();
        break;
    case 1:
        SelectLevelShutdown_40f260();
        break;
    }
    OptionKill3DSprites_40d6a0();
    if (g_Option_page_request_g_498500 == 9)
        g_485460 = 0;
    g_4773e4 = g_4773e0;
    g_4773f8 = 0;
}
extern s32 g_497e98;
extern PTR32(OBJECT) g_4983d4;
extern s32 g_49830c;
s32 MRSNDPlaySound_44c290(s32 id, s16 *pos, s32 a, s32 b);
void Func_42e740(void);

extern s32 g_496858;
extern s32 g_Option_page_request_g_498500;
void HSUpdateScrollyHighScores_42e5a0(void);
void HSViewUpdate_MODE_SHOW_LEVEL_INFO_automatic_42c860(void);

/* Input slot (0x190 bytes; SLOT_499FC0 in u44fd00.c) with 64-bit button flags at +0x40. */
typedef struct PAD {
    u8 field_00[0x40];
    __int64 flags;
    u8 field_48[0x148];
} PAD;
typedef char check_pad_size[sizeof(PAD) == 0x190 ? 1 : -1];
extern PAD g_slots_499fc0[4];
extern u32 g_47d070;
extern s32 g_Frog_input_ports_46f198;
extern u8 g_48cdf0[0x100];
extern s32 g_4983e4;
extern s32 g_496858;
void Func_43ab80(void);
void OptionsCameraSnapToMain_445d00(void);
void OptionsCameraSnapToOptions_445da0(void);
void SelectUpdateLevelSlide_410850(void);
void SelectLevelUpdateBG_411670(void);
void HSViewUpdate_MODE_SELECTING_manual_42cb00(void);
void HSViewUpdate_MODE_SHOW_LEVEL_INFO_manual_42d050(void);
void HSViewUpdate_MODE_SELECTING_automatic_42c5b0(void);

/* FUNCTION 0x0042c300 */
void HSViewUpdate_42c300(void)
{
    Func_43ab80();
    if (g_48abe0 == 0) {
        if ((g_47d070 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198].flags & 0x1010)) || (g_48cdf0[0x1c] & 2)) {
            g_Option_page_request_g_498500 = 8;
            OptionsCameraSnapToMain_445d00();
            g_4983d4->field_0c |= 1;
        }
    }
    switch (g_4773e4) {
    case 0:
        HSUpdateScrollyHighScores_42e5a0();
        Func_42e740();
        if (g_48abe0 == 1) {
            if ((g_48cdf0[0xcd] & 2) || (g_47d070 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198].flags & 2))) {
                MRSNDPlaySound_44c290(6, 0, 0, 0);
                g_49830c = 0;
                g_Option_page_request_g_498500 = 0x16;
                g_4773e0 = 1;
                ((OBJECT *)g_495490)->field_0c |= 1;
                ((OBJECT *)g_495494)->field_0c |= 1;
            } else if ((g_48cdf0[0x01] & 2) || (g_47d070 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198].flags & 0x80))) {
                MRSNDPlaySound_44c290(3, 0, 0, 0);
                g_4983e4 = 0;
                g_Option_page_request_g_498500 = 9;
                OptionsCameraSnapToOptions_445da0();
                ((OBJECT *)g_495490)->field_0c |= 1;
                ((OBJECT *)g_495494)->field_0c |= 1;
            }
        } else if (g_4968dc-- == 0) {
            g_4983e4 = 0;
            g_496858 = 0;
            g_Option_page_request_g_498500 = 8;
            OptionsCameraSnapToMain_445d00();
        }
        break;
    case 1:
        if (g_4773f8 == 0) {
            SelectUpdateLevelSlide_410850();
            SelectLevelUpdateBG_411670();
            switch (g_497e98) {
            case 0:
                HSViewUpdate_MODE_SELECTING_manual_42cb00();
                break;
            case 1:
                HSViewUpdate_MODE_SHOW_LEVEL_INFO_manual_42d050();
                break;
            }
        } else {
            SelectUpdateLevelSlide_410850();
            SelectLevelUpdateBG_411670();
            switch (g_497e98) {
            case 0:
                HSViewUpdate_MODE_SELECTING_automatic_42c5b0();
                break;
            case 1:
                HSViewUpdate_MODE_SHOW_LEVEL_INFO_automatic_42c860();
                break;
            }
        }
        break;
    }
    if (g_48abe0 == 1) {
        ((u8 *)g_495490)[0x10] = *(u16 *)(PTR_OF(u8 *, g_4985bc) + 0xa) << 4;
        ((u8 *)g_495490)[0x11] = *(u16 *)(PTR_OF(u8 *, g_4985bc) + 0xa) << 4;
        ((u8 *)g_495490)[0x12] = *(u16 *)(PTR_OF(u8 *, g_4985bc) + 0xa) << 4;
        ((u8 *)g_495494)[0x10] = *(u16 *)(PTR_OF(u8 *, g_4985bc) + 0xa) << 4;
        ((u8 *)g_495494)[0x11] = *(u16 *)(PTR_OF(u8 *, g_4985bc) + 0xa) << 4;
        ((u8 *)g_495494)[0x12] = *(u16 *)(PTR_OF(u8 *, g_4985bc) + 0xa) << 4;
    }
}

/* Sprite with a screen position word at 0x94. */
typedef struct PANEL {
    u8 field_00[0x94];
    s16 field_94;
} PANEL;
extern PTR32(s32) g_497ec0;
extern PTR32(PANEL) g_497e9c;
void MRChangeSprite_454160(void *o, void *data);
void HSViewUpdate_MODE_SELECTING_automatic_reached_level_42c730(void);

extern u8 g_497ce0[];
extern u8 g_497d1c;
extern s32 g_495588;
extern s32 g_4773e8;
extern s32 g_4983e4;
extern s32 g_497ec8;
extern s32 g_498304;
extern s32 g_4782dc;
extern PTR32(u8) g_497f24;
s32 SelectFindTarget_4108f0(s32 forward);
void HSViewUpdate_MODE_SELECTING_automatic_reached_level_42c730(void);

/* FUNCTION 0x0042c5b0 */
void HSViewUpdate_MODE_SELECTING_automatic_42c5b0(void)
{
    u8 *rec = (g_484780 + 300)[g_495098 * 0x172 + g_48a99c];
    u32 next;
    s32 ok;
    MRChangeSprite_454160(g_497e9c, rec);
    Func_40e3f0(g_497e9c);
    g_497e9c->field_94 = (s16)g_498498 - (u16)rec[2] * (s16)g_475944 + (s16)g_4983d0;
    if (g_497ce0[0x18] == 1 || g_497ce0[0x1d] == 1) {
        g_497ce0[0x18] = 0;
        g_497ce0[0x1d] = 0;
        HSViewUpdate_MODE_SELECTING_automatic_reached_level_42c730();
    } else if (g_495588 == 0) {
        next = 8;
        do {
            if (!SelectFindTarget_4108f0(1)) {
                g_4983d4->field_0c |= 1;
                if (g_497d1c == 1) {
                    g_4773e0 = 0;
                    g_Option_page_request_g_498500 = 0x16;
                    g_4773e8 = 0;
                    return;
                }
                g_4983e4 = 0;
                g_Option_page_request_g_498500 = next;
                return;
            }
            ok = 0;
            if (*g_497ec0 == 0x13) {
                if (g_497ce0[0x12] == 1)
                    ok = 1;
            } else if (g_497ce0[*g_497ec0] == 1)
                ok = 1;
        } while (!ok);
        g_495588 = 1;
    } else if (g_498304 < g_497ec8) {
        g_498304 += 0x14;
        *(s32 *)(g_497f24 + 0x24) = g_498304;
    } else if (++g_4782dc == 10) {
        HSViewUpdate_MODE_SELECTING_automatic_reached_level_42c730();
        g_495588 = 0;
        g_4782dc = 0;
    }
}
/* Text line slots: string pointer plus layout words. */
typedef struct TEXT_LINE {
    PTR32(char) text;
    u32 field_04[24];
} TEXT_LINE;
extern TEXT_LINE g_471b88[];
extern PTR32(void) g_4984c0;
extern PTR32(void) g_4984c4;
extern PTR32(void) g_4984c8;
void SelectEnableSpinMOF_410d90(s32 *p);
void HighScoreBuildArcadeTimeTable_42d3d0(s32 id, s32 a);
void HighScoreBuildRaceScoreTable_42d560(s32 id, s32 a);
void MRBuildText_4599e0(void *o, TEXT_LINE *l, s32 a);

/* FUNCTION 0x0042c730 */
void HSViewUpdate_MODE_SELECTING_automatic_reached_level_42c730(void)
{
    s32 *p;
    u8 *rec;
    MRSNDPlaySound_44c290(3, 0, 0, 0);
    p = g_497ec0;
    p[0x14] = -0x1e0;
    g_497e98 = 1;
    SelectEnableSpinMOF_410d90(p);
    MRChangeSprite_454160(g_4983d4, PTR_OF(void *, p[10]));
    g_4983d4->field_0c &= ~1;
    rec = (g_484780 + 300)[g_495098 * 0x172 + g_48a99c];
    MRChangeSprite_454160(g_497e9c, rec);
    Func_40e3f0(g_497e9c);
    g_497e9c->field_94 = (s16)g_498498 - (u16)rec[2] * (s16)g_475944 + (s16)g_4983d0;
    if (g_49830c == 0)
        HighScoreBuildArcadeTimeTable_42d3d0(*p, 3);
    else
        HighScoreBuildRaceScoreTable_42d560(*p, 3);
    MRBuildText_4599e0(g_4984c0, &g_471b88[0], 0);
    MRBuildText_4599e0(g_4984c4, &g_471b88[1], 0);
    MRBuildText_4599e0(g_4984c8, &g_471b88[2], 0);
    g_4968dc = 0x5a;
}

/* Translation part of a matrix block (rotation first). */
typedef struct MATRIX {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
void Func_4472c0(s32 *a, s32 *b, s32 *out);
void Func_447000(s32 *in, s32 *out);
void Func_4472c0(s32 *a, s32 *b, s32 *out);
void Func_447000(s32 *in, s32 *out);

extern s32 g_49509c;

/* Object holding a matrix at 0xc. */
typedef struct MAT_HOLDER {
    u32 field_00[3];
    MATRIX mat;
} MAT_HOLDER;
extern s32 g_498490;
extern s32 g_497ea8;
extern s32 g_498470;
extern PTR32(MAT_HOLDER) g_4983f4;
extern s32 g_497eb0[4];
extern s32 g_4984b0[4];
extern s32 g_497f00[4];
extern s32 g_497f30;
void SelectUpdateInterpolation_4111e0(void);
void SelectDisableSpinMOF_4111c0(void);

/* FUNCTION 0x0042c860 */
void HSViewUpdate_MODE_SHOW_LEVEL_INFO_automatic_42c860(void)
{
    s32 a[4];
    s32 b[4];
    s32 c[4];
    u8 *rec;
    if (g_498490 == 1 || g_498490 == 2) {
        SelectUpdateInterpolation_4111e0();
        if (g_498490 == 1) {
            if (g_498470 < ++g_497ea8) {
                g_498490 = 4;
                g_497ea8 = g_498470;
            }
        } else if (--g_497ea8 < 0) {
            g_497e98 = 0;
            SelectDisableSpinMOF_4111c0();
            g_4983d4->field_0c |= 1;
            rec = (g_484780 + 300)[g_495098 * 0x172 + g_48a99c];
            MRChangeSprite_454160(g_497e9c, rec);
            Func_40e3f0(g_497e9c);
            g_497e9c->field_94 = (s16)g_498498 - (u16)rec[2] * (s16)g_475944 + (s16)g_4983d0;
        }
        g_4983f4->mat.t[0] = g_497eb0[0];
        g_4983f4->mat.t[1] = g_497eb0[1];
        g_4983f4->mat.t[2] = g_497eb0[2];
        Func_447000(g_4984b0, b);
        Func_4472c0(b, g_497f00, a);
        Func_447000(a, a);
        Func_4472c0(a, b, c);
        g_4983f4->mat.m[0][0] = a[0];
        g_4983f4->mat.m[1][0] = a[1];
        g_4983f4->mat.m[2][0] = a[2];
        g_4983f4->mat.m[0][1] = b[0];
        g_4983f4->mat.m[1][1] = b[1];
        g_4983f4->mat.m[2][1] = b[2];
        g_4983f4->mat.m[0][2] = c[0];
        g_4983f4->mat.m[1][2] = c[1];
        g_4983f4->mat.m[2][2] = c[2];
        if (g_49509c == 1)
            ((PANEL *)g_4983d4)->field_94 = (s16)(g_498498 >> 1)
                - (*(PTR32(u8) *)((u8 *)g_4983d4 + 0x88))[2] + (s16)g_497f30;
        else
            ((PANEL *)g_4983d4)->field_94 = (s16)(g_498498 >> 1)
                - (u8)((*(PTR32(u8) *)((u8 *)g_4983d4 + 0x88))[2] >> 1) + (s16)g_497f30;
        *(s16 *)((u8 *)g_4984c0 + 0x18) = g_497f30;
        *(s16 *)((u8 *)g_4984c4 + 0x18) = g_497f30;
        *(s16 *)((u8 *)g_4984c8 + 0x18) = g_497f30;
    } else if (g_4968dc-- == 0) {
        MRSNDPlaySound_44c290(3, 0, 0, 0);
        g_498490 = 2;
    }
}

extern s32 g_471b80;
extern s32 g_497ea0;
extern s32 g_498308;

/* FUNCTION 0x0042cb00 */
void HSViewUpdate_MODE_SELECTING_manual_42cb00(void)
{
    s32 *p;
    u8 *rec;
    s32 done;
    g_497ea0 += g_498308;
    if (g_497ea0 > 0x38)
        g_497ea0 = 0x38;
    if (g_497ea0 < -0x38)
        g_497ea0 = -0x38;
    g_498304 += g_497ea0;
    done = 0;
    if (g_471b80 & 2) {
        if (*(s32 *)(g_497f24 + 0x24) <= g_497ec8 && g_497ec8 <= g_498304)
            done = 1;
    } else if (g_471b80 & 1) {
        if (g_497ec8 <= *(s32 *)(g_497f24 + 0x24) && g_498304 <= g_497ec8)
            done = 1;
    } else if (g_471b80 == 4)
        done = 1;
    *(s32 *)(g_497f24 + 0x24) = g_498304;
    if (g_471b80 & 4) {
        if ((g_48cdf0[0xd0] & 1) || (g_47d070 > 1 && (*(__int64 *)g_slots_499fc0[g_Frog_input_ports_46f198].field_48 & 8))) {
            MRSNDPlaySound_44c290(6, 0, 0, 0);
            if (SelectFindTarget_4108f0(1) == 1) {
                g_471b80 = 2;
                g_498308 = 4;
                done = 0;
            } else
                MRSNDPlaySound_44c290(3, 0, 0, 0);
        } else if ((g_48cdf0[0xc8] & 1) || (g_47d070 > 1 && (*(__int64 *)g_slots_499fc0[g_Frog_input_ports_46f198].field_48 & 4))) {
            MRSNDPlaySound_44c290(6, 0, 0, 0);
            if (SelectFindTarget_4108f0(0) == 1) {
                g_471b80 = 1;
                g_498308 = -4;
                done = 0;
            } else
                MRSNDPlaySound_44c290(3, 0, 0, 0);
        } else if ((g_48cdf0[0xcb] & 2) || (g_47d070 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198].flags & 1))) {
            if (g_49830c == 0) {
                MRSNDPlaySound_44c290(6, 0, 0, 0);
                g_4773e0 = 0;
                g_Option_page_request_g_498500 = 0x16;
                ((OBJECT *)g_495490)->field_0c |= 1;
                ((OBJECT *)g_495494)->field_0c |= 1;
            }
        } else if ((g_48cdf0[0x1c] & 2) || (g_47d070 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198].flags & 0x10))) {
            p = g_497ec0;
            if (p[0x14] == -0x1e0) {
                MRSNDPlaySound_44c290(3, 0, 0, 0);
                g_497e98 = 1;
                SelectEnableSpinMOF_410d90(p);
                MRChangeSprite_454160(g_4983d4, PTR_OF(void *, p[10]));
                Func_40e3f0(g_4983d4);
                g_4983d4->field_0c &= ~1;
                rec = (g_484780 + 65)[g_495098 * 0x172 + g_48a99c];
                MRChangeSprite_454160(g_497e9c, rec);
                Func_40e3f0(g_497e9c);
                g_497e9c->field_94 = (s16)g_498498 - (u16)rec[2] * (s16)g_475944 + (s16)g_4983d0;
                if (g_49830c == 0)
                    HighScoreBuildArcadeTimeTable_42d3d0(*p, 3);
                else
                    HighScoreBuildRaceScoreTable_42d560(*p, 3);
                MRBuildText_4599e0(g_4984c0, &g_471b88[0], 0);
                MRBuildText_4599e0(g_4984c4, &g_471b88[1], 0);
                MRBuildText_4599e0(g_4984c8, &g_471b88[2], 0);
                return;
            }
        } else if ((g_48cdf0[0x01] & 2) || (g_47d070 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198].flags & 0x80))) {
            MRSNDPlaySound_44c290(3, 0, 0, 0);
            g_4983e4 = 0;
            g_Option_page_request_g_498500 = 9;
            OptionsCameraSnapToOptions_445da0();
            ((OBJECT *)g_495490)->field_0c |= 1;
            ((OBJECT *)g_495494)->field_0c |= 1;
        }
    }
    if (g_471b80 == 2) {
        if ((g_48cdf0[0xd0] & 1) || (g_47d070 > 1 && (*(__int64 *)g_slots_499fc0[g_Frog_input_ports_46f198].field_48 & 8))) {
            if (done == 1) {
                if (SelectFindTarget_4108f0(1))
                    done = 0;
                else
                    g_471b80 |= 8;
            }
        } else
            g_471b80 |= 8;
    }
    if (g_471b80 == 1) {
        if ((g_48cdf0[0xc8] & 1) || (g_47d070 > 1 && (*(__int64 *)g_slots_499fc0[g_Frog_input_ports_46f198].field_48 & 4))) {
            if (done == 1) {
                if (SelectFindTarget_4108f0(0))
                    done = 0;
                else
                    g_471b80 |= 8;
            }
        } else
            g_471b80 |= 8;
    }
    if ((g_471b80 & 8) && done == 1) {
        g_498308 = 0;
        g_497ea0 = 0;
        g_498304 = g_497ec8;
        g_471b80 = 4;
        *(s32 *)(g_497f24 + 0x24) = g_497ec8;
    }
}

/* FUNCTION 0x0042d050 */
void HSViewUpdate_MODE_SHOW_LEVEL_INFO_manual_42d050(void)
{
    s32 a[4];
    s32 b[4];
    s32 c[4];
    u8 *rec;
    if (g_498490 == 1 || g_498490 == 2) {
        SelectUpdateInterpolation_4111e0();
        if (g_498490 == 1) {
            if (g_498470 < ++g_497ea8) {
                g_498490 = 4;
                g_497ea8 = g_498470;
            }
        } else if (--g_497ea8 < 0) {
            g_4983d4->field_0c |= 1;
            g_497e98 = 0;
            SelectDisableSpinMOF_4111c0();
            rec = (g_484780 + 55)[g_495098 * 0x172 + g_48a99c];
            MRChangeSprite_454160(g_497e9c, rec);
            g_497e9c->field_94 = (s16)g_498498 - (u16)rec[2] * (s16)g_475944 + (s16)g_4983d0;
            Func_40e3f0(g_497e9c);
            if (g_49509c == 1)
                g_497e9c->field_94 += 0x20;
        }
        g_4983f4->mat.t[0] = g_497eb0[0];
        g_4983f4->mat.t[1] = g_497eb0[1];
        g_4983f4->mat.t[2] = g_497eb0[2];
        Func_447000(g_4984b0, b);
        Func_4472c0(b, g_497f00, a);
        Func_447000(a, a);
        Func_4472c0(a, b, c);
        g_4983f4->mat.m[0][0] = a[0];
        g_4983f4->mat.m[1][0] = a[1];
        g_4983f4->mat.m[2][0] = a[2];
        g_4983f4->mat.m[0][1] = b[0];
        g_4983f4->mat.m[1][1] = b[1];
        g_4983f4->mat.m[2][1] = b[2];
        g_4983f4->mat.m[0][2] = c[0];
        g_4983f4->mat.m[1][2] = c[1];
        g_4983f4->mat.m[2][2] = c[2];
        if (g_49509c == 1)
            ((PANEL *)g_4983d4)->field_94 = (s16)(g_498498 >> 1)
                - (*(PTR32(u8) *)((u8 *)g_4983d4 + 0x88))[2] + (s16)g_497f30;
        else
            ((PANEL *)g_4983d4)->field_94 = (s16)(g_498498 >> 1)
                - (u8)((*(PTR32(u8) *)((u8 *)g_4983d4 + 0x88))[2] >> 1) + (s16)g_497f30;
        *(s16 *)((u8 *)g_4984c0 + 0x18) = g_497f30;
        *(s16 *)((u8 *)g_4984c4 + 0x18) = g_497f30;
        *(s16 *)((u8 *)g_4984c8 + 0x18) = g_497f30;
    } else if ((g_48cdf0[0x01] & 2) || (g_47d070 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198].flags & 0x80))) {
        MRSNDPlaySound_44c290(3, 0, 0, 0);
        g_498490 = 2;
    } else if (((g_48cdf0[0xcb] & 2) || (g_47d070 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198].flags & 1))) && g_49830c == 0) {
        MRSNDPlaySound_44c290(6, 0, 0, 0);
        g_4773e0 = 0;
        g_Option_page_request_g_498500 = 0x16;
        ((OBJECT *)g_495490)->field_0c |= 1;
        ((OBJECT *)g_495494)->field_0c |= 1;
        g_4983d4->field_0c |= 1;
    }
}

#include <string.h>

/* High-score entry: initials, score and five level times. */
typedef struct SCORE {
    char name[4];
    u32 score;
    u16 time[5];
    u16 pad;
} SCORE;
extern SCORE g_Level_high_scores_4774c8[];

/* FUNCTION 0x0042d3d0 */
void HighScoreBuildArcadeTimeTable_42d3d0(s32 a, s32 n)
{
    TEXT_LINE *l;
    u32 sec;
    char *s;
    u32 t;
    u32 v;
    u32 min;
    SCORE *e;
    u32 k;
    u32 i;

    if (a == 0x13)
        a = 0x12;
    i = 0;
    e = &g_Level_high_scores_4774c8[a * 3];
    if (n != 0) {
        l = g_471b88;
        do {
            s = l->text;
            memset(s + 3, ' ', 21);
            k = 3;
            s[k] = i + '1';
            s[4] = '.';
            s[5] = e->name[0];
            s[6] = e->name[1];
            s[7] = e->name[2];
            t = e->time[0] + e->time[1] + e->time[2] + e->time[3] + e->time[4];
            sec = t % 60;
            min = t / 60;
            if (min > 99) {
                min = 99;
                sec = 59;
            }
            s[0x17] = 's';
            s[0x16] = sec % 10 + '0';
            s[0x15] = sec / 10 + '0';
            s[0x14] = ':';
            s[0x13] = min % 10 + '0';
            s[0x12] = min / 10 + '0';
            v = e->score;
            k = 7;
            do {
                s[k + 9] = v % 10 + '0';
                v /= 10;
            } while (k--);
            for (k = 0; k < 7; k++) {
                if (s[k + 9] != '0')
                    break;
                s[k + 9] = ' ';
            }
            e++;
            l++;
            i++;
        } while (i < n);
    }
}

/* FUNCTION 0x0042d560 */
void HighScoreBuildRaceScoreTable_42d560(s32 a, s32 n)
{
    TEXT_LINE *l;
    char *s;
    if (n != 0) {
        l = g_471b88;
        do {
            s = l->text;
            l++;
            memset(s + 3, ' ', 21);
        } while (--n != 0);
    }
}

#ifdef FROGGER_PORT   /* the definition's parameter types */
void *MRAllocMem_446c60(u32 size, char *name);
#else
void *MRAllocMem_446c60(u32 size, const char *name);
#endif
void *MRAllocMem_446c60(u32 size, char *name);
extern PTR32(s16) g_496854;

extern PTR32(void) g_495550[2];
extern PTR32(void) g_495378;
extern PTR32(void) g_4952c8;

/* Water and riverbed meshes: 2 x 16 x 14 textured quads each, plus a 15 x 17 point grid. */
extern u32 g_495124;
extern u32 g_4773f0;
extern u32 g_4773f4;
extern PTR32(void) g_49537c;

/* FUNCTION 0x0042d5a0 */
void HSInitialiseWater_42d5a0(u8 *tex, u8 *bed)
{
    s32 r;
    u8 *p;
    s32 j;
    s32 i;
    s32 c;
    s32 k;
    s32 r2;
    u8 *p2;
    s16 *v2;
    s32 j2;
    s16 *v;
    s32 i2;
    s32 c2;
    s32 k2;
    MRSetDisplayClearColour_44d4f0(0, 0, 0);
    g_496854 = MRAllocMem_446c60(0x7f8, "HS water points");
    g_4952c8 = MRAllocMem_446c60(0x7f8, "HS riverbed points");
    g_495550[0] = MRAllocMem_446c60(0x5400, "HS water prims");
    g_495550[1] = (u8 *)g_495550[0] + 0x2a00;
    p = g_495550[0];
    if (g_495124 & 1)
        tex[0xb] |= 1;
    for (k = 0; k < 2; k++) {
        for (j = 0; j < 16; j++) {
            for (i = 0; i < 14; i++) {
                *(u32 *)(p + 0xc) = g_4773f0;
                *(u32 *)(p + 4) = 0x20003;
                *(u16 *)(p + 0x16) = 1;
                *(u16 *)(p + 0x1e) = 1;
                *(u16 *)(p + 0x26) = 1;
                *(u16 *)(p + 0x2e) = 1;
                *(u32 *)(p + 4) |= 0x40000;
                p[0xf] = 0x60;
                p[0x14] = tex[4] + tex[2] * i / 14;
                p[0x1c] = tex[4] + tex[2] * (i + 1) / 14;
                p[0x24] = tex[4] + tex[2] * i / 14;
                p[0x2c] = tex[4] + tex[2] * (i + 1) / 14;
                p[0x15] = tex[5] + tex[3] * j / 16;
                p[0x1d] = tex[5] + tex[3] * j / 16;
                p[0x25] = tex[5] + tex[3] * (j + 1) / 16;
                p[0x2d] = tex[5] + tex[3] * (j + 1) / 16;
                *(u32 *)(p + 8) = *(u16 *)(tex + 10);
                p += 0x30;
            }
        }
    }
    v = g_496854;
    for (r = 0; r < 17; r++) {
        for (c = 0; c < 15; c++) {
            v[0] = c * 0x240 - 0xfc0;
            v[1] = 0;
            v[2] = 0x1200 - r * 0x240;
            v += 4;
        }
    }
    g_495378 = MRAllocMem_446c60(0x5400, "HS riverbed prims");
    g_49537c = (u8 *)g_495378 + 0x2a00;
    p2 = g_495378;
    for (k2 = 0; k2 < 2; k2++) {
        for (j2 = 0; j2 < 16; j2++) {
            for (i2 = 0; i2 < 14; i2++) {
                *(u32 *)(p2 + 0xc) = g_4773f4;
                *(u32 *)(p2 + 4) = 0x20003;
                *(u16 *)(p2 + 0x16) = 1;
                *(u16 *)(p2 + 0x1e) = 1;
                *(u16 *)(p2 + 0x26) = 1;
                *(u16 *)(p2 + 0x2e) = 1;
                if (j2 & 1) {
                    *(u16 *)(p2 + 0x14) = *(u16 *)(bed + 4);
                    *(u16 *)(p2 + 0x1c) = *(u16 *)(bed + 8);
                    *(u16 *)(p2 + 0x24) = *(u16 *)(bed + 0xc);
                    *(u16 *)(p2 + 0x2c) = *(u16 *)(bed + 0xe);
                } else {
                    *(u16 *)(p2 + 0x24) = *(u16 *)(bed + 4);
                    *(u16 *)(p2 + 0x2c) = *(u16 *)(bed + 8);
                    *(u16 *)(p2 + 0x14) = *(u16 *)(bed + 0xc);
                    *(u16 *)(p2 + 0x1c) = *(u16 *)(bed + 0xe);
                }
                *(u32 *)(p2 + 8) = *(u16 *)(bed + 10);
                p2 += 0x30;
            }
        }
    }
    v2 = g_4952c8;
    for (r2 = 0; r2 < 17; r2++) {
        for (c2 = 0; c2 < 15; c2++) {
            v2[0] = c2 * 0x240 - 0xfc0;
            v2[1] = 0;
            v2[2] = 0x1200 - r2 * 0x240;
            v2 += 4;
        }
    }
}

typedef struct BANK_INFO {
    u32 field_00[2];
    u16 field_08;
    u16 field_0a;
} BANK_INFO;
extern PTR32(BANK_INFO) g_Option_viewport_ptr_b_4984e0;
s32 Func_446ee0(s32 angle);

/* FUNCTION 0x0042d8c0 */
void HSUpdateWater_42d8c0(void)
{
    s16 *p = g_496854;
    s32 bj;
    s32 i;
    u32 base = g_Option_viewport_ptr_b_4984e0->field_0a;
    s32 j;
    s32 b;
    s32 a;
    for (j = 0; j <= 0x20000; j += 0x2000) {
        bj = base * 0x80 + j / 16;
        for (i = 0; i <= 0x1c000; i += 0x2000) {
            a = Func_446ee0(i / 14 + base * 0x60);
            b = Func_446ee0(bj);
            p[1] = (a * 0x40 + b * 0x50) >> 12;
            p += 4;
        }
    }
}

/* Longword vector with padding. */
typedef struct VECTOR {
    s32 x;
    s32 y;
    s32 z;
    s32 pad;
} VECTOR;
extern PTR32(MATRIX) g_488720;
typedef struct SVECTOR {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} SVECTOR;
void Func_447660(SVECTOR *rot, VECTOR *out);
void Func_42d970(void);

/* Screen-space grid quads (16 rows of 14) rebuilt from the grid vertices. */
typedef struct GRID_POLY {
    u32 field_00[4];
    u32 xy[8];
} GRID_POLY;
typedef struct GRID_OWNER {
    u32 field_00[20];
    s32 field_50;
    u32 field_54[4];
    PTR32(u8) field_64;
    u32 field_68[9];
    u32 matrix[5];
    s32 field_a0;
    s32 field_a4;
    s32 field_a8;
} GRID_OWNER;
typedef struct GTE_REGS {
    u32 v0[2];
    u32 v1[2];
    u32 v2[2];
    u32 field_18[6];
    u32 sxy0;
    u32 sxy1;
    u32 sxy2;
} GTE_REGS;
extern PTR32(GTE_REGS) g_48871c;
extern PTR32(MATRIX) g_4ab700;
extern s32 g_MRFrame_index_49aaa0;
void MRSetActiveViewport_44ea80(void *camera);
void Func_448860(void);
void Func_448600(void);
void Func_44ce30(u8 *list, GRID_POLY *poly);

/* FUNCTION 0x0042d970 */
void Func_42d970(void)
{
    GRID_POLY *poly;
    s32 row;
    s32 col;
    u32 *p[4];
    SVECTOR r;
    MRSetActiveViewport_44ea80(g_Option_viewport_ptr_b_4984e0);
    r.x = -((GRID_OWNER *)g_Option_viewport_ptr_b_4984e0)->field_a0;
    r.y = -((GRID_OWNER *)g_Option_viewport_ptr_b_4984e0)->field_a4;
    r.z = -((GRID_OWNER *)g_Option_viewport_ptr_b_4984e0)->field_a8;
    ((u32 *)g_488720)[0] = ((GRID_OWNER *)g_Option_viewport_ptr_b_4984e0)->matrix[0];
    ((u32 *)g_488720)[1] = ((GRID_OWNER *)g_Option_viewport_ptr_b_4984e0)->matrix[1];
    ((u32 *)g_488720)[2] = ((GRID_OWNER *)g_Option_viewport_ptr_b_4984e0)->matrix[2];
    ((u32 *)g_488720)[3] = ((GRID_OWNER *)g_Option_viewport_ptr_b_4984e0)->matrix[3];
    ((u32 *)g_488720)[4] = ((GRID_OWNER *)g_Option_viewport_ptr_b_4984e0)->matrix[4];
    Func_447660(&r, (VECTOR *)g_4ab700->t);
    g_488720->t[0] = g_4ab700->t[0];
    g_488720->t[1] = g_4ab700->t[1];
    g_488720->t[2] = g_4ab700->t[2];
    if (g_495124 & 1) {
        p[0] = (u32 *)g_4952c8;
        p[1] = p[0] + 2;
        p[2] = p[0] + 0x1e;
        p[3] = p[0] + 0x20;
        poly = ((PTR32(GRID_POLY) *)&g_495378)[g_MRFrame_index_49aaa0];
        for (row = 0; row < 16; row++) {
            for (col = 0; col < 14; col++) {
                g_48871c->v0[0] = p[0][0];
                g_48871c->v0[1] = p[0][1];
                g_48871c->v1[0] = p[1][0];
                g_48871c->v1[1] = p[1][1];
                g_48871c->v2[0] = p[2][0];
                g_48871c->v2[1] = p[2][1];
                Func_448860();
                p[0] += 2;
                p[1] += 2;
                poly->xy[0] = g_48871c->sxy0;
                poly->xy[2] = g_48871c->sxy1;
                poly->xy[4] = g_48871c->sxy2;
                g_48871c->v0[0] = p[3][0];
                g_48871c->v0[1] = p[3][1];
                p[2] += 2;
                Func_448600();
                poly->xy[6] = g_48871c->sxy2;
                Func_44ce30(((GRID_OWNER *)g_Option_viewport_ptr_b_4984e0)->field_64 + (((GRID_OWNER *)g_Option_viewport_ptr_b_4984e0)->field_50 - 1) * 4, poly);
                poly++;
                p[3] += 2;
            }
            p[0] += 2;
            p[1] += 2;
            p[2] += 2;
            p[3] += 2;
        }
    }
    p[0] = (u32 *)g_496854;
    p[1] = p[0] + 2;
    p[2] = p[0] + 0x1e;
    p[3] = p[0] + 0x20;
    poly = ((PTR32(GRID_POLY) *)&g_495550[0])[g_MRFrame_index_49aaa0];
    for (row = 0; row < 16; row++) {
        for (col = 0; col < 14; col++) {
            g_48871c->v0[0] = p[0][0];
            g_48871c->v0[1] = p[0][1];
            g_48871c->v1[0] = p[1][0];
            g_48871c->v1[1] = p[1][1];
            g_48871c->v2[0] = p[2][0];
            g_48871c->v2[1] = p[2][1];
            Func_448860();
            p[0] += 2;
            p[1] += 2;
            poly->xy[0] = g_48871c->sxy0;
            poly->xy[2] = g_48871c->sxy1;
            poly->xy[4] = g_48871c->sxy2;
            g_48871c->v0[0] = p[3][0];
            g_48871c->v0[1] = p[3][1];
            p[2] += 2;
            Func_448600();
            poly->xy[6] = g_48871c->sxy2;
            Func_44ce30(((GRID_OWNER *)g_Option_viewport_ptr_b_4984e0)->field_64 + (((GRID_OWNER *)g_Option_viewport_ptr_b_4984e0)->field_50 - 3) * 4, poly);
            poly++;
            p[3] += 2;
        }
        p[0] += 2;
        p[1] += 2;
        p[2] += 2;
        p[3] += 2;
    }
}

void MRFreeMem_446e00(void *memory);
void InitialisePrimFree_40d380(void *object);

/* FUNCTION 0x0042dce0 */
void HSDeinitialiseWater_42dce0(void)
{
    InitialisePrimFree_40d380(g_495550[0]);
    InitialisePrimFree_40d380(g_495378);
    MRFreeMem_446e00(g_496854);
    MRFreeMem_446e00(g_4952c8);
}
void MRAnimEnvFlipbookSetAction_451510(OBJECT *o, s32 a);
void MRAnimEnvSingleSetAction_453e00(OBJECT *o, s32 a);

/* Model header: piece count at +0x18. */
typedef struct MODEL {
    u32 field_00[6];
    u16 count;
} MODEL;

OBJECT *MRAnimEnvSingleCreateWhole_452f40(MODEL *model, s32 a, s32 n, MATRIX *m);
OBJECT *MRAnimEnvFlipbookCreateWhole_4514d0(MODEL *model, s32 n, MATRIX *m);
OBJECT *MRCreateMesh_457be0(MODEL *model, MATRIX *m, s32 n, s32 kind);

typedef struct SHADOW {
    u32 field_00[2];
    u16 flags;              /* +0x08 */
    u8 field_0a;
    u8 field_0b;
    PTR32(u8) image;        /* +0x0c */
} SHADOW;
/* Player record; here the frog on the score board. */
typedef struct PLAYER {
    u32 field_00;
    s32 state;              /* +0x04 */
    u32 field_08;
    s32 dir;                /* +0x0c */
    u32 field_10[5];
    s32 row;                /* +0x24 */
    u32 field_28;
    s32 start_y;            /* +0x2c */
    s32 x;                  /* +0x30 */
    s32 y;
    s32 z;
    u32 field_3c[11];
    s32 timer;              /* +0x68 */
    u32 field_6c;
    s32 step_x;             /* +0x70 */
    s32 step_y;
    s32 step_z;             /* +0x78 */
    u32 field_7c;
    s16 to_x;               /* +0x80 */
    s16 to_y;
    s16 to_z;
    s16 field_86;
    PTR32(MATRIX) mat;      /* +0x88 */
    u32 field_8c[0x31];
    PTR32(SHADOW) shadow;   /* +0x150 */
    u32 field_154[0x60];
} PLAYER;
extern PLAYER g_players_498650[4];
extern PTR32(void) g_4952f8;
extern PTR32(OBJECT) g_495520[10];
extern PTR32(OBJECT) g_4953f0[30];
extern PTR32(OBJECT) g_495560[10];
extern PTR32(OBJECT) g_4952b0[5];
extern PTR32(OBJECT) g_495548;
void HSUpdateScrollyCamera_42e790(void);

extern s32 g_High_score_view_flyon_counter_4952c4;
extern PTR32(MATRIX) g_4954a0[];
extern PTR32(MATRIX) g_495380[];
extern PTR32(MATRIX) g_495260[];
extern PTR32(MATRIX) g_4952d0[];
extern PTR32(void) g_Frog_jump_shadow_offsets_46f248[];
extern PTR32(void) g_Frog_jump_shadow_textures_46f260[];
void *MRAddObjectToViewport_44de00(void *obj, void *light, s32 c);

#define SET_IDENTITY_42dd20(x) \
    (((u32 *)(x))[0] = 0x1000, ((u32 *)(x))[1] = 0, ((u32 *)(x))[2] = 0x1000, \
     ((u32 *)(x))[3] = 0, (x)->m[2][2] = 0x1000)
extern PTR32(MATRIX) g_4968d8;
typedef struct POINT_XZ {
    s32 x;
    s32 z;
} POINT_XZ;
extern POINT_XZ g_4773b8[5];
extern s32 g_477388[5];
extern s32 g_4773a0[5];
extern s32 g_49476c;
extern PTR32(MODEL) g_495498;
extern MATRIX g_495470;
extern SCORE g_hiscores_477400[];
extern s32 g_474ab8[30];       /* A to Z, the dot and the space */
extern s32 g_474a40[30];
extern PTR32(MODEL) g_495300[30];
extern PTR32(void) g_496860[30];
extern PTR32(MODEL) g_4953b0[10];
extern PTR32(void) g_495280[10];
extern u16 g_477378[];
extern s32 g_4950cc;
MODEL *MRGetResourceAddr_459500(s32 id);
void *MRAnimAddEnvToViewport_452e20(void *a, void *b, s32 c);
void MRMeshAnimatedPolySetCel_458190(u8 *obj, s32 i, s32 v);
OBJECT *MRAnimEnvSingleCreateWhole_452f40(MODEL *model, s32 a, s32 n, MATRIX *m);
void MRAnimEnvSingleCreateLWTransforms_4534b0(OBJECT *o);
u8 MRAnimEnvSingleSetPartFlags_4533b0(OBJECT *o, s32 a, s32 b);
void MRAnimEnvSingleSetImportedTransform_4534e0(OBJECT *o, s32 a, s32 *v);
u8 MRAnimEnvSingleClearPartFlags_453430(OBJECT *o, s32 a, s32 b);
SHADOW *CreateShadow_4010d0(void *a, MATRIX *b, void *c);
void MRUpdateViewportMeshInstancesAnimatedPolys_457e90(void *p);
void MRUpdateFrames_458590(void);
void MRUpdateViewportRenderMatrices_44e9c0(void);
s32 MRDisableDisplayClear_44d4d0(void);

/* Unused names: they keep the next functions identical. */
typedef char pad_42dd20_0[1], pad_42dd20_1[1], pad_42dd20_2[1], pad_42dd20_3[1], pad_42dd20_4[1];

/* FUNCTION 0x0042dd20 */
void HSInitialiseScrollyHighScore_42dd20(void)
{
    PLAYER *pl = g_players_498650;
    u32 v;
    s32 i;
    s32 j;
    s32 n;
    s32 id;
    s32 started;
    u8 c;

    g_4952f8 = MRAllocMem_446c60(0x700, "HS matrices 4");
    g_4968d8 = (MATRIX *)g_4952f8;
    for (i = 0; i < 10; i++)
        g_495380[i] = (MATRIX *)g_4952f8 + i + 1;
    for (i = 0; i < 30; i++)
        g_4954a0[i] = (MATRIX *)g_4952f8 + i + 11;
    for (i = 0; i < 10; i++)
        g_4952d0[i] = (MATRIX *)g_4952f8 + i + 41;
    for (i = 0; i < 5; i++)
        g_495260[i] = (MATRIX *)g_4952f8 + i + 51;

    for (i = 0; i < 5; i++) {
        SET_IDENTITY_42dd20(g_495260[i]);
        g_495260[i]->t[0] = g_4773b8[i].x;
        g_495260[i]->t[1] = -0x640;
        g_495260[i]->t[2] = g_4773b8[i].z;
        if (g_49476c == 1) {
            g_4952b0[i] = MRCreateMesh_457be0(MRGetResourceAddr_459500(g_477388[i]), g_495260[i], 0x80, 0);
            MRAddObjectToViewport_44de00(g_4952b0[i], g_Option_viewport_ptr_b_4984e0, 0);
        } else {
            g_4952b0[i] = MRCreateMesh_457be0(MRGetResourceAddr_459500(g_4773a0[i]), g_495260[i], 0x80, 0);
            MRAddObjectToViewport_44de00(g_4952b0[i], g_Option_viewport_ptr_b_4984e0, 0);
        }
    }

    for (i = 0; i < 10; i++) {
        u32 *flags;
        SET_IDENTITY_42dd20(g_495380[i]);
        g_495380[i]->t[0] = -0x480;
        g_495380[i]->t[1] = -0x640;
        g_495380[i]->t[2] = i * 0x100 - 0x480;
        if (g_49476c == 1)
            g_495520[i] = MRAnimEnvFlipbookCreateWhole_4514d0(MRGetResourceAddr_459500(0x93), 0x80, g_495380[i]);
        else
            g_495520[i] = MRAnimEnvFlipbookCreateWhole_4514d0(MRGetResourceAddr_459500(0x6a), 0x80, g_495380[i]);
        MRAnimEnvFlipbookSetAction_451510(g_495520[i], 0);
        MRAnimAddEnvToViewport_452e20(g_495520[i], g_Option_viewport_ptr_b_4984e0, 0);
        flags = *(PTR32(u32) *)(*(PTR32(u8) *)g_495520[i]->field_20 + 0x2c);
        *flags |= 0x40;
        for (j = 0; j < 12; j++)
            MRMeshAnimatedPolySetCel_458190((u8 *)flags, j, 9 - i);
    }

    if (g_49476c == 1)
        g_495498 = MRGetResourceAddr_459500(0xd6);
    else
        g_495498 = MRGetResourceAddr_459500(0xc0);
    SET_IDENTITY_42dd20(g_4968d8);
    g_495548 = MRAnimEnvSingleCreateWhole_452f40(g_495498, 0, 0x80, g_4968d8);
    g_495548->field_08 |= 0x100;
    MRAnimEnvSingleSetAction_453e00(g_495548, 0x15);
    g_495548->field_0e = 2;
    MRAnimEnvSingleCreateLWTransforms_4534b0(g_495548);
    MRAnimEnvSingleSetPartFlags_4533b0(g_495548, 0xf, 2);
    MRAnimEnvSingleSetImportedTransform_4534e0(g_495548, 0xf, (s32 *)&g_495470);
    SET_IDENTITY_42dd20(&g_495470);
    g_495470.m[0][0] = 0x200;
    g_495470.m[1][1] = 0x200;
    g_495470.m[2][2] = 0x200;
    g_495548->flags |= 1;
    MRAnimEnvSingleClearPartFlags_453430(g_495548, 0xf, 1);
    MRAnimAddEnvToViewport_452e20(g_495548, g_Option_viewport_ptr_b_4984e0, 0);
    pl->mat = g_4968d8;
    pl->row = 0;
    pl->state = 0;
    pl->timer = 0x12;
    pl->x = g_495380[0]->t[0] << 16;
    pl->y = g_495380[0]->t[1] << 16;
    pl->z = g_495380[0]->t[2] << 16;
    pl->dir = 0;
    pl->shadow = CreateShadow_4010d0(g_Frog_jump_shadow_textures_46f260[0], pl->mat, g_Frog_jump_shadow_offsets_46f248[0]);
    pl->shadow->flags |= 1;
    pl->shadow->flags &= ~0x10;

    for (i = 0; i < 30; i++) {
        c = g_hiscores_477400[i / 3].name[i % 3];
        if (c == '.') {
            if (g_49476c == 1)
                id = g_474a40[26];
            else
                id = g_474ab8[26];
        } else if (c == ' ') {
            if (g_49476c == 1)
                id = g_474a40[27];
            else
                id = g_474ab8[27];
        } else if (g_49476c == 1)
            id = g_474a40[c - 'A'];
        else
            id = g_474ab8[c - 'A'];
        g_495300[i] = MRGetResourceAddr_459500(id);
        SET_IDENTITY_42dd20(g_4954a0[i]);
        g_4954a0[i]->t[0] = (i % 3 - 3) * 0x100;
        g_4954a0[i]->t[1] = -0x640;
        g_4954a0[i]->t[2] = i / -3 * 0x100 + 0x480;
        g_4953f0[i] = MRCreateMesh_457be0(g_495300[i], g_4954a0[i], 0x80, 0);
        g_496860[i] = MRAddObjectToViewport_44de00(g_4953f0[i], g_Option_viewport_ptr_b_4984e0, 0);
    }

    for (i = 0; i < 10; i++) {
        if (g_49476c == 1)
            g_4953b0[i] = MRGetResourceAddr_459500(0x90);
        else
            g_4953b0[i] = MRGetResourceAddr_459500(0x67);
        SET_IDENTITY_42dd20(g_4954a0[i]);
        g_4952d0[i]->t[0] = 0x280;
        g_4952d0[i]->t[1] = -0x640;
        g_4952d0[i]->t[2] = 0x480 - i * 0x100;
        g_495560[i] = MRCreateMesh_457be0(g_4953b0[i], g_4952d0[i], 0x80, 0);
        **(PTR32(u32) *)((u8 *)g_495560[i] + 0x2c) |= 0x40;
        g_495280[i] = MRAddObjectToViewport_44de00(g_495560[i], g_Option_viewport_ptr_b_4984e0, 0);
        v = g_hiscores_477400[i].score;
        started = 0;
        for (j = 0; j < 8; j++) {
            u32 digit;
            u32 div;
            n = 7 - j;
            div = 1;
            while (n--)
                div *= 10;
            digit = v / div;
            v -= digit * div;
            if (digit == 0 && started == 0 && j < 7)
                digit = 10;
            else
                started = 1;
            for (n = 0; n < 8; n++)
                MRMeshAnimatedPolySetCel_458190(*(PTR32(u8) *)((u8 *)g_495560[i] + 0x2c), g_477378[j] + n, digit);
        }
    }

    g_MRFrame_index_49aaa0 ^= 1;
    MRUpdateViewportMeshInstancesAnimatedPolys_457e90(g_Option_viewport_ptr_b_4984e0);
    g_MRFrame_index_49aaa0 ^= 1;
    MRUpdateViewportMeshInstancesAnimatedPolys_457e90(g_Option_viewport_ptr_b_4984e0);
    for (i = 0; i < 10; i++) {
        **(PTR32(u32) *)((u8 *)g_495560[i] + 0x2c) &= ~0x20;
        **(PTR32(u32) *)(*(PTR32(u8) *)g_495520[i]->field_20 + 0x2c) &= ~0x20;
    }
    g_High_score_view_flyon_counter_4952c4 = 10;
    g_496858 = 0;
    HSUpdateScrollyCamera_42e790();
    MRUpdateFrames_458590();
    MRUpdateViewportRenderMatrices_44e9c0();
    if (g_4950cc != 1)
        MRDisableDisplayClear_44d4d0();
}

void MRAnimEnvDestroyByDisplay_453d80(OBJECT *o);
s32 MREnableDisplayClear_44d4b0(void);

/* FUNCTION 0x0042e500 */
void HSDeinitialiseScrollyHighScore_42e500(void)
{
    s32 i;
    MRFreeMem_446e00(g_4952f8);
    for (i = 0; i < 10; i++)
        MRAnimEnvDestroyByDisplay_453d80(g_495520[i]);
    for (i = 0; i < 30; i++)
        g_4953f0[i]->flags |= 0x100;
    for (i = 0; i < 10; i++)
        g_495560[i]->flags |= 0x100;
    for (i = 0; i < 5; i++)
        g_4952b0[i]->flags |= 0x100;
    MRAnimEnvDestroyByDisplay_453d80(g_495548);
    if (g_players_498650[0].shadow != 0)
        g_players_498650[0].shadow->field_0b = 2;
    MREnableDisplayClear_44d4b0();
}
void Func_447c70(MATRIX *a, MATRIX *b, MATRIX *out);
void UpdateEffects_401290(void);
s32 HSGetWaterSurfaceInfoFromXZ_42e7c0(s32 x, s32 z, u32 *a, u32 *b);
extern s32 g_High_score_view_flyoff_counter_bz_496850;
void HSProjectMatricesOntoWaterSurface_42e920(MATRIX *m, s32 n, MATRIX *parent);
void HSUpdateFlying_42ee70(void);

extern MATRIX g_4ab630;
extern MATRIX g_MRRot_matrix_X_e_4ab6a0;
s32 Func_446f00(s32 angle);
void HSUpdateFrog_42ea30(void);

/* FUNCTION 0x0042e5a0 */
void HSUpdateScrollyHighScores_42e5a0(void)
{
    MATRIX m;
    s32 c;
    s32 s;
    s32 i;
    s16 *p;
    s32 *t;
    if (g_4773e8 == 1 && g_High_score_view_flyoff_counter_bz_496850 == 0 && g_High_score_view_flyon_counter_4952c4 == 0) {
        t = &g_players_498650[0].mat->t[2];
        g_Cameras_497120[0].off[2] = *t - 0x80;
        g_Cameras_497120[0].look[2] = *t + 0x160;
    }
    HSUpdateScrollyCamera_42e790();
    HSUpdateWater_42d8c0();
    HSUpdateFlying_42ee70();
    g_4ab630.m[0][0] = 0x1300;
    g_4ab630.m[1][1] = 0x1300;
    g_4ab630.m[2][2] = 0x1300;
    HSProjectMatricesOntoWaterSurface_42e920(g_4954a0[0], 0x1e, &g_4ab630);
    HSProjectMatricesOntoWaterSurface_42e920(g_495380[0], 10, &g_4ab630);
    HSProjectMatricesOntoWaterSurface_42e920(g_495260[0], 5, &g_4ab630);
    c = Func_446f00(0x500);
    s = Func_446ee0(0x500);
    g_4ab630.m[0][0] = 0x1200;
    g_MRRot_matrix_X_e_4ab6a0.m[1][1] = c;
    g_MRRot_matrix_X_e_4ab6a0.m[1][2] = -s;
    g_MRRot_matrix_X_e_4ab6a0.m[2][1] = s;
    g_MRRot_matrix_X_e_4ab6a0.m[2][2] = c;
    Func_447c70(&g_4ab630, &g_MRRot_matrix_X_e_4ab6a0, &m);
    HSProjectMatricesOntoWaterSurface_42e920(g_4952d0[0], 10, &m);
    if (g_4773e8 == 1) {
        HSUpdateFrog_42ea30();
        UpdateEffects_401290();
        if (g_players_498650[0].shadow != 0) {
            p = (s16 *)(g_players_498650[0].shadow->image + 0x30a);
            i = 4;
            do {
                *p = HSGetWaterSurfaceInfoFromXZ_42e7c0(p[-1], p[1], 0, 0);
                p += 4;
            } while (--i != 0);
        }
    } else {
        g_495548->field_08 &= 0xefff;
        if (g_players_498650[0].shadow != 0)
            g_players_498650[0].shadow->flags |= 6;
    }
}

/* FUNCTION 0x0042e740 */
void Func_42e740(void)
{
    s32 i;
    s16 *p;
    Func_42d970();
    if (g_4773e8 == 1) {
        UpdateEffects_401290();
        if (g_players_498650[0].shadow != 0) {
            p = (s16 *)(g_players_498650[0].shadow->image + 0x30a);
            i = 4;
            do {
                *p = HSGetWaterSurfaceInfoFromXZ_42e7c0(p[-1], p[1], 0, 0);
                p += 4;
            } while (--i != 0);
        }
    }
}

void UpdateCamera_41a370(void *p);

/* FUNCTION 0x0042e790 */
void HSUpdateScrollyCamera_42e790(void)
{
    g_Cameras_497120[0].mode = 2;
    g_Cameras_497120[0].count = (g_Cameras_497120[0].count <= 1) ? 1 : g_Cameras_497120[0].count;
    UpdateCamera_41a370(g_Cameras_497120);
}

/* Ground height at x/z from the wave tables, with optional slope normals. */
/* FUNCTION 0x0042e7c0 */
s32 HSGetWaterSurfaceInfoFromXZ_42e7c0(s32 x, s32 y, u32 *a, u32 *b)
{
    s32 dx;
    s32 h;
    s32 dy;
    s32 bx;
    s32 ax;
    s32 by;
    s32 ay;
    s32 p;
    s32 t;

    dx = x - g_496854[0];
    dy = g_496854[2] - y;
    bx = g_Option_viewport_ptr_b_4984e0->field_0a * 0x60;
    ax = (dx * 0x2000) / 0x1f80 + bx;
    by = g_Option_viewport_ptr_b_4984e0->field_0a * 0x80;
    ay = (dy * 0x2000) / 0x2400 + by;
    h = (Func_446ee0(ax) * 0x40 + Func_446ee0(ay) * 0x50) >> 12;
    if (a != 0) {
        p = (Func_446ee0(((dx + 0x100) * 0x2000) / 0x1f80 + bx) * 0x40 + Func_446ee0(ay) * 0x50) >> 12;
        a[0] = 0x100;
        a[2] = 0;
        a[1] = p - h;
        Func_447000((s32 *)a, (s32 *)a);
    }
    if (b != 0) {
        t = ((dy + 0x100) * 0x2000) / 0x2400 + by;
        p = (Func_446ee0(ax) * 0x40 + Func_446ee0(t) * 0x50) >> 12;
        b[0] = 0;
        b[2] = 0x100;
        b[1] = p - h;
        Func_447000((s32 *)b, (s32 *)b);
    }
    return h;
}
void WriteAxesAsMatrix_427b20(s16 *m, s32 *a, s32 *b, s32 *c);
void WriteAxesAsMatrix_427b20(s16 *m, s32 *a, s32 *b, s32 *c);
void Func_447ab0(MATRIX *parent, MATRIX *m);

/* FUNCTION 0x0042e920 */
void HSProjectMatricesOntoWaterSurface_42e920(MATRIX *m, s32 n, MATRIX *parent)
{
    s32 y;
    s32 a[4];
    s32 b[4];
    s32 c[4];
    while (n--) {
        y = HSGetWaterSurfaceInfoFromXZ_42e7c0(m->t[0], m->t[2], (u32 *)c, (u32 *)b);
        if (g_High_score_view_flyon_counter_4952c4 != 0 && (m->t[1] += 0xa0) >= y)
            m->t[1] = y;
        if (g_High_score_view_flyoff_counter_bz_496850 != 0) {
            if (m->t[0] < 0)
                m->t[0] -= 0x100;
            else
                m->t[0] += 0x100;
        }
        if (g_High_score_view_flyon_counter_4952c4 == 0)
            m->t[1] = y;
        Func_4472c0(b, c, a);
        Func_447000(a, a);
        Func_4472c0(c, a, b);
        WriteAxesAsMatrix_427b20(&m->m[0][0], c, a, b);
        if (parent != 0)
            Func_447ab0(parent, m);
        m++;
    }
}
OBJECT *MRCreate3DSprite_4540a0(MATRIX *mat, s32 flags, void *data);

/* Model data an object points at (flags and offsets). */
typedef struct OBJ_MODEL {
    u8 field_00[0xc];
    u16 flags;
    s16 field_0e;
    u32 field_10;
    s32 field_14;
} OBJ_MODEL;
typedef struct OBJ_2C {
    u8 field_00[0x2c];
    PTR32(OBJ_MODEL) field_2c;
} OBJ_2C;
extern u32 g_477310[]; /* holds pointers; the element type is a placeholder */

/* FUNCTION 0x0042ea30 */
void HSUpdateFrog_42ea30(void)
{
    MATRIX flip;
    OBJ_2C *obj;
    PTR32(void) *q;
    SHADOW *lv;
    s32 k;
    s32 d;
    PLAYER *pl = g_players_498650;

    switch (pl->state) {
    case 0:
        pl->y = g_495380[pl->row]->t[1] << 16;
        if (--pl->timer == 0) {
            if (pl->row == 9)
                pl->dir = 2;
            else if (pl->row == 0)
                pl->dir = 0;
            if (pl->dir == 0)
                pl->row++;
            else
                pl->row--;
            pl->state = 1;
            pl->timer = 0xc;
            pl->to_x = g_495380[pl->row]->t[0];
            pl->to_y = g_495380[pl->row]->t[1];
            pl->to_z = g_495380[pl->row]->t[2];
            pl->start_y = pl->y;
            pl->step_x = (pl->to_x * 0x10000 - pl->x) / pl->timer;
            pl->step_z = (pl->to_z * 0x10000 - pl->z) / pl->timer;
            MRAnimEnvSingleSetAction_453e00(g_495548, 0x10);
            MRSNDPlaySound_44c290(6, 0, 0, 0);
        }
        *(u32 *)&pl->mat->m[0][0] = *(u32 *)&g_495380[pl->row]->m[0][0];
        *(u32 *)&pl->mat->m[0][2] = *(u32 *)&g_495380[pl->row]->m[0][2];
        *(u32 *)&pl->mat->m[1][1] = *(u32 *)&g_495380[pl->row]->m[1][1];
        *(u32 *)&pl->mat->m[2][0] = *(u32 *)&g_495380[pl->row]->m[2][0];
        pl->mat->m[2][2] = g_495380[pl->row]->m[2][2];
        g_4ab630.m[0][0] = 0x1400;
        g_4ab630.m[1][1] = 0x1400;
        g_4ab630.m[2][2] = 0x1400;
        Func_447ab0(&g_4ab630, pl->mat);
        if (pl->dir == 2) {
            ((u32 *)&flip)[0] = 0x1000;
            ((u32 *)&flip)[1] = 0;
            ((u32 *)&flip)[2] = 0x1000;
            ((u32 *)&flip)[3] = 0;
            flip.m[0][0] = -0x1000;
            flip.m[2][2] = -0x1000;
            Func_447ab0(&flip, pl->mat);
        }
        break;
    case 1:
        pl->to_y = g_495380[pl->row]->t[1];
        pl->start_y += (pl->to_y * 0x10000 - pl->start_y) / pl->timer;
        d = pl->timer - 6;
        pl->y = (d * d - 0x24) * 0x80000 + pl->start_y;
        pl->x += pl->step_x;
        pl->z += pl->step_z;
        if (--pl->timer == 0) {
            pl->x = pl->to_x << 16;
            pl->y = pl->to_y << 16;
            pl->z = pl->to_z << 16;
            pl->state = 0;
            pl->timer = 0x12;
            MRAnimEnvSingleSetAction_453e00(g_495548, 3);
            obj = (OBJ_2C *)MRCreate3DSprite_4540a0(g_495380[pl->row], 0x80, (u8 *)g_477310);
            MRAddObjectToViewport_44de00(obj, g_Option_viewport_ptr_b_4984e0, 0);
            obj->field_2c->flags |= 0x1000;
            obj->field_2c->field_0e = -8;
            obj->field_2c->field_14 = 0xa0000;
            MRSNDPlaySound_44c290(0xf, 0, 0, 0);
        }
        break;
    }
    if (g_High_score_view_flyoff_counter_bz_496850 != 0) {
        pl->x -= 0x1000000;
        pl->to_x -= 0x100;
    }
    pl->mat->t[0] = pl->x >> 16;
    pl->mat->t[1] = (pl->y >> 16) - 0x40;
    pl->mat->t[2] = pl->z >> 16;
    *(s16 *)((u8 *)g_495548->field_20 + 0xc) = -1;
    lv = pl->shadow;
    if (lv != 0) {
        if (g_High_score_view_flyon_counter_4952c4 != 0) {
            lv->flags |= 6;
            return;
        }
        lv->flags &= ~6;
        q = (PTR32(void) *)lv->image;
        if (pl->state == 1) {
            k = (0xc - pl->timer) * 6 / 0xc;
            k = k < 5 ? k : 5;
            k = k > 0 ? k : 0;
        } else {
            k = 0;
        }
        q[1] = g_Frog_jump_shadow_offsets_46f248[k];
        q[0] = g_Frog_jump_shadow_textures_46f260[k];
    }
}

/* FUNCTION 0x0042ee70 */
void HSUpdateFlying_42ee70(void)
{
    if (g_High_score_view_flyon_counter_4952c4 != 0)
        g_High_score_view_flyon_counter_4952c4--;
    if (g_High_score_view_flyoff_counter_bz_496850 != 0 && --g_High_score_view_flyoff_counter_bz_496850 == 0)
        g_Option_page_request_g_498500 = g_496858;
}
/* ---- Variables ---- */
#ifndef FROGGER_PORT
PTR32(MATRIX) g_495260[8];
PTR32(void) g_495280[10];
PTR32(OBJECT) g_4952b0[5];
s32 g_High_score_view_flyon_counter_4952c4;
PTR32(void) g_4952c8;
PTR32(MATRIX) g_4952d0[10];
PTR32(void) g_4952f8;
PTR32(MODEL) g_495300[30];
PTR32(void) g_495378;
PTR32(void) g_49537c;
PTR32(MATRIX) g_495380[12];
PTR32(MODEL) g_4953b0[10];
u16 g_4953e0[5];
PTR32(OBJECT) g_4953f0[30];
MATRIX g_495470;
PTR32(void) g_495490;
PTR32(void) g_495494;
PTR32(MODEL) g_495498;
s32 g_49549c;
PTR32(MATRIX) g_4954a0[32];
PTR32(OBJECT) g_495520[10];
PTR32(OBJECT) g_495548;
PTR32(void) g_495550[2];
PTR32(OBJECT) g_495560[10];
s32 g_495588;
s32 g_Frog_score_data_495590[0x3c][20];
s32 g_High_score_view_flyoff_counter_bz_496850;
PTR32(s16) g_496854;
s32 g_496858;
PTR32(void) g_496860[30];
PTR32(MATRIX) g_4968d8;
s32 g_4968dc;
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u42c050.h"
u32 g_477310[26] = {
#include "477310.h"
};
u16 g_477378[8] = {
#include "477378.h"
};
s32 g_477388[5] = {
#include "477388.h"
};
s32 g_4773a0[5] = {
#include "4773a0.h"
};
POINT_XZ g_4773b8[5] = {
#include "4773b8.h"
};
s32 g_4773e0 = {
#include "4773e0.h"
};
s32 g_4773e4 = {
#include "4773e4.h"
};
s32 g_4773e8 = {
#include "4773e8.h"
};
u32 g_4773ec[1] = {
#include "4773ec.h"
};
u32 g_4773f0 = {
#include "4773f0.h"
};
u32 g_4773f4 = {
#include "4773f4.h"
};
s32 g_4773f8 = {
#include "4773f8.h"
};
SCORE g_hiscores_477400[10] = {
#include "477400.h"
};
SCORE g_Level_high_scores_4774c8[180] = {
#include "4774c8.h"
};
PTR32(void) g_4782d8 = {
#include "4782d8.h"
};
s32 g_4782dc = {
#include "4782dc.h"
};
#endif
