/* FROGGER.EXE, functions 0x40e870 to 0x4118c0. */
#include <stddef.h>
#include "frogger.h"

/* 0x5c-byte entries in tables ending with id -1. */
typedef struct ZONE {
    s32 id;
    u32 field_04[2];
    s32 group;
    u32 field_10;
    u32 field_14;
    u32 field_18[6];
    s32 flags;
    PTR32(u8) field_34;
    PTR32(u8) field_38;
    u32 field_3c;
    PTR32(u8) field_40;
    u32 field_44[3];
    s32 field_50;
    s32 field_54;
    s32 field_58;
} ZONE;

typedef struct SVEC {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} SVEC;

typedef struct OBJ_410970 {
    u16 field_00[6];
    u16 field_0c;
    u8 field_0e[0x7a];
    PTR32(u8) field_88;
    u8 field_8c[8];
    s16 field_94;
} OBJ_410970;

/* Quad face: four vertex indices, a normal index and a color. */
typedef struct FACE_40fda0 {
    s16 v[4];
    s16 n;
    s16 field_0a;
    u8 field_0c[12];
    u8 rgb[3];
    u8 pad;
} FACE_40fda0;

/* A six-faced box model, 0x168 bytes. */
typedef struct MODEL_40fda0 {
    u32 field_00;
    s32 size;
    s32 field_08;
    s32 field_0c;
    s16 field_10;
    s16 field_12;
    s16 field_14;
    s16 field_16;
    s16 field_18;
    s16 field_1a;
    PTR32(void) field_1c;
    PTR32(void) field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2c[4];
    PTR32(void) field_3c;
    PTR32(void) field_40;
    PTR32(void) field_44;
    s32 field_48;
    SVEC vert[8];
    SVEC normal[6];
    s16 type;
    s16 count;
    FACE_40fda0 face[6];
} MODEL_40fda0;

/* 0x30-byte screen polygons, ten per player. */
typedef struct POLY_40f530 {
    u32 field_00[4];
    u32 xy0;
    u8 uv0[2];
    u16 field_16;
    u32 xy1;
    u8 uv1[2];
    u16 field_1e;
    u32 xy2;
    u8 uv2[2];
    u16 field_26;
    u32 xy3;
    u8 uv3[2];
    u16 field_2e;
} POLY_40f530;

/* Texture corners and pages. */
typedef struct TEXINFO_40ec10 {
    u8 u0, v0;
    u16 clut;
    u8 u1, v1;
    u16 tpage;
    u8 u2, v2;
    u8 u3, v3;
} TEXINFO_40ec10;

typedef struct VEC {
    s32 x;
    s32 y;
    s32 z;
    s32 pad;
} VEC;

typedef struct PAD_410970 {    /* an input slot: SLOT_499FC0 in u44fd00.c */
    u8 field_00[0x40];
    __int64 flags;
    __int64 field_48;
    u8 field_50[0x140];
} PAD_410970;

typedef char check_pad_410970[sizeof(PAD_410970) == 0x190 ? 1 : -1];

typedef struct FRAME_410970 {
    u8 field_00[0xc];
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} FRAME_410970;

typedef struct SPRITE_410970 {
    u8 field_00[0x18];
    s16 field_18;
} SPRITE_410970;

/* 0x30-byte textured quads, one row of six per wall. */
typedef struct QUAD_410d90 {
    u32 field_00[2];
    u32 field_08;
    u32 field_0c[2];
    u8 field_14[2];
    u8 field_16[6];
    u8 field_1c[2];
    u8 field_1e[6];
    u8 field_24[2];
    u8 field_26[6];
    u8 field_2c[2];
    u8 field_2e[2];
} QUAD_410d90;

typedef struct TEX_410d90 {
    u8 field_00[4];
    u8 field_04[2];
    u8 field_06[2];
    u8 field_08[2];
    u16 field_0a;
    u8 field_0c[2];
    u8 field_0e[2];
} TEX_410d90;

