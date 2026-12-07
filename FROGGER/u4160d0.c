/* FROGGER.EXE, functions 0x4160d0 to 0x417220. */
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "frogger.h"

/* One high-score row: three initials, score, and five extra values. */
typedef struct SCORE_ENTRY {
    u8 initials[3];
    u8 field_03;
    u32 score;
    s16 field_08[5];
    s16 field_12;
} SCORE_ENTRY;

/* A 0x2d4-byte player record. */
typedef struct PLAYER {
    u32 flags;
    u32 field_04;
    s32 camera;
    s32 field_0c;
    u8 field_10[0x78];
    PTR32(void) field_88;
    u8 field_8c[0x24];
    PTR32(void) field_b0;
    u8 field_b4[0x4c];
    s32 field_100;
    u8 field_104[0x30];
    u32 field_134;
    u8 field_138[0x18];
    PTR32(struct SPRITE) field_150;
    u8 field_154[0x160];
    PTR32(void) field_2b4;
    u8 field_2b8[0x1c];
} PLAYER;

typedef struct OWNER_MATRIX {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} OWNER_MATRIX;

typedef struct SPRITE {
    u8 field_00[0xa];
    u16 field_0a;
} SPRITE;

typedef struct CAMERA_OBJECT {
    u32 field_00[0x1a];
    s32 field_68;
    u32 field_6c[0x10];
    s16 field_ac;
} CAMERA_OBJECT;

/* Initials being entered, one per player. */
typedef struct NAME_INPUT {
    s32 letters[3];
} NAME_INPUT;

#ifdef FROGGER_PORT   /* named types: P<> needs them */
typedef struct SPIN_OBJECT { u32 field_00[3]; PTR32(OWNER_MATRIX) field_0c; } SPIN_OBJECT;
#endif

typedef struct SPIN_ENTRY {
#ifdef FROGGER_PORT
    PTR32(SPIN_OBJECT) object;
#else
    struct { u32 field_00[3]; OWNER_MATRIX *field_0c; } *object;
#endif
    s32 angle;
    s32 field_08;
    s32 field_0c;
} SPIN_ENTRY;

/* Player fields set up for the high-score screen. */
typedef struct PLAYER_SETUP {
    u32 flags;
    s32 field_04;
    u32 field_08;
    s32 field_0c;
    u32 field_10[4];
    s32 field_20;
    s32 field_24;
    u32 field_28[2];
    s32 field_30;
    s32 field_34;
    s32 field_38;
    u32 field_3c[11];
    s32 field_68;
    u32 field_6c[7];
    PTR32(OWNER_MATRIX) field_88;
    u32 field_8c[8];
    PTR32(struct HS_MODEL) field_ac;
    PTR32(void) field_b0;
    u32 field_b4[39];
    PTR32(struct HS_SHADOW) field_150;
    u32 field_154[88];
    PTR32(struct HS_PIECES) field_2b4;
    u32 field_2b8[7];
} PLAYER_SETUP;

typedef struct HS_PIECES {
    PTR32(void) field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c[2];
    PTR32(OWNER_MATRIX) field_14;
    u32 field_18[4];
    PTR32(void) field_28;
    PTR32(void) field_2c;
} HS_PIECES;

typedef struct HS_MODEL {
    u8 field_00[8];
    u16 field_08;
    u8 field_0a[4];
    u16 field_0e;
} HS_MODEL;

typedef struct HS_SHADOW {
    u16 field_00[4];
    u16 field_08;
} HS_SHADOW;

#define HS_IDENTITY(x) \
    (((u32 *)(x))[0] = 0x1000, ((u32 *)(x))[1] = 0, ((u32 *)(x))[2] = 0x1000, \
     ((u32 *)(x))[3] = 0, (x)->m[2][2] = 0x1000)

typedef struct FROG_MODELS {
    u32 field_00[7];
    u32 headers[4];    /* 0x1c */
    u32 sets_2c[4];    /* 0x2c */
    u32 field_3c[10];
    u32 field_64[7]; /* guess: not used; the size comes from the next variable */
} FROG_MODELS;

typedef struct PARTICLE_GROUP {
    u32 field_00[2];
    s32 field_08;
} PARTICLE_GROUP;

typedef struct PLAYER_MODEL {
    u32 field_00[3];
    PTR32(u8) field_0c;
} PLAYER_MODEL;

typedef struct FROG_2D4 FROG_2D4;

typedef struct SHADOW_150 {
    u32 field_00[2];
    u16 flags;
    u16 field_0a;
    PTR32(PTR32(void)) field_0c;
} SHADOW_150;

typedef struct FROG_2B4 {
    u32 field_00[5];
    PTR32(void) frame;
} FROG_2B4;

/* Name-entry frog: the PLAYER_2D4 fields as HSInputUpdateFrog_417220 uses them. */
struct FROG_2D4 {
    u32 flags;
    s32 state;
    u32 index;
    s32 dir;
    u32 field_10[4];
    s32 col;
    s32 row;
    u32 field_28;
    s32 field_2c;
    s32 pos[3];
    u32 field_3c[11];
    s32 steps;
    u32 field_6c;
    s32 vx;
    u32 field_74;
    s32 vz;
    u32 field_7c;
    s16 to_x;
    s16 to_y;
    s16 to_z;
    s16 pad_86;
    PTR32(OWNER_MATRIX) matrix;
    u32 field_8c[8];
    PTR32(void) model;
    u32 field_b0[40];
    PTR32(SHADOW_150) field_150;
    u32 field_154[88];
    PTR32(FROG_2B4) field_2b4;
    u32 field_2b8[7];
};