typedef struct MATRIX_410d90 {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX_410d90;

#define LERP(from, to, t) (((to) - (from)) * (t) / 0x2000 + (from))

typedef struct VIEW_RECT {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} VIEW_RECT;

void *SelectGetLevelPointer_40ebb0(s32 id);
s32 MNHost_41b300(void);
void Func_439c10(s32 a);
void Func_439cd0(s32 a);
void SelectSetLevelFlags_40eaa0(s32 id, s32 flags);
void *MRAllocMem_446c60(u32 size, const char *name);
void *Func_40e410(s16 a, s16 b, void *c, void *d, void *e);
s32 MNIsNetGameRunning_41b2d0(void);
u8 *MRCreate2DSprite_453f50(s16 x, s16 y, void *c, u8 *image, s32 e);
void Func_40d2f0(void);
void MRUpdateFrames_458590(void);
void MRUpdateViewportRenderMatrices_44e9c0(void);
void HSDeinitialiseWater_42dce0(void);
void HSInitialiseWater_42d5a0(void *a, void *b);
void StopLoadingSfxLoop_40e860(void);
void SelectCreateScene_40fb60(void);
void SelectLevelCreateBG_4113b0(void);
void Func_4118c0(void);
void MRChangeSprite_454160(void *o, void *data);
void Func_40e3f0(void *o);
void SelectCreateMOF_40fda0(MODEL_40fda0 *m, ZONE *z);
void InitialiseSync_438970(void);
void Func_423920(s32 id, const char *path);
void LoadOptionsResources_445a70(void);
void *MRAllocateTextArea_459680(s32 a, void *b, void *c, s32 d, s16 x, s16 y, s16 w, s32 h);
void SendSync_438940(void);
void Func_4300a0(s32 a, s32 b);
void Func_40d320(void);
void Func_4426f0(s32 a);
s32 MRLoadResource_459120(s32 a);
void MRUnloadResource_459480(s32 a);
void Func_45a870(void);
void MRFreeMem_446e00(void *memory);
void MRKill2DSprite_454080(void *p);
void MRProcessResource_4593a0(s32 a);
void Func_4300e0(void);
void MRFreeTextArea_459990(void *p);
void MRDetachFrameFromObject_458480(void *p);
void MRRemoveLightInstanceFromViewportPhysically_44e210(void *a, void *b);
void MRKillFrame_458560(void *p);
void OptionsTidyMemory_445a40(s32 a);
void MRKillAllOTs_44cfd0(void);
void InitialiseOptionsCamera_445c70(void);
void OptionsCameraSnapToOptions_445da0(void);
void HSUpdateScrollyCamera_42e790(void);
void Func_43ef40(s32 a);
void Func_443360(void);
void SelectLevelKillBG_411840(void);
void SelectUpdateGlowyColours_40fa10(void);
void SelectUpdateLevelSlide_410850(void);
void Func_44ce30(u8 *list, u8 *poly);
void SelectLevelUpdateBG_411670(void);
void Func_447660(SVEC *in, void *out);
void Func_448600(void);
void SelectUpdate_MODE_SHOW_LEVEL_INFO_410970(void);
s32 CheckForNetworkSync_4389b0(void);
void Func_43ab80(void);
void HSUpdateWater_42d8c0(void);
void SelectUpdate_MODE_SELECTING_410260(void);
void Func_438430(s32 a, s32 b, s32 c);
s32 Func_442c90(s32 a, s32 b);
void MRUpdateFrameLWTransform_4586f0(void *frame);
void MRReadInput_450da0(void);
void MRSNDUpdateSound_44c4d0(void);
void Func_4432b0(s32 a, s32 b);
void Func_42d970(void);
void Func_448860(void);
int abs(int v);
void *MRCreateFrame_4584a0(VEC *pos, SVEC *rot, s32 c);
void MRPointMatrixAtVector_4587d0(void *m, VEC *pos, void *c);
void *MRCreateLight_458830(s32 kind, u32 color, void *frame, s32 d);
void *MRAddObjectToViewport_44de00(void *a, void *b, s32 c);
void *MRCreateMesh_457be0(void *model, void *frame, s32 a, s32 b);
void *MRCreateOT_44ce90(s32 a, s32 b, void *frame);

/* Builds the box model of a zone and its quads. */

void MRWritePartPrimCodes_44ed10(void *p, s32 a);
void MRBuildText_4599e0(void *a, void *b, s32 c);
s32 MRSNDPlaySound_44c290(s32 id, s16 *pos, s32 a, s32 b);
s32 SelectFindTarget_4108f0(s32 forward);
void SelectEnableSpinMOF_410d90(ZONE *z);
void SendGenericMessage_438a50(s32 id);
void MNCloseSession_41c300(void);
void HighScoreBuildArcadeTimeTable_42d3d0(s32 id, s32 a);
void HighScoreBuildRaceScoreTable_42d560(s32 id, s32 a);
void SelectDisableSpinMOF_4111c0(void);
void SelectUpdateInterpolation_4111e0(void);
s32 Func_439c50(void);
void SendOptionsStartGame_4388e0(s32 id, s32 a, s32 b);
void Func_447000(VEC *in, VEC *out);
void Func_4472c0(VEC *a, VEC *b, VEC *out);
void Func_447480(void *m, SVEC *in, SVEC *out);
s32 Func_446ee0(s32 angle);
void Func_447500(void *m, VEC *in, VEC *out);
s32 Func_446f00(s32 angle);
int rand(void);
void InitialisePrimFree_40d380(void *p);
void MRAllocPackedResource_459520(s32 a);
void *MRGetResourceAddr_459500(s32 a);
s32 MRProcessVLO_45a8c0(s32 a, void *b);
void MRFreePackedResource_4595f0(s32 a);

extern TEXINFO_40ec10 g_493cf4;
extern POLY_40f530 g_497f40[];
extern PTR32(OBJ_410970) g_4983d4;
extern PAD_410970 g_slots_499fc0[4];
extern MATRIX_410d90 g_4ab6e0;
extern s32 g_Frog_input_ports_46f198;
extern s32 g_46f87c;
extern s32 g_471b80;
extern u32 g_471b88[3][0x19];    /* 3 text lines: TEXT_LINE in u42c050.c; the element type here is a placeholder */
extern ZONE g_Sel_arcade_levels_471cb8[];
extern ZONE g_Sel_race_levels_4728f0[];
extern u32 g_472b18;
extern s32 g_472b20[];
extern s32 g_472b48;
extern s32 g_474dc4;
extern s32 g_music_track_4750c8;
extern VEC g_Null_vector_475768;
extern SVEC g_475778;
extern s32 volatile g_timer_half_ticks_47591c;
extern s32 g_475944;
extern s32 g_4773f8;
extern u8 g_Game_y_axis_pos_478580;
extern u32 g_47d070;
extern s32 g_484768[];
extern PTR32(u8) g_484780[];
extern s32 g_4853e8[];
extern s32 g_485450;
extern s32 g_485460;
extern PTR32(u32) g_48871c;
extern PTR32(u32) g_488720;
extern PTR32(u8) g_MRDisplay_ptr_488980;
extern u8 g_48a840;
extern s32 g_48a99c;
extern s32 g_48abe0;
extern s32 g_48ac18;
extern u8 g_48cdf0[0x100];
extern s32 g_Map_mof_index_48d330;
extern u8 g_4912b0[];
extern u8 g_491f60[];

extern u8 g_492ad0[], g_492df0[], g_48dd80[], g_492da0[], g_48f080[], g_48f470[],
    g_490390[], g_490c30[];

extern s32 g_multiplayer_494760;
extern s32 g_Game_map_494768;
extern s32 g_49476c;
extern u32 g_Game_flags_494774;
extern s32 g_495098;
extern s32 g_49509c;
extern u32 g_495124;
extern u32 g_player_count_495180;
extern VIEW_RECT g_view_4951a0;
extern s32 g_Game_display_width_a_4951c8;
extern u32 g_Gold_frogs_496d68;
extern s32 g_497e78;
extern PTR32(void) g_497e7c;
extern u32 g_497e80;
extern PTR32(ZONE) g_Sel_level_ptr_497e84;
extern s32 g_497e88;
extern PTR32(void) g_497e8c;
extern PTR32(void) g_497e90;
extern PTR32(void) g_497e94;
extern s32 g_497e98;
extern PTR32(void) g_497e9c;
extern s32 g_497ea0;
extern s32 g_497ea4;
extern PTR32(ZONE) g_498404;
extern s32 g_497ea8;
extern VEC g_497eb0;
extern PTR32(ZONE) g_497ec0;
extern s32 g_497ec4;
extern s32 g_497ec8;
extern s32 g_497ecc;
extern PTR32(void) g_497ed0;
extern PTR32(void) g_497ed4;
extern PTR32(void) g_497ed8;
extern PTR32(void) g_497edc;
extern PTR32(void) g_497ee0;
extern s32 g_497ee4;
extern PTR32(void) g_497ee8;
extern PTR32(void) g_497eec;
extern PTR32(void) g_497ef0;
extern VEC g_497f00;
extern PTR32(void) g_497f10;
extern PTR32(void) g_497f18[2];
extern s32 g_497f20;
extern PTR32(u8) g_497f24;
extern SVEC g_497f28;
extern s32 g_497f30;
extern s32 g_497f34;
extern s32 g_498300;
extern s32 g_498304;
extern s32 g_498308;
extern s32 g_49830c;

/* Word pairs; light k uses the four pairs from pair 2 * k on. */
extern u32 g_498310[24][2]; /* guess (the number): 20 are used; the size comes from the next variable */
extern s32 g_4983d0;
extern SVEC g_4983d8;
extern s32 g_4983e0;
extern s32 g_4983e4;
extern s32 g_4983e8;
extern s32 g_4983ec;
extern s32 g_4983f0;
extern PTR32(void) g_4983f4;
extern PTR32(void) g_4983f8;
extern PTR32(void) g_4983fc;
extern PTR32(u8) g_498400;
extern ZONE g_498410;
extern s32 g_49846c;
extern s32 g_498470;
extern SVEC g_498478;
extern u8 g_pulse_rgb_498480[3];
extern s32 g_pulse_step_498484;
extern SVEC g_498488;
extern s32 g_498490;
extern PTR32(void) g_498494;
extern s32 g_498498;
extern s32 g_49849c;
extern SVEC g_4984a0;
extern VEC g_4984b0;
extern PTR32(void) g_4984c0;
extern PTR32(void) g_4984c4;
extern PTR32(void) g_4984c8;
extern s32 g_4984cc;
extern SVEC g_4984d0;
extern PTR32(void) g_Option_viewport_ptr_b_4984e0;
extern s32 g_4984e4;
extern s32 g_Option_page_request_g_498500;
extern s32 g_4985bc;
extern s32 g_498610;
extern s32 g_498620[];
extern s32 g_MRFrame_index_49aaa0;
extern PTR32(u8) g_4ab700;

void SelectLevelInit_40e870(void);
u32 SelectGetLevelFlags_40eb10(s32 id);
void SelectLevelStartup_40ec10(void);
void SelectLevelShutdown_40f260(void);
void SelectLevelUpdate_40f530(void);
void SelectUpdateLevelZ_4107d0(ZONE *z);
void SelectLevelCollectGoldFrog_411850(void);

/* FUNCTION 0x0040e870 */
void SelectLevelInit_40e870(void)
{
    ZONE *next;
    ZONE *z;
    s32 pos;
    s32 last;

    pos = 0;
    z = g_Sel_arcade_levels_471cb8;
    while (z->id != -1) {
        z->field_54 = 0xf0 / z->field_14;
        z->field_58 = pos;
        pos += 0xf0 / z->field_14;
        next = z + 1;
        if (next->id != -1)
            pos += 0xf0 / next->field_14;
        z->flags = 0;
        z = next;
    }
    last = z[-1].field_58;
    for (z = g_Sel_arcade_levels_471cb8; z->id != -1; z++)
        z->field_58 -= last;
    pos = 0;
    z = g_Sel_race_levels_4728f0;
    while (z->id != -1) {
        z->field_54 = 0xf0 / z->field_14;
        z->field_58 = pos;
        pos += 0xf0 / z->field_14;
        next = z + 1;
        if (next->id != -1)
            pos += 0xf0 / next->field_14;
        z->flags = 0;
        z = next;
    }
    last = z[-1].field_58;
    for (z = g_Sel_race_levels_4728f0; z->id != -1; z++)
        z->field_58 -= last;
    SelectSetLevelFlags_40eaa0(0x18, 6);
    SelectSetLevelFlags_40eaa0(0x30, 6);
    SelectSetLevelFlags_40eaa0(0xc, 6);
    SelectSetLevelFlags_40eaa0(0x36, 6);
    SelectSetLevelFlags_40eaa0(0x19, 4);
    SelectSetLevelFlags_40eaa0(0x1a, 4);
    SelectSetLevelFlags_40eaa0(0x1b, 4);
    SelectSetLevelFlags_40eaa0(0x1c, 4);
    SelectSetLevelFlags_40eaa0(0x31, 4);
    SelectSetLevelFlags_40eaa0(0x32, 4);
    SelectSetLevelFlags_40eaa0(0x33, 4);
    SelectSetLevelFlags_40eaa0(0x34, 4);
    SelectSetLevelFlags_40eaa0(0xd, 4);
    SelectSetLevelFlags_40eaa0(0x37, 4);
    SelectSetLevelFlags_40eaa0(0x38, 4);
    SelectSetLevelFlags_40eaa0(0x1d, 6);
    SelectSetLevelFlags_40eaa0(0x35, 6);
    SelectSetLevelFlags_40eaa0(0x11, 6);
    SelectSetLevelFlags_40eaa0(0x3b, 6);
    SelectSetLevelFlags_40eaa0(0x17, 6);
    g_498494 = SelectGetLevelPointer_40ebb0(0x18);
    g_497f10 = SelectGetLevelPointer_40ebb0(0x1d);
    if (g_multiplayer_494760 != 0) {
        if (MNHost_41b300() != 0) {
            Func_439c10(0x10);
            return;
        }
        Func_439cd0(0x10);
    }
}

/* FUNCTION 0x0040eaa0 */
void SelectSetLevelFlags_40eaa0(s32 id, s32 flags)
{
    ZONE *z;

    if (id == 5 || id == 0xb || id == 0x11 || id == 0x17 || id == 0x1d ||
        id == 0x23 || id == 0x29 || id == 0x2f || id == 0x35 || id == 0x3b)
        z = g_Sel_race_levels_4728f0;
    else
        z = g_Sel_arcade_levels_471cb8;
    if (z->id != -1) {
        while (z->id != id) {
            z++;
            if (z->id == -1)
                return;
        }
        z->flags = flags;
    }
}

/* FUNCTION 0x0040eb10 */
u32 SelectGetLevelFlags_40eb10(s32 id)
{
    ZONE *z;

    if (id == 5 || id == 0xb || id == 0x11 || id == 0x17 || id == 0x1d ||
        id == 0x23 || id == 0x29 || id == 0x2f || id == 0x35 || id == 0x3b)
        z = g_Sel_race_levels_4728f0;
    else
        z = g_Sel_arcade_levels_471cb8;
    for (; z->id != -1; z++) {
        if (z->id == id)
            return z->flags;
    }
    if (id == 0x12 || id == 0x13) {
        for (z = g_Sel_arcade_levels_471cb8; (id = z->id) != -1; z++) {
            if (z->id == 0x12 || z->id == 0x13)
                return z->flags;
        }
    }
    return id;
}

/* FUNCTION 0x0040ebb0 */
void *SelectGetLevelPointer_40ebb0(s32 id)
{
    ZONE *z;

    if (id == 5 || id == 0xb || id == 0x11 || id == 0x17 || id == 0x1d ||
        id == 0x23 || id == 0x29 || id == 0x2f || id == 0x35 || id == 0x3b)
        z = g_Sel_race_levels_4728f0;
    else
        z = g_Sel_arcade_levels_471cb8;
    for (; z->id != -1; z++) {
        if (z->id == id)
            return z;
    }
    return z;
}

/* FUNCTION 0x0040ec10 */
void SelectLevelStartup_40ec10(void)
{
    SVEC *v;
    ZONE *z;
    s32 n;
    s32 j;
    u32 tpage;
    u32 *row;
    s32 key;
    u32 *q;
    MODEL_40fda0 *m;
    u8 *info;

    g_Map_mof_index_48d330 = 0;
    if (g_46f87c == 0 && g_4984e4 != 0x16)
        Func_40d2f0();
    if (MNIsNetGameRunning_41b2d0() != 0)
        InitialiseSync_438970();
    if (g_player_count_495180 > 1) {
        if (MNIsNetGameRunning_41b2d0() != 0) {
            if (MNHost_41b300() != 0)
                g_4984cc = g_498620[g_498610 * 3 + 1];
            else
                g_4984cc = -1;
        } else {
            g_4984cc = g_498620[g_48ac18 * 3 + 1];
        }
    } else {
        g_4984cc = g_Frog_input_ports_46f198;
    }
    if (g_music_track_4750c8 != 0x5e)
        Func_423920(0x5e, "winmaps\\options.pal");
    LoadOptionsResources_445a70();
    Func_4118c0();
    HSDeinitialiseWater_42dce0();
    if (g_49476c == 1)
        HSInitialiseWater_42d5a0(g_491f60, g_4912b0);
    g_497e98 = 0;
    if (g_49830c == 0) {
        g_Sel_level_ptr_497e84 = g_Sel_arcade_levels_471cb8;
        g_497ec0 = g_498494;
        g_498404 = g_498494;
    } else {
        g_497ec0 = g_497f10;
        g_498404 = g_498494;
        g_Sel_level_ptr_497e84 = g_Sel_race_levels_4728f0;
    }
    z = g_Sel_level_ptr_497e84;
    n = 0;
    for (; z->id != -1; z++)
        n++;
    *(s16 *)((u8 *)g_Option_viewport_ptr_b_4984e0 + 0xac) = 1000;
    SelectCreateScene_40fb60();
    g_pulse_rgb_498480[0] = 0xa0;
    g_pulse_rgb_498480[1] = 0xa0;
    g_pulse_rgb_498480[2] = 0xa0;
    g_pulse_step_498484 = -0x10;
    g_497e7c = m = (MODEL_40fda0 *)(MRAllocMem_446c60((n * 5 + 5) * 0x48, "LEVELMOFS"));
    for (z = g_Sel_level_ptr_497e84; z->id != -1; z++) {
        SelectCreateMOF_40fda0(m, z);
        m++;
    }
    SelectCreateMOF_40fda0(m, &g_498410);
    *(u16 *)(g_498410.field_38 + 10) |= 0x40;
    g_498304 = g_497ec0->field_58 + g_49846c;
    *(s32 *)(g_497f24 + 0x24) = g_497ec0->field_58 + g_49846c;
    g_497ee4 = g_Game_display_width_a_4951c8 + 0x20;
    g_497f34 = g_4983d0;
    info = (g_484780 + 255)[g_495098 * 0x172 + g_48a99c];
    g_4983fc = Func_40e410((s16)(g_Game_display_width_a_4951c8 >> 1), 0x10, PTR_OF(void *, g_4985bc), info, 0);
    ((u8 *)g_4983fc)[0x10] = 0x80;
    ((u8 *)g_4983fc)[0x11] = 0x80;
    ((u8 *)g_4983fc)[0x12] = 0x80;
    if (g_4984e4 == 0x16 && g_4773f8 == 1)
        ((u8 *)g_4983fc)[0xc] |= 1;
    if (g_49849c == 1 || g_49830c == 1)
        info = (g_484780 + 55)[g_495098 * 0x172 + g_48a99c];
    else
        info = (g_484780 + 75)[g_495098 * 0x172 + g_48a99c];
    if (MNIsNetGameRunning_41b2d0() == 0 || MNHost_41b300() != 0) {
        g_497e9c = MRCreate2DSprite_453f50((s16)g_498498 - info[2] * (s16)g_475944 + (s16)g_4983d0, (s16)g_497ecc, PTR_OF(void *, g_4985bc), info, 0);
        Func_40e3f0(g_497e9c);
        if (g_49509c == 1)
            ((OBJ_410970 *)g_497e9c)->field_94 += 0x20;
    } else {
        g_497e9c = 0;
    }
    g_4983d4->field_94 = (s16)g_497ee4;
    *(s16 *)((u8 *)g_4983d4 + 0x96) = (s16)g_498300;
    MRChangeSprite_454160(g_4983d4, info);
    g_4983d4->field_0c &= ~1;
    ((u8 *)g_4983d4)[0x10] = 0x80;
    ((u8 *)g_4983d4)[0x11] = 0x80;
    ((u8 *)g_4983d4)[0x12] = 0x80;
    g_4984c0 = MRAllocateTextArea_459680(0, 0, PTR_OF(void *, g_4985bc), 0x20, (s16)g_497ee4, (s16)g_4983f0, (s16)g_498498, 0x10);
    g_4984c4 = MRAllocateTextArea_459680(0, 0, PTR_OF(void *, g_4985bc), 0x20, (s16)g_497ee4, (s16)g_4983ec, (s16)g_498498, 0x10);
    g_4984c8 = MRAllocateTextArea_459680(0, 0, PTR_OF(void *, g_4985bc), 0x20, (s16)g_497ee4, (s16)g_4983e8, (s16)g_498498, 0x10);
    StopLoadingSfxLoop_40e860();
    g_4983d4->field_0c |= 1;
    SendSync_438940();
    if (g_485450 == 0)
        Func_4300a0(0xd, 1);
    /* row walks the polygons' word 3; both players' copies sit ten polygons apart. */
    tpage = g_493cf4.tpage;
    for (row = &g_497f40[0].field_00[3]; row < &g_497f40[10].field_00[3]; row += 12) {
        q = row;
        j = 2;
        do {
            q[0] = g_472b18;
            { u8 u0 = g_493cf4.u0;
            q[-2] = 0x20003;
            *(u16 *)((u8 *)q + 0xa) = 1;
            *(u16 *)((u8 *)q + 0x12) = 1;
            *(u16 *)((u8 *)q + 0x1a) = 1;
            *(u16 *)((u8 *)q + 0x22) = 1;
            ((u8 *)q)[8] = u0; }
            ((u8 *)q)[9] = g_493cf4.v0;
            ((u8 *)q)[0x10] = g_493cf4.u1;
            ((u8 *)q)[0x11] = g_493cf4.v1;
            ((u8 *)q)[0x18] = g_493cf4.u2;
            ((u8 *)q)[0x19] = g_493cf4.v2;
            ((u8 *)q)[0x20] = g_493cf4.u3;
            ((u8 *)q)[0x21] = g_493cf4.v3;
            q[-1] = tpage;
            q += 0x78;
        } while (--j);

    }
    m = g_497e7c;
    z = g_Sel_arcade_levels_471cb8;
    key = g_Sel_arcade_levels_471cb8[0].field_04[0];
    v = (SVEC *)g_498310;
    do {
        v[0].x = m->vert[4].x - 0xa00;
        v[0].y = m->vert[4].y;
        v[0].z = m->vert[4].z - 0xa00;
        v[1].x = m->vert[0].x - 0xa00;
        v[1].y = m->vert[0].y;
        v[1].z = m->vert[0].z - 0xa00;
        do {
            z++;
            m++;
        } while (z->field_04[0] == key);
        key = z->field_04[0];
        v += 2;
    } while (v < (SVEC *)g_498310 + 18);
    m--;
    ((SVEC *)g_498310)[18].x = m->vert[6].x - 0xa00;
    ((SVEC *)g_498310)[18].y = m->vert[6].y;
    ((SVEC *)g_498310)[18].z = m->vert[6].z - 0xa00;
    ((SVEC *)g_498310)[19].x = m->vert[2].x - 0xa00;
    ((SVEC *)g_498310)[19].y = m->vert[2].y;
    ((SVEC *)g_498310)[19].z = m->vert[2].z - 0xa00;
    if (g_49476c != 1)
        SelectLevelCreateBG_4113b0();
    MRUpdateFrames_458590();
    MRUpdateViewportRenderMatrices_44e9c0();
    if (g_4984e4 != 0x16)
        Func_40d320();
    if (MNIsNetGameRunning_41b2d0() != 0)
        Func_4426f0(1);
}

/* FUNCTION 0x0040f260 */
void SelectLevelShutdown_40f260(void)
{
    ZONE *z;

    if (g_4984e4 != 0x16)
        Func_40d2f0();
    if (g_485450 == 0)
        Func_4300e0();
    MRFreeTextArea_459990(g_4984c8);
    MRFreeTextArea_459990(g_4984c4);
    MRFreeTextArea_459990(g_4984c0);
    if (g_497e9c != 0)
        MRKill2DSprite_454080(g_497e9c);
    MRKill2DSprite_454080(g_4983fc);
    for (z = g_Sel_level_ptr_497e84; z->id != -1; z++) {
        MRDetachFrameFromObject_458480(z->field_38);
        *(u16 *)(z->field_38 + 10) |= 0x100;
    }
    MRFreeMem_446e00(g_497e7c);
    MRRemoveLightInstanceFromViewportPhysically_44e210(g_497eec, g_Option_viewport_ptr_b_4984e0);
    MRRemoveLightInstanceFromViewportPhysically_44e210(g_497ef0, g_Option_viewport_ptr_b_4984e0);
    MRRemoveLightInstanceFromViewportPhysically_44e210(g_497ee8, g_Option_viewport_ptr_b_4984e0);
    MRRemoveLightInstanceFromViewportPhysically_44e210(g_497ee0, g_Option_viewport_ptr_b_4984e0);
    MRKillFrame_458560(g_497e90);
    MRKillFrame_458560(g_497e94);
    MRKillFrame_458560(g_497e8c);
    MRDetachFrameFromObject_458480(g_498410.field_38);
    g_498410.field_38[0xb] |= 1;
    MRKillFrame_458560(g_4983f4);
    MRKillFrame_458560(g_4983f8);
    MRKillFrame_458560(g_497f24);
    if (g_49830c == 0)
        g_Game_map_494768 = *(s32 *)g_498494;
    else
        g_Game_map_494768 = *(s32 *)g_497f10;
    OptionsTidyMemory_445a40(0);
    MRKillAllOTs_44cfd0();
    InitialiseOptionsCamera_445c70();
    if (g_Option_page_request_g_498500 == 9) {
        OptionsCameraSnapToOptions_445da0();
        HSUpdateScrollyCamera_42e790();
        MRUpdateFrames_458590();
        MRUpdateViewportRenderMatrices_44e9c0();
        g_48abe0 = 0;
    }
    g_485460 = 1;
    MRLoadResource_459120(g_4853e8[g_48a99c]);
    MRProcessResource_4593a0(g_4853e8[g_48a99c]);
    MRUnloadResource_459480(g_4853e8[g_48a99c]);
    if (g_Game_flags_494774 & 0x2000)
        Func_43ef40(0);
    else
        Func_43ef40(1);
    MRLoadResource_459120(5);
    MRProcessResource_4593a0(5);
    MRUnloadResource_459480(5);
    MRLoadResource_459120(g_484768[g_48a99c]);
    MRProcessResource_4593a0(g_484768[g_48a99c]);
    MRUnloadResource_459480(g_484768[g_48a99c]);
    if (g_49476c == 1)
        HSDeinitialiseWater_42dce0();
    else
        SelectLevelKillBG_411840();
    Func_45a870();
    HSInitialiseWater_42d5a0(g_491f60, g_4912b0);
    if (MNIsNetGameRunning_41b2d0() != 0)
        Func_443360();
}

/* FUNCTION 0x0040f530 */
void SelectLevelUpdate_40f530(void)
{
    s32 n;
    u32 i;
    s32 k;
    SVEC v;

    if (MNIsNetGameRunning_41b2d0() != 0 && CheckForNetworkSync_4389b0() == 0)
        return;
    n = g_timer_half_ticks_47591c;
    if (!n) {
        while (!g_timer_half_ticks_47591c)
            ;
        n = g_timer_half_ticks_47591c;
    }
    g_timer_half_ticks_47591c = 0;
    if (n > 2)
        n = 2;
    do {
        Func_43ab80();
        if (g_49476c == 1)
            HSUpdateWater_42d8c0();
        SelectUpdateLevelSlide_410850();
        switch (g_497e98) {
        case 0:
            SelectUpdateGlowyColours_40fa10();
            if (MNIsNetGameRunning_41b2d0() == 0) {
                SelectUpdate_MODE_SELECTING_410260();
            } else if (MNHost_41b300() != 0 && g_472b48 == 0) {
                SelectUpdate_MODE_SELECTING_410260();
                Func_438430(g_498304, g_497e98, g_498490);
            }
            break;
        case 1:
            SelectUpdateGlowyColours_40fa10();
            if (MNIsNetGameRunning_41b2d0() == 0) {
                SelectUpdate_MODE_SHOW_LEVEL_INFO_410970();
            } else if (MNHost_41b300() != 0 && g_472b48 == 0) {
                SelectUpdate_MODE_SHOW_LEVEL_INFO_410970();
                Func_438430(g_498304, g_497e98, g_498490);
            }
            break;
        case 2:
            g_497e98 = 3;
            g_497f20 = 0;
        case 3:
            g_497f20++;
            if ((u32)g_497f20 <= 0x20) {
                *(s16 *)((u8 *)g_4983fc + 0x96) -= 8;
                if (g_497e9c != 0)
                    *(s16 *)((u8 *)g_497e9c + 0x96) += 8;
                if (g_49509c == 1)
                    k = (g_Game_display_width_a_4951c8 >> 1) - (&g_4983d4->field_88)[g_MRFrame_index_49aaa0][2];
                else
                    k = (g_Game_display_width_a_4951c8 >> 1) - ((&g_4983d4->field_88)[g_MRFrame_index_49aaa0][2] >> 1);
                {
                    u32 d = 0x21 - g_497f20;
                    g_4983d4->field_94 -= (u32)(g_4983d4->field_94 - k) / d;
                }
            } else {
                g_Option_page_request_g_498500 = 0x1a;
            }
        }
        if (MNIsNetGameRunning_41b2d0() != 0) {
            g_472b48 = Func_442c90(g_472b48, 1);
            if (g_472b48 == 0 && (g_48cdf0[0x14] & 2)) {
                g_472b48 = 1;
                g_48a840 = 0;
            }
        }
        MRUpdateFrameLWTransform_4586f0(g_497f24);
        if (n > 1) {
            MRReadInput_450da0();
            MRSNDUpdateSound_44c4d0();
        }
    } while (--n);
    if (MNIsNetGameRunning_41b2d0() != 0)
        Func_4432b0(g_472b48, 1);
    if (g_49476c == 1)
        Func_42d970();
    else
        SelectLevelUpdateBG_411670();
    g_488720[0x18] = *(u16 *)((u8 *)g_Option_viewport_ptr_b_4984e0 + 0x3c) << 16;
    g_488720[0x19] = *(u16 *)((u8 *)g_Option_viewport_ptr_b_4984e0 + 0x3e) << 16;
    if (g_49830c == 0) {
        MRUpdateViewportRenderMatrices_44e9c0();
        v.x = -*(s32 *)(g_497f24 + 0x20);
        v.y = -*(s32 *)(g_497f24 + 0x24);
        v.z = -*(s32 *)(g_497f24 + 0x28);
        g_488720[0] = *(u32 *)((u8 *)g_Option_viewport_ptr_b_4984e0 + 0x8c);
        g_488720[1] = *(u32 *)((u8 *)g_Option_viewport_ptr_b_4984e0 + 0x90);
        g_488720[2] = *(u32 *)((u8 *)g_Option_viewport_ptr_b_4984e0 + 0x94);
        g_488720[3] = *(u32 *)((u8 *)g_Option_viewport_ptr_b_4984e0 + 0x98);
        g_488720[4] = *(u32 *)((u8 *)g_Option_viewport_ptr_b_4984e0 + 0x9c);
        Func_447660(&v, g_4ab700 + 0x14);
        g_488720[5] = *(u32 *)(g_4ab700 + 0x14);
        g_488720[6] = *(u32 *)(g_4ab700 + 0x18);
        g_488720[7] = *(u32 *)(g_4ab700 + 0x1c);
        for (i = 0; i < 10; i++) {
            if (g_Gold_frogs_496d68 & (1 << (i + 1))) {
                k = g_472b20[i] * 2;
                g_48871c[0] = g_498310[k][0];
                g_48871c[1] = g_498310[k][1];
                g_48871c[2] = g_498310[k + 1][0];
                g_48871c[3] = g_498310[k + 1][1];
                g_48871c[4] = g_498310[k + 2][0];
                g_48871c[5] = g_498310[k + 2][1];
                Func_448860();
                g_497f40[i + g_MRFrame_index_49aaa0 * 10].xy0 = g_48871c[0xc];
                g_497f40[i + g_MRFrame_index_49aaa0 * 10].xy1 = g_48871c[0xd];
                g_497f40[i + g_MRFrame_index_49aaa0 * 10].xy2 = g_48871c[0xe];
                g_48871c[0] = g_498310[k + 3][0];
                g_48871c[1] = g_498310[k + 3][1];
                Func_448600();
                g_497f40[i + g_MRFrame_index_49aaa0 * 10].xy3 = g_48871c[0xe];
                Func_44ce30(*(PTR32(u8) *)((u8 *)g_Option_viewport_ptr_b_4984e0 + 0x64) + 0xc, (u8 *)&g_497f40[i + g_MRFrame_index_49aaa0 * 10]);
            }
        }
    }
}

/* FUNCTION 0x0040fa10 */
void SelectUpdateGlowyColours_40fa10(void)
{
    s32 j;
    u32 flags;
    ZONE *z;

    if (g_471b80 == 4 && g_497e98 != 3 && g_pulse_rgb_498480[0] <= 0xa0) {
        if (g_pulse_rgb_498480[0] < 0x60)
            g_pulse_step_498484 = abs(g_pulse_step_498484);
    } else {
        g_pulse_step_498484 = -abs(g_pulse_step_498484);
    }
    if (g_pulse_rgb_498480[0] >= 0x40 || g_pulse_rgb_498480[0] >= 0x60) {
        g_pulse_rgb_498480[0] += g_pulse_step_498484;
        g_pulse_rgb_498480[1] += g_pulse_step_498484;
        g_pulse_rgb_498480[2] += g_pulse_step_498484;
    }
    for (z = g_Sel_level_ptr_497e84; z->id != -1; z++) {
        for (j = 0; j < 0xa8; j += 0x1c) {
            flags = z->flags;
            if (!(flags & 2) || (flags & 1) || g_498404->group != z->group) {
                if (!(flags & 4) | (flags & 1)) {
                    z->field_34[0xd8 + j] = 0x80;
                    z->field_34[0xd9 + j] = 0x80;
                    z->field_34[0xda + j] = 0x80;
                } else {
                    z->field_34[0xd8 + j] = 0x40;
                    z->field_34[0xd9 + j] = 0x40;
                    z->field_34[0xda + j] = 0x40;
                }
            } else {
                z->field_34[0xd8 + j] = g_pulse_rgb_498480[0];
                z->field_34[0xd9 + j] = g_pulse_rgb_498480[1];
                z->field_34[0xda + j] = g_pulse_rgb_498480[2];
            }
        }
    }
}

/* FUNCTION 0x0040fb60 */
void SelectCreateScene_40fb60(void)
{
    SVEC rot;
    VEC pos;
    VEC at;

    pos.x = -0xa00;
    pos.z = -0xa00;
    pos.y = 0;
    g_4983f8 = MRCreateFrame_4584a0(&pos, &g_475778, 0);
    g_4983f4 = MRCreateFrame_4584a0(&pos, &g_475778, 0);
    at.x = pos.x - 0x1000;
    at.y = pos.y - 0x1800;
    at.z = pos.z - 0x1800;
    g_497f24 = MRCreateFrame_4584a0(&at, &g_475778, 0);
    MRPointMatrixAtVector_4587d0((s32 *)g_497f24 + 3, &pos, &g_Game_y_axis_pos_478580);
    ((s32 *)g_497f24)[8] += 0x700;
    ((s32 *)g_497f24)[9] += 0x900;
    ((s32 *)g_497f24)[10] += 0x700;
    g_49846c = ((s32 *)g_497f24)[9];
    *(PTR32(u8) *)((u8 *)g_Option_viewport_ptr_b_4984e0 + 0x68) = g_497f24;
    if (g_495124 & 4)
        g_497ed0 = MRCreateLight_458830(1, 0x404040, 0, 0x80);
    else
        g_497ed0 = MRCreateLight_458830(1, 0x808080, 0, 0x80);
    g_497ee0 = MRAddObjectToViewport_44de00(g_497ed0, g_Option_viewport_ptr_b_4984e0, 0);
    rot.x = 0;
    rot.z = 0;
    rot.y = -0x200;
    g_497e8c = MRCreateFrame_4584a0(&g_Null_vector_475768, &rot, 0);
    g_497edc = MRCreateLight_458830(2, 0x606060, g_497e8c, 0);
    g_497ee8 = MRAddObjectToViewport_44de00(g_497edc, g_Option_viewport_ptr_b_4984e0, 0);
    rot.x = 0;
    rot.z = 0;
    rot.y = 0x200;
    g_497e94 = MRCreateFrame_4584a0(&g_Null_vector_475768, &rot, 0);
    g_497ed8 = MRCreateLight_458830(2, 0x404040, g_497e94, 0);
    g_497ef0 = MRAddObjectToViewport_44de00(g_497ed8, g_Option_viewport_ptr_b_4984e0, 0);
    rot.x = 0;
    rot.y = 0;
    rot.z = 0;
    g_497e90 = MRCreateFrame_4584a0(&g_Null_vector_475768, &rot, 0);
    g_497ed4 = MRCreateLight_458830(2, 0x303030, g_497e90, 0);
    g_497eec = MRAddObjectToViewport_44de00(g_497ed4, g_Option_viewport_ptr_b_4984e0, 0);
}

/* FUNCTION 0x0040fda0 */
void SelectCreateMOF_40fda0(MODEL_40fda0 *m, ZONE *z)
{
    s32 top;
    u8 h;
    s32 k;
    s32 half;
    u8 w;
    s32 j;
    u8 *q;
    u8 *tex;
    u8 u;
    u8 v;

    m->size = 0x168;
    m->field_08 = 7;
    m->field_0c = 1;
    m->field_10 = 0;
    m->field_12 = 1;
    m->field_14 = 8;
    m->field_16 = 6;
    m->field_18 = 6;
    m->field_1a = 0;
    m->field_1c = &m->field_3c;
    m->field_20 = &m->type;
    m->field_24 = 0;
    m->field_28 = 0x120;
    m->field_2c[0] = 0;
    m->field_2c[1] = 0;
    m->field_2c[2] = 0;
    m->field_2c[3] = 0;
    m->field_3c = m->vert;
    m->field_40 = m->normal;
    m->field_44 = m->vert;
    m->field_48 = 0;
    m->type = 3;
    m->count = 6;
    if (z != &g_498410) {
        half = z->field_54;
        top = z->field_58;
    } else {
        half = 0;
        top = 0;
    }
    m->vert[0].x = -0xf0;
    m->vert[0].y = top - half;
    m->vert[0].z = -0xf0;
    m->vert[1].x = 0xf0;
    m->vert[1].y = top - half;
    m->vert[1].z = -0xf0;
    m->vert[2].x = -0xf0;
    m->vert[2].y = half + top;
    m->vert[2].z = -0xf0;
    m->vert[3].x = 0xf0;
    m->vert[3].y = half + top;
    m->vert[3].z = -0xf0;
    m->vert[4].x = -0xf0;
    m->vert[4].y = top - half;
    m->vert[4].z = 0xf0;
    m->vert[5].x = 0xf0;
    m->vert[5].y = top - half;
    m->vert[5].z = 0xf0;
    m->vert[6].x = -0xf0;
    m->vert[6].y = half + top;
    m->vert[6].z = 0xf0;
    m->vert[7].x = 0xf0;
    m->vert[7].y = half + top;
    m->vert[7].z = 0xf0;
    MRWritePartPrimCodes_44ed10(&m->field_10, 0);
    m->normal[0].x = 0;
    m->normal[0].y = 0;
    m->normal[0].z = 0x1000;
    m->face[0].v[0] = 0;
    m->face[0].v[1] = 1;
    m->face[0].v[2] = 3;
    m->face[0].v[3] = 2;
    m->face[0].n = 0;
    m->face[0].field_0a = 0;
    m->normal[1].x = 0x1000;
    m->normal[1].y = 0;
    m->normal[1].z = 0;
    m->face[1].v[0] = 4;
    m->face[1].v[1] = 0;
    m->face[1].v[2] = 2;
    m->face[1].v[3] = 6;
    m->face[1].n = 1;
    m->face[1].field_0a = 0;
    m->normal[2].x = 0;
    m->normal[2].y = 0;
    m->normal[2].z = -0x1000;
    m->face[2].v[0] = 5;
    m->face[2].v[1] = 4;
    m->face[2].v[2] = 6;
    m->face[2].v[3] = 7;
    m->face[2].n = 2;
    m->face[2].field_0a = 0;
    m->normal[3].x = -0x1000;
    m->normal[3].y = 0;
    m->normal[3].z = 0;
    m->face[3].v[0] = 1;
    m->face[3].v[1] = 5;
    m->face[3].v[2] = 7;
    m->face[3].v[3] = 3;
    m->face[3].n = 3;
    m->face[3].field_0a = 0;
    m->normal[4].x = 0;
    m->normal[4].y = 0x1000;
    m->normal[4].z = 0;
    m->face[4].v[0] = 4;
    m->face[4].v[1] = 5;
    m->face[4].v[2] = 1;
    m->face[4].v[3] = 0;
    m->face[4].n = 4;
    m->face[4].field_0a = 0;
    m->normal[5].x = 0;
    m->normal[5].y = -0x1000;
    m->normal[5].z = 0;
    m->face[5].v[0] = 6;
    m->face[5].v[1] = 2;
    m->face[5].v[2] = 3;
    m->face[5].v[3] = 7;
    m->face[5].n = 5;
    m->face[5].field_0a = 0;
    for (j = 0; j < 6; j++) {
        if (z->flags & 1) {
            m->face[j].rgb[0] = 0x80;
            m->face[j].rgb[1] = 0x80;
            m->face[j].rgb[2] = 0x80;
        } else {
            m->face[j].rgb[0] = 0x40;
            m->face[j].rgb[1] = 0x40;
            m->face[j].rgb[2] = 0x40;
        }
    }
    if (z != &g_498410) {
        z->field_40 = 0;
        z->field_38 = MRCreateMesh_457be0(m, g_4983f8, 0, 0);
    } else {
        z->field_40 = (u8 *)g_4983f4;
        z->field_38 = MRCreateMesh_457be0(m, g_4983f4, 0, 0);
    }
    z->field_34 = (u8 *)m;
    z->field_3c = ADDR32(MRAddObjectToViewport_44de00(z->field_38, g_Option_viewport_ptr_b_4984e0, 0));
    z->field_44[0] = **PTR_OF(PTR32(s32) *, (z->field_3c + 0x18));
    z->field_58 = top;
    z->field_50 = 0;
    z->field_44[1] = z->field_44[0] + 0x120;
    if (z != &g_498410) {
        if (z->flags & 4)
            tex = PTR_OF(u8 *, z->field_18[0]);
        else
            tex = PTR_OF(u8 *, z->field_18[2]);
        w = tex[2];
        u = tex[4];
        h = tex[3] / z->field_14;
        v = tex[5] + (u8)z->field_10 * h;
        for (k = 0; k < 2; k++) {
            q = PTR_OF(u8 *, z->field_44[k]);
            for (j = 0; j < 6; j++) {
                *(u32 *)(q + 8) = *(u16 *)(tex + 10);
                if (j < 4) {
                    q[0x14] = u;
                    q[0x15] = v;
                    q[0x1c] = u + w;
                    q[0x1d] = v;
                    q[0x24] = u;
                    q[0x25] = h + v;
                    q[0x2c] = u + w;
                    q[0x2d] = h + v;
                } else {
                    q[0x14] = tex[4];
                    q[0x15] = tex[5];
                    q[0x1c] = tex[8];
                    q[0x1d] = tex[9];
                    q[0x24] = tex[0xc];
                    q[0x25] = tex[0xd];
                    q[0x2c] = tex[0xe];
                    q[0x2d] = tex[0xf];
                }
                q += 0x30;
            }
        }
        z->field_44[2] = ADDR32(MRCreateOT_44ce90(2, 0xd, g_4983f8));
        if (g_49830c == 0)
            *PTR_OF(s16 *, (z->field_44[2] + 0x1c)) = (s16)z->field_58;
        else
            *PTR_OF(s16 *, (z->field_44[2] + 0x1c)) = (s16)z->field_58;
        *PTR_OF(u32 *, (z->field_3c + 0x20)) = z->field_44[2];
    }
}

/* FUNCTION 0x00410260 */
void SelectUpdate_MODE_SELECTING_410260(void)
{
    s32 hit;
    ZONE *z;
    u8 *info;

    g_497ea0 += g_498308;
    if (g_497ea0 > 0x38)
        g_497ea0 = 0x38;
    if (g_497ea0 < -0x38)
        g_497ea0 = -0x38;
    g_498304 += g_497ea0;
    hit = 0;
    if (g_471b80 & 2) {
        if (*(s32 *)(g_497f24 + 0x24) <= g_497ec8 && g_497ec8 <= g_498304) {
            hit = 1;
            g_pulse_rgb_498480[0] = 0x40;
            g_pulse_rgb_498480[1] = 0x40;
            g_pulse_rgb_498480[2] = 0x40;
        }
    } else if (g_471b80 & 1) {
        if (g_497ec8 <= *(s32 *)(g_497f24 + 0x24) && g_498304 <= g_497ec8) {
            hit = 1;
            g_pulse_rgb_498480[0] = 0x40;
            g_pulse_rgb_498480[1] = 0x40;
            g_pulse_rgb_498480[2] = 0x40;
        }
    } else if (g_471b80 == 4) {
        hit = 1;
    }
    *(s32 *)(g_497f24 + 0x24) = g_498304;
    if ((g_471b80 & 4) && g_4984cc != -1) {
        if ((g_48cdf0[0xd0] & 1) || (g_47d070 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198].field_48 & 8))) {
            if (SelectFindTarget_4108f0(1) == 1) {
                MRSNDPlaySound_44c290(6, 0, 0, 0);
                g_471b80 = 2;
                g_498308 = 4;
                hit = 0;
            }
        } else if ((g_48cdf0[0xc8] & 1) || (g_47d070 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198].field_48 & 4))) {
            if (SelectFindTarget_4108f0(0) == 1) {
                MRSNDPlaySound_44c290(6, 0, 0, 0);
                g_471b80 = 1;
                g_498308 = -4;
                hit = 0;
            }
        } else if ((g_48cdf0[0x1c] & 2) || (g_47d070 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198].flags & 0x1010))) {
            z = g_497ec0;
            if (z->field_50 == -0x1e0) {
                MRSNDPlaySound_44c290(6, 0, 0, 0);
                g_497e98 = 1;
                SelectEnableSpinMOF_410d90(z);
                MRChangeSprite_454160(g_4983d4, PTR_OF(void *, z->field_18[4]));
                Func_40e3f0(g_4983d4);
                g_4983d4->field_0c &= ~1;
                if (g_497e9c != 0) {
                    info = (g_484780 + 60)[g_495098 * 0x172 + g_48a99c];
                    MRChangeSprite_454160(g_497e9c, info);
                    ((OBJ_410970 *)g_497e9c)->field_94 = (s16)g_498498 - info[2] * (s16)g_475944 + (s16)g_4983d0;
                    Func_40e3f0(g_497e9c);
                    if (g_49509c == 1)
                        ((OBJ_410970 *)g_497e9c)->field_94 += 0x20;
                }
                if (g_49830c == 0)
                    HighScoreBuildArcadeTimeTable_42d3d0(z->id, 3);
                else
                    HighScoreBuildRaceScoreTable_42d560(z->id, 3);
                MRBuildText_4599e0(g_4984c0, g_471b88[0], 0);
                MRBuildText_4599e0(g_4984c4, g_471b88[1], 0);
                MRBuildText_4599e0(g_4984c8, g_471b88[2], 0);
                return;
            }
        } else if ((g_49830c == 1 || g_49849c == 1)
                   && ((g_47d070 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198].flags & 0x80)) || (g_48cdf0[0x01] & 2))) {
            g_4983e4 = 0;
            g_Option_page_request_g_498500 = 8;
            if (MNIsNetGameRunning_41b2d0() != 0) {
                SendGenericMessage_438a50(0x48d);
                MNCloseSession_41c300();
                Func_443360();
                if (g_474dc4 != 0)
                    g_Option_page_request_g_498500 = -1;
            }
        }
    }
    if (g_471b80 == 2) {
        if (g_4984cc == -1 || (g_48cdf0[0xd0] & 1) || (g_47d070 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198].field_48 & 8))) {
            if (hit == 1) {
                if (SelectFindTarget_4108f0(1) != 0)
                    hit = 0;
                else
                    g_471b80 |= 8;
            }
        } else {
            g_471b80 |= 8;
        }
    }
    if (g_471b80 == 1) {
        if (g_4984cc == -1 || (g_48cdf0[0xc8] & 1) || (g_47d070 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198].field_48 & 4))) {
            if (hit == 1) {
                if (SelectFindTarget_4108f0(0) != 0)
                    hit = 0;
                else
                    g_471b80 |= 8;
            }
        } else {
            g_471b80 |= 8;
        }
    }
    if ((g_471b80 & 8) && hit == 1) {
        g_498308 = 0;
        g_497ea0 = 0;
        g_498304 = g_497ec8;
        g_471b80 = 4;
        *(s32 *)(g_497f24 + 0x24) = g_497ec8;
    }
    if ((g_48cdf0[0x38] & 1) && (g_48cdf0[0x3e] & 2))
        g_Option_page_request_g_498500 = -1;
}

/* FUNCTION 0x004107d0 */
void SelectUpdateLevelZ_4107d0(ZONE *z)
{
    *(s16 *)(z->field_34 + 0x50) = (s16)z->field_50 - 0xf0;
    *(s16 *)(z->field_34 + 0x58) = (s16)z->field_50 - 0xf0;
    *(s16 *)(z->field_34 + 0x60) = (s16)z->field_50 - 0xf0;
    *(s16 *)(z->field_34 + 0x68) = (s16)z->field_50 - 0xf0;
    *(s16 *)(z->field_34 + 0x70) = (s16)z->field_50 + 0xf0;
    *(s16 *)(z->field_34 + 0x78) = (s16)z->field_50 + 0xf0;
    *(s16 *)(z->field_34 + 0x80) = (s16)z->field_50 + 0xf0;
    *(s16 *)(z->field_34 + 0x88) = (s16)z->field_50 + 0xf0;
}

/* FUNCTION 0x00410850 */
void SelectUpdateLevelSlide_410850(void)
{
    s32 y = *(s32 *)(g_497f24 + 0x24) - g_49846c;
    ZONE *z = g_Sel_level_ptr_497e84;
    s32 limit;

    g_498404 = g_497ec0;
    limit = g_497ec0->field_50;
    while (z->id != -1) {
        if (y < z->field_58 - z->field_54 || y > z->field_54 + z->field_58) {
            z->field_50 += 0x40;
            if (z->field_50 > 0)
                z->field_50 = 0;
        } else {
            z->field_50 -= 0x40;
            if (z->field_50 < -0x1e0)
                z->field_50 = -0x1e0;
        }
        if (z->field_50 < limit)
            g_498404 = z;
        SelectUpdateLevelZ_4107d0(z);
        z++;
    }
}