extern SCORE_ENTRY g_Frog_score_data_495590[0x3c][4];
extern PLAYER g_players_498650[4];
extern u32 g_part_list_count_494764;
extern s32 g_46f87c;
extern s32 g_497bc0;
extern PTR32(void) g_4952f8;
extern PTR32(SPRITE) g_497c60[30];
extern PTR32(SPRITE) g_497c30[];
extern PTR32(SPRITE) g_497bd0[6];
extern PTR32(void) g_497c20[];
extern NAME_INPUT g_name_input_497bf0[];
extern u8 g_497d1c;
extern u8 g_497ce0[];
extern PTR32(OWNER_MATRIX) g_497b00[30];
extern PTR32(OWNER_MATRIX) g_497ae0[6];
extern u32 g_player_count_495180;
extern PTR32(OWNER_MATRIX) g_497b80[];
extern s32 g_Option_page_request_g_498500;
extern s32 g_497cd8;
extern s32 g_4951cc;
extern s32 g_49830c;
extern s32 g_music_track_4750c8;
extern s32 g_49476c;
extern s32 g_4749e0[6];
extern s32 g_4749f8[6];
extern s32 g_474a40[30];
extern FROG_MODELS g_Model_MOF_ptrs_48acd0;
extern s32 g_474a10[12];
extern PTR32(void) g_Frog_model_pieces_mof_b_48acc4;
extern s32 g_474ab8[30];
extern SPIN_ENTRY g_497aa0[];
extern u32 g_Frog_model_pieces_polys_d_48acc8;
extern PTR32(void) g_48accc;
extern PTR32(void) g_Frog_jump_shadow_textures_46f260[];
extern PTR32(void) g_Frog_jump_shadow_offsets_46f248[];
extern PTR32(void) g_495080;
extern PTR32(OWNER_MATRIX) g_497bb0[4];
extern s32 g_497a90[4];
extern PTR32(CAMERA_OBJECT) g_Option_viewport_ptr_b_4984e0;
extern OWNER_MATRIX g_4ab6c0;
extern OWNER_MATRIX g_4ab630;
extern volatile s32 g_timer_half_ticks_47591c;
extern s32 g_4773f8;
extern s32 g_4773e4;
extern s32 g_4773e8;
extern s32 g_48abe0;
extern SCORE_ENTRY g_hiscores_477400[10];
extern SCORE_ENTRY g_Level_high_scores_4774c8[][3];
/* 0x497120 is filled by InitialiseCamera_41a190; the words after it are set here. */
extern u32 g_Cameras_497120[];
extern s32 g_4985e4;
extern u8 g_Null_vector_475768[];

void MRAnimEnvFlipbookSetAction_451510(void *, s32);
s32 HighScoreCheckScore_416c70(u32 score);
s32 HighScoreCheckAllArcadeTimes_417090(s32 slot);
s32 HighScoreCheckAllRaceScores_4170d0(s32 slot);
void HSInputInitialiseCamera_4171b0(void);
void Func_423920(s32 id, const char *path);
void Func_43ecd0(s32);
void LoadOptionsResources_445a70(void);
void *MRAllocMem_446c60(u32 size, const char *name);
void *MRGetResourceAddr_459500(s32 id);
SPRITE *MRCreateMesh_457be0(void *model, OWNER_MATRIX *m, s32 n, s32 kind);
void MRAddObjectToViewport_44de00(void *obj, void *camera, s32 c);
HS_MODEL *MRAnimEnvFlipbookCreateWhole_4514d0(void *model, s32 n, OWNER_MATRIX *m);
void MRAnimEnvFlipbookSetCel_451560(void *model, s32 a);
void *MRAnimAddEnvToViewport_452e20(void *model, void *camera, s32 c);
HS_SHADOW *CreateShadow_4010d0(void *texture, OWNER_MATRIX *m, void *b);
void StopLoadingSfxLoop_40e860(void);
void Func_40d320(void);
s32 Func_446ee0(s32 angle);
s32 Func_446f00(s32 angle);
void HighScoreAddAllArcadeTimes_417130(s32 slot);
void HighScoreAddAllRaceScores_417170(s32 slot);
void HighScoreEnterScore_416d20(u32 score);
void Func_43ab80(void);
void HSUpdateScrollyCamera_42e790(void);
void HSUpdateWater_42d8c0(void);
void Func_42d970(void);
void UpdateEffects_401290(void);
void HSProjectMatricesOntoWaterSurface_42e920(void *list, s32 n, OWNER_MATRIX *m);
s32 HSGetWaterSurfaceInfoFromXZ_42e7c0(s32 x, s32 z, u32 *a, u32 *b);
void Func_447ab0(OWNER_MATRIX *a, OWNER_MATRIX *b);
void HSInputUpdateFrog_417220(FROG_2D4 *f);
void UpdatePolyPiecePop_403a70(PARTICLE_GROUP *);
void RenderPolyPiecePop_403b00(PARTICLE_GROUP *x, void *v, s32 i);
void Func_40d2f0(void);
void MRFreeMem_446e00(void *memory);
void InitialiseCamera_41a190(u32 *out, CAMERA_OBJECT *object);

/* FUNCTION 0x004160d0 */
void HighScoreInitialiseData_4160d0(void)
{
    int i;
    int j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 0x3c; j++) {
            g_Frog_score_data_495590[j][i].initials[0] = 'A';
            g_Frog_score_data_495590[j][i].initials[1] = 'A';
            g_Frog_score_data_495590[j][i].initials[2] = 'A';
            g_Frog_score_data_495590[j][i].score = 0;
            g_Frog_score_data_495590[j][i].field_08[0] = 0;
            g_Frog_score_data_495590[j][i].field_08[1] = 0;
            g_Frog_score_data_495590[j][i].field_08[2] = 0;
            g_Frog_score_data_495590[j][i].field_08[3] = 0;
            g_Frog_score_data_495590[j][i].field_08[4] = 0;
        }
    }
}