/* FUNCTION 0x004108f0 */
s32 SelectFindTarget_4108f0(s32 forward)
{
    s32 found;
    s32 end;
    ZONE *z;

    found = 0;
    end = 0;
    z = g_497ec0;

    while (!end) {
        if (forward == 0) {
            z--;
            if (z < g_Sel_level_ptr_497e84)
                end = 1;
            else if (z->flags & 2)
                found = 1;
        } else {
            z++;
            if (z->id == -1)
                end = 1;
            else if (z->flags & 2)
                found = 1;
        }
        if (found)
            break;
    }
    if (found == 1) {
        g_497ec0 = z;
        g_497ec8 = z->field_58 + g_49846c;
    }
    return found;
}

/* FUNCTION 0x00410970 */
void SelectUpdate_MODE_SHOW_LEVEL_INFO_410970(void)
{
    VEC a;
    VEC b;
    VEC c;
    u8 *info;

    if (g_498490 != 1 && g_498490 != 2) {
        if (g_multiplayer_494760 != 0 && MNHost_41b300() == 0)
            return;
        if (g_4984cc != -1 && ((g_48cdf0[0x01] & 2) || (g_47d070 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198].flags & 0x80)))) {
            MRSNDPlaySound_44c290(6, 0, 0, 0);
            g_498490 = 2;
        } else if (g_4984cc != -1 && ((g_48cdf0[0x1c] & 2) || (g_47d070 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198].flags & 0x1010)))) {
            if (g_multiplayer_494760 != 0 && Func_439c50() == 0)
                return;
            MRSNDPlaySound_44c290(3, 0, 0, 0);
            g_4983e4 = 1;
            if (g_49830c == 0)
                g_498494 = g_497ec0;
            else
                g_497f10 = g_497ec0;
            g_497f20 = 0;
            g_497e98 = 2;
            g_49849c = 0;
            SendOptionsStartGame_4388e0(0x489, *(s32 *)g_497f10, 0);
        }
    } else {
        SelectUpdateInterpolation_4111e0();
        if (g_498490 == 1) {
            g_497ea8++;
            if (g_497ea8 > g_498470) {
                g_498490 = 4;
                g_497ea8 = g_498470;
            }
        } else {
            g_497ea8--;
            if (g_497ea8 < 0) {
                g_497e98 = 0;
                SelectDisableSpinMOF_4111c0();
                g_4983d4->field_0c |= 1;
                if (g_49830c == 1 || g_49849c == 1)
                    info = (g_484780 + 55)[g_495098 * 0x172 + g_48a99c];
                else
                    info = (g_484780 + 75)[g_495098 * 0x172 + g_48a99c];
                if (g_497e9c != 0) {
                    MRChangeSprite_454160(g_497e9c, info);
                    ((OBJ_410970 *)g_497e9c)->field_94 = (s16)g_498498 - info[2] * (s16)g_475944 + (s16)g_4983d0;
                    Func_40e3f0(g_497e9c);
                    if (g_49509c == 1)
                        ((OBJ_410970 *)g_497e9c)->field_94 += 0x20;
                }
            }
        }
        ((FRAME_410970 *)g_4983f4)->t[0] = g_497eb0.x;
        ((FRAME_410970 *)g_4983f4)->t[1] = g_497eb0.y;
        ((FRAME_410970 *)g_4983f4)->t[2] = g_497eb0.z;
        Func_447000(&g_4984b0, &b);
        Func_4472c0(&b, &g_497f00, &a);
        Func_447000(&a, &a);
        Func_4472c0(&a, &b, &c);
        ((FRAME_410970 *)g_4983f4)->m[0][0] = (s16)a.x;
        ((FRAME_410970 *)g_4983f4)->m[1][0] = (s16)a.y;
        ((FRAME_410970 *)g_4983f4)->m[2][0] = (s16)a.z;
        ((FRAME_410970 *)g_4983f4)->m[0][1] = (s16)b.x;
        ((FRAME_410970 *)g_4983f4)->m[1][1] = (s16)b.y;
        ((FRAME_410970 *)g_4983f4)->m[2][1] = (s16)b.z;
        ((FRAME_410970 *)g_4983f4)->m[0][2] = (s16)c.x;
        ((FRAME_410970 *)g_4983f4)->m[1][2] = (s16)c.y;
        ((FRAME_410970 *)g_4983f4)->m[2][2] = (s16)c.z;
        if (g_49509c == 1)
            g_4983d4->field_94 = (s16)(g_498498 >> 1) - g_4983d4->field_88[2] + (s16)g_497f30;
        else
            g_4983d4->field_94 = (s16)(g_498498 >> 1) - (g_4983d4->field_88[2] >> 1) + (s16)g_497f30;
        ((SPRITE_410970 *)g_4984c0)->field_18 = (s16)g_497f30;
        ((SPRITE_410970 *)g_4984c4)->field_18 = (s16)g_497f30;
        ((SPRITE_410970 *)g_4984c8)->field_18 = (s16)g_497f30;
    }
    if ((g_48cdf0[0x38] & 1) && (g_48cdf0[0x3e] & 2))
        g_Option_page_request_g_498500 = -1;
}