/* Sets up the high-score screen when any player made a table. */
/* FUNCTION 0x00416120 */
void HighScoreInputStartup_416120(void)
{
    s32 *q;
    PLAYER_SETUP *p;
    u32 i;
    u32 j;
    s32 n;

    g_497bc0 = 0;
    if (g_4951cc == 0xff) {
        g_Option_page_request_g_498500 = 8;
        return;
    }
    for (i = 0; i < g_player_count_495180; i++) {
        p = &((PLAYER_SETUP *)g_players_498650)[i];
        if (HighScoreCheckScore_416c70(((PLAYER *)p)->field_134) == 1) {
            p->flags |= 0x20000;
            g_497bc0 = 1;
        }
        if (g_49830c == 0) {
            if (HighScoreCheckAllArcadeTimes_417090(i) == 1) {
                p->flags |= 0x40000;
                g_497bc0 = 1;
            }
        } else if (HighScoreCheckAllRaceScores_4170d0(i) == 1) {
            p->flags |= 0x80000;
            g_497bc0 = 1;
        }
    }
    if (g_497bc0 == 0) {
        g_Option_page_request_g_498500 = 8;
        return;
    }
    if (g_music_track_4750c8 != 0x5e)
        Func_423920(0x5e, "winmaps\\options.pal");
    Func_43ecd0(0);
    LoadOptionsResources_445a70();
    Func_43ecd0(1);
    g_4952f8 = MRAllocMem_446c60(0x680, "HS matrices 3");
    for (i = 0; i < 30; i++)
        g_497b00[i] = (OWNER_MATRIX *)g_4952f8 + i;
    for (i = 0; i < 4; i++)
        g_497bb0[i] = (OWNER_MATRIX *)g_4952f8 + 30 + i;
    for (i = 0; i < 12; i++)
        g_497b80[i] = (OWNER_MATRIX *)g_4952f8 + 34 + i;
    for (i = 0; i < 6; i++)
        g_497ae0[i] = (OWNER_MATRIX *)g_4952f8 + 46 + i;

    for (i = 0; i < 6; i++) {
        HS_IDENTITY(g_497ae0[i]);
        g_497ae0[i]->t[0] = g_474a10[i * 2];
        g_497ae0[i]->t[2] = g_474a10[i * 2 + 1];
        if (g_49476c == 1)
            g_497bd0[i] = MRCreateMesh_457be0(MRGetResourceAddr_459500(g_4749f8[i]), g_497ae0[i], 0x80, 0);
        else
            g_497bd0[i] = MRCreateMesh_457be0(MRGetResourceAddr_459500(g_4749e0[i]), g_497ae0[i], 0x80, 0);
        MRAddObjectToViewport_44de00(g_497bd0[i], g_Option_viewport_ptr_b_4984e0, 0);
    }

    for (i = 0; i < 30; i++) {
        HS_IDENTITY(g_497b00[i]);
        g_497b00[i]->t[0] = (i % 10) * 0x100 - 0x480;
        g_497b00[i]->t[2] = (3 - i / 10) * 0x100;
        if (g_49476c == 1)
            g_497c60[i] = MRCreateMesh_457be0(MRGetResourceAddr_459500(g_474a40[i]), g_497b00[i], 0x80, 0);
        else
            g_497c60[i] = MRCreateMesh_457be0(MRGetResourceAddr_459500(g_474ab8[i]), g_497b00[i], 0x80, 0);
        MRAddObjectToViewport_44de00(g_497c60[i], g_Option_viewport_ptr_b_4984e0, 0);
    }

    for (i = 0; i < g_player_count_495180; i++) {
        g_497cd8 = i;
        HS_IDENTITY(g_497bb0[i]);
        g_497c20[i] = MRAnimEnvFlipbookCreateWhole_4514d0(PTR_OF(void *, g_Model_MOF_ptrs_48acd0.sets_2c[i]), 0x80, g_497bb0[i]);
        MRAnimEnvFlipbookSetAction_451510(g_497c20[i], 1);
        MRAnimEnvFlipbookSetCel_451560(g_497c20[i], 0);
        ((HS_MODEL *)g_497c20[i])->field_0e = 2;
        ((HS_MODEL *)g_497c20[i])->field_08 |= 0x100;
        p = &((PLAYER_SETUP *)g_players_498650)[i];
        p->field_88 = g_497bb0[i];
        p->field_08 = i;
        p->field_ac = g_497c20[i];
        p->field_b0 = MRAnimAddEnvToViewport_452e20(g_497c20[i], g_Option_viewport_ptr_b_4984e0, 0);
        p->field_20 = (i & 1) + 4;
        p->field_24 = (i >> 1) + 1;
        p->field_0c = (i & 2) + 1;
        p->field_68 = 0;
        n = p->field_20 + p->field_24 * 10;
        p->field_30 = g_497b00[n]->t[0] << 16;
        p->field_34 = g_497b00[n]->t[1] << 16;
        p->field_38 = g_497b00[n]->t[2] << 16;
        g_495080 = g_Option_viewport_ptr_b_4984e0;
        g_part_list_count_494764 = 1;
        p->field_150 = CreateShadow_4010d0(g_Frog_jump_shadow_textures_46f260[0], p->field_88, g_Frog_jump_shadow_offsets_46f248[0]);
        p->field_150->field_08 |= 1;
        p->field_150->field_08 &= ~0x10;
        p->field_2b4 = MRAllocMem_446c60(g_Frog_model_pieces_polys_d_48acc8 * 0x20 + 0x34, "FROG POLY PIECE POP");
        p->field_2b4->field_00 = g_Frog_model_pieces_mof_b_48acc4;
        p->field_2b4->field_04 = g_Frog_model_pieces_polys_d_48acc8;
        p->field_2b4->field_08 = 0;
        p->field_2b4->field_14 = p->field_88;
        p->field_2b4->field_28 = g_48accc;
        p->field_2b4->field_2c = (u8 *)p->field_2b4 + 0x34;
        if (p->flags & 0xe0000)
            p->field_04 = 0;
        else
            p->field_04 = 6;
    }

    for (i = 0; i < g_player_count_495180; i++) {
        for (j = 0; j < 3; j++) {
            n = j + i * 3;
            HS_IDENTITY(g_497b80[n]);
            g_497b80[n]->t[0] = (j - 1) * 0x100;
            g_497b80[n]->t[2] = -0x80 - i * 0x100;
            if (g_49476c == 1)
                g_497c30[n] = MRCreateMesh_457be0(MRGetResourceAddr_459500(0x94), g_497b80[n], 0x80, 0);
            else
                g_497c30[n] = MRCreateMesh_457be0(MRGetResourceAddr_459500(0x6b), g_497b80[n], 0x80, 0);
            MRAddObjectToViewport_44de00(g_497c30[n], g_Option_viewport_ptr_b_4984e0, 0);
        }
        g_497aa0[i].object = 0;
        g_497aa0[i].angle = 0;
        g_497aa0[i].field_0c = 0;
    }
    HSInputInitialiseCamera_4171b0();
    memset(g_497ce0, 0, 0x3c);
    g_497d1c = 0;
    g_497a90[0] = 0;
    g_497a90[1] = 0;
    g_497a90[2] = 0;
    g_497a90[3] = 0;
    q = g_name_input_497bf0[0].letters;
    n = 11;
    do {
        *q++ = 0x20;
    } while (n--);
    StopLoadingSfxLoop_40e860();
    if (g_46f87c == 1 && g_Option_page_request_g_498500 == 0)
        Func_40d320();
}