/* FUNCTION 0x00410d90 */
void SelectEnableSpinMOF_410d90(ZONE *z)
{
    PTR32(QUAD_410d90) *dst;
    TEX_410d90 *tex;
    VEC v;
    s32 sn;
    PTR32(QUAD_410d90) *src;
    QUAD_410d90 *s;
    QUAD_410d90 *d;
    s32 i;
    s32 y;
    s32 c;

    g_498400 = (u8 *)z;
    tex = PTR_OF(TEX_410d90 *, g_497ec0->field_18[3]);
    *(u16 *)(z->field_38 + 10) |= 0x40;
    dst = (PTR32(QUAD_410d90) *)&g_498410.field_44[0];
    src = (PTR32(QUAD_410d90) *)&z->field_44[0];
    for (; dst < (PTR32(QUAD_410d90) *)&g_498410.field_44[2]; dst++, src++) {
        s = *src;
        d = *dst;
        for (i = 0; i < 0xa8; i += 0x1c) {
            if (i < 0x8c) {
                d->field_08 = s->field_08;
                d->field_14[0] = s->field_14[0];
                d->field_14[1] = s->field_14[1];
                d->field_1c[0] = s->field_1c[0];
                d->field_1c[1] = s->field_1c[1];
                d->field_24[0] = s->field_24[0];
                d->field_24[1] = s->field_24[1];
                d->field_2c[0] = s->field_2c[0];
                d->field_2c[1] = s->field_2c[1];
                g_498410.field_34[0xd8 + i] = z->field_34[0xd8 + i];
                g_498410.field_34[0xd9 + i] = z->field_34[0xd9 + i];
                g_498410.field_34[0xda + i] = z->field_34[0xda + i];
            } else {
                d->field_08 = tex->field_0a;
                d->field_14[0] = tex->field_0c[0];
                d->field_14[1] = tex->field_0c[1];
                d->field_1c[0] = tex->field_04[0];
                d->field_1c[1] = tex->field_04[1];
                d->field_24[0] = tex->field_0e[0];
                d->field_24[1] = tex->field_0e[1];
                d->field_2c[0] = tex->field_08[0];
                d->field_2c[1] = tex->field_08[1];
                g_498410.field_34[0xd8 + i] = 0x80;
                g_498410.field_34[0xd9 + i] = 0x80;
                g_498410.field_34[0xda + i] = 0x80;
            }
            s++;
            d++;
        }
    }
    y = z->field_54;
    *(s16 *)(g_498410.field_34 + 0x4c) = -0xf0;
    *(s16 *)(g_498410.field_34 + 0x4e) = -y;
    *(s16 *)(g_498410.field_34 + 0x50) = -0xf0;
    *(s16 *)(g_498410.field_34 + 0x54) = 0xf0;
    *(s16 *)(g_498410.field_34 + 0x56) = -y;
    *(s16 *)(g_498410.field_34 + 0x58) = -0xf0;
    *(s16 *)(g_498410.field_34 + 0x5c) = -0xf0;
    *(s16 *)(g_498410.field_34 + 0x5e) = y;
    *(s16 *)(g_498410.field_34 + 0x60) = -0xf0;
    *(s16 *)(g_498410.field_34 + 0x64) = 0xf0;
    *(s16 *)(g_498410.field_34 + 0x66) = y;
    *(s16 *)(g_498410.field_34 + 0x68) = -0xf0;
    *(s16 *)(g_498410.field_34 + 0x6c) = -0xf0;
    *(s16 *)(g_498410.field_34 + 0x6e) = -y;
    *(s16 *)(g_498410.field_34 + 0x70) = 0xf0;
    *(s16 *)(g_498410.field_34 + 0x74) = 0xf0;
    *(s16 *)(g_498410.field_34 + 0x76) = -y;
    *(s16 *)(g_498410.field_34 + 0x78) = 0xf0;
    *(s16 *)(g_498410.field_34 + 0x7c) = -0xf0;
    *(s16 *)(g_498410.field_34 + 0x7e) = y;
    *(s16 *)(g_498410.field_34 + 0x80) = 0xf0;
    *(s16 *)(g_498410.field_34 + 0x84) = 0xf0;
    *(s16 *)(g_498410.field_34 + 0x86) = y;
    *(s16 *)(g_498410.field_34 + 0x88) = 0xf0;
    *(s32 *)(g_498410.field_40 + 0x20) = -0xa00;
    *(s32 *)(g_498410.field_40 + 0x24) = z->field_58;
    *(s32 *)(g_498410.field_40 + 0x28) = z->field_50 - 0xa00;
    *(u16 *)(g_498410.field_38 + 10) &= ~0x40;
    v.x = 0x127;
    v.y = -0xb5;
    v.z = z->field_54 + 0xc9;
    Func_447500(g_497f24 + 0xc, &v, &v);
    g_497f28.x = (s16)*(s32 *)(g_498410.field_40 + 0x20);
    g_497f28.y = (s16)*(s32 *)(g_498410.field_40 + 0x24);
    g_497f28.z = (s16)*(s32 *)(g_498410.field_40 + 0x28);
    g_4984d0.x = (s16)*(s32 *)(g_497f24 + 0x20) + *(s16 *)(g_497f24 + 0x10) + (s16)v.x;
    g_4984d0.y = (s16)*(s32 *)(g_497f24 + 0x24) + *(s16 *)(g_497f24 + 0x16) + (s16)v.y;
    g_4984d0.z = (s16)*(s32 *)(g_497f24 + 0x28) + *(s16 *)(g_497f24 + 0x1c) + (s16)v.z;
    g_4983d8.x = 0;
    g_4983d8.y = 0x1000;
    g_4983d8.z = 0;
    g_4984a0.x = -*(s16 *)(g_497f24 + 0x10);
    g_4984a0.y = -*(s16 *)(g_497f24 + 0x16);
    g_4984a0.z = -*(s16 *)(g_497f24 + 0x1c);
    c = Func_446f00(0x40);
    sn = Func_446ee0(0x40);
    g_4ab6e0.m[0][0] = c;
    g_4ab6e0.m[0][2] = sn;
    g_4ab6e0.m[2][0] = -sn;
    g_4ab6e0.m[2][2] = c;
    Func_447480(&g_4ab6e0, &g_4984a0, &g_4984a0);
    g_498478.x = 0;
    g_498478.y = 0;
    g_498478.z = 0x1000;
    g_498488.x = *(s16 *)(g_497f24 + 0xe);
    g_498488.y = *(s16 *)(g_497f24 + 0x14);
    g_498488.z = *(s16 *)(g_497f24 + 0x1a);
    g_497ea8 = 0;
    g_498470 = 10;
    g_498490 = 1;
}