/* FUNCTION 0x00416810 */
void HighScoreInputUpdate_416810(void)
{
    s32 done = 0;
    s32 n;
    u32 i;
    s32 frames;
    u32 j;
    s32 all_out;
    PTR32(OWNER_MATRIX) *mp;

    if (g_497bc0 == 0)
        return;
    frames = g_timer_half_ticks_47591c;
    if (frames == 0) {
        while (g_timer_half_ticks_47591c == 0)
            ;
        frames = g_timer_half_ticks_47591c;
    }
    g_timer_half_ticks_47591c = 0;
    if (frames > 2)
        frames = 2;
    do {
        Func_43ab80();
        HSUpdateScrollyCamera_42e790();
        HSUpdateWater_42d8c0();
        g_4ab630.m[0][0] = 0x1300;
        g_4ab630.m[1][1] = 0x1300;
        g_4ab630.m[2][2] = 0x1300;
        HSProjectMatricesOntoWaterSurface_42e920(g_497b00[0], 0x1e, &g_4ab630);
        mp = g_497b80;
        n = g_player_count_495180 * 3;
        while (n--) {
            ((u32 *)*mp)[0] = ((u32 *)&g_4ab630)[0];
            ((u32 *)*mp)[1] = ((u32 *)&g_4ab630)[1];
            ((u32 *)*mp)[2] = ((u32 *)&g_4ab630)[2];
            ((u32 *)*mp)[3] = ((u32 *)&g_4ab630)[3];
            ((u16 *)*mp)[8] = ((u16 *)&g_4ab630)[8];
            (*mp)->t[1] = HSGetWaterSurfaceInfoFromXZ_42e7c0((*mp)->t[0], (*mp)->t[2], 0, 0);
            mp++;
        }
        for (i = 0; i < g_player_count_495180; i++) {
            SPIN_ENTRY *e = &g_497aa0[i];

            if (e->field_0c) {
                s32 c = Func_446f00(e->angle);
                s32 s = Func_446ee0(e->angle);

                g_4ab6c0.m[0][0] = c;
                g_4ab6c0.m[0][1] = s;
                g_4ab6c0.m[1][0] = -s;
                g_4ab6c0.m[1][1] = c;
                Func_447ab0(&g_4ab6c0, e->object->field_0c);
            }
        }
        HSProjectMatricesOntoWaterSurface_42e920(g_497ae0[0], 6, &g_4ab630);
        for (i = 0; i < g_player_count_495180; i++)
            HSInputUpdateFrog_417220((FROG_2D4 *)&g_players_498650[i]);
        for (i = 0; i < g_player_count_495180; i++) {
            if (g_players_498650[i].field_150) {
                s16 *v = (s16 *)(((PLAYER_MODEL *)g_players_498650[i].field_150)->field_0c + 0x30a);

                /* The original reuses i here, so only the first model is done. */
                for (i = 0; i < 4; i++) {
                    v += 4;
                    v[-4] = HSGetWaterSurfaceInfoFromXZ_42e7c0(v[-5], v[-3], 0, 0);
                }
            }
        }
        all_out = 1;
        for (i = 0; i < g_player_count_495180; i++) {
            if (g_players_498650[i].field_04 != 6 || ((PARTICLE_GROUP *)g_players_498650[i].field_2b4)->field_08 > 0)
                all_out = 0;
        }
        if (all_out == 1)
            done = 1;
    } while (--frames);
    if (done == 1) {
        for (i = 0; i < g_player_count_495180; i++) {
            g_497cd8 = i;
            if (g_players_498650[i].flags & 0x20000)
                HighScoreEnterScore_416d20(g_players_498650[i].field_134);
            if (g_players_498650[i].flags & 0x40000)
                HighScoreAddAllArcadeTimes_417130(i);
            if (g_players_498650[i].flags & 0x80000)
                HighScoreAddAllRaceScores_417170(i);
        }
        g_Option_page_request_g_498500 = 0x16;
        g_4773f8 = 1;
        g_4773e4 = 1;
        g_4773e8 = 0;
        g_48abe0 = 0;
    }
    for (j = 0; j < g_player_count_495180; j++) {
        if (g_players_498650[j].field_2b4 && ((PARTICLE_GROUP *)g_players_498650[j].field_2b4)->field_08) {
            UpdatePolyPiecePop_403a70(g_players_498650[j].field_2b4);
            RenderPolyPiecePop_403b00(g_players_498650[j].field_2b4, PTR_OF(void *, **(PTR32(s32) *)((u8 *)g_players_498650[j].field_b0 + 0x14)), 0);
        }
    }
    Func_42d970();
    UpdateEffects_401290();
}