/* FUNCTION 0x004111c0 */
void SelectDisableSpinMOF_4111c0(void)
{
    u8 *p;

    *(u16 *)(g_498410.field_38 + 10) |= 0x40;
    p = *(PTR32(u8) *)(g_498400 + 0x38);
    *(u16 *)(p + 10) &= ~0x40;
}

/* FUNCTION 0x004111e0 */
void SelectUpdateInterpolation_4111e0(void)
{
    s32 c;
    s32 t;

    if (g_497ea8 < g_498470 >> 1)
        c = -Func_446ee0(((g_498470 >> 1) - g_497ea8) * 0x800 / g_498470);
    else
        c = Func_446ee0((g_497ea8 - (g_498470 >> 1)) * 0x800 / g_498470);
    t = c + 0x1000;
    g_497eb0.x = LERP(g_497f28.x, g_4984d0.x, t);
    g_497eb0.y = LERP(g_497f28.y, g_4984d0.y, t);
    g_497eb0.z = LERP(g_497f28.z, g_4984d0.z, t);
    g_4984b0.x = LERP(g_4983d8.x, g_4984a0.x, t);
    g_4984b0.y = LERP(g_4983d8.y, g_4984a0.y, t);
    g_4984b0.z = LERP(g_4983d8.z, g_4984a0.z, t);
    g_497f00.x = LERP(g_498478.x, g_498488.x, t);
    g_497f00.y = LERP(g_498478.y, g_498488.y, t);
    g_497f00.z = LERP(g_498478.z, g_498488.z, t);
    g_497f30 = LERP(g_497ee4, g_497f34, t);
}