typedef struct PANEL {
    u8 field_00[0xb];
    u8 field_0b;
} PANEL;

void MRAnimEnvDestroyByDisplay_453d80(void *p);
void OptionsTidyMemory_445a40(s32 a);

/* FUNCTION 0x00416b70 */
void HighScoreInputShutdown_416b70(void)
{
    u32 i;

    if (g_46f87c == 0)
        Func_40d2f0();
    if (g_497bc0 == 0)
        return;
    MRFreeMem_446e00(g_4952f8);
    for (i = 0; i < 30; i++)
        g_497c60[i]->field_0a |= 0x100;
    for (i = 0; i < g_player_count_495180 * 3; i++)
        g_497c30[i]->field_0a |= 0x100;
    for (i = 0; i < 6; i++)
        g_497bd0[i]->field_0a |= 0x100;
    for (i = 0; i < g_player_count_495180; i++) {
        MRAnimEnvDestroyByDisplay_453d80(g_497c20[i]);
        if (g_players_498650[i].field_150)
            ((PANEL *)g_players_498650[i].field_150)->field_0b = 2;
        if (g_players_498650[i].field_2b4) {
            MRFreeMem_446e00(g_players_498650[i].field_2b4);
            g_players_498650[i].field_2b4 = 0;
        }
    }
    OptionsTidyMemory_445a40(1);
}

/* FUNCTION 0x00416c70 */
s32 HighScoreCheckScore_416c70(u32 score)
{
    int i;

    for (i = 0; i < 10; i++) {
        if (g_hiscores_477400[i].score < score)
            return 1;
    }
    return 0;
}

/* FUNCTION 0x00416ca0 */
s32 HighScoreCheckArcadeTime_416ca0(s32 level, u32 score)
{
    u32 i;

    if (level == 0x13)
        level = 0x12;
    for (i = 0; i < 3; i++) {
        if (g_Level_high_scores_4774c8[level][i].score < score)
            return 1;
    }
    return 0;
}

/* FUNCTION 0x00416ce0 */
s32 HighScoreCheckRaceScore_416ce0(s32 level, u32 score)
{
    u32 i;

    for (i = 0; i < 3; i++) {
        if (g_Level_high_scores_4774c8[level][i].score < score)
            return 1;
    }
    return 0;
}

/* FUNCTION 0x00416d20 */
void HighScoreEnterScore_416d20(u32 score)
{
    s32 i;
    s32 j;

    for (i = 0; i < 10; i++) {
        if (g_hiscores_477400[i].score < score)
            break;
    }
    if (i == 10)
        return;
    if (i != 9) {
        j = 9;
        do {
            j--;
            g_hiscores_477400[j + 1].initials[0] = g_hiscores_477400[j].initials[0];
            g_hiscores_477400[j + 1].initials[1] = g_hiscores_477400[j].initials[1];
            g_hiscores_477400[j + 1].initials[2] = g_hiscores_477400[j].initials[2];
            g_hiscores_477400[j + 1].score = g_hiscores_477400[j].score;
        } while (j != i);
    }
    g_hiscores_477400[i].initials[0] = g_name_input_497bf0[g_497cd8].letters[0];
    g_hiscores_477400[i].initials[1] = g_name_input_497bf0[g_497cd8].letters[1];
    g_hiscores_477400[i].initials[2] = g_name_input_497bf0[g_497cd8].letters[2];
    g_hiscores_477400[i].score = score;
    g_497d1c = 1;
}

/* FUNCTION 0x00416dc0 */
void HighScoreEnterArcadeTime_416dc0(u32 level, u32 score)
{
    s32 i;
    s32 j;

    if (level == 0x13)
        level = 0x12;
    for (i = 0; i < 3; i++) {
        if (g_Level_high_scores_4774c8[level][i].score < score)
            break;
    }
    if (i == 3)
        return;
    if (i != 2) {
        j = 2;
        do {
            j--;
            g_Level_high_scores_4774c8[level][j + 1].initials[0] = g_Level_high_scores_4774c8[level][j].initials[0];
            g_Level_high_scores_4774c8[level][j + 1].initials[1] = g_Level_high_scores_4774c8[level][j].initials[1];
            g_Level_high_scores_4774c8[level][j + 1].initials[2] = g_Level_high_scores_4774c8[level][j].initials[2];
            g_Level_high_scores_4774c8[level][j + 1].score = g_Level_high_scores_4774c8[level][j].score;
            g_Level_high_scores_4774c8[level][j + 1].field_08[0] = g_Level_high_scores_4774c8[level][j].field_08[0];
            g_Level_high_scores_4774c8[level][j + 1].field_08[1] = g_Level_high_scores_4774c8[level][j].field_08[1];
            g_Level_high_scores_4774c8[level][j + 1].field_08[2] = g_Level_high_scores_4774c8[level][j].field_08[2];
            g_Level_high_scores_4774c8[level][j + 1].field_08[3] = g_Level_high_scores_4774c8[level][j].field_08[3];
            g_Level_high_scores_4774c8[level][j + 1].field_08[4] = g_Level_high_scores_4774c8[level][j].field_08[4];
        } while (j != i);
    }
    g_Level_high_scores_4774c8[level][i].initials[0] = g_name_input_497bf0[g_497cd8].letters[0];
    g_Level_high_scores_4774c8[level][i].initials[1] = g_name_input_497bf0[g_497cd8].letters[1];
    g_Level_high_scores_4774c8[level][i].initials[2] = g_name_input_497bf0[g_497cd8].letters[2];
    g_Level_high_scores_4774c8[level][i].score = g_Frog_score_data_495590[level][0].score;
    g_Level_high_scores_4774c8[level][i].field_08[0] = g_Frog_score_data_495590[level][0].field_08[0];
    g_Level_high_scores_4774c8[level][i].field_08[1] = g_Frog_score_data_495590[level][0].field_08[1];
    g_Level_high_scores_4774c8[level][i].field_08[2] = g_Frog_score_data_495590[level][0].field_08[2];
    g_Level_high_scores_4774c8[level][i].field_08[3] = g_Frog_score_data_495590[level][0].field_08[3];
    g_Level_high_scores_4774c8[level][i].field_08[4] = g_Frog_score_data_495590[level][0].field_08[4];
    g_497ce0[level] = 1;
}

/* FUNCTION 0x00416f40 */
void HighScoreEnterRaceScore_416f40(u32 level, u32 score)
{
    s32 i;
    s32 j;

    for (i = 0; i < 3; i++) {
        if (g_Level_high_scores_4774c8[level][i].score < score)
            break;
    }
    if (i == 3)
        return;
    if (i != 2) {
        j = 2;
        do {
            j--;
            g_Level_high_scores_4774c8[level][j + 1].initials[0] = g_Level_high_scores_4774c8[level][j].initials[0];
            g_Level_high_scores_4774c8[level][j + 1].initials[1] = g_Level_high_scores_4774c8[level][j].initials[1];
            g_Level_high_scores_4774c8[level][j + 1].initials[2] = g_Level_high_scores_4774c8[level][j].initials[2];
            g_Level_high_scores_4774c8[level][j + 1].score = g_Level_high_scores_4774c8[level][j].score;
            g_Level_high_scores_4774c8[level][j + 1].field_08[0] = g_Level_high_scores_4774c8[level][j].field_08[0];
            g_Level_high_scores_4774c8[level][j + 1].field_08[1] = g_Level_high_scores_4774c8[level][j].field_08[1];
            g_Level_high_scores_4774c8[level][j + 1].field_08[2] = g_Level_high_scores_4774c8[level][j].field_08[2];
            g_Level_high_scores_4774c8[level][j + 1].field_08[3] = g_Level_high_scores_4774c8[level][j].field_08[3];
            g_Level_high_scores_4774c8[level][j + 1].field_08[4] = g_Level_high_scores_4774c8[level][j].field_08[4];
        } while (j != i);
    }
    g_Level_high_scores_4774c8[level][i].initials[0] = g_name_input_497bf0[g_497cd8].letters[0];
    g_Level_high_scores_4774c8[level][i].initials[1] = g_name_input_497bf0[g_497cd8].letters[1];
    g_Level_high_scores_4774c8[level][i].initials[2] = g_name_input_497bf0[g_497cd8].letters[2];
    g_Level_high_scores_4774c8[level][i].score = score;
    g_Level_high_scores_4774c8[level][i].field_08[0] = 0;
    g_Level_high_scores_4774c8[level][i].field_08[1] = 0;
    g_Level_high_scores_4774c8[level][i].field_08[2] = 0;
    g_Level_high_scores_4774c8[level][i].field_08[3] = 0;
    g_Level_high_scores_4774c8[level][i].field_08[4] = 0;
    g_497ce0[level] = 1;
}

/* FUNCTION 0x00417090 */
s32 HighScoreCheckAllArcadeTimes_417090(s32 slot)
{
    u32 level;

    for (level = 0; level < 0x3c; level++) {
        if (g_Frog_score_data_495590[level][slot].initials[0] == 'Z') {
            if (HighScoreCheckArcadeTime_416ca0(level, g_Frog_score_data_495590[level][slot].score))
                return 1;
        }
    }
    return 0;
}

/* FUNCTION 0x004170d0 */
s32 HighScoreCheckAllRaceScores_4170d0(s32 slot)
{
    u32 i;

    for (i = 0; i < 10; i++) {
        if (g_Frog_score_data_495590[i * 6 + 5][slot].initials[0] == 'Z') {
            if (HighScoreCheckRaceScore_416ce0(i * 6 + 5, g_Frog_score_data_495590[i][slot].score))
                return 1;
        }
    }
    return 0;
}

/* FUNCTION 0x00417130 */
void HighScoreAddAllArcadeTimes_417130(s32 slot)
{
    u32 level;

    for (level = 0; level < 0x3c; level++) {
        if (g_Frog_score_data_495590[level][slot].initials[0] == 'Z')
            HighScoreEnterArcadeTime_416dc0(level, g_Frog_score_data_495590[level][slot].score);
    }
}

/* FUNCTION 0x00417170 */
void HighScoreAddAllRaceScores_417170(s32 slot)
{
    u32 i;

    for (i = 0; i < 10; i++) {
        if (g_Frog_score_data_495590[i * 6 + 5][slot].initials[0] == 'Z')
            HighScoreEnterRaceScore_416f40(i * 6 + 5, g_Frog_score_data_495590[i * 6 + 5][slot].score);
    }
}

/* FUNCTION 0x004171b0 */
void HSInputInitialiseCamera_4171b0(void)
{
    g_Option_viewport_ptr_b_4984e0->field_68 = g_4985e4;
    g_Option_viewport_ptr_b_4984e0->field_ac = 0x100;
    InitialiseCamera_41a190(g_Cameras_497120, g_Option_viewport_ptr_b_4984e0);
    {
        s16 *v = (s16 *)&g_Cameras_497120[7];

        v[0] = 0;
        v[1] = -0x960;
        v[2] = -0x100;
        v[4] = 0;
        v[5] = 0x400;
        v[6] = 0;
        *(s32 *)(v - 2) = 0; /* g_Cameras_497120[6] */
    }
    *(PTR32(void) *)&g_Cameras_497120[1] = g_Null_vector_475768;
}

typedef struct LETTER_OBJ {
    u8 field_00[0xa];
    u16 flags;
    PTR32(void) frame;
} LETTER_OBJ;