/* FUNCTION 0x004113b0 */
void SelectLevelCreateBG_4113b0(void)
{
    u8 *tex[2];
    s32 col;
    s32 pass;
    u8 *poly;
    u8 *t;
    u32 flags;

    if (g_49830c == 1) {
        switch (rand() & 3) {
        case 0:
            tex[0] = g_492ad0;
            tex[1] = g_490c30;
            break;
        case 1:
            tex[0] = g_48f470;
            tex[1] = g_492da0;
            break;
        case 2:
            tex[0] = g_492ad0;
            tex[1] = g_48f470;
            break;
        case 3:
            tex[0] = g_490390;
            tex[1] = g_490c30;
            break;
        }
    } else {
        switch (rand() & 3) {
        case 0:
            tex[0] = g_492ad0;
            tex[1] = g_492df0;
            break;
        case 1:
            tex[0] = g_48dd80;
            tex[1] = g_492da0;
            break;
        case 2:
            tex[0] = g_48f080;
            tex[1] = g_48f470;
            break;
        case 3:
            tex[0] = g_490390;
            tex[1] = g_490c30;
            break;
        }
    }
    g_497e78 = (s16)(g_view_4951a0.w / 6);
    g_497e88 = (s16)(g_view_4951a0.h / 4);
    g_497ea4 = 8;
    g_497ec4 = 6;
    g_497f18[0] = MRAllocMem_446c60(0x1200, "Select BG polys");
    g_497f18[1] = (u8 *)g_497f18[0] + 0x900;
    poly = g_497f18[0];
    pass = 2;
    do {
        s32 row;

        for (row = 0; g_497ec4 > row; row++) {
            for (col = 0; col < g_497ea4; col++) {
                t = tex[(row + col) & 1];
                flags = *(u32 *)(g_MRDisplay_ptr_488980 + 0x48);
                *(u32 *)(poly + 0xc) = 0x404040;
                if (!(flags & 0x10))
                    *(u32 *)(poly + 0xc) = 0x202020;
                *(u32 *)(poly + 4) = 0x20003;
                *(s16 *)(poly + 0x16) = 1;
                *(s16 *)(poly + 0x1e) = 1;
                *(s16 *)(poly + 0x26) = 1;
                *(s16 *)(poly + 0x2e) = 1;
                *(s16 *)(poly + 0x10) = (s16)g_497e78 * (s16)col;
                *(s16 *)(poly + 0x18) = (s16)g_497e78 * (s16)(col + 1);
                *(s16 *)(poly + 0x20) = (s16)g_497e78 * (s16)col;
                *(s16 *)(poly + 0x28) = (s16)g_497e78 * (s16)(col + 1);
                *(s16 *)(poly + 0x12) = (s16)g_497e88 * (s16)row;
                *(s16 *)(poly + 0x1a) = (s16)g_497e88 * (s16)(row + 1);
                *(s16 *)(poly + 0x22) = (s16)g_497e88 * (s16)row;
                *(s16 *)(poly + 0x2a) = (s16)g_497e88 * (s16)(row + 1);
                *(u16 *)(poly + 0x14) = *(u16 *)(t + 4);
                *(u16 *)(poly + 0x1c) = *(u16 *)(t + 8);
                *(u32 *)(poly + 8) = *(u16 *)(t + 0xa);
                *(u16 *)(poly + 0x24) = *(u16 *)(t + 0xc);
                *(u16 *)(poly + 0x2c) = *(u16 *)(t + 0xe);
                poly += 0x30;
            }
        }
    } while (--pass);
    g_497e80 = 0;
    g_4983e0 = 0;
    if (rand() & 1)
        g_497e80 |= 4;
    else
        g_497e80 |= 8;
    if (rand() & 1)
        g_497e80 |= 1;
    else
        g_497e80 |= 2;
}