/* 0x10 bytes per player: the letter model that spins in. */
typedef struct LETTER_SPIN {
    PTR32(LETTER_OBJ) object;
    s32 angle;
    s32 slot;
    PTR32(void) model;
} LETTER_SPIN;

/* Both the object and its 0x2c block use this layout. */
typedef struct FX_OBJ {
    u8 field_00[0xc];
    u16 flags;
    s16 field_0e;
    u32 field_10;
    s32 field_14;
    u32 field_18[5];
    PTR32(struct FX_OBJ) params;
    u32 field_30;
} FX_OBJ;

typedef struct INPUT_190 {    /* an input slot: SLOT_499FC0 in u44fd00.c */
    u8 field_00[0x40];
    unsigned __int64 pressed;
    unsigned __int64 held;
    u8 field_50[0x140];
} INPUT_190;

#define LETTER_SPINS ((LETTER_SPIN *)g_497aa0)
#define LETTER_OBJS ((PTR32(LETTER_OBJ) *)g_497c30)
#define NAME_LETTERS (g_name_input_497bf0[0].letters)

extern u32 g_495124;
extern OWNER_MATRIX g_4ab6e0;
extern u8 g_48cdf0[0x100];
extern s32 g_Frog_input_ports_46f198;
extern u32 g_47d070;
extern INPUT_190 g_slots_499fc0[4];
extern char g_475eb0[];
extern u32 g_475f90[];
extern u8 g_477310[];

void __fastcall FrogStartPolyPiecePop_4096b0(FROG_2D4 *f);
s32 MRSNDPlaySound_44c290(s32 id, s16 *pos, s32 a, s32 b);
void *MRCreatePgen_44fb80(void *, void *, s32, void *);
void *MRCreate3DSprite_4540a0(void *, s32, void *);