/* FUNCTION 0x00411670 */
void SelectLevelUpdateBG_411670(void)
{
    s32 col;
    u8 *poly;
    s32 x;
    s32 y;
    u32 row;

    if (g_4773f8 == 0) {
        if (++g_4983e0 == 0x18)
            g_4983e0 = 0;
    } else {
        g_4983e0 = 0xc;
    }
    if (g_497e80 & 8)
        x = g_497e78 * g_4983e0 / 0x18;
    else
        x = g_497e78 + g_497e78 * g_4983e0 / -0x18;
    if (g_497e80 & 1)
        y = g_497e88 * g_4983e0 / 0x18;
    else
        y = g_497e88 + g_497e88 * g_4983e0 / -0x18;
    poly = ((PTR32(u8) *)&g_497f18[0])[g_MRFrame_index_49aaa0];
    for (row = 0; (s32)row < g_497ec4; row++) {
        for (col = 0; col < g_497ea4; col++) {
            *(s16 *)(poly + 0x10) = (s16)g_497e78 * (s16)col - x;
            *(s16 *)(poly + 0x18) = (s16)g_497e78 * (s16)(col + 1) - x;
            *(s16 *)(poly + 0x20) = (s16)g_497e78 * (s16)col - x;
            *(s16 *)(poly + 0x28) = (s16)g_497e78 * (s16)(col + 1) - x;
            *(s16 *)(poly + 0x12) = (s16)g_497e88 * (s16)row - y;
            *(s16 *)(poly + 0x1a) = (s16)g_497e88 * (s16)row - y;
            *(s16 *)(poly + 0x22) = (s16)g_497e88 * (s16)(row + 1) - y;
            *(s16 *)(poly + 0x2a) = (s16)g_497e88 * (s16)(row + 1) - y;
            Func_44ce30(*(PTR32(u8) *)((u8 *)g_Option_viewport_ptr_b_4984e0 + 0x64) + *(s32 *)((u8 *)g_Option_viewport_ptr_b_4984e0 + 0x50) * 4 - 8, poly);
            poly += 0x30;
        }
    }
}

/* FUNCTION 0x00411840 */
void SelectLevelKillBG_411840(void)
{
    InitialisePrimFree_40d380(g_497f18[0]);
}

/* FUNCTION 0x00411850 */
void SelectLevelCollectGoldFrog_411850(void)
{
    ZONE *z = g_Sel_arcade_levels_471cb8;
    s32 group;
    s32 id;
    s32 busy;

    do {
        id = z->id;
        if (id == -1)
            return;
        group = z->group;
        busy = 0;
        while (z->group == group) {
            if (z->flags & 2)
                busy = 1;
            z++;
        }
    } while (busy);
    for (z = g_Sel_level_ptr_497e84; z->id != -1; z++) {
        if (z->group == group)
            SelectSetLevelFlags_40eaa0(z->id, 4);
    }
    SelectSetLevelFlags_40eaa0(id, 6);
}

/* FUNCTION 0x004118c0 */
void Func_4118c0(void)
{
    if (g_49830c == 0) {
        MRLoadResource_459120(0xf);
        MRAllocPackedResource_459520(0xf);
        MRProcessVLO_45a8c0(0xf, MRGetResourceAddr_459500(0xf));
        MRFreePackedResource_4595f0(0xf);
        MRUnloadResource_459480(0xf);
        Func_45a870();
        return;
    }
    MRLoadResource_459120(0x10);
    MRAllocPackedResource_459520(0x10);
    MRProcessVLO_45a8c0(0x10, MRGetResourceAddr_459500(0x10));
    MRFreePackedResource_4595f0(0x10);
    MRUnloadResource_459480(0x10);
    Func_45a870();
}

/* ---- Variables ---- */
#ifndef FROGGER_PORT
s32 g_497e78;
PTR32(void) g_497e7c;
u32 g_497e80;
PTR32(ZONE) g_Sel_level_ptr_497e84;
s32 g_497e88;
PTR32(void) g_497e8c;
PTR32(void) g_497e90;
PTR32(void) g_497e94;
s32 g_497e98;
PTR32(void) g_497e9c;
s32 g_497ea0;
s32 g_497ea4;
s32 g_497ea8;
VEC g_497eb0;
PTR32(ZONE) g_497ec0;
s32 g_497ec4;
s32 g_497ec8;
s32 g_497ecc;
PTR32(void) g_497ed0;
PTR32(void) g_497ed4;
PTR32(void) g_497ed8;
PTR32(void) g_497edc;
PTR32(void) g_497ee0;
s32 g_497ee4;
PTR32(void) g_497ee8;
PTR32(void) g_497eec;
PTR32(void) g_497ef0;
VEC g_497f00;
PTR32(void) g_497f10;
PTR32(void) g_497f18[2];
s32 g_497f20;
PTR32(u8) g_497f24;
SVEC g_497f28;
s32 g_497f30;
s32 g_497f34;
POLY_40f530 g_497f40[20];
s32 g_498300;
s32 g_498304;
s32 g_498308;
s32 g_49830c;
u32 g_498310[24][2];
s32 g_4983d0;
PTR32(OBJ_410970) g_4983d4;
SVEC g_4983d8;
s32 g_4983e0;
s32 g_4983e4;
s32 g_4983e8;
s32 g_4983ec;
s32 g_4983f0;
PTR32(void) g_4983f4;
PTR32(void) g_4983f8;
PTR32(void) g_4983fc;
PTR32(u8) g_498400;
PTR32(ZONE) g_498404;
ZONE g_498410;
s32 g_49846c;
s32 g_498470;
SVEC g_498478;
u8 g_pulse_rgb_498480[3];
s32 g_pulse_step_498484;
SVEC g_498488;
s32 g_498490;
PTR32(void) g_498494;
s32 g_498498;
s32 g_49849c;
SVEC g_4984a0;
VEC g_4984b0;
PTR32(void) g_4984c0;
PTR32(void) g_4984c4;
PTR32(void) g_4984c8;
s32 g_4984cc;
SVEC g_4984d0;
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u40e870.h"
s32 g_471b80 = {
#include "471b80.h"
};
u32 g_471b88[3][0x19] = {
#include "471b88.h"
};
ZONE g_Sel_arcade_levels_471cb8[34] = {
#include "471cb8.h"
};
ZONE g_Sel_race_levels_4728f0[6] = {
#include "4728f0.h"
};
u32 g_472b18 = {
#include "472b18.h"
};
s32 g_472b20[10] = {
#include "472b20.h"
};
s32 g_472b48 = {
#include "472b48.h"
};
#endif