/* Moves a frog over the 10x3 letter grid of the name-entry screen. */
/* FUNCTION 0x00417220 */
void HSInputUpdateFrog_417220(FROG_2D4 *f)
{
    s32 col;
    s32 moved;
    s32 cell;
    s32 row;
    s32 s;
    LETTER_SPIN *e;
    s32 c;

    row = f->row;
    col = f->col;
    cell = col + row * 10;
    switch (f->state) {
    case 0:
        moved = 0;
        f->pos[1] = g_497b00[cell]->t[1] << 16;
        if (((g_48cdf0[0xc8] & 1) || (g_47d070 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198].held & 4))) && row > 0) {
            f->dir = 0;
            moved = 1;
            f->row--;
        } else if (((g_48cdf0[0xd0] & 1) || (g_47d070 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198].held & 8))) && row < 2) {
            f->dir = 2;
            moved = 1;
            f->row++;
        } else if (((g_48cdf0[0xcb] & 1) || (g_47d070 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198].held & 1))) && col > 0) {
            f->dir = 3;
            moved = 1;
            f->col--;
        } else if (((g_48cdf0[0xcd] & 1) || (g_47d070 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198].held & 2))) && col < 9) {
            f->dir = 1;
            moved = 1;
            f->col++;
        } else if (LETTER_SPINS[f->index].model == NULL &&
                   ((g_48cdf0[0x1c] & 2) || (g_47d070 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198].pressed & 0x1010)))) {
            if (cell == 0x1c) {
                if (g_497a90[f->index] != 0) {
                    MRSNDPlaySound_44c290(5, 0, 0, 0);
                    g_497a90[f->index]--;
                    NAME_LETTERS[g_497a90[f->index] + f->index * 3] = ' ';
                    LETTER_SPINS[f->index].slot = g_497a90[f->index] + f->index * 3;
                    LETTER_SPINS[f->index].object = LETTER_OBJS[LETTER_SPINS[f->index].slot];
                    LETTER_SPINS[f->index].angle = 0;
                    if (g_49476c == 1)
                        LETTER_SPINS[f->index].model = MRGetResourceAddr_459500(0x94);
                    else
                        LETTER_SPINS[f->index].model = MRGetResourceAddr_459500(0x6b);
                }
            } else if (cell == 0x1d) {
                MRSNDPlaySound_44c290(0x11, 0, 0, 0);
                if (f->field_2b4 != NULL) {
                    FrogStartPolyPiecePop_4096b0(f);
                    if (g_495124 & 1) {
                        FX_OBJ *fx;

                        fx = (FX_OBJ *)MRCreatePgen_44fb80(g_475eb0, f->field_2b4->frame, 0x80, 0);
                        fx->params->field_30 = g_475f90[f->index];
                        MRAddObjectToViewport_44de00(fx, g_Option_viewport_ptr_b_4984e0, 0);
                    }
                    f->state = 6;
                    f->field_150->flags |= 6;
                }
            } else if (g_497a90[f->index] < 3) {
                MRSNDPlaySound_44c290(3, 0, 0, 0);
                if (cell < 0x1a)
                    NAME_LETTERS[g_497a90[f->index] + f->index * 3] = cell + 'A';
                else if (cell == 0x1a)
                    NAME_LETTERS[g_497a90[f->index] + f->index * 3] = '.';
                else if (cell == 0x1b)
                    NAME_LETTERS[g_497a90[f->index] + f->index * 3] = ' ';
                LETTER_SPINS[f->index].slot = g_497a90[f->index] + f->index * 3;
                LETTER_SPINS[f->index].object = LETTER_OBJS[LETTER_SPINS[f->index].slot];
                LETTER_SPINS[f->index].angle = 0;
                if (g_49476c == 1)
                    LETTER_SPINS[f->index].model = MRGetResourceAddr_459500(g_474a40[cell]);
                else
                    LETTER_SPINS[f->index].model = MRGetResourceAddr_459500(g_474ab8[cell]);
                g_497a90[f->index]++;
            }
        }
        if (moved == 1) {
            u32 i;

            for (i = 0; i < g_player_count_495180; i++) {
                if (i != f->index && ((FROG_2D4 *)g_players_498650)[i].state != 6 &&
                    ((FROG_2D4 *)g_players_498650)[i].col == f->col && ((FROG_2D4 *)g_players_498650)[i].row == f->row) {
                    f->col = col;
                    f->row = row;
                    goto place;
                }
            }
            MRSNDPlaySound_44c290(6, 0, 0, 0);
            f->state = 1;
            cell = f->col + f->row * 10;
            f->steps = 6;
            f->to_x = g_497b00[cell]->t[0];
            f->to_y = g_497b00[cell]->t[1];
            f->to_z = g_497b00[cell]->t[2];
            f->field_2c = f->pos[1];
            f->vx = (f->to_x * 0x10000 - f->pos[0]) / 6;
            f->vz = (f->to_z * 0x10000 - f->pos[2]) / 6;
            MRAnimEnvFlipbookSetAction_451510(f->model, 0);
            MRAnimEnvFlipbookSetCel_451560(f->model, 0);
        }
    place:
        *(u32 *)&f->matrix->m[0][0] = *(u32 *)&g_497b00[cell]->m[0][0];
        *(u32 *)&f->matrix->m[0][2] = *(u32 *)&g_497b00[cell]->m[0][2];
        *(u32 *)&f->matrix->m[1][1] = *(u32 *)&g_497b00[cell]->m[1][1];
        *(u32 *)&f->matrix->m[2][0] = *(u32 *)&g_497b00[cell]->m[2][0];
        f->matrix->m[2][2] = g_497b00[cell]->m[2][2];
        g_4ab630.m[0][0] = 0x1400;
        g_4ab630.m[1][1] = 0x1400;
        g_4ab630.m[2][2] = 0x1400;
        Func_447ab0(&g_4ab630, f->matrix);
        c = Func_446f00(f->dir << 10);
        s = Func_446ee0(f->dir << 10);
        g_4ab6e0.m[0][0] = c;
        g_4ab6e0.m[0][2] = s;
        g_4ab6e0.m[2][0] = -s;
        g_4ab6e0.m[2][2] = c;
        Func_447ab0(&g_4ab6e0, f->matrix);
        break;
    case 1:
        f->to_y = g_497b00[cell]->t[1];
        f->field_2c += ((f->to_y << 16) - f->field_2c) / f->steps;
        f->pos[1] = f->field_2c + ((f->steps - 3) * (f->steps - 3) - 9) * 0x80000;
        f->pos[0] += f->vx;
        f->pos[2] += f->vz;
        if (--f->steps == 0) {
            f->pos[1] = f->to_y << 16;
            f->pos[0] = f->to_x << 16;
            f->pos[2] = f->to_z << 16;
            f->state = 0;
            if (g_49476c == 1) {
                FX_OBJ *puff;

                puff = (FX_OBJ *)MRCreate3DSprite_4540a0(g_497b00[cell], 0x80, g_477310);
                MRAddObjectToViewport_44de00(puff, g_Option_viewport_ptr_b_4984e0, 0);
                puff->params->flags |= 0x1000;
                puff->params->field_0e = -8;
                puff->params->field_14 = 0xa0000;
            }
            MRAnimEnvFlipbookSetAction_451510(f->model, 1);
            MRAnimEnvFlipbookSetCel_451560(f->model, 0);
            MRSNDPlaySound_44c290(0xf, 0, 0, 0);
        }
        break;
    }
    f->matrix->t[0] = f->pos[0] >> 16;
    f->matrix->t[1] = f->pos[1] >> 16;
    f->matrix->t[2] = f->pos[2] >> 16;
    if (f->field_150 != NULL) {
        PTR32(void) *q;
        s32 n;
        s32 k;

        q = f->field_150->field_0c;
        if (f->state == 1) {
            n = (6 - f->steps) * 6 / 6;
            n = n >= 5 ? 5 : n;
            n = n > 0 ? n : 0;
            k = n;
        } else {
            k = 0;
        }
        q[1] = g_Frog_jump_shadow_offsets_46f248[k];
        q[0] = g_Frog_jump_shadow_textures_46f260[k];
    }
    e = &LETTER_SPINS[f->index];
    if (e->model != NULL) {
        e->angle += 0x100;
        if (e->angle == 0x500) {
            e->object->flags |= 0x100;
            e->object = (LETTER_OBJ *)MRCreateMesh_457be0(e->model, e->object->frame, 0x80, 0);
            LETTER_OBJS[e->slot] = e->object;
            MRAddObjectToViewport_44de00(e->object, g_Option_viewport_ptr_b_4984e0, 0);
            e->angle = -0x300;
            return;
        }
        if (e->angle == 0)
            e->model = NULL;
    }
}
/* ---- Variables ---- */
#ifndef FROGGER_PORT
s32 g_497a90[4];
SPIN_ENTRY g_497aa0[4];
PTR32(OWNER_MATRIX) g_497ae0[6];
PTR32(OWNER_MATRIX) g_497b00[30];
PTR32(OWNER_MATRIX) g_497b80[12];
PTR32(OWNER_MATRIX) g_497bb0[4];
s32 g_497bc0;
PTR32(SPRITE) g_497bd0[6];
NAME_INPUT g_name_input_497bf0[4];
PTR32(void) g_497c20[4];
PTR32(SPRITE) g_497c30[12];
PTR32(SPRITE) g_497c60[30];
s32 g_497cd8;
u8 g_497ce0[60];
u8 g_497d1c;
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u4160d0.h"
s32 g_4749e0[6] = {
#include "4749e0.h"
};
s32 g_4749f8[6] = {
#include "4749f8.h"
};
s32 g_474a10[12] = {
#include "474a10.h"
};
s32 g_474a40[30] = {
#include "474a40.h"
};
s32 g_474ab8[30] = {
#include "474ab8.h"
};
#endif
