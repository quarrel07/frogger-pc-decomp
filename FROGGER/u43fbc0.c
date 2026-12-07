/* FROGGER.EXE, functions 0x43fbc0 to 0x446470. */
#include <stddef.h>
#include "frogger.h"

typedef struct SPRITE_INFO {
    u8 field_00;
    u8 field_01;
    u8 w;  /* 0x02 */
    u8 h;  /* 0x03 */
} SPRITE_INFO;

typedef struct SPRITE {
    u8 field_00[0xc];
    u16 flags;      /* 0x0c */
    u8 field_0e[0x86];
    s16 x;          /* 0x94 */
    s16 y;          /* 0x96 */
} SPRITE;

typedef struct HOOKS {
    u8 field_00[0x50];
    FPTR32(void, __cdecl, field_50, (s32 a));
} HOOKS;

typedef struct PLAYER_SLOT {
    s32 id;
    s32 value;
    s32 active;
} PLAYER_SLOT;

typedef struct OBJ_FLAGS0C {
    u8 pad_00[0xc];
    u16 flags;     /* 0x0c */
} OBJ_FLAGS0C;

/* Two 0x30-byte shaded, textured quads at 0x48ab40. */
typedef struct QUAD_43F {
    u32 tag;
    u32 flags;     /* 0x04 */
    u32 field_08;
    u8 r0, g0, b0, code;
    s16 x0, y0;    /* 0x10 */
    u16 uv0;
    u16 field_16;
    s16 x1, y1;    /* 0x18 */
    u16 uv1;
    u16 field_1e;
    s16 x2, y2;    /* 0x20 */
    u16 uv2;
    u16 field_26;
    s16 x3, y3;    /* 0x28 */
    u16 uv3;
    u16 field_2e;
} QUAD_43F;

typedef struct SVECTOR {
    s16 vx, vy, vz, pad;
} SVECTOR;

/* One of the four 0x128-byte records at 0x497120. */
typedef struct CAM_440 {
    PTR32(void) matrix;
    PTR32(void) target;  /* 0x04 */
    u8 field_08[0x10];
    s32 count;     /* 0x18 */
    SVECTOR off;   /* 0x1c */
    SVECTOR look;  /* 0x24 */
    SVECTOR field_2c;
    SVECTOR field_34;
    u8 field_3c[0xec];
} CAM_440;

typedef struct OBJ_NODE {
    PTR32(struct OBJ_NODE) next;
    u32 field_04;
    s16 type;      /* 0x08 */
    u16 flags;     /* 0x0a */
} OBJ_NODE;

/* 400-byte input slots (SLOT_499FC0 in u44fd00.c): 64 held bits at +0x40. */
typedef struct INPUT_43E {
    u16 state;
    u16 flags;
    u8 pad_04[0x3c];
    unsigned __int64 held;     /* 0x40 */
    unsigned __int64 pressed;  /* 0x48 */
    u8 pad_50[0x190 - 0x50];
} INPUT_43E;

typedef struct ROW84 {        /* as in u43a3a0.c */
    u32 field_00;
    s32 field_04;
    u32 field_08[15];
    s32 field_44;
    u32 field_48[15];
} ROW84;

typedef struct LEVEL_440 {
    s32 id;
    s32 anim;      /* 0x04 */
    s32 field_08;
} LEVEL_440;

typedef struct FADE_440 {
    u8 pad_00[8];
    u8 r, g, b;    /* 0x08 */
    u8 pad_0b[0x24 - 0xb];
} FADE_440;

typedef struct APPFLAGS_440 {
    u8 pad_00[0x48];
    u32 field_48;
} APPFLAGS_440;

/* Copies x and y as one dword, then z. */
#define COPY_VEC_440(a, b) (*(u32 *)&(a)->vx = *(u32 *)&(b)->vx, (a)->vz = (b)->vz)
#define SPR_Y(p) (((SPRITE *)(p))->y)

typedef struct SHADOW_43F {
    u8 pad_00[8];
    u16 flags;     /* 0x08 */
    u8 field_0a;
    u8 field_0b;
    PTR32(PTR32(void)) field_0c;
} SHADOW_43F;

/* One player record (0x2d4 bytes). Only the fields used here are named.
   The options screen moves its frog with the first one. */
typedef struct PLAYER_43F {
    u32 flags;
    s32 state;     /* 0x04 */
    s32 index;
    s32 dir;       /* 0x0c */
    u8 pad_10[0x24 - 0x10];
    s32 row;       /* 0x24 */
    u8 pad_28[4];
    s32 field_2c;
    s32 pos[3];    /* 0x30 */
    u8 pad_3c[0x68 - 0x3c];
    s32 steps;     /* 0x68 */
    u8 pad_6c[4];
    s32 vx;        /* 0x70 */
    u8 pad_74[4];
    s32 vz;        /* 0x78 */
    u8 pad_7c[4];
    s16 to_x;      /* 0x80 */
    s16 to_y;
    s16 to_z;
    s16 pad_86;
    PTR32(struct MATRIX_43E) matrix;  /* 0x88 */
    u8 pad_8c[0x148 - 0x8c];
    s32 field_148;
    s32 field_14c;
    PTR32(SHADOW_43F) field_150;
    u8 pad_154[0x2d4 - 0x154];
} PLAYER_43F;

typedef struct OBJ_FLAGS {
    u8 pad_00[0xa];
    u16 flags;     /* 0x0a */
} OBJ_FLAGS;

/* PSX-style rotation matrix with translation. */
typedef struct MATRIX_43E {
    s16 m[3][3];
    s16 pad_12;
    s32 t[3];
} MATRIX_43E;

typedef struct OBJ_4984E0 {
    u8 pad_00[0xa];
    u16 field_0a;
    u8 pad_0c[0x58];
    PTR32(u8) field_64;
    s32 field_68;
    u8 pad_6c[0x40];
    u16 field_ac;
} OBJ_4984E0;

typedef struct FLAGS1E_442 {
    u8 pad_00[0x1e];
    u16 flags;     /* 0x1e */
} FLAGS1E_442;

typedef struct STATE_442 {
    u8 pad_00[8];
    u16 flags;     /* 0x08 */
    u16 field_0a;
    u8 pad_0c[2];
    u16 field_0e;
} STATE_442;

/* Five 0x24-byte colored boxes behind the talk text. */
typedef struct TALK_POLY {
    u32 field_00;
    s32 field_04;
    u8 r, g, b;    /* 0x08 */
    u8 field_0b;
    s16 x0, y0;    /* 0x0c */
    s16 x1, y1;
    s16 x2, y2;
    s16 x3, y3;
    s16 field_1c[4];
} TALK_POLY;

typedef struct FROG_MODELS {
    u32 field_00[7];
    PTR32(void) headers[4];    /* 0x1c */
    u32 sets_2c[4];    /* 0x2c */
    u32 field_3c[10];
} FROG_MODELS;

typedef struct OBJ2C_444 {
    u8 pad_00[0xc];
    u16 flags;     /* 0x0c */
    s16 field_0e;
    u8 pad_10[4];
    s32 field_14;
} OBJ2C_444;

typedef struct OBJ_444 {
    u8 pad_00[0x2c];
    PTR32(OBJ2C_444) field_2c;
} OBJ_444;

typedef struct TEXINFO_443 {
    u8 pad_00[2];
    u8 w;          /* 0x02 */
    u8 pad_03[7];
    u16 field_0a;
    u8 pad_0c[4];
} TEXINFO_443;

typedef struct PART_443 {
    u8 pad_00[0xc];
    u16 flags;     /* 0x0c */
    u16 field_0e;
    u8 r, g, b, a; /* 0x10 */
    s32 field_14;
    u8 pad_18[0x1a];
    u16 field_32;
    u16 field_34;
} PART_443;

typedef struct MODEL_443 {
    u8 pad_00[0x2c];
    PTR32(PART_443) field_2c;
} MODEL_443;

typedef struct ZONE_444 {
    s32 id;
    s32 field_04;
    u8 pad_08[0x24];
    PTR32(u8) field_2c;
    u8 pad_30[0x2c];
} ZONE_444;

typedef struct TEXTS_40D {
    u32 field_00;
    PTR32(u8) field_04[5];
    PTR32(PTR32(u8)) field_18[5];
    PTR32(u8) field_2c;
    PTR32(u8) field_30[4];
    PTR32(u8) field_40;
    PTR32(u8) field_44[6];
} TEXTS_40D;

typedef struct WIBBLE_497A18 {
    s32 count;
    PTR32(void) vertices;
} WIBBLE_497A18;

typedef struct VIEW_68 {
    u8 pad_00[0x68];
    s32 field_68;
    s32 field_6c;
    s32 field_70;
    s32 field_74;
    s32 field_78;
} VIEW_68;

void *MRAllocateTextArea_459680(s32, void *, void *, s32, s32, s16 y, s16 f, s32 g);
void MRFreeTextArea_459990(void *);
void OptionsTidyMemory_445a40(s32);
void VersionStartup_43fbc0(void);
void VersionUpdate_43fc90(void);
void VersionShutdown_43fcb0(void);
void Func_43fd00(void);
void Func_43fde0(void);
void Func_43fe10(void);
s32 MRLoadResource_459120(s32 id);
void MRProcessResource_4593a0(s32 id);
void MRUnloadResource_459480(s32 id);
void Func_45a870(void);
void MRSetDisplayClearColour_44d4f0(s32 r, s32 g, s32 b);
void Func_423920(s32 track, const char *name);
void MRChangeSprite_454160(SPRITE *sprite, SPRITE_INFO *info);
void InitialiseVab_40e590(void);
void Func_40d2f0(void);
void Func_40d320(void);
void KillOptionsForStream_40d640(void);
s32 Func_43d6a0(s32 index);
s32 MRCreateDisplay_44d040(void);
void CreateOptionsAfterStream_40d4c0(void);
void UnloadOptionsResources_445a90(void);
void LoadOptionsResources_445a70(void);
void UpdateSpriteDisplay_40e350(u8 *obj, u8 *text, s32 x, s32 y);
void Func_439d10(void);
s32 MREnableDisplayClear_44d4b0(void);
void Func_43ecd0(s32);
void GameUpdateControllers_434c90(void);
void UpdateControllerInputFlags_42fb80(void);
void HSDeinitialiseScrollyHighScore_42e500(void);
void Func_43ab80(void);
void *MRGetResourceAddr_459500(s32 id);
s32 Func_43b510(void);
void Func_43ad90(void);
void OptionsCameraSnapToMain_445d00(void);
void Func_44ce30(u8 *src, u8 *dst);
void GameEnd_430560(s32);
s32 MRSNDPlaySound_44c290(s32 id, s16 *pos, s32 flags, s32 pitch);
void ShutdownOptionsMusic_446470(void);
void PlayOptionsMusic_446450(void);
s32 MRGetAsyncStatus_437200(s32 anim);
void GameMainloop_431240(void);
void GamePauseAddPrim_42fcb0(void);
u32 SelectGetLevelFlags_40eb10(s32 id);
void HSInitialiseScrollyHighScore_42dd20(void);
void StopLoadingSfxLoop_40e860(void);
void HSUpdateScrollyHighScores_42e5a0(void);
void Func_42e740(void);
void MakeSpriteVisible_40d490(void);
void *SelectGetLevelPointer_40ebb0(s32 id);
void GameInitialise_430170(void);
void HighScoreInitialiseData_4160d0(void);
void OptionsCameraMoveToOptions_445d50(void);
void GameStart_4301d0(void);
void LevelStart_4306c0(s32 mode);
void OptionKill3DSprites_40d6a0(void);
void *Func_40e410(s16 x, s16 y, void *, u8 *text, s32);
u8 *MRCreate2DSprite_453f50(s16 x, s16 y, void *, u8 *text, s32);
void Func_40e3f0(void *o);
s32 Func_438a90(void);
void HSUpdateWater_42d8c0(void);
void Func_42d970(void);
void OptionsCameraMoveToMain_445cc0(void);
void MRKill2DSprite_454080(void *p);
void OptionClearSpcores_40d3d0(void);
void *MRAllocMem_446c60(u32 size, const char *name);
void *MRCreateMesh_457be0(void *model, void *m, s32 n, s32 kind);
void MRAddObjectToViewport_44de00(void *obj, void *p, s32 arg);
void FrogSelectionCreateFrog_4433d0(s32, s32);
void HSUpdateScrollyCamera_42e790(void);
void MRAnimEnvSingleSetAction_453e00(void *env, s16 n);
void Func_447170(SVECTOR *r, MATRIX_43E *m);
void Func_447ab0(MATRIX_43E *, MATRIX_43E *);
void HSProjectMatricesOntoWaterSurface_42e920(void *m, s32 n, MATRIX_43E *parent);
void HSUpdateFlying_42ee70(void);
void MRFreeMem_446e00(void *memory);
void MRAnimEnvDestroyByDisplay_453d80(void *p);
void Func_4426f0(s32);
s32 MNHost_41b300(void);
void Func_439c10(s32);
void Func_439cd0(s32);
s32 *MNGetPlayerList_41b4a0(void);
s32 MNGetPlayerNumber_41b2f0(void);
void SendGenericMessage_438a50(s32 id);
void MNFindCurrentGamePlayers_41bc10(void);
s32 Func_442c90(s32, s32);
s32 Func_439c50(void);
void MNCloseSession_41c300(void);
void MNIssuePlayerNumbers_41b1e0(void);
void MNStopPoll_41b2e0(void);
void MNSignalGameStart_41b190(void);

#ifdef FROGGER_PORT
void MNSetGameMessageHandlerCallback_41b1b0(void (*f)(void)); /* VC 4.2 takes it undeclared: one more name changes 0x442120 */
#endif

void Func_41b160(void);
s32 GameMessageHandlerCallBack_437260(void);
void Func_4432b0(s32, s32);
void Func_443360(void);
void MRBuildText_4599e0(void *, void *, s32);
char *strcpy(char *d, const char *s);
char *strcat(char *d, const char *s);
void Func_439d70(char *name);
void MRFreeTextAreaPhysically_4599b0(void *node);
void *MRAnimEnvSingleCreateWhole_452f40(void *data, u16 model, u16 n, void *p);
void *MRAnimEnvSingleCreateLWTransforms_4534b0(void *env);
u8 MRAnimEnvSingleSetPartFlags_4533b0(void *env, u16 part, u8 flag);
void MRAnimEnvSingleSetImportedTransform_4534e0(void *env, s32 part, void *p);
void *MRAnimAddEnvToViewport_452e20(void *env, void *owner, s16 arg);
void OptUpdateGame_445910(void);
void Func_445980(void);
void SendOptionsStartGame_4388e0(s32 id, s32, s32);
void Func_4300a0(u32 id, s32 loop);
void Func_4300e0(void);
void Func_435490(s32, u32);
void MRSNDSetVolumeLevel_44cd40(s32 kind, s32 value);
void __fastcall LiveEntityChangeVolume_42bd60(s32, s32);
void Func_4354e0(void);
void MRReadInput_450da0(void);
void MRSNDUpdateSound_44c4d0(void);
OBJ_444 *MRCreate3DSprite_4540a0(void *m, s32 n, void *p);
void *CreateShadow_4010d0(void *, void *m, void *);
u8 MRAnimEnvSingleClearPartFlags_453430(void *env, s32 part, s32 flag);
void OptionsSetupVolumeLogAnimatedPolys_444040(u8 *obj, s32 n);
void MRMeshAnimatedPolySetCel_458190(u8 *obj, s32 i, s32 v);
void MRSNDKillSound_44c6c0(s32 handle);
void Func_40e490(void);
void Func_447c70(MATRIX_43E *, MATRIX_43E *, MATRIX_43E *out);
s32 Func_446f00(s32 angle);
s32 Func_446ee0(s32 angle);
s32 HSGetWaterSurfaceInfoFromXZ_42e7c0(s32 x, s32 z, u32 *, u32 *);
void UpdateEffects_401290(void);
void OptionsUpdateFrog_444720(void);
void LanguageSelectionUpdate_444d60(void);
void LanguageSelectionShutdown_444d70(void);
__declspec(dllimport) u32 __stdcall GetUserDefaultLCID(void);
void Func_40e3b0(void *t, void *g, s32 x, s32 y);
void HUDGetDigits_414570(u32 value, s32 *, s32 *, s32 *);
void SelectSetLevelFlags_40eaa0(s32 id, s32 flags);
void Func_430110(void);
void Func_434dc0(s32 x, s32 y, s32 w, s32 h);
void PlayZoneComplete_43e580(void);
void Func_434e70(void);
void UnlinkEntities_42b5f0(void);
void UpdatePathRunners_41cd30(void);
void UpdateLiveEntities_42a530(void);
void LinkEntities_42b680(void);
void UpdateFrogs_4054e0(void);
void UpdateCameras_41a310(void);
void MRUpdateFrames_458590(void);
void __stdcall MRUpdateObjects_458440(void);
void UpdateFrogAnimationScripts_429260(void);
void MRAnimUpdateEnvironments_452c60(void);
void __stdcall MRUpdateMeshesAnimatedPolys_457d10(void);
void MRUpdateViewportRenderMatrices_44e9c0(void);
void MapUpdateAnimatedPolys_419ef0(void);
void MRUpdateViewport2DSpriteAnims_44ea50(u8 *obj);
void __fastcall WaterWibbleVertices_427c80(void *list, s32 n);
void UpdateScoreSprites_411a20(void);
void UpdateHUD_412420(void);
void CreateMapViewList_4289f0(u32 i);
void __fastcall CreateMapGroups_4188b0(u32 i);
void UpdateSkyLand_419d00(void);
void MRRenderViewport_44e470(u8 *obj);
void MRUpdateViewportMeshInstancesAnimatedPolys_457e90(u8 *obj);
void MRSetActiveViewport_44ea80(u8 *obj);
void __fastcall RenderMap_4188f0(u32 i);
void MRClearAllViewportOTs_44d380(void);
void Func_445ab0(void);
void Func_445ba0(void);
void Func_445b70(void);
void Func_445c50(void);
void Func_43f010(void);
void MRRotateMOF_44f600(void *set, MATRIX_43E *m);
void HSInitialiseWater_42d5a0(void *tex, void *bed);
void InitialiseOptionsCamera_445c70(void);
void HSDeinitialiseWater_42dce0(void);
void InitialiseCamera_41a190(void *, OBJ_4984E0 *);
s32 MNIsNetGameRunning_41b2d0(void);
void PlayLevelMusic_43e5a0(s32 id);

extern u32 g_Frog_control_methods_46f0b8[4][10];    /* rows of 10 button masks */
extern s32 g_Frog_input_ports_46f198[];
extern PTR32(void) g_Frog_jump_shadow_offsets_46f248[];
extern PTR32(void) g_Frog_jump_shadow_textures_46f260[];
extern s32 g_46f87c;
extern ZONE_444 g_Sel_arcade_levels_471cb8[];
extern PTR32(void) g_473f30[];
extern PTR32(void) g_474318[5];
extern PTR32(void) g_474330[5];
extern s32 g_474dc4;
extern s32 g_music_track_4750c8;
extern u8 g_Null_vector_475768[];
extern volatile s32 g_timer_ticks_475918;
extern s32 g_timer_half_ticks_47591c;
extern s16 g_475928;
extern s32 g_475944;
extern s32 g_475940;
extern u8 g_477310[];
extern u16 g_477378[];
extern s32 g_4773e4;
extern s32 g_4773e8;
extern s32 g_4773f8;
extern s32 g_478694;
extern PTR32(void) g_47869c;
extern s32 g_4786f0;
extern s32 g_478738;
extern ROW84 g_47d070[4];
extern u8 g_47f350[];
extern s32 g_48441c;
extern LEVEL_440 g_484420[];
extern PTR32(u8) g_484780[];
extern s32 g_485310[];
extern s32 g_485328[];
extern s32 g_485340[][2];
extern PTR32(TEXINFO_443) g_485370[];
extern u8 g_4853dc;
extern s32 g_4853e0;
extern s32 g_4853e8[];
extern s32 g_4853fc;
extern u32 g_485400[]; /* holds pointers; the element type is a placeholder */
extern s32 g_48544c;
extern s32 g_485450;
extern s32 g_485454;
extern s32 g_485458;
extern s32 g_Game_over_no_new_sound_48545c;
extern s32 g_485460;
extern s32 g_485464;
extern PTR32(void) g_485468[];
extern PTR32(void) g_485478[];
extern PTR32(void) g_485488[];
extern PTR32(void) g_485498[];
extern PTR32(void) g_4854a8[];
extern s32 g_4854b4;
extern s32 g_4854b8;
extern PTR32(char) g_4854c0[];
extern PTR32(char) g_4858c0[12];
extern PTR32(char) g_4858f0[2];
extern PTR32(char) g_4858f8[3];
extern PTR32(char) g_485908[3];
extern PTR32(VIEW_68) g_488720;
extern PTR32(APPFLAGS_440) g_MRDisplay_ptr_488980;
extern PTR32(HOOKS) g_488984;
extern s32 g_488988;
extern s32 g_48a5c4;
extern s32 g_48a5c8;
extern s32 g_48a838;
extern u8 g_48a840[];
extern u32 g_48a880;
extern s32 g_48a884;
extern PTR32(OBJ_FLAGS0C) g_48a888;
extern TEXTS_40D g_48a890;
extern s32 g_48a8ec;
extern PTR32(u8) g_48a8f0;
extern PTR32(u8) g_48a8f4;
extern PTR32(u8) g_48a8f8;
extern PTR32(u8) g_48a8fc;
extern PTR32(u8) g_48a900[39]; /* guess: only element 0 is used; the size comes from the next variable */
extern s32 g_48a99c;
extern PTR32(u8) g_48a9a0;
extern PTR32(void) g_48a9b0[6];
extern PTR32(u8) g_48a9d0[6];
extern PTR32(s32) g_48a9e8;
extern PTR32(u8) g_48a9ec;
extern PTR32(s32) g_48a9f0;
extern PTR32(OBJ_FLAGS) g_48aa00[];
extern u32 g_48aa18;
extern u8 g_48aa20[];
extern u8 g_48aa60[];
extern u8 g_48aaa0[];
extern u8 g_48aae0[];
extern PTR32(void) g_48ab20;
extern s16 g_48ab24;
extern s32 g_48ab28;
extern PTR32(u8) g_48ab2c;
extern PTR32(u8) g_Playagain_ex_sprite_ptr_48ab30;
extern QUAD_43F g_48ab40[2];
extern PTR32(OBJ_FLAGS0C) g_48aba0;
extern PTR32(void) g_48abb0[];
extern u32 g_48abc0;
extern PTR32(u8) g_48abd0[];
extern s32 g_48abe0;
extern s32 g_48abe4;
extern PTR32(u8) g_48abe8;
extern PTR32(u8) g_48abec;
extern PTR32(u8) g_48abf0;
extern PTR32(u8) g_48abf4;
extern s32 g_48ac00[4];
extern PTR32(void) g_48ac10;
extern s32 g_48ac14;
extern s32 g_48ac18;
extern s32 g_48ac1c;
extern PTR32(void) g_48ac20;
extern s32 g_48ac24;
extern s32 g_48ac28;
extern s32 g_48ac2c;
extern s32 g_48ac30;
extern s32 g_48ac40[];
extern PTR32(OBJ_FLAGS0C) g_48ac50;
extern PTR32(u8) g_Playagain_pa_sprite_ptr_48ac54;
extern s32 g_48ac58;
extern PTR32(OBJ_FLAGS0C) g_48ac5c;
extern PTR32(void) g_48ac60;
extern PTR32(void) g_48ac64;
extern PTR32(TEXINFO_443) g_48ac70[];
extern PTR32(void) g_48ac80[];
extern PTR32(void) g_48ac90;
extern PTR32(u8) g_Playagain_cc_sprite_ptr_48ac94;
extern s32 g_48ac98;
extern FROG_MODELS g_Model_MOF_ptrs_48acd0;

/* The keyboard: one byte per DirectInput key code. Bit 0: held, bit 1: just pressed. */
extern u8 g_48cdf0[];
extern s32 g_Map_mof_index_48d330;
extern SPRITE_INFO g_48d790;
extern u8 g_4912b0[];
extern u8 g_491f60[];
extern u16 g_493300[8];
extern s32 g_multiplayer_494760;
extern s32 g_part_list_count_494764;
/* The width and height of the screen. */
extern s32 g_Game_display_width_a_4951c8;
extern s32 g_Game_display_height_49512c;
extern s32 g_Game_map_494768;
extern s32 g_49476c;
extern u32 g_Game_flags_494774;
extern PTR32(u8) g_495080[5];
extern PTR32(u8) g_495094;
extern s32 g_495098;
extern s32 g_49509c;
extern s32 g_4950cc;
extern s32 g_Game_map_theme_g_495118;
extern u32 g_495124;
extern s32 g_495130;
extern u32 g_player_count_495180;
extern FADE_440 g_495210[];
extern s32 g_High_score_view_flyon_counter_4952c4;
extern PTR32(void) g_4952d0;
extern PTR32(void) g_4952f8;
extern PTR32(void) g_495380[];
extern u16 g_4953e0[5];
extern PTR32(OBJ_FLAGS) g_4953f0[];
extern u8 g_495470[];
extern PTR32(void) g_495498;
extern s32 g_49549c;
extern PTR32(void) g_4954a0;
extern PTR32(void) g_495548;
extern PTR32(OBJ_FLAGS) g_495560;

/* Four 20-byte scores for each of the 60 levels (SCORE_ENTRY in u4160d0.c). */
extern s32 g_Frog_score_data_495590[0x3c][20];
extern s32 g_High_score_view_flyoff_counter_bz_496850;
extern s32 g_496858;
extern PTR32(MATRIX_43E) g_4968d8;
extern PTR32(OBJ_FLAGS) g_4968e0[];
extern s32 g_event_bits_496d34;
extern s32 g_496f3c;
extern CAM_440 g_Cameras_497120[4];
extern WIBBLE_497A18 g_497a18;
extern u8 g_497d20[10];
extern PTR32(s32) g_497f10;
extern s32 g_49830c;
extern PTR32(SPRITE) g_4983d4;
extern s32 g_498494;
extern s32 g_49849c;
extern PTR32(OBJ_4984E0) g_Option_viewport_ptr_b_4984e0;
extern s32 g_Option_page_request_g_498500;
extern PTR32(void) g_498510[9];
extern s32 g_4985bc;
extern s32 g_4985e0;
extern s32 g_4985e4;
extern s32 g_498610;
extern PLAYER_SLOT g_498620[];
extern PLAYER_43F g_players_498650[4];
extern PTR32(PTR32(OBJ_NODE)) g_MRObject_root_ptr_499d40;
extern INPUT_43E g_slots_499fc0[4];
extern s32 g_MRFrame_number_l_49aa98;
extern s32 g_MRFrame_index_49aaa0;
extern MATRIX_43E g_4ab630;
extern MATRIX_43E g_MRRot_matrix_X_e_4ab6a0;
extern MATRIX_43E g_4ab6e0;

/* FUNCTION 0x0043FBC0 */
void VersionStartup_43fbc0(void)
{
    g_48ac00[0] = (s32)ADDR32(MRAllocateTextArea_459680(0, g_47f350, PTR_OF(void *, g_4985bc), 100, 0, (g_Game_display_height_49512c >> 1) - 20, g_Game_display_width_a_4951c8, 16));
    g_48ac00[1] = (s32)ADDR32(MRAllocateTextArea_459680(0, g_47f350, PTR_OF(void *, g_4985bc), 100, 0, (g_Game_display_height_49512c >> 1) + 20, g_Game_display_width_a_4951c8, 16));
    g_48ac00[2] = (s32)ADDR32(MRAllocateTextArea_459680(0, g_47f350, PTR_OF(void *, g_4985bc), 100, 0, (g_Game_display_height_49512c >> 1) + 30, g_Game_display_width_a_4951c8, 16));
    g_48ac00[3] = (s32)ADDR32(MRAllocateTextArea_459680(0, g_47f350, PTR_OF(void *, g_4985bc), 100, 0, (g_Game_display_height_49512c >> 1) + 40, g_Game_display_width_a_4951c8, 16));
}

/* FUNCTION 0x0043FC90 */
void VersionUpdate_43fc90(void)
{
    if (g_48cdf0[0x1c] & 2)
        g_Option_page_request_g_498500 = 3;
}

/* FUNCTION 0x0043FCB0 */
void VersionShutdown_43fcb0(void)
{
    MRFreeTextArea_459990(PTR_OF(void *, g_48ac00[3]));
    MRFreeTextArea_459990(PTR_OF(void *, g_48ac00[2]));
    MRFreeTextArea_459990(PTR_OF(void *, g_48ac00[1]));
    MRFreeTextArea_459990(PTR_OF(void *, g_48ac00[0]));
    OptionsTidyMemory_445a40(0);
}

/* FUNCTION 0x0043FD00 */
void Func_43fd00(void)
{
    MRSetDisplayClearColour_44d4f0(0, 0, 0);
    if (g_music_track_4750c8 != 0x5e)
        Func_423920(0x5e, "winmaps\\options.pal");
    MRLoadResource_459120(0x11);
    MRProcessResource_4593a0(0x11);
    MRUnloadResource_459480(0x11);
    Func_45a870();
    if (g_488984->field_50 != NULL)
        g_488984->field_50(0);
    MRChangeSprite_454160(g_4983d4, &g_48d790);
    g_4983d4->x = (g_Game_display_width_a_4951c8 >> 1) - (g_48d790.w >> 1);
    g_4983d4->y = (g_Game_display_height_49512c >> 1) - (g_48d790.h >> 1);
    g_4983d4->flags &= ~1;
    g_48ac14 = g_timer_half_ticks_47591c + 0x5a;
}

/* FUNCTION 0x0043FDE0 */
void Func_43fde0(void)
{
    if (g_timer_half_ticks_47591c > g_48ac14) {
        g_Game_map_theme_g_495118 = 0;
        InitialiseVab_40e590();
        g_Option_page_request_g_498500 = 3;
    }
}

/* FUNCTION 0x0043FE10 */
void Func_43fe10(void)
{
    Func_40d2f0();
    g_4983d4->flags |= 1;
}

/* FUNCTION 0x0043FE20 */
void HasbroLogoUpdate_43fe20(void)
{
    Func_40d320();
    KillOptionsForStream_40d640();
    Func_43d6a0(1);
    MRCreateDisplay_44d040();
    CreateOptionsAfterStream_40d4c0();
    Func_40d2f0();
    g_Option_page_request_g_498500 = 5;
}

/* FUNCTION 0x0043FE50 */
void MillenniumLogoUpdate_43fe50(void)
{
    g_Option_page_request_g_498500 = 7;
}

/* FUNCTION 0x0043FE60 */
void IntroStartup_43fe60(void)
{
    Func_40d320();
    KillOptionsForStream_40d640();
    Func_43d6a0(2);
    MRCreateDisplay_44d040();
    CreateOptionsAfterStream_40d4c0();
    Func_40d2f0();
}

/* FUNCTION 0x0043FE90 */
s32 IntroUpdate_43fe90(void)
{
    s32 *p = &g_48544c;
    g_Option_page_request_g_498500 = 8;
    if (*p == 1)
        *p = 0;
    g_485460 = 1;
    return PORT_RET0(UnloadOptionsResources_445a90());
}

/* FUNCTION 0x0043FEC0 */
void MainOptionsStartup_43fec0(void)
{
    s32 i;
    u32 w;
    s32 n;
    u8 m;
    QUAD_43F *q;

    Func_439d10();
    MRLoadResource_459120(g_4853e8[g_48a99c]);
    MRProcessResource_4593a0(g_4853e8[g_48a99c]);
    MRUnloadResource_459480(g_4853e8[g_48a99c]);
    if (g_music_track_4750c8 != 0x5e)
        Func_423920(0x5e, "winmaps\\options.pal");
    Func_43ecd0(0);
    LoadOptionsResources_445a70();
    i = g_495098 * 370 + g_48a99c;
    UpdateSpriteDisplay_40e350((u8 *)g_48aba0, (g_484780 + 100)[i], g_Game_display_width_a_4951c8 >> 1, g_Game_display_height_49512c - g_475940 + 0x50);
    i = g_495098 * 370 + g_48a99c;
    UpdateSpriteDisplay_40e350((u8 *)g_48a888, (g_484780 + 110)[i], g_Game_display_width_a_4951c8 >> 1, (g_475944 + 5) * 0x10 - g_475940 + g_Game_display_height_49512c);
    i = g_495098 * 370 + g_48a99c;
    UpdateSpriteDisplay_40e350((u8 *)g_48ac5c, (g_484780 + 105)[i], g_Game_display_width_a_4951c8 >> 1, g_475944 * 0x20 - g_475940 + g_Game_display_height_49512c + 0x50);
    i = g_495098 * 370 + g_48a99c;
    UpdateSpriteDisplay_40e350((u8 *)g_48ac50, (g_484780 + 135)[i], g_Game_display_width_a_4951c8 >> 1, g_475944 * 0x30 - g_475940 + g_Game_display_height_49512c + 0x50);
    g_498510[0] = g_48aba0;
    g_498510[1] = g_48a888;
    g_498510[2] = g_48ac5c;
    g_498510[3] = g_48ac50;
    g_498510[4] = 0;
    m = (g_484780 + 105)[g_495098 * 370 + g_48a99c][2] > (g_484780 + 135)[g_495098 * 370 + g_48a99c][2] ? (g_484780 + 105)[g_495098 * 370 + g_48a99c][2] : (g_484780 + 135)[g_495098 * 370 + g_48a99c][2];
    m = m > (g_484780 + 110)[g_495098 * 370 + g_48a99c][2] ? m : (g_484780 + 110)[g_495098 * 370 + g_48a99c][2];
    m = m > (g_484780 + 100)[g_495098 * 370 + g_48a99c][2] ? m : (g_484780 + 100)[g_495098 * 370 + g_48a99c][2];
    w = m + 0x10;
    if (g_49509c == 1)
        w = (m + 0x10) * 2;
    if (g_495124 & 1) {
        for (n = 0, q = g_48ab40; n < 2; n++, q++) {
            q->r0 = 0x40;
            q->g0 = 0x40;
            q->b0 = 0x40;
            q->code = 0x80;
            q->flags = 0x20003;
            q->field_16 = 1;
            q->field_1e = 1;
            q->field_26 = 1;
            q->field_2e = 1;
            q->flags |= 0x40000;
            q->x0 = (g_Game_display_width_a_4951c8 >> 1) - (w >> 1);
            q->y0 = g_Game_display_height_49512c - g_475940 - 8;
            q->x1 = (g_Game_display_width_a_4951c8 >> 1) + (w >> 1);
            q->y1 = g_Game_display_height_49512c - g_475940 - 8;
            q->x2 = (g_Game_display_width_a_4951c8 - w) >> 1;
            q->y2 = (g_484780 + 135)[g_495098 * 370 + g_48a99c][3] - g_475940 + g_Game_display_height_49512c + 0x40;
            q->x3 = (g_Game_display_width_a_4951c8 + w) >> 1;
            q->y3 = (g_484780 + 135)[g_495098 * 370 + g_48a99c][3] - g_475940 + g_Game_display_height_49512c + 0x40;
            q->uv0 = g_493300[2];
            q->uv1 = g_493300[4];
            q->field_08 = g_493300[5];
            q->uv2 = g_493300[6];
            q->uv3 = g_493300[7];
        }
    }
    g_High_score_view_flyon_counter_4952c4 = 10;
    g_48ab28 = 0;
    g_48abe0 = 0;
    g_High_score_view_flyoff_counter_bz_496850 = 0;
    g_496858 = 0;
    g_48ab24 = 4;
    if (g_485460 == 1) {
        g_Cameras_497120[0].count = 1;
        g_485460 = 0;
    } else {
        g_Cameras_497120[0].count = 10;
    }
    g_498620[0].id = 0;
    if (g_46f87c == 1)
        Func_40d320();
    if (g_4950cc == 1)
        MREnableDisplayClear_44d4b0();
}

/* State machine on g_48ab24 with a four-item menu on g_48ab28. */
/* FUNCTION 0x00440320 */
void MainOptionsUpdate_440320(void)
{
    s32 n;
    s32 i;
    s16 dy;
    OBJ_NODE *node;
    u8 c;
    s32 anim;
    u32 v;
    FADE_440 *fade;
    s32 done;

    Func_43ab80();
    switch ((u16)g_48ab24) {
    case 0:
        switch (g_485454) {
        case 0:
            g_High_score_view_flyoff_counter_bz_496850 = 10;
            g_High_score_view_flyon_counter_4952c4 = 0;
            g_485458 = 1;
            ShutdownOptionsMusic_446470();
            UnloadOptionsResources_445a90();
            g_player_count_495180 = 1;
            g_part_list_count_494764 = 1;
            g_Game_map_494768 = g_49476c ? (g_484420 + 35)[g_48441c].id : g_484420[g_48441c].id;
            for (i = 0; i < 4; i++) {
                g_498620[i].active = 1;
                g_498620[i].value = i;
            }
            g_Game_flags_494774 &= ~0x1f;
            for (node = *g_MRObject_root_ptr_499d40; node != NULL; node = node->next)
                node->flags |= 0x40;
            if (g_49476c)
                MRLoadResource_459120((g_484420 + 35)[g_48441c].anim);
            else
                MRLoadResource_459120(g_484420[g_48441c].anim);
            g_485454 = 1;
            break;
        case 1:
            if (g_49476c)
                n = MRGetAsyncStatus_437200((g_484420 + 35)[g_48441c].anim);
            else
                n = MRGetAsyncStatus_437200(g_484420[g_48441c].anim);
            if (g_High_score_view_flyoff_counter_bz_496850--) {
                SPR_Y(g_48aba0) += 8;
                SPR_Y(g_48a888) += 8;
                SPR_Y(g_48ac5c) += 8;
                SPR_Y(g_48ac50) += 8;
            }
            if (n <= 0 && g_High_score_view_flyoff_counter_bz_496850 == 0) {
                if (g_49476c) {
                    MRProcessResource_4593a0((g_484420 + 35)[g_48441c].anim);
                    anim = (g_484420 + 35)[g_48441c].anim;
                } else {
                    MRProcessResource_4593a0(g_484420[g_48441c].anim);
                    anim = g_484420[g_48441c].anim;
                }
                g_48a9e8 = (s32 *)MRGetResourceAddr_459500(anim);
                g_485454 = 2;
                g_478738 = 0;
            }
            break;
        case 2:
            switch (g_478738) {
            case 0:
                g_Game_flags_494774 |= 0x400;
                GameStart_4301d0();
                g_478738++;
                break;
            case 1:
                g_478738++;
                break;
            case 2:
                g_485454 = 3;
                break;
            }
            break;
        case 3:
            LevelStart_4306c0(0xb);
            g_48ac98 = *g_48a9e8;
            g_High_score_view_flyon_counter_4952c4 = 10;
            g_48ab24 = 1;
            g_48a9f0 = g_48a9e8 + 3;
            g_485454 = 0;
            g_High_score_view_flyoff_counter_bz_496850 = 0;
            g_485458 = 0;
            break;
        }
        break;
    case 1:
        if (g_High_score_view_flyon_counter_4952c4) {
            SPR_Y(g_48aba0) -= 8;
            SPR_Y(g_48a888) -= 8;
            SPR_Y(g_48ac5c) -= 8;
            SPR_Y(g_48ac50) -= 8;
            g_High_score_view_flyon_counter_4952c4--;
        }
        GameMainloop_431240();
        if (g_48ac98 < 0x28) {
            g_48abc0 = 0x1e;
            g_High_score_view_flyoff_counter_bz_496850 = 10;
            g_High_score_view_flyon_counter_4952c4 = 0;
            g_48ab24 = 2;
            Func_40d2f0();
        }
        break;
    case 2:
        GameMainloop_431240();
        if (g_High_score_view_flyoff_counter_bz_496850) {
            SPR_Y(g_48aba0) += 8;
            SPR_Y(g_48a888) += 8;
            SPR_Y(g_48ac5c) += 8;
            SPR_Y(g_48ac50) += 8;
            g_High_score_view_flyoff_counter_bz_496850--;
        }
        g_48abc0--;
        v = ((0x1e - g_48abc0) * 0xff) / 0x1e;
        if (v >= 0xff)
            v = 0xff;
        c = v;
        fade = &g_495210[g_MRFrame_index_49aaa0];
        fade->r = c;
        fade->g = c;
        fade->b = c;
        if (g_MRDisplay_ptr_488980->field_48 & 4)
            GamePauseAddPrim_42fcb0();
        if (g_48abc0 == 0)
            g_48ab24 = 3;
        break;
    case 3:
        if (g_MRDisplay_ptr_488980->field_48 & 4)
            GamePauseAddPrim_42fcb0();
        GameEnd_430560(1);
        g_Game_flags_494774 &= ~0x400;
        g_Game_flags_494774 |= 0x1f;
        if (g_49476c)
            MRUnloadResource_459480((g_484420 + 35)[g_48441c].anim);
        else
            MRUnloadResource_459480(g_484420[g_48441c].anim);
        done = 0;
        do {
            g_48441c++;
            if (g_484420[g_48441c].id == -1)
                g_48441c = 0;
            if (g_484420[g_48441c].id == -2 || (SelectGetLevelFlags_40eb10(g_484420[g_48441c].field_08) & 2))
                done = 1;
        } while (!done);
        if (g_48441c == 0) {
            g_Option_page_request_g_498500 = 7;
            g_48ab24 = 4;
        } else if (g_484420[g_48441c].id == -2) {
            g_Option_page_request_g_498500 = 7;
            g_48ab24 = 4;
            g_48441c++;
        } else {
            g_48ab24 = 4;
            Func_423920(0x5e, "winmaps\\options.pal");
        }
        LoadOptionsResources_445a70();
        Func_43ecd0(0);
        OptionsCameraSnapToMain_445d00();
        if (g_Option_page_request_g_498500 != 7)
            Func_40d320();
        break;
    case 4:
        g_496858 = 0;
        SPR_Y(g_48aba0) = (s16)g_Game_display_height_49512c - (s16)g_475940 + 0x5a;
        SPR_Y(g_48a888) = (s16)g_475944 * 16 - (s16)g_475940 + (s16)g_Game_display_height_49512c + 0x5a;
        SPR_Y(g_48ac5c) = (s16)g_475944 * 32 - (s16)g_475940 + (s16)g_Game_display_height_49512c + 0x5a;
        SPR_Y(g_48ac50) = (s16)g_475944 * 48 - (s16)g_475940 + (s16)g_Game_display_height_49512c + 0x5a;
        HSInitialiseScrollyHighScore_42dd20();
        g_4773e8 = 1;
        g_48a5c4 = 0x32a;
        g_48ab24 = 5;
        g_49549c = 0;
        StopLoadingSfxLoop_40e860();
        PlayOptionsMusic_446450();
    case 5:
        n = g_timer_half_ticks_47591c;
        if (n == 0) {
            while (*(volatile s32 *)&g_timer_half_ticks_47591c == 0)
                ;
            n = g_timer_half_ticks_47591c;
        }
        g_timer_half_ticks_47591c = 0;
        if (n > 2)
            n = 2;
        do {
            HSUpdateScrollyHighScores_42e5a0();
            if (g_High_score_view_flyoff_counter_bz_496850) {
                SPR_Y(g_48aba0) += 8;
                SPR_Y(g_48a888) += 8;
                SPR_Y(g_48ac5c) += 8;
                SPR_Y(g_48ac50) += 8;
            } else if (g_High_score_view_flyon_counter_4952c4) {
                SPR_Y(g_48aba0) += -8;
                SPR_Y(g_48a888) += -8;
                SPR_Y(g_48ac5c) += -8;
                SPR_Y(g_48ac50) += -8;
            }
            if (g_High_score_view_flyoff_counter_bz_496850 == 0 && g_High_score_view_flyon_counter_4952c4 == 0 && g_496858 == 0 && g_48a5c4-- == 0) {
                g_48ab24 = 6;
                break;
            }
        } while (--n);
        Func_42e740();
        break;
    case 6:
        Func_40d2f0();
        HSDeinitialiseScrollyHighScore_42e500();
        g_48ab24 = 0;
        break;
    }
    if (g_495124 & 1) {
        i = g_MRFrame_index_49aaa0;
        g_48ab40[i].y0 = SPR_Y(g_48aba0) - 8;
        g_48ab40[i].y1 = SPR_Y(g_48aba0) - 8;
        dy = (s16)g_475944 << 4;
        g_48ab40[i].y2 = SPR_Y(g_48ac50) + dy + 8;
        g_48ab40[i].y3 = SPR_Y(g_48ac50) + dy + 8;
        Func_44ce30(PTR_OF(u8 *, (*PTR_OF(s32 *, (g_4985bc + 0x64)) + 0x28)), (u8 *)&g_48ab40[i]);
    }
    if ((g_47d070[0].field_00 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198[0]].held & 4)) || (g_48cdf0[0xc8] & 2)) {
        MRSNDPlaySound_44c290(6, 0, 0, 0);
        if (g_48ab28)
            g_48ab28--;
        else
            g_48ab28 = 3;
    }
    if ((g_47d070[0].field_00 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198[0]].held & 8)) || (g_48cdf0[0xd0] & 2)) {
        MRSNDPlaySound_44c290(6, 0, 0, 0);
        if ((u32)g_48ab28 < 3)
            g_48ab28++;
        else
            g_48ab28 = 0;
    }
    g_4985e0 = g_48ab28;
    if (g_High_score_view_flyon_counter_4952c4 == 0 && g_High_score_view_flyoff_counter_bz_496850 == 0 && g_485458 == 0 && g_496858 == 0
        && ((g_47d070[0].field_00 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198[0]].held & 0x10)) || (g_48cdf0[0x1c] & 2))) {
        MRSNDPlaySound_44c290(3, 0, 0, 0);
        MakeSpriteVisible_40d490();
        switch (g_48ab28) {
        case 0:
            Func_43b510();
            Func_43ad90();
            if (g_47d070[0].field_00 == 0 || (g_47d070[0].field_00 == 1 && g_47d070[0].field_04 == 0)) {
                g_Option_page_request_g_498500 = 0x19;
            } else {
                ShutdownOptionsMusic_446470();
                g_49830c = 0;
                g_Option_page_request_g_498500 = 0x10;
                g_498494 = (s32)ADDR32(SelectGetLevelPointer_40ebb0(0x18));
                GameInitialise_430170();
                g_player_count_495180 = 1;
                g_part_list_count_494764 = 1;
                for (i = 0; i < 4; i++) {
                    g_498620[i].active = 1;
                    g_498620[i].value = i;
                }
                GameUpdateControllers_434c90();
                UpdateControllerInputFlags_42fb80();
                HighScoreInitialiseData_4160d0();
            }
            if (g_Game_flags_494774 & 0x400) {
                GameEnd_430560(1);
                g_Game_flags_494774 &= ~0x400;
                g_Game_flags_494774 |= 0x1f;
                if (g_49476c)
                    MRUnloadResource_459480((g_484420 + 35)[g_48441c].anim);
                else
                    MRUnloadResource_459480(g_484420[g_48441c].anim);
                LoadOptionsResources_445a70();
                Func_43ecd0(0);
                if (g_496858) {
                    g_Option_page_request_g_498500 = g_496858;
                    g_496858 = 0;
                    g_High_score_view_flyoff_counter_bz_496850 = 0;
                    COPY_VEC_440(&g_Cameras_497120[0].off, &g_Cameras_497120[0].field_2c);
                    COPY_VEC_440(&g_Cameras_497120[0].look, &g_Cameras_497120[0].field_34);
                    g_Cameras_497120[0].count = 1;
                }
                StopLoadingSfxLoop_40e860();
                return;
            }
            break;
        case 1:
            g_496858 = 10;
            g_49830c = 1;
            GameInitialise_430170();
            g_497f10 = (s32 *)SelectGetLevelPointer_40ebb0(0x1d);
            HighScoreInitialiseData_4160d0();
            g_players_498650[0].field_148 = 0;
            g_players_498650[0].field_14c = 0;
            g_players_498650[1].field_148 = 0;
            g_players_498650[1].field_14c = 0;
            g_players_498650[2].field_148 = 0;
            g_players_498650[2].field_14c = 0;
            g_players_498650[3].field_148 = 0;
            g_players_498650[3].field_14c = 0;
            if (g_Game_flags_494774 & 0x400) {
                GameEnd_430560(1);
                if (g_49476c)
                    MRUnloadResource_459480((g_484420 + 35)[g_48441c].anim);
                else
                    MRUnloadResource_459480(g_484420[g_48441c].anim);
                LoadOptionsResources_445a70();
                Func_43ecd0(0);
            }
            g_Cameras_497120[0].field_2c.vx = 0;
            g_Cameras_497120[0].field_2c.vy = -0x4b0;
            g_Cameras_497120[0].field_2c.vz = -10;
            g_Cameras_497120[0].field_34.vx = 0;
            g_Cameras_497120[0].field_34.vy = 0;
            g_Cameras_497120[0].field_34.vz = 0;
            g_Cameras_497120[0].count = 0x14;
            g_High_score_view_flyoff_counter_bz_496850 = 10;
            if (g_Game_flags_494774 & 0x400) {
                g_Game_flags_494774 &= ~0x400;
                g_Game_flags_494774 |= 0x1f;
                g_Option_page_request_g_498500 = g_496858;
                g_496858 = 0;
                g_High_score_view_flyoff_counter_bz_496850 = 0;
                COPY_VEC_440(&g_Cameras_497120[0].off, &g_Cameras_497120[0].field_2c);
                COPY_VEC_440(&g_Cameras_497120[0].look, &g_Cameras_497120[0].field_34);
                g_Cameras_497120[0].count = 1;
            }
            StopLoadingSfxLoop_40e860();
            return;
        case 2:
            g_496858 = 9;
            if (g_music_track_4750c8 != 0x5e) {
                Func_423920(0x5e, "winmaps\\options.pal");
                Func_45a870();
            }
            if (g_Game_flags_494774 & 0x400) {
                Func_40d2f0();
                GameEnd_430560(1);
                if (g_49476c)
                    MRUnloadResource_459480((g_484420 + 35)[g_48441c].anim);
                else
                    MRUnloadResource_459480(g_484420[g_48441c].anim);
                LoadOptionsResources_445a70();
                Func_43ecd0(0);
            }
            OptionsCameraMoveToOptions_445d50();
            g_High_score_view_flyoff_counter_bz_496850 = 10;
            g_High_score_view_flyon_counter_4952c4 = 0;
            if (g_Game_flags_494774 & 0x400) {
                g_Game_flags_494774 &= ~0x400;
                g_Game_flags_494774 |= 0x1f;
                g_Option_page_request_g_498500 = g_496858;
                g_496858 = 0;
                g_High_score_view_flyoff_counter_bz_496850 = 0;
                COPY_VEC_440(&g_Cameras_497120[0].off, &g_Cameras_497120[0].field_2c);
                COPY_VEC_440(&g_Cameras_497120[0].look, &g_Cameras_497120[0].field_34);
                g_Cameras_497120[0].count = 1;
            }
            StopLoadingSfxLoop_40e860();
            return;
        case 3:
            g_Option_page_request_g_498500 = -1;
            break;
        }
    }
}

/* FUNCTION 0x00441060 */
void MainOptionsShutdown_441060(void)
{
    g_48aba0->flags |= 1;
    g_48a888->flags |= 1;
    g_48ac5c->flags |= 1;
    g_48ac50->flags |= 1;
    g_49849c = 1;
    if (g_48ab24 == 5 || g_48ab24 == 6)
        HSDeinitialiseScrollyHighScore_42e500();
    g_48abe0 = 1;
    OptionKill3DSprites_40d6a0();
}

/* FUNCTION 0x004410C0 */
void MultiplayerModeOptionsStartup_4410c0(void)
{
    u8 *text;

    text = (g_484780 + 340)[g_495098 * 370 + g_48a99c];
    g_48ac90 = Func_40e410(g_Game_display_width_a_4951c8 >> 1, (g_Game_display_height_49512c >> 1) - text[3] * g_475944, PTR_OF(void *, g_4985bc), text, 0);
    text = (g_484780 + 345)[g_495098 * 370 + g_48a99c];
    g_48ac10 = Func_40e410(g_Game_display_width_a_4951c8 >> 1, (g_Game_display_height_49512c >> 1) + text[3] * g_475944, PTR_OF(void *, g_4985bc), text, 0);
    g_498510[0] = g_48ac90;
    g_498510[1] = g_48ac10;
    g_4985e0 = g_4853fc;
    g_498510[2] = 0;
    text = (g_484780 + 65)[g_495098 * 370 + g_48a99c];
    g_48ac60 = MRCreate2DSprite_453f50((-16 - text[2]) * g_475944 + g_Game_display_width_a_4951c8, g_Game_display_height_49512c - text[3] - 16, PTR_OF(void *, g_4985bc), text, 0);
    Func_40e3f0(g_48ac60);
}

/* FUNCTION 0x00441220 */
void MultiplayerModeOptionsUpdate_441220(void)
{
    s32 n;

    Func_43ab80();
    if ((g_47d070[0].field_00 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198[0]].held & 0x10)) || (g_48cdf0[0x1c] & 2)) {
        if (g_4853fc == 0)
            g_Option_page_request_g_498500 = 0xe;
        else
            Func_438a90();
    }
    if ((g_47d070[0].field_00 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198[0]].held & 4)) || (g_48cdf0[0xc8] & 2)
        || (g_47d070[0].field_00 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198[0]].held & 8)) || (g_48cdf0[0xd0] & 2))
        g_4985e0 = g_4853fc = (g_4853fc == 0);
    n = g_timer_half_ticks_47591c;
    if (n == 0) {
        while (*(volatile s32 *)&g_timer_half_ticks_47591c == 0)
            ;
        n = g_timer_half_ticks_47591c;
    }
    g_timer_half_ticks_47591c = 0;
    if (n > 2)
        n = 2;
    do {
        HSUpdateWater_42d8c0();
    } while (--n);
    Func_42d970();
    if ((g_48cdf0[0x38] & 1) && (g_48cdf0[0x3e] & 2))
        g_Option_page_request_g_498500 = -1;
    if ((g_48cdf0[0x1] & 2) || (g_47d070[0].field_00 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198[0]].held & 0x80))) {
        g_Option_page_request_g_498500 = 8;
        OptionsCameraMoveToMain_445cc0();
        Func_40d2f0();
    }
}

/* FUNCTION 0x004413B0 */
void MultiplayerModeOptionsShutdown_4413b0(void)
{
    MRKill2DSprite_454080(g_48ac90);
    MRKill2DSprite_454080(g_48ac10);
    MRKill2DSprite_454080(g_48ac60);
    OptionClearSpcores_40d3d0();
}

/* FUNCTION 0x004413E0 */
void FrogSelectionStartup_4413e0(void)
{
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 m;
    s32 x;
    s32 y;
    u8 *text;

    Func_43ecd0(0);
    g_4952f8 = MRAllocMem_446c60(0x80, "HS matrices 1");
    for (j = 0; j < 4; j++)
        g_495380[j] = (u8 *)g_4952f8 + j * 0x20;
    n = 0;
    for (i = 0; i < 4; i++, n++) {
        *(u32 *)&((MATRIX_43E *)g_495380[i])->m[0][0] = 0x1000;
        *(u32 *)&((MATRIX_43E *)g_495380[i])->m[0][2] = 0;
        *(u32 *)&((MATRIX_43E *)g_495380[i])->m[1][1] = 0x1000;
        *(u32 *)&((MATRIX_43E *)g_495380[i])->m[2][0] = 0;
        ((MATRIX_43E *)g_495380[i])->m[2][2] = 0x1000;
        ((MATRIX_43E *)g_495380[i])->t[0] = (n & 1) * 0x200 - 0x100;
        ((MATRIX_43E *)g_495380[i])->t[1] = -0x640;
        ((MATRIX_43E *)g_495380[i])->t[2] = 0x100 - (n & ~1) * 0x100;
        if (g_49476c == 1)
            g_4968e0[i] = MRCreateMesh_457be0(MRGetResourceAddr_459500(0x94), g_495380[i], 0x80, 0);
        else
            g_4968e0[i] = MRCreateMesh_457be0(MRGetResourceAddr_459500(0x6b), g_495380[i], 0x80, 0);
        MRAddObjectToViewport_44de00(g_4968e0[i], g_Option_viewport_ptr_b_4984e0, 0);
    }
    g_High_score_view_flyoff_counter_bz_496850 = 0;
    g_496858 = 0;
    *(u32 *)&((MATRIX_43E *)g_495470)->m[0][0] = 0x1000;
    *(u32 *)&((MATRIX_43E *)g_495470)->m[0][2] = 0;
    *(u32 *)&((MATRIX_43E *)g_495470)->m[1][1] = 0x1000;
    *(u32 *)&((MATRIX_43E *)g_495470)->m[2][0] = 0;
    ((MATRIX_43E *)g_495470)->m[2][2] = 0x1000;
    g_48a880 = 0;
    g_High_score_view_flyon_counter_4952c4 = 10;
    ((MATRIX_43E *)g_495470)->m[0][0] = 0x200;
    ((MATRIX_43E *)g_495470)->m[1][1] = 0x200;
    g_48ac58 = 4;
    ((MATRIX_43E *)g_495470)->m[2][2] = 0x200;
    m = 0;
    for (k = 0; k < 4; k++, m++) {
        FrogSelectionCreateFrog_4433d0(m, m);
        text = (g_484780 + 95)[g_495098 * 370 + g_48a99c];
        x = (m & 1) * (g_Game_display_width_a_4951c8 >> 1) + (g_Game_display_width_a_4951c8 >> 2);
        y = (g_Game_display_height_49512c >> 2) + (m >> 1) * (g_Game_display_height_49512c >> 1);
        if (m & 2)
            y += 0x5a;
        else
            y -= 0x5a;
        g_48abb0[k] = Func_40e410(x, y - (text[3] >> 1), PTR_OF(void *, g_4985bc), text, 0);
        ((u8 *)g_48abb0[k])[0x10] = 0x80;
        ((u8 *)g_48abb0[k])[0x11] = 0x80;
        ((u8 *)g_48abb0[k])[0x12] = 0x80;
        g_48ac40[k] = 0;
    }
    text = (g_484780 + 110)[g_495098 * 370 + g_48a99c];
    g_48ac64 = Func_40e410(g_Game_display_width_a_4951c8 >> 1, -0x4c, PTR_OF(void *, g_4985bc), text, 0);
    Func_43b510();
    Func_43ad90();
}

/* One 0x84-byte record per pad at 0x47d070. */
typedef struct PAD_441 {
    s32 kind;
    s32 field_04;
    u8 pad_08[0x3c];
    s32 input;     /* 0x44 */
    u8 pad_48[0x84 - 0x48];
} PAD_441;
typedef struct FLAGS08_441 {
    u8 pad_00[8];
    u16 flags;     /* 0x08 */
} FLAGS08_441;

/* Unused names: they keep the next functions identical. */
typedef char pad_441660_0[1], pad_441660_1[1], pad_441660_2[1], pad_441660_3[1], pad_441660_4[1], pad_441660_5[1];

/* FUNCTION 0x00441660 */
void FrogSelectionUpdate_441660(void)
{
    SPRITE_INFO *info;
    SVECTOR r;
    MATRIX_43E m;
    s32 ready;
    s32 i;
    s32 in;
    s32 x;
    s32 y;

    Func_43ab80();
    GameUpdateControllers_434c90();
    HSUpdateScrollyCamera_42e790();
    HSUpdateWater_42d8c0();
    Func_42d970();
    HSUpdateFlying_42ee70();
    g_4ab630.m[0][0] = 0x1800;
    g_4ab630.m[1][1] = 0x1800;
    g_4ab630.m[2][2] = 0x1800;
    r.vx = 0;
    r.vy = 0x800;
    r.vz = 0;
    Func_447170(&r, &m);
    Func_447ab0(&g_4ab630, &m);
    HSProjectMatricesOntoWaterSurface_42e920(g_495380[0], 4, &m);
    if (g_High_score_view_flyoff_counter_bz_496850 == 0 && g_Option_page_request_g_498500 == 0) {
        if (g_High_score_view_flyon_counter_4952c4 != 0)
            ((SPRITE *)g_48ac64)->y += 10;
        ready = 0;
        for (i = 0; i < 4; i++)
            if (g_48ac40[i] == 2)
                ready++;
        for (i = 0; i < 4; i++) {
            in = ((PAD_441 *)g_47d070)[i].input;
            if (((PAD_441 *)g_47d070)[i].kind == 0)
                in = -1;
            if (((PAD_441 *)g_47d070)[i].kind == 1 && ((PAD_441 *)g_47d070)[i].field_04 == 0)
                in = -1;
            if (in == -1) {
                ((FLAGS08_441 *)g_48ac80[i])->flags &= ~0x1000;
                ((SPRITE *)g_48abb0[i])->flags |= 1;
                g_4968e0[i]->flags |= 0x40;
            } else {
                g_4968e0[i]->flags &= ~0x40;
                if (g_slots_499fc0[in].flags & 1) {
                    g_48ac40[i] = 0;
                    ((SPRITE *)g_48abb0[i])->flags &= ~1;
                    info = (SPRITE_INFO *)(g_484780 + 95)[g_495098 * 370 + g_48a99c];
                    MRChangeSprite_454160(g_48abb0[i], info);
                    x = (i & 1) * (g_Game_display_width_a_4951c8 >> 1) + (g_Game_display_width_a_4951c8 >> 2);
                    y = (i >> 1) * (g_Game_display_height_49512c >> 1) + (g_Game_display_height_49512c >> 2);
                    if (g_49509c == 1)
                        ((SPRITE *)g_48abb0[i])->x = x - info->w;
                    else
                        ((SPRITE *)g_48abb0[i])->x = x - (info->w >> 1);
                    ((SPRITE *)g_48abb0[i])->y = y - (info->h >> 1);
                    ((FLAGS08_441 *)g_48ac80[i])->flags &= ~0x1000;
                    MRAnimEnvSingleSetAction_453e00(g_48ac80[i], 0xe);
                    g_48a880 &= ~(1 << i);
                    g_48a880 &= ~(0x10 << i);
                    g_48a880 &= ~(0x100 << i);
                    if ((1 << i) & g_48a880)
                        g_48a880 &= ~(1 << i);
                } else {
                    ((FLAGS08_441 *)g_48ac80[i])->flags |= 0x1000;
                    if ((u32)g_48ac40[i] < 2) {
                        ((SPRITE *)g_48abb0[i])->flags &= ~1;
                        info = ((PTR32(SPRITE_INFO) *)g_484780 + 360)[g_495098 * 370 + g_48a99c];
                        MRChangeSprite_454160(g_48abb0[i], info);
                        x = (i & 1) * (g_Game_display_width_a_4951c8 >> 1) + (g_Game_display_width_a_4951c8 >> 2);
                        y = (i >> 1) * (g_Game_display_height_49512c >> 1) + g_Game_display_height_49512c * 3 / 8;
                        if (g_49509c == 1)
                            ((SPRITE *)g_48abb0[i])->x = x - info->w;
                        else
                            ((SPRITE *)g_48abb0[i])->x = x - (info->w >> 1);
                        ((SPRITE *)g_48abb0[i])->y = y - (info->h >> 1);
                        (**(PTR32(PTR32(FLAGS1E_442)) *)(g_48abd0[i] + 0x14))->flags |= 2;
                        g_48ac40[i] = 1;
                        if (g_Frog_control_methods_46f0b8[in][7] & g_slots_499fc0[in].held) {
                            g_48ac40[i] = 2;
                            MRSNDPlaySound_44c290(3, NULL, 0, 0);
                            MRAnimEnvSingleSetAction_453e00(g_48ac80[i], 0x13);
                            (**(PTR32(PTR32(FLAGS1E_442)) *)(g_48abd0[i] + 0x14))->flags &= ~2;
                            g_48a880 |= 0x10 << i;
                            g_48a880 |= 0x100 << i;
                            if (!(g_48a880 & 0xf))
                                g_48a880 |= 1 << i;
                            ((SPRITE *)g_48abb0[i])->flags |= 1;
                        }
                    } else if (ready < 2 || !(g_48a880 & 1 << i)) {
                        ((SPRITE *)g_48abb0[i])->flags |= 1;
                    } else {
                        ((SPRITE *)g_48abb0[i])->flags &= ~1;
                        info = ((PTR32(SPRITE_INFO) *)g_484780 + 275)[g_495098 * 370 + g_48a99c];
                        MRChangeSprite_454160(g_48abb0[i], info);
                        x = (i & 1) * (g_Game_display_width_a_4951c8 >> 1) + (g_Game_display_width_a_4951c8 >> 2);
                        y = (i >> 1) * (g_Game_display_height_49512c >> 1) + g_Game_display_height_49512c * 3 / 8;
                        if (g_49509c)
                            ((SPRITE *)g_48abb0[i])->x = x - info->w;
                        else
                            ((SPRITE *)g_48abb0[i])->x = x - (info->w >> 1);
                        ((SPRITE *)g_48abb0[i])->y = y - (info->h >> 1);
                    }
                }
            }
        }
        if (ready >= 2) {
            for (i = 0; i < 4; i++) {
                in = ((PAD_441 *)g_47d070)[i].input;
                if ((g_48a880 & 1 << i) && g_48ac40[i] == 2
                    && (g_Frog_control_methods_46f0b8[in][7] & g_slots_499fc0[in].held)
                    && g_High_score_view_flyon_counter_4952c4 == 0 && g_High_score_view_flyoff_counter_bz_496850 == 0) {
                    g_Option_page_request_g_498500 = 0x10;
                    ShutdownOptionsMusic_446470();
                    return;
                }
            }
        }
        if (g_High_score_view_flyon_counter_4952c4 == 0 && g_High_score_view_flyoff_counter_bz_496850 == 0 && (g_48cdf0[0x1] & 2)) {
            g_48a880 = 0;
            g_496858 = 8;
            OptionsCameraMoveToMain_445cc0();
            g_High_score_view_flyoff_counter_bz_496850 = 10;
        }
    } else {
        if (g_49509c == 1) {
            ((SPRITE *)g_48abb0[0])->y -= 0x19;
            ((SPRITE *)g_48abb0[1])->y -= 0x19;
            ((SPRITE *)g_48abb0[2])->y += 0x19;
            ((SPRITE *)g_48abb0[3])->y += 0x19;
        } else {
            ((SPRITE *)g_48abb0[0])->y -= 0x19;
            ((SPRITE *)g_48abb0[1])->y -= 0x19;
            ((SPRITE *)g_48abb0[2])->y += 0x19;
            ((SPRITE *)g_48abb0[3])->y += 0x19;
        }
        ((SPRITE *)g_48ac64)->y -= 10;
    }
}

/* FUNCTION 0x00441CE0 */
void FrogSelectionShutdown_441ce0(void)
{
    OBJ_NODE *node;
    s32 k;
    s32 i;

    GameUpdateControllers_434c90();
    UpdateControllerInputFlags_42fb80();
    MRKill2DSprite_454080(g_48ac64);
    for (node = *g_MRObject_root_ptr_499d40; node != NULL; node = node->next) {
        if (node->type == 4)
            node->flags |= 0x100;
    }
    for (i = 0; i < 4; i++) {
        MRAnimEnvDestroyByDisplay_453d80(g_48ac80[i]);
        MRKill2DSprite_454080(g_48abb0[i]);
        g_4968e0[i]->flags |= 0x100;
    }
    k = 0;
    g_player_count_495180 = 0;
    g_part_list_count_494764 = 0;
    for (i = 0; i < 4; i++) {
        if (g_48a880 & (0x100 << i)) {
            if (g_48a880 & (1 << i))
                g_48ac18 = g_player_count_495180;
            g_498620[k].active = 1;
            g_498620[k].value = g_Frog_input_ports_46f198[i];
            g_part_list_count_494764++;
            g_498620[k].id = i;
            k++;
            g_player_count_495180++;
        }
    }
    MRFreeMem_446e00(g_4952f8);
    g_495080[0] = 0;
    g_495080[1] = 0;
    g_495080[2] = 0;
    g_495080[3] = 0;
}

/* FUNCTION 0x00441E00 */
void Func_441e00(void)
{
    s32 y;
    u8 *text;
    s32 k;
    s32 m;
    s32 i;
    s32 n;
    s32 j;
    s32 x;

    HSUpdateScrollyCamera_42e790();
    if (g_474dc4 == 1) {
        Func_40d2f0();
        if (g_music_track_4750c8 != 0x5e)
            Func_423920(0x5e, "winmaps\\options.pal");
        LoadOptionsResources_445a70();
        OptionsCameraSnapToMain_445d00();
        g_Cameras_497120[0].off.vx = 0;
        g_Cameras_497120[0].off.vy = -0x4b0;
        g_Cameras_497120[0].off.vz = -10;
        g_Cameras_497120[0].look.vx = 0;
        g_Cameras_497120[0].look.vy = 0;
        g_Cameras_497120[0].look.vz = 0;
    }
    Func_43ecd0(0);
    g_4952f8 = MRAllocMem_446c60(0x80, "HS matrices 1");
    for (j = 0; j < 4; j++)
        g_495380[j] = (u8 *)g_4952f8 + j * 0x20;
    n = 0;
    for (i = 0; i < 4; i++, n++) {
        *(u32 *)&((MATRIX_43E *)g_495380[i])->m[0][0] = 0x1000;
        *(u32 *)&((MATRIX_43E *)g_495380[i])->m[0][2] = 0;
        *(u32 *)&((MATRIX_43E *)g_495380[i])->m[1][1] = 0x1000;
        *(u32 *)&((MATRIX_43E *)g_495380[i])->m[2][0] = 0;
        ((MATRIX_43E *)g_495380[i])->m[2][2] = 0x1000;
        ((MATRIX_43E *)g_495380[i])->t[0] = (n & 1) * 0x200 - 0x100;
        ((MATRIX_43E *)g_495380[i])->t[1] = -0x640;
        ((MATRIX_43E *)g_495380[i])->t[2] = 0x100 - (n & ~1) * 0x100;
        if (g_49476c == 1)
            g_4968e0[i] = MRCreateMesh_457be0(MRGetResourceAddr_459500(0x94), g_495380[i], 0x80, 0);
        else
            g_4968e0[i] = MRCreateMesh_457be0(MRGetResourceAddr_459500(0x6b), g_495380[i], 0x80, 0);
        MRAddObjectToViewport_44de00(g_4968e0[i], g_Option_viewport_ptr_b_4984e0, 0);
    }
    g_High_score_view_flyoff_counter_bz_496850 = 0;
    g_496858 = 0;
    *(u32 *)&((MATRIX_43E *)g_495470)->m[0][0] = 0x1000;
    *(u32 *)&((MATRIX_43E *)g_495470)->m[0][2] = 0;
    *(u32 *)&((MATRIX_43E *)g_495470)->m[1][1] = 0x1000;
    *(u32 *)&((MATRIX_43E *)g_495470)->m[2][0] = 0;
    ((MATRIX_43E *)g_495470)->m[2][2] = 0x1000;
    g_48a880 = 0;
    g_High_score_view_flyon_counter_4952c4 = 10;
    ((MATRIX_43E *)g_495470)->m[0][0] = 0x200;
    ((MATRIX_43E *)g_495470)->m[1][1] = 0x200;
    ((MATRIX_43E *)g_495470)->m[2][2] = 0x200;
    m = 0;
    for (k = 0; k < 4; k++, m++) {
        FrogSelectionCreateFrog_4433d0(m, m);
        text = (g_484780 + 95)[g_495098 * 370 + g_48a99c];
        x = (m & 1) * (g_Game_display_width_a_4951c8 >> 1) + (g_Game_display_width_a_4951c8 >> 2);
        y = (g_Game_display_height_49512c >> 2) + (m >> 1) * (g_Game_display_height_49512c >> 1);
        if (m & 2)
            y += 0x5a;
        else
            y -= 0x5a;
        g_48abb0[k] = Func_40e410(x, y - (text[3] >> 1), PTR_OF(void *, g_4985bc), text, 0);
        ((u8 *)g_48abb0[k])[0x10] = 0x80;
        ((u8 *)g_48abb0[k])[0x11] = 0x80;
        ((u8 *)g_48abb0[k])[0x12] = 0x80;
        g_48ac40[k] = 0;
    }
    text = (g_484780 + 110)[g_495098 * 370 + g_48a99c];
    g_48ac64 = Func_40e410(g_Game_display_width_a_4951c8 >> 1, -0x4c, PTR_OF(void *, g_4985bc), text, 0);
    Func_43b510();
    Func_43ad90();
    if (g_474dc4 == 0)
        Func_4426f0(0);
    if (g_474dc4 == 1)
        Func_40d320();
    if (MNHost_41b300() != 0)
        Func_439c10(0xf);
    else
        Func_439cd0(0xf);
    g_4854b4 = 0;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_442120_6[1], pad_442120_7[1], pad_442120_8[1], pad_442120_9[1], pad_442120_10[1], pad_442120_11[1], pad_442120_12[1];

/* FUNCTION 0x00442120 */
void Func_442120(void)
{
    s32 k;
    SVECTOR r;
    MATRIX_43E m;
    s32 n;
    SPRITE_INFO *info;
    s32 y;
    s32 i;

    Func_43ab80();
    GameUpdateControllers_434c90();
    HSUpdateScrollyCamera_42e790();
    HSUpdateWater_42d8c0();
    Func_42d970();
    HSUpdateFlying_42ee70();
    g_4ab630.m[0][0] = 0x1800;
    g_4ab630.m[1][1] = 0x1800;
    g_4ab630.m[2][2] = 0x1800;
    r.vx = 0;
    r.vy = 0x800;
    r.vz = 0;
    Func_447170(&r, &m);
    Func_447ab0(&g_4ab630, &m);
    HSProjectMatricesOntoWaterSurface_42e920(g_495380[0], 4, &m);
    if (g_High_score_view_flyoff_counter_bz_496850 == 0 && g_Option_page_request_g_498500 == 0) {
        if (g_High_score_view_flyon_counter_4952c4 != 0)
            ((SPRITE *)g_48ac64)->y += 10;
        MNFindCurrentGamePlayers_41bc10();
        n = *MNGetPlayerList_41b4a0();
        for (i = 0; i < 4; i++) {
            ((STATE_442 *)g_48ac80[i])->flags |= 0x1000;
            if (i >= n) {
                ((SPRITE *)g_48abb0[i])->flags &= ~1;
                info = ((PTR32(SPRITE_INFO) *)g_484780 + 10)[g_495098 * 370 + g_48a99c];
                MRChangeSprite_454160(g_48abb0[i], info);
                y = (i >> 1) * (g_Game_display_height_49512c >> 1) + g_Game_display_height_49512c * 3 / 8;
                ((SPRITE *)g_48abb0[i])->x = (i & 1) * (g_Game_display_width_a_4951c8 >> 1) - (info->w >> 1) + (g_Game_display_width_a_4951c8 >> 2);
                ((SPRITE *)g_48abb0[i])->y = y - (info->h >> 1);
                (**(PTR32(PTR32(FLAGS1E_442)) *)(g_48abd0[i] + 0x14))->flags |= 2;
            } else {
                (**(PTR32(PTR32(FLAGS1E_442)) *)(g_48abd0[i] + 0x14))->flags &= ~2;
                ((SPRITE *)g_48abb0[i])->flags |= 1;
            }
            if (MNHost_41b300() != 0 && MNGetPlayerNumber_41b2f0() == i) {
                if (n >= 2) {
                    ((SPRITE *)g_48abb0[i])->flags &= ~1;
                    info = ((PTR32(SPRITE_INFO) *)g_484780 + 275)[g_495098 * 370 + g_48a99c];
                    MRChangeSprite_454160(g_48abb0[i], info);
                    y = (i >> 1) * (g_Game_display_height_49512c >> 1) + g_Game_display_height_49512c * 3 / 8;
                    ((SPRITE *)g_48abb0[i])->x = (i & 1) * (g_Game_display_width_a_4951c8 >> 1) - (info->w >> 1) + (g_Game_display_width_a_4951c8 >> 2);
                    ((SPRITE *)g_48abb0[i])->y = y - (info->h >> 1);
                } else {
                    ((SPRITE *)g_48abb0[i])->flags |= 1;
                }
            }
        }
        MNGetPlayerNumber_41b2f0();
        if (g_High_score_view_flyon_counter_4952c4 == 0 && g_High_score_view_flyoff_counter_bz_496850 == 0 && (g_48cdf0[0x1] & 2)) {
            g_496858 = 8;
            if (MNHost_41b300() != 0) {
                SendGenericMessage_438a50(0x48d);
                MNCloseSession_41c300();
                if (g_474dc4 != 0)
                    g_496858 = -1;
            } else {
                SendGenericMessage_438a50(0x47d);
            }
            OptionsCameraMoveToMain_445cc0();
            g_High_score_view_flyoff_counter_bz_496850 = 10;
            return;
        }
        if (g_4854b8 == 0 && n >= 2 && MNHost_41b300() != 0) {
            k = g_47d070[MNGetPlayerNumber_41b2f0()].field_44;
            if ((g_Frog_control_methods_46f0b8[k][7] & g_slots_499fc0[k].held) && g_High_score_view_flyon_counter_4952c4 == 0
                && g_High_score_view_flyoff_counter_bz_496850 == 0 && g_4854b4 == 0) {
                g_4854b4 = 1;
                if (g_timer_ticks_475918 - 0x78 <= 0)
                    g_48a5c8 = g_timer_ticks_475918 - 0x78;
                else
                    g_48a5c8 = 0;
            }
            if (g_4854b4 == 1 && g_48a5c8 + 0x78 <= g_timer_ticks_475918) {
                g_48a5c8 = g_timer_ticks_475918;
                if (Func_439c50() != 0) {
                    g_Option_page_request_g_498500 = 0x10;
                    MNIssuePlayerNumbers_41b1e0();
                    SendGenericMessage_438a50(0x488);
                    MNStopPoll_41b2e0();
                    MNSetGameMessageHandlerCallback_41b1b0((void (*)())GameMessageHandlerCallBack_437260);
                    MNSignalGameStart_41b190();
                    Func_41b160();
                    ShutdownOptionsMusic_446470();
                    return;
                }
            }
        }
        if (g_474dc4 == 0) {
            g_4854b8 = Func_442c90(g_4854b8, 0);
            Func_4432b0(g_4854b8, 0);
        }
    } else {
        ((SPRITE *)g_48abb0[0])->y -= 10;
        ((SPRITE *)g_48abb0[1])->y -= 10;
        ((SPRITE *)g_48abb0[2])->y += 10;
        ((SPRITE *)g_48abb0[3])->y += 10;
        ((SPRITE *)g_48ac64)->y -= 10;
    }
}

/* FUNCTION 0x004425E0 */
void Func_4425e0(void)
{
    s32 i;
    s32 n = *MNGetPlayerList_41b4a0();
    OBJ_NODE *node;

    GameUpdateControllers_434c90();
    UpdateControllerInputFlags_42fb80();
    MRKill2DSprite_454080(g_48ac64);
    for (node = *g_MRObject_root_ptr_499d40; node != NULL; node = node->next) {
        if (node->type == 4)
            node->flags |= 0x100;
    }
    for (i = 0; i < 4; i++) {
        MRAnimEnvDestroyByDisplay_453d80(g_48ac80[i]);
        MRKill2DSprite_454080(g_48abb0[i]);
        g_4968e0[i]->flags |= 0x100;
    }
    g_player_count_495180 = n;
    g_part_list_count_494764 = 1;
    for (i = 0; n > i; i++) {
        if (MNGetPlayerNumber_41b2f0() == i) {
            g_498620[i].active = 1;
            g_498620[i].value = g_Frog_input_ports_46f198[0];
        } else {
            g_498620[i].active = 0;
        }
        g_498620[i].id = i;
    }
    g_48ac18 = 0;
    MRFreeMem_446e00(g_4952f8);
    g_495080[0] = 0;
    g_495080[1] = 0;
    g_495080[2] = 0;
    g_495080[3] = 0;
    if (g_474dc4 == 0)
        Func_443360();
    g_475928 = 0;
}

/* FUNCTION 0x004426F0 */
void Func_4426f0(s32 a)
{
    s32 y;
    TALK_POLY *p;
    s32 n;
    s32 x;

    if (g_485464 != 1) {
        g_48ab2c = (u8 *)(p = (TALK_POLY *)MRAllocMem_446c60(0xb4, "Talk poly backgrounds"));
        for (n = 0; n < 5; n++, p++) {
            p->r = 0xff;
            p->g = 0xff;
            p->b = 0xff;
            p->field_04 = 1;
            p->field_1c[0] = 1;
            p->field_1c[1] = 1;
            p->field_1c[2] = 1;
            p->field_1c[3] = 1;
        }
        p = (TALK_POLY *)g_48ab2c;
        p++;
        p->r = 0;
        p->g = 0xff;
        p->b = 0;
        p++;
        p->r = 0xff;
        p->g = 0;
        p->b = 0;
        p++;
        p->r = 0xff;
        p->g = 0xff;
        p->b = 0;
        p++;
        p->r = 0;
        p->g = 0;
        p->b = 0xff;
        switch (a) {
        default:
            g_48abe4 = (s32)ADDR32(MRAllocateTextArea_459680(0, g_47869c, PTR_OF(void *, g_4985bc), 0x36, 8, g_Game_display_height_49512c >> 1, g_Game_display_width_a_4951c8 - 0x10, 8));
            p = (TALK_POLY *)g_48ab2c;
            p->x0 = 6;
            p->x1 = g_Game_display_width_a_4951c8 - 2;
            p->x2 = p->x0;
            p->x3 = p->x1;
            p->y1 = p->y0 = (g_Game_display_height_49512c >> 1) - 2;
            p->y3 = p->y2 = p->y0 + 10;
            p++;
            g_48ac30 = (s32)ADDR32(MRAllocateTextArea_459680(0, g_47869c, PTR_OF(void *, g_4985bc), 0x36, 8, 8, 0x90, 0x10));
            p->x0 = 6;
            p->x1 = 0x9a;
            p->x2 = p->x0;
            p->x3 = p->x1;
            p->y0 = 6;
            p->y1 = 6;
            p->y2 = 0x22;
            p->y3 = 0x22;
            p++;
            x = g_Game_display_width_a_4951c8 - 0x98;
            g_48ac24 = (s32)ADDR32(MRAllocateTextArea_459680(0, g_47869c, PTR_OF(void *, g_4985bc), 0x36, x, 8, 0x90, 0x10));
            p->x0 = x - 2;
            p->x1 = x + 0x92;
            p->x2 = p->x0;
            p->x3 = p->x1;
            p->y0 = 6;
            p->y1 = 6;
            p->y2 = 0x22;
            p->y3 = 0x22;
            p++;
            y = g_Game_display_height_49512c - 0x20;
            g_48ac28 = (s32)ADDR32(MRAllocateTextArea_459680(0, g_47869c, PTR_OF(void *, g_4985bc), 0x36, 8, y, 0x90, 0x10));
            p->x0 = 6;
            p->x1 = 0x9a;
            p->x2 = p->x0;
            p->x3 = p->x1;
            p->y0 = y - 2;
            p->y1 = y - 2;
            p->y2 = y + 0x1a;
            p->y3 = y + 0x1a;
            p++;
            x = g_Game_display_width_a_4951c8 - 0x98;
            y = g_Game_display_height_49512c - 0x20;
            g_48ac2c = (s32)ADDR32(MRAllocateTextArea_459680(0, g_47869c, PTR_OF(void *, g_4985bc), 0x36, x, y, 0x90, 0x10));
            p->x0 = x - 2;
            p->x1 = x + 0x92;
            p->x2 = p->x0;
            p->x3 = p->x1;
            break;
        case 2:
            g_48abe4 = (s32)ADDR32(MRAllocateTextArea_459680(0, g_47869c, PTR_OF(void *, g_4985bc), 0x36, 8, 4, g_Game_display_width_a_4951c8 - 0x10, 8));
            p = (TALK_POLY *)g_48ab2c;
            p->x0 = 6;
            p->x1 = g_Game_display_width_a_4951c8 - 2;
            p->x2 = p->x0;
            p->x3 = p->x1;
            p->y0 = 2;
            p->y1 = 2;
            p->y3 = p->y2 = p->y0 + 10;
            p++;
            y = g_Game_display_height_49512c - 0x20;
            g_48ac30 = (s32)ADDR32(MRAllocateTextArea_459680(0, g_47869c, PTR_OF(void *, g_4985bc), 0x36, 8, y, 0x90, 0x10));
            p->x0 = 6;
            p->x1 = 0x9a;
            p->x2 = p->x0;
            p->x3 = p->x1;
            p->y0 = y - 2;
            p->y1 = y - 2;
            p->y2 = y + 0x1a;
            p->y3 = y + 0x1a;
            p++;
            y = g_Game_display_height_49512c - 0x40;
            g_48ac24 = (s32)ADDR32(MRAllocateTextArea_459680(0, g_47869c, PTR_OF(void *, g_4985bc), 0x36, 8, y, 0x90, 0x10));
            p->x0 = 6;
            p->x1 = 0x9a;
            p->x2 = p->x0;
            p->x3 = p->x1;
            p->y0 = y - 2;
            p->y1 = y - 2;
            p->y2 = y + 0x1a;
            p->y3 = y + 0x1a;
            p++;
            y = g_Game_display_height_49512c - 0x60;
            g_48ac28 = (s32)ADDR32(MRAllocateTextArea_459680(0, g_47869c, PTR_OF(void *, g_4985bc), 0x36, 8, y, 0x90, 0x10));
            p->x0 = 6;
            p->x1 = 0x9a;
            p->x2 = p->x0;
            p->x3 = p->x1;
            p->y0 = y - 2;
            p->y1 = y - 2;
            p->y2 = y + 0x1a;
            p->y3 = y + 0x1a;
            p++;
            y = g_Game_display_height_49512c - 0x80;
            g_48ac2c = (s32)ADDR32(MRAllocateTextArea_459680(0, g_47869c, PTR_OF(void *, g_4985bc), 0x36, 8, y, 0x90, 0x10));
            p->x0 = 6;
            p->x1 = 0x9a;
            p->x2 = p->x0;
            p->x3 = p->x1;
            break;
        }
        p->y0 = y - 2;
        p->y1 = y - 2;
        p->y2 = y + 0x1a;
        p->y3 = y + 0x1a;
        g_48a9a0 = g_48a840;
        g_48abe8 = g_48aae0;
        g_48abec = g_48aa60;
        g_48abf0 = g_48aaa0;
        g_48abf4 = g_48aa20;
        g_48a840[0] = 0;
        g_48aae0[0] = 0;
        g_48aa60[0] = 0;
        g_48aaa0[0] = 0;
        g_48aa20[0] = 0;
        MRBuildText_4599e0(PTR_OF(void *, g_48abe4), g_485468, 1);
        MRBuildText_4599e0(PTR_OF(void *, g_48ac30), g_485478, 1);
        MRBuildText_4599e0(PTR_OF(void *, g_48ac24), g_485488, 1);
        MRBuildText_4599e0(PTR_OF(void *, g_48ac28), g_485498, 1);
        MRBuildText_4599e0(PTR_OF(void *, g_48ac2c), g_4854a8, 1);
        g_48a838 = 0;
        g_485464 = 1;
    }
}

/* ---- Variables in front of 0x00442c90 ----
   The function and the table at 0x4854c0 share the text " " (0x484324). In the exe it is in the order of
   the tables' texts, not behind them all, so the table was defined before the function.
*/
#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u43fbc0_442c90.h"
u32 g_484418 = {
#include "484418.h"
};
s32 g_48441c = {
#include "48441c.h"
};
LEVEL_440 g_484420[70] = {
#include "484420.h"
};
s32 g_484768[6] = {
#include "484768.h"
};
PTR32(u8) g_484780[740] = {
#include "484780.h"
};
s32 g_485310[6] = {
#include "485310.h"
};
s32 g_485328[6] = {
#include "485328.h"
};
s32 g_485340[6][2] = {
#include "485340.h"
};
PTR32(TEXINFO_443) g_485370[26] = {
#include "485370.h"
};
u8 g_4853d8 = {
#include "4853d8.h"
};
u8 g_4853dc = {
#include "4853dc.h"
};
s32 g_4853e0 = {
#include "4853e0.h"
};
s32 g_4853e8[5] = {
#include "4853e8.h"
};
s32 g_4853fc = {
#include "4853fc.h"
};
u32 g_485400[19] = {
#include "485400.h"
};
s32 g_48544c = {
#include "48544c.h"
};
s32 g_485450 = {
#include "485450.h"
};
s32 g_485454 = {
#include "485454.h"
};
s32 g_485458 = {
#include "485458.h"
};
s32 g_Game_over_no_new_sound_48545c = {
#include "48545c.h"
};
s32 g_485460 = {
#include "485460.h"
};
s32 g_485464 = {
#include "485464.h"
};
PTR32(void) g_485468[4] = {
#include "485468.h"
};
PTR32(void) g_485478[4] = {
#include "485478.h"
};
PTR32(void) g_485488[4] = {
#include "485488.h"
};
PTR32(void) g_485498[4] = {
#include "485498.h"
};
PTR32(void) g_4854a8[3] = {
#include "4854a8.h"
};
s32 g_4854b4 = {
#include "4854b4.h"
};
s32 g_4854b8 = {
#include "4854b8.h"
};
PTR32(char) g_4854c0[256] = {
#include "4854c0.h"
};
#endif
/* ---- end of the variables in front of 0x00442c90 ---- */

/* Name entry on the high-score screen: one key per frame. */
/* FUNCTION 0x00442C90 */
s32 Func_442c90(s32 a, s32 unused)
{
    s32 i;

    if (g_485464 == 0)
        return 0;
    if (a == 0) {
        if (g_48cdf0[0x14] & 2) {
            g_48a840[0] = 0;
            a = 1;
        }
    } else if ((g_48cdf0[0x1c] & 2) || (g_48cdf0[0x9c] & 2)) {
        a = 0;
        Func_439d70((char *)g_48a840);
        switch (MNGetPlayerNumber_41b2f0()) {
        case 0:
            strcpy((char *)g_48aae0, (char *)g_48a840);
            MRBuildText_4599e0(PTR_OF(void *, g_48ac30), g_485478, 1);
            break;
        case 1:
            strcpy((char *)g_48aa60, (char *)g_48a840);
            MRBuildText_4599e0(PTR_OF(void *, g_48ac24), g_485488, 1);
            break;
        case 2:
            strcpy((char *)g_48aaa0, (char *)g_48a840);
            MRBuildText_4599e0(PTR_OF(void *, g_48ac28), g_485498, 1);
            break;
        case 3:
            strcpy((char *)g_48aa20, (char *)g_48a840);
            MRBuildText_4599e0(PTR_OF(void *, g_48ac2c), g_4854a8, 1);
            break;
        }
        g_48a838 = 0;
        g_48a840[0] = 0;
        MRBuildText_4599e0(PTR_OF(void *, g_48abe4), g_485468, 1);
    } else if (g_48cdf0[0xe] & 2) {
        if (g_48a838 > 0) {
            g_48a840[--g_48a838] = 0;
            MRBuildText_4599e0(PTR_OF(void *, g_48abe4), g_485468, 1);
            return a;
        }
    } else if (g_48cdf0[0x39] & 2) {
        strcat((char *)g_48a840, " ");
        MRBuildText_4599e0(PTR_OF(void *, g_48abe4), g_485468, 1);
        g_48a838++;
        return a;
    } else if (!((g_48cdf0[0x1d] & 2) || (g_48cdf0[0x9d] & 2) || (g_48cdf0[0x2a] & 2) || (g_48cdf0[0x36] & 2)
                 || (g_48cdf0[0x38] & 2) || (g_48cdf0[0xb8] & 2) || (g_48cdf0[0x3a] & 2))) {
        if (g_48cdf0[0xf] & 2) {
            if (g_48a838 + 3 < 0x36) {
                strcat((char *)g_48a840, "   ");
                MRBuildText_4599e0(PTR_OF(void *, g_48abe4), g_485468, 1);
                g_48a838 += 3;
                return a;
            }
        } else {
            if (((g_48cdf0[0x2a] & 1) || (g_48cdf0[0x36] & 1)) && g_48a838 < 0x36) {
                for (i = 2; i <= 0xd; i++) {
                    if (g_48cdf0[i] & 2) {
                        strcat((char *)g_48a840, g_4858c0[i - 2]);
                        MRBuildText_4599e0(PTR_OF(void *, g_48abe4), g_485468, 1);
                        g_48a838++;
                        break;
                    }
                }
                for (i = 0x1a; i <= 0x1b; i++) {
                    if (g_48cdf0[i] & 2) {
                        strcat((char *)g_48a840, g_4858f0[i - 0x1a]);
                        MRBuildText_4599e0(PTR_OF(void *, g_48abe4), g_485468, 1);
                        g_48a838++;
                        break;
                    }
                }
                for (i = 0x27; i <= 0x29; i++) {
                    if (g_48cdf0[i] & 2) {
                        strcat((char *)g_48a840, g_4858f8[i - 0x27]);
                        MRBuildText_4599e0(PTR_OF(void *, g_48abe4), g_485468, 1);
                        g_48a838++;
                        break;
                    }
                }
                for (i = 0x33; i <= 0x35; i++) {
                    if (g_48cdf0[i] & 2) {
                        strcat((char *)g_48a840, g_485908[i - 0x33]);
                        MRBuildText_4599e0(PTR_OF(void *, g_48abe4), g_485468, 1);
                        g_48a838++;
                        break;
                    }
                }
            }
            if (g_48a838 < 0x36) {
                for (i = 2; i < 0x39; i++) {
                    if (g_48cdf0[i] & 2) {
                        strcat((char *)g_48a840, g_4854c0[i]);
                        MRBuildText_4599e0(PTR_OF(void *, g_48abe4), g_485468, 1);
                        g_48a838++;
                        break;
                    }
                }
                for (i = 0x47; i < 0x54; i++) {
                    if (g_48cdf0[i] & 2) {
                        strcat((char *)g_48a840, g_4854c0[i]);
                        MRBuildText_4599e0(PTR_OF(void *, g_48abe4), g_485468, 1);
                        g_48a838++;
                        return a;
                    }
                }
            }
        }
    }
    return a;
}

/* FUNCTION 0x004432B0 */
void Func_4432b0(s32 a, s32 b)
{
    u8 *dst;
    s32 i;
    s32 n;

    if (g_485464 != 0) {
        n = *MNGetPlayerList_41b4a0();
        dst = g_48ab2c + 0x24;
        for (i = 0; i < n; i++) {
            if (b != 1)
                Func_44ce30(*PTR_OF(PTR32(u8) *, (g_4985bc + 100)) + *PTR_OF(s32 *, (g_4985bc + 0x50)) * 4 - 0x14, dst);
            else
                Func_44ce30(*PTR_OF(PTR32(u8) *, (g_4985bc + 100)) + 0x28, dst);
            dst += 0x24;
        }
        if (a == 1) {
            if (b != 1)
                Func_44ce30(*PTR_OF(PTR32(u8) *, (g_4985bc + 100)) + *PTR_OF(s32 *, (g_4985bc + 0x50)) * 4 - 0x14, g_48ab2c);
            else
                Func_44ce30(*PTR_OF(PTR32(u8) *, (g_4985bc + 100)) + 0x28, g_48ab2c);
        }
    }
}

/* FUNCTION 0x00443360 */
void Func_443360(void)
{
    if (g_485464 == 1) {
        MRFreeTextAreaPhysically_4599b0(PTR_OF(void *, g_48abe4));
        MRFreeTextAreaPhysically_4599b0(PTR_OF(void *, g_48ac30));
        MRFreeTextAreaPhysically_4599b0(PTR_OF(void *, g_48ac24));
        MRFreeTextAreaPhysically_4599b0(PTR_OF(void *, g_48ac28));
        MRFreeTextAreaPhysically_4599b0(PTR_OF(void *, g_48ac2c));
        MRFreeMem_446e00(g_48ab2c);
        g_485464 = 0;
    }
}

/* FUNCTION 0x004433D0 */
void FrogSelectionCreateFrog_4433d0(s32 a, s32 b)
{
    g_48ac80[a] = MRAnimEnvSingleCreateWhole_452f40(g_Model_MOF_ptrs_48acd0.headers[b], 0, 0x80, g_495380[a]);
    MRAnimEnvSingleSetAction_453e00(g_48ac80[a], 0xe);
    MRAnimEnvSingleCreateLWTransforms_4534b0(g_48ac80[a]);
    MRAnimEnvSingleSetPartFlags_4533b0(g_48ac80[a], 0xf, 2);
    MRAnimEnvSingleSetImportedTransform_4534e0(g_48ac80[a], 0xf, g_495470);
    g_48abd0[a] = MRAnimAddEnvToViewport_452e20(g_48ac80[a], g_Option_viewport_ptr_b_4984e0, 0);
    (**(PTR32(PTR32(u8)) *)(g_48abd0[a] + 0x14))[0x10] = 0x20;
    (**(PTR32(PTR32(u8)) *)(g_48abd0[a] + 0x14))[0x11] = 0x20;
    (**(PTR32(PTR32(u8)) *)(g_48abd0[a] + 0x14))[0x12] = 0x20;
}

/* FUNCTION 0x004434A0 */
void ContinueStartup_4434a0(void)
{
    g_495130 = 0;
}

/* FUNCTION 0x004434B0 */
void ContinueUpdate_4434b0(void)
{
    s32 n;

    n = g_timer_half_ticks_47591c;
    if (n == 0) {
        while (*(volatile s32 *)&g_timer_half_ticks_47591c == 0)
            ;
        n = g_timer_half_ticks_47591c;
    }
    g_timer_half_ticks_47591c = 0;
    if (n > 2)
        n = 2;
    do {
        Func_43ab80();
        OptUpdateGame_445910();
    } while (--n);
    if (g_49830c == 1) {
        switch (g_48ab28) {
        case 0:
            g_Option_page_request_g_498500 = 0x1a;
            if (g_multiplayer_494760) {
                g_478694 = 1;
                SendOptionsStartGame_4388e0(0x48c, *g_497f10, 0);
            }
            break;
        case 1:
            g_Option_page_request_g_498500 = 0x10;
            if (g_multiplayer_494760) {
                g_478694 = 1;
                SendGenericMessage_438a50(0x488);
            }
            break;
        case 2:
            if (g_multiplayer_494760) {
                g_478694 = 0;
                SendGenericMessage_438a50(0x48e);
                if (g_474dc4)
                    g_Option_page_request_g_498500 = -1;
                else
                    g_Option_page_request_g_498500 = 8;
            } else {
                g_Option_page_request_g_498500 = 8;
            }
            Func_40d2f0();
            break;
        }
    } else {
        g_Option_page_request_g_498500 = 0x15;
        Func_40d2f0();
    }
    Func_445980();
}

/* FUNCTION 0x00443610 */
void ContinueShutdown_443610(void)
{
    g_495130 = 1;
    GameEnd_430560(1);
}

/* FUNCTION 0x00443630 */
void GameOverStartup_443630(void)
{
    u8 *text;

    text = (g_484780 + 125)[g_495098 * 370 + g_48a99c];
    UpdateSpriteDisplay_40e350(g_48a9ec, text, g_Game_display_width_a_4951c8 >> 1, (g_Game_display_height_49512c >> 1) - (text[3] >> 1));
    if (g_495124 & 1) {
        g_48a9ec[0x10] = 0;
        g_48a9ec[0x11] = 0;
        g_48a9ec[0x12] = 0;
    }
    g_48abc0 = 0xa5;
    g_Game_over_no_new_sound_48545c = 1;
    MRSNDSetVolumeLevel_44cd40(2, 0);
    Func_4300e0();
    Func_4300a0(0x16, 0);
    Func_435490(0, g_48abc0 >> 2);
    *(u16 *)(g_495094 + 8) |= 4;
}

/* FUNCTION 0x00443700 */
void GameOverUpdate_443700(void)
{
    s32 n;
    u32 v;

    n = g_timer_half_ticks_47591c;
    if (n == 0) {
        while (*(volatile s32 *)&g_timer_half_ticks_47591c == 0)
            ;
        n = g_timer_half_ticks_47591c;
    }
    g_timer_half_ticks_47591c = 0;
    if (n > 2)
        n = 2;
    do {
        Func_43ab80();
        OptUpdateGame_445910();
        LiveEntityChangeVolume_42bd60(0, 0);
        g_48abc0--;
        if (g_48abc0 < 0x87) {
            if (g_48abc0 == 0) {
                g_Option_page_request_g_498500 = 0x11;
            } else if (g_48abc0 < 0x5a && (g_48cdf0[0x1c] & 2)) {
                MRSNDPlaySound_44c290(3, NULL, 0, 0);
                g_Option_page_request_g_498500 = 0x11;
            }
            Func_4354e0();
            if (g_495124 & 1) {
                v = ((0x87 - g_48abc0) * 0xff) / 0x1e;
                if (v >= 0xff)
                    v = 0xff;
                g_48a9ec[0x10] = (s32)v >> 1;
                g_48a9ec[0x11] = (s32)v >> 1;
                g_48a9ec[0x12] = (s32)v >> 1;
            }
        }
        if (n > 1) {
            MRReadInput_450da0();
            MRSNDUpdateSound_44c4d0();
        }
    } while (--n);
    Func_445980();
}

/* FUNCTION 0x00443800 */
void GameOverShutdown_443800(void)
{
    g_Game_over_no_new_sound_48545c = 0;
    *(u16 *)(g_48a9ec + 0xc) |= 1;
    MRSNDSetVolumeLevel_44cd40(2, g_4853dc * 0x7f / 8);
}

/* FUNCTION 0x00443840 */
void Func_443840(void)
{
    if (g_495130 == 1)
        GameEnd_430560(0);
    Func_40d320();
    KillOptionsForStream_40d640();
    Func_43d6a0(3);
    MRCreateDisplay_44d040();
    CreateOptionsAfterStream_40d4c0();
    Func_40d2f0();
    g_Option_page_request_g_498500 = 0x14;
}

/* FUNCTION 0x00443890 */
void OptionsStartup_443890(void)
{
    s32 i1;
    s32 i2;
    s32 i3;
    s32 i4;
    s32 i5;
    s32 i6;
    PTR32(MODEL_443) *po;
    s32 i7;
    s32 i8;
    s32 i9;
    PLAYER_43F *pl = g_players_498650;
    u8 *text;

    PlayOptionsMusic_446450();
    g_48ac20 = MRAllocMem_446c60(0x30, "options shadow txtures");
    for (i1 = 0; i1 < 3; i1++) {
        g_48ac70[i1] = g_485370[g_48a99c * 3 + i1];
        g_48ac70[i1]->field_0a = (g_48ac70[i1]->field_0a & 0xff) | 0x100;
        ((TEXINFO_443 *)g_48ac20)[i1] = *g_48ac70[i1];
        ((TEXINFO_443 *)g_48ac20)[i1].field_0a &= 0xff;
    }
    g_4968d8 = g_4952f8 = MRAllocMem_446c60(0x220, "HS matrices 2");
    for (i2 = 0; i2 < 4; i2++)
        g_495380[i2] = (MATRIX_43E *)g_4952f8 + 1 + i2;
    for (i3 = 0; i3 < 4; i3++)
        (&g_4954a0)[i3] = (MATRIX_43E *)g_4952f8 + 5 + i3;
    for (i4 = 0; i4 < 2; i4++)
        (&g_4952d0)[i4] = (MATRIX_43E *)g_4952f8 + 9 + i4;
    for (i5 = 0; i5 < 6; i5++)
        g_48a9b0[i5] = (MATRIX_43E *)g_4952f8 + 11 + i5;
    for (i6 = 0; i6 < 6; i6++) {
        *(u32 *)&((MATRIX_43E *)g_48a9b0[i6])->m[0][0] = 0x1000;
        *(u32 *)&((MATRIX_43E *)g_48a9b0[i6])->m[0][2] = 0;
        *(u32 *)&((MATRIX_43E *)g_48a9b0[i6])->m[1][1] = 0x1000;
        *(u32 *)&((MATRIX_43E *)g_48a9b0[i6])->m[2][0] = 0;
        ((MATRIX_43E *)g_48a9b0[i6])->m[2][2] = 0x1000;
        ((MATRIX_43E *)g_48a9b0[i6])->t[0] = g_485340[i6][0];
        ((MATRIX_43E *)g_48a9b0[i6])->t[1] = -0x640;
        ((MATRIX_43E *)g_48a9b0[i6])->t[2] = g_485340[i6][1];
        if (g_49476c == 1)
            g_48aa00[i6] = MRCreateMesh_457be0(MRGetResourceAddr_459500(g_485310[i6]), g_48a9b0[i6], 0x80, 0);
        else
            g_48aa00[i6] = MRCreateMesh_457be0(MRGetResourceAddr_459500(g_485328[i6]), g_48a9b0[i6], 0x80, 0);
        g_48a9d0[i6] = ((u8 *(*)(void *, void *, s32))MRAddObjectToViewport_44de00)(g_48aa00[i6], g_Option_viewport_ptr_b_4984e0, 0);
    }
    g_48a9d0[0][0x1e] |= 1;
    for (i7 = 0; i7 < 4; i7++) {
        *(u32 *)&((MATRIX_43E *)g_495380[i7])->m[0][0] = 0x1000;
        *(u32 *)&((MATRIX_43E *)g_495380[i7])->m[0][2] = 0;
        *(u32 *)&((MATRIX_43E *)g_495380[i7])->m[1][1] = 0x1000;
        *(u32 *)&((MATRIX_43E *)g_495380[i7])->m[2][0] = 0;
        ((MATRIX_43E *)g_495380[i7])->m[2][2] = 0x1000;
        ((MATRIX_43E *)g_495380[i7])->t[0] = -0x380;
        ((MATRIX_43E *)g_495380[i7])->t[1] = -0x640;
        ((MATRIX_43E *)g_495380[i7])->t[2] = 0x2c0 - i7 * 0x200;
        if (g_49476c == 1)
            g_4968e0[i7] = MRCreateMesh_457be0(MRGetResourceAddr_459500(0x94), g_495380[i7], 0x80, 0);
        else
            g_4968e0[i7] = MRCreateMesh_457be0(MRGetResourceAddr_459500(0x6b), g_495380[i7], 0x80, 0);
        MRAddObjectToViewport_44de00(g_4968e0[i7], g_Option_viewport_ptr_b_4984e0, 0);
    }
    *(u32 *)&((MATRIX_43E *)g_4952d0)->m[0][0] = 0x1000;
    *(u32 *)&((MATRIX_43E *)g_4952d0)->m[0][2] = 0;
    *(u32 *)&((MATRIX_43E *)g_4952d0)->m[1][1] = 0x1000;
    *(u32 *)&((MATRIX_43E *)g_4952d0)->m[2][0] = 0;
    ((MATRIX_43E *)g_4952d0)->m[2][2] = 0x1000;
    ((MATRIX_43E *)g_4952d0)->t[0] = 0;
    ((MATRIX_43E *)g_4952d0)->t[1] = -0x640;
    ((MATRIX_43E *)g_4952d0)->t[2] = -0x340;
    if (g_49476c == 1)
        g_495560 = MRCreateMesh_457be0(MRGetResourceAddr_459500(0x90), g_4952d0, 0x80, 0);
    else
        g_495560 = MRCreateMesh_457be0(MRGetResourceAddr_459500(0x67), g_4952d0, 0x80, 0);
    MRAddObjectToViewport_44de00(g_495560, g_Option_viewport_ptr_b_4984e0, 0);
    *(u32 *)((MODEL_443 *)g_495560)->field_2c |= 0x40;
    OptionsSetupVolumeLogAnimatedPolys_444040((u8 *)((MODEL_443 *)g_495560)->field_2c, g_4853dc);
    for (i8 = 0; i8 < 3; i8++) {
        *(u32 *)&((MATRIX_43E *)(&g_4954a0)[i8])->m[0][0] = 0x1000;
        *(u32 *)&((MATRIX_43E *)(&g_4954a0)[i8])->m[0][2] = 0;
        *(u32 *)&((MATRIX_43E *)(&g_4954a0)[i8])->m[1][1] = 0x1000;
        *(u32 *)&((MATRIX_43E *)(&g_4954a0)[i8])->m[2][0] = 0;
        ((MATRIX_43E *)(&g_4954a0)[i8])->m[2][2] = 0x1000;
        ((MATRIX_43E *)(&g_4954a0)[i8])->t[0] = (g_485370[g_48a99c * 3 + i8]->w & ~1) * 4 - 0x200;
        ((MATRIX_43E *)(&g_4954a0)[i8])->t[1] = -0x640;
        ((MATRIX_43E *)(&g_4954a0)[i8])->t[2] = 0x2c0 - i8 * 0x200;
        g_4953f0[i8] = (OBJ_FLAGS *)MRCreate3DSprite_4540a0((&g_4954a0)[i8], 0x80, g_485370[g_48a99c * 3 + i8]);
        ((MODEL_443 *)g_4953f0[i8])->field_2c->field_14 = 0xa0000;
        ((MODEL_443 *)g_4953f0[i8])->field_2c->field_32 = 0xffc0;
        MRAddObjectToViewport_44de00(g_4953f0[i8], g_Option_viewport_ptr_b_4984e0, 0);
        g_498510[i8] = ((MODEL_443 *)g_4953f0[i8])->field_2c;
    }
    g_498510[i8] = 0;
    po = (PTR32(MODEL_443) *)&g_4953f0[3];
    for (i9 = 0; i9 < 3; i9++) {
        *po = (MODEL_443 *)(MRCreate3DSprite_4540a0((&g_4954a0)[i9], 0x80, (TEXINFO_443 *)g_48ac20 + i9));
        (*po)->field_2c->field_14 = 0xa0000;
        (*po)->field_2c->flags |= 0x1000;
        (*po)->field_2c->field_0e = 0x10;
        (*po)->field_2c->r = 0x10;
        (*po)->field_2c->g = 0x10;
        (*po)->field_2c->b = 0x10;
        (*po)->field_2c->a = 0x40;
        (*po)->field_2c->field_34 = 0x48;
        MRAddObjectToViewport_44de00(*po, g_Option_viewport_ptr_b_4984e0, 0);
        po++;
    }
    if (g_49476c == 1)
        g_495498 = MRGetResourceAddr_459500(0xd6);
    else
        g_495498 = MRGetResourceAddr_459500(0xc0);
    *(u32 *)&g_4968d8->m[0][0] = 0x1000;
    *(u32 *)&g_4968d8->m[0][2] = 0;
    *(u32 *)&g_4968d8->m[1][1] = 0x1000;
    *(u32 *)&g_4968d8->m[2][0] = 0;
    g_4968d8->m[2][2] = 0x1000;
    g_495548 = MRAnimEnvSingleCreateWhole_452f40(g_495498, 0, 0x80, g_4968d8);
    ((STATE_442 *)g_495548)->flags |= 0x100;
    MRAnimEnvSingleSetAction_453e00(g_495548, 0x15);
    ((STATE_442 *)g_495548)->field_0e = 2;
    MRAnimEnvSingleCreateLWTransforms_4534b0(g_495548);
    MRAnimEnvSingleSetPartFlags_4533b0(g_495548, 0xf, 2);
    MRAnimEnvSingleSetImportedTransform_4534e0(g_495548, 0xf, g_495470);
    *(u32 *)&((MATRIX_43E *)g_495470)->m[0][0] = 0x1000;
    *(u32 *)&((MATRIX_43E *)g_495470)->m[0][2] = 0;
    *(u32 *)&((MATRIX_43E *)g_495470)->m[1][1] = 0x1000;
    *(u32 *)&((MATRIX_43E *)g_495470)->m[2][0] = 0;
    ((MATRIX_43E *)g_495470)->m[2][2] = 0x1000;
    ((MATRIX_43E *)g_495470)->m[0][0] = 0x200;
    ((MATRIX_43E *)g_495470)->m[1][1] = 0x200;
    ((MATRIX_43E *)g_495470)->m[2][2] = 0x200;
    ((STATE_442 *)g_495548)->field_0a |= 1;
    MRAnimEnvSingleClearPartFlags_453430(g_495548, 0xf, 1);
    MRAnimAddEnvToViewport_452e20(g_495548, g_Option_viewport_ptr_b_4984e0, 0);
    if (g_48abe0 == 1) {
        g_48abe0 = 0;
        g_48ac1c = 0;
    }
    g_48a884 = 0;
    pl->matrix = g_4968d8;
    pl->row = g_48ac1c;
    pl->state = 0;
    pl->steps = 0;
    pl->pos[0] = ((MATRIX_43E *)g_495380[pl->row])->t[0] << 16;
    pl->pos[1] = ((MATRIX_43E *)g_495380[pl->row])->t[1] << 16;
    pl->pos[2] = ((MATRIX_43E *)g_495380[pl->row])->t[2] << 16;
    pl->dir = 2;
    pl->field_150 = CreateShadow_4010d0(g_Frog_jump_shadow_textures_46f260[0], pl->matrix, g_Frog_jump_shadow_offsets_46f248[0]);
    pl->field_150->flags |= 1;
    pl->field_150->flags &= ~0x10;
    g_High_score_view_flyoff_counter_bz_496850 = 0;
    g_High_score_view_flyon_counter_4952c4 = 10;
    g_496858 = 0;
    g_Cameras_497120[0].count = 10;
    text = (g_484780 + 85)[g_495098 * 370 + g_48a99c];
    g_48ab20 = Func_40e410(g_Game_display_width_a_4951c8 >> 1, g_Game_display_height_49512c - text[3] + 0x4c, PTR_OF(void *, g_4985bc), text, 0);
    if (g_46f87c == 1)
        Func_40d320();
}

/* FUNCTION 0x00444040 */
void OptionsSetupVolumeLogAnimatedPolys_444040(u8 *obj, s32 n)
{
    s32 i;
    s32 j;
    u16 *p;

    if (n == 0)
        i = 1;
    else {
        for (i = 1; i <= 8; i++) {
            if (i == n) {
                for (j = 0; j < 8; j++)
                    MRMeshAnimatedPolySetCel_458190(obj, g_477378[i - 1] + j, 0xc);
                i++;
                break;
            }
            for (j = 0; j < 8; j++)
                MRMeshAnimatedPolySetCel_458190(obj, g_477378[i - 1] + j, 0xb);
        }
    }
    if (i <= 8)
        for (p = &g_477378[i - 1]; i <= 8; i++, p++)
            for (j = 0; j < 8; j++)
                MRMeshAnimatedPolySetCel_458190(obj, *p + j, 10);
}

/* FUNCTION 0x004440E0 */
void OptionsUpdate_4440e0(void)
{
    MATRIX_43E m;
    s32 n;
    s32 c;
    s32 s;
    s16 *p;
    s32 i;

    n = g_timer_half_ticks_47591c;
    if (n == 0) {
        while (*(volatile s32 *)&g_timer_half_ticks_47591c == 0)
            ;
        n = g_timer_half_ticks_47591c;
    }
    g_timer_half_ticks_47591c = 0;
    if (n > 2)
        n = 2;
    do {
        Func_43ab80();
        Func_40e490();
        HSUpdateScrollyCamera_42e790();
        HSUpdateWater_42d8c0();
        HSUpdateFlying_42ee70();
        g_4ab630.m[0][0] = 0x1600;
        g_4ab630.m[1][1] = 0x1600;
        g_4ab630.m[2][2] = 0x1600;
        HSProjectMatricesOntoWaterSurface_42e920(g_495380[0], 4, &g_4ab630);
        g_MRRot_matrix_X_e_4ab6a0.m[1][2] = 0;
        g_MRRot_matrix_X_e_4ab6a0.m[2][1] = 0;
        g_MRRot_matrix_X_e_4ab6a0.m[1][1] = -0x1000;
        g_MRRot_matrix_X_e_4ab6a0.m[2][2] = -0x1000;
        g_4ab630.m[0][0] = 0x1300;
        g_4ab630.m[1][1] = 0x1300;
        g_4ab630.m[2][2] = 0x1300;
        Func_447c70(&g_4ab630, &g_MRRot_matrix_X_e_4ab6a0, &m);
        HSProjectMatricesOntoWaterSurface_42e920(g_4952d0, 1, &m);
        g_4ab630.m[0][0] = 0x1000;
        g_4ab630.m[2][2] = 0x1000;
        g_4ab630.m[1][1] = 0x1400;
        HSProjectMatricesOntoWaterSurface_42e920(g_4954a0, 3, &g_4ab630);
        g_4ab630.m[0][0] = 0x1800;
        g_4ab630.m[1][1] = 0x1800;
        g_4ab630.m[2][2] = 0x1800;
        HSProjectMatricesOntoWaterSurface_42e920(g_48a9b0[1], 5, &g_4ab630);
        c = Func_446f00(0x400);
        s = Func_446ee0(0x400);
        g_MRRot_matrix_X_e_4ab6a0.m[1][1] = c;
        g_MRRot_matrix_X_e_4ab6a0.m[1][2] = -s;
        g_MRRot_matrix_X_e_4ab6a0.m[2][1] = s;
        g_MRRot_matrix_X_e_4ab6a0.m[2][2] = c;
        c = Func_446f00(g_Option_viewport_ptr_b_4984e0->field_0a << 8);
        s = Func_446ee0(g_Option_viewport_ptr_b_4984e0->field_0a << 8);
        g_4ab6e0.m[0][0] = c;
        g_4ab6e0.m[0][2] = s;
        g_4ab6e0.m[2][2] = c;
        g_4ab6e0.m[2][0] = -s;
        Func_447c70(&g_4ab6e0, &g_MRRot_matrix_X_e_4ab6a0, &m);
        HSProjectMatricesOntoWaterSurface_42e920(g_48a9b0[0], 1, &m);
        g_48a9d0[0][0x14] = 0x20;
        g_48a9d0[0][0x15] = 0x20;
        g_48a9d0[0][0x16] = 0x20;
        if (g_High_score_view_flyon_counter_4952c4 != 0) {
            if (g_49509c != 0)
                *(s16 *)((u8 *)g_48ab20 + 0x96) -= 11;
            else
                *(s16 *)((u8 *)g_48ab20 + 0x96) -= 10;
        }
        if (g_High_score_view_flyoff_counter_bz_496850 != 0) {
            if (g_49509c != 0)
                *(s16 *)((u8 *)g_48ab20 + 0x96) += 15;
            else
                *(s16 *)((u8 *)g_48ab20 + 0x96) += 10;
        }
        OptionsUpdateFrog_444720();
        if (g_496858 != 0 || g_Option_page_request_g_498500 != 0)
            goto done;
        g_4985e0 = g_players_498650[0].row;
        if (g_players_498650[0].field_150) {
            p = (s16 *)((u8 *)g_players_498650[0].field_150->field_0c + 0x30a);
            i = 4;
            do {
                *p = HSGetWaterSurfaceInfoFromXZ_42e7c0(p[-1], p[1], 0, 0);
                p += 4;
            } while (--i != 0);
        }
        if (((g_47d070[0].field_00 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198[0]].held & 0x80)) || (g_48cdf0[0x1] & 2))
            && g_High_score_view_flyoff_counter_bz_496850 == 0 && g_High_score_view_flyon_counter_4952c4 == 0)
            goto quit;
        switch (g_48a884) {
        case 0:
            if (g_players_498650[0].state != 0)
                break;
            if (g_players_498650[0].row == 3) {
                g_48a9d0[0][0x14] = g_Option_viewport_ptr_b_4984e0->field_0a << 5;
                g_48a9d0[0][0x15] = g_Option_viewport_ptr_b_4984e0->field_0a << 5;
                g_48a9d0[0][0x16] = g_Option_viewport_ptr_b_4984e0->field_0a << 5;
                if ((g_47d070[0].field_00 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198[0]].held & 2)) || (g_48cdf0[0xcd] & 2)) {
                    if (g_4853dc < 8) {
                        g_4853dc++;
                        MRSNDPlaySound_44c290(6, NULL, 0, 0);
                        if (g_4853dc == 1) {
                            MRAnimEnvSingleSetAction_453e00(g_495548, 0x12);
                            ((STATE_442 *)g_495548)->flags &= ~0x100;
                        }
                    }
                } else if (((g_47d070[0].field_00 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198[0]].held & 1)) || (g_48cdf0[0xcb] & 2))
                           && g_4853dc != 0) {
                    g_4853dc--;
                    MRSNDPlaySound_44c290(6, NULL, 0, 0);
                    if (g_4853dc == 0)
                        ((STATE_442 *)g_495548)->flags |= 0x100;
                }
                MRSNDSetVolumeLevel_44cd40(2, g_4853dc * 0x7f / 8);
                OptionsSetupVolumeLogAnimatedPolys_444040(*(PTR32(u8) *)((u8 *)g_495560 + 0x2c), g_4853dc);
            }
            if (((g_47d070[0].field_00 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198[0]].held & 0x10)) || (g_48cdf0[0x1c] & 2))
                && g_High_score_view_flyoff_counter_bz_496850 == 0 && g_High_score_view_flyon_counter_4952c4 == 0) {
                MRSNDPlaySound_44c290(3, NULL, 0, 0);
                MRAnimEnvSingleSetAction_453e00(g_495548, 0xd);
                switch (g_players_498650[0].row) {
                case 0:
                    g_496858 = 8;
                    g_High_score_view_flyoff_counter_bz_496850 = 10;
                    OptionsCameraMoveToMain_445cc0();
                    g_High_score_view_flyoff_counter_bz_496850 = 10;
                    g_High_score_view_flyon_counter_4952c4 = 0;
                    break;
                case 1:
                    g_4773e8 = 0;
                    g_49830c = 0;
                    g_4773e4 = 1;
                    g_48abe0 = 1;
                    g_4773f8 = 0;
                    Func_40d2f0();
                    g_Option_page_request_g_498500 = 0x16;
                    break;
                case 2:
                    g_Option_page_request_g_498500 = 0x19;
                    break;
                }
            }
            break;
        case 3:
            LanguageSelectionUpdate_444d60();
            break;
        case 5:
            LanguageSelectionShutdown_444d70();
            g_48a884 = 0;
            break;
        }
        if (n > 1) {
            MRReadInput_450da0();
            MRSNDUpdateSound_44c4d0();
        }
    } while (--n);
    goto done;
quit:
    if (g_4853e0 != -1) {
        MRSNDKillSound_44c6c0(g_4853e0);
        g_4853e0 = -1;
    }
    MRSNDPlaySound_44c290(3, NULL, 0, 0);
    g_496858 = 8;
    g_High_score_view_flyoff_counter_bz_496850 = 10;
    OptionsCameraMoveToMain_445cc0();
    g_High_score_view_flyon_counter_4952c4 = 0;
    g_High_score_view_flyoff_counter_bz_496850 = 10;
done:
    Func_42d970();
    UpdateEffects_401290();
}

/* Moves the frog between the four rows of the options screen (up and down keys). */
/* FUNCTION 0x00444720 */
void OptionsUpdateFrog_444720(void)
{
    PLAYER_43F *pl = g_players_498650;
    MATRIX_43E flip;
    OBJ_444 *obj;
    PTR32(void) *q;
    SHADOW_43F *sh;
    s32 old;
    s32 moved;
    s32 k;

    switch (pl->state) {
    case 0:
        pl->pos[1] = ((MATRIX_43E *)g_495380[pl->row])->t[1] << 16;
        moved = 0;
        old = pl->row;
        if (((g_47d070[0].field_00 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198[0]].held & 4)) || (g_48cdf0[0xc8] & 1)) && pl->row > 0) {
            pl->dir = 0;
            pl->row--;
            moved = 1;
        } else if (((g_47d070[0].field_00 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198[0]].held & 8)) || (g_48cdf0[0xd0] & 1)) && pl->row < 3) {
            pl->dir = 2;
            pl->row++;
            moved = 1;
        }
        if (moved == 1) {
            pl->state = 1;
            pl->steps = 0xc;
            pl->to_x = ((MATRIX_43E *)g_495380[pl->row])->t[0];
            pl->to_y = ((MATRIX_43E *)g_495380[pl->row])->t[1];
            pl->to_z = ((MATRIX_43E *)g_495380[pl->row])->t[2];
            pl->field_2c = pl->pos[1];
            pl->vx = (pl->to_x * 0x10000 - pl->pos[0]) / pl->steps;
            pl->vz = (pl->to_z * 0x10000 - pl->pos[2]) / pl->steps;
            MRAnimEnvSingleSetAction_453e00(g_495548, 0x10);
            MRSNDPlaySound_44c290(6, NULL, 0, 0);
            if (old == 3 && g_4853e0 != -1) {
                MRSNDKillSound_44c6c0(g_4853e0);
                g_4853e0 = -1;
            }
        }
        *(u32 *)&pl->matrix->m[0][0] = *(u32 *)&((MATRIX_43E *)g_495380[pl->row])->m[0][0];
        *(u32 *)&pl->matrix->m[0][2] = *(u32 *)&((MATRIX_43E *)g_495380[pl->row])->m[0][2];
        *(u32 *)&pl->matrix->m[1][1] = *(u32 *)&((MATRIX_43E *)g_495380[pl->row])->m[1][1];
        *(u32 *)&pl->matrix->m[2][0] = *(u32 *)&((MATRIX_43E *)g_495380[pl->row])->m[2][0];
        pl->matrix->m[2][2] = ((MATRIX_43E *)g_495380[pl->row])->m[2][2];
        g_4ab630.m[0][0] = 0x1400;
        g_4ab630.m[1][1] = 0x1400;
        g_4ab630.m[2][2] = 0x1400;
        Func_447ab0(&g_4ab630, pl->matrix);
        if (pl->dir == 2) {
            *(u32 *)&flip.m[0][0] = 0x1000;
            *(u32 *)&flip.m[0][2] = 0;
            *(u32 *)&flip.m[1][1] = 0x1000;
            *(u32 *)&flip.m[2][0] = 0;
            flip.m[0][0] = -0x1000;
            flip.m[2][2] = -0x1000;
            Func_447ab0(&flip, pl->matrix);
        }
        break;
    case 1:
        pl->to_y = ((MATRIX_43E *)g_495380[pl->row])->t[1];
        pl->field_2c += (pl->to_y * 0x10000 - pl->field_2c) / pl->steps;
        pl->pos[1] = ((pl->steps - 6) * (pl->steps - 6) - 0x24) * 0x80000 + pl->field_2c;
        pl->pos[0] += pl->vx;
        pl->pos[2] += pl->vz;
        if (--pl->steps == 0) {
            pl->pos[0] = pl->to_x << 16;
            pl->pos[1] = pl->to_y << 16;
            pl->pos[2] = pl->to_z << 16;
            pl->state = 0;
            MRAnimEnvSingleSetAction_453e00(g_495548, 3);
            obj = MRCreate3DSprite_4540a0(g_495380[pl->row], 0x80, g_477310);
            MRAddObjectToViewport_44de00(obj, g_Option_viewport_ptr_b_4984e0, 0);
            MRSNDPlaySound_44c290(0xf, NULL, 0, 0);
            obj->field_2c->flags |= 0x1000;
            obj->field_2c->field_0e = -8;
            obj->field_2c->field_14 = 0xa0000;
            if (pl->row == 3) {
                g_4853e0 = MRSNDPlaySound_44c290(0x1c, NULL, 0, 0);
                MRSNDSetVolumeLevel_44cd40(2, g_4853dc * 0x7f / 8);
            }
        }
    }
    g_48ac1c = pl->row;
    if (g_High_score_view_flyoff_counter_bz_496850 != 0) {
        pl->pos[0] -= 0x1000000;
        pl->to_x -= 0x100;
    }
    pl->matrix->t[0] = pl->pos[0] >> 16;
    pl->matrix->t[1] = pl->pos[1] >> 16;
    pl->matrix->t[2] = pl->pos[2] >> 16;
    *(s16 *)(*(PTR32(u8) *)((u8 *)g_495548 + 0x20) + 0xc) = -1;
    sh = pl->field_150;
    if (sh != NULL) {
        if (g_High_score_view_flyon_counter_4952c4 != 0) {
            sh->flags |= 6;
            return;
        }
        sh->flags &= ~6;
        q = sh->field_0c;
        if (pl->state == 1) {
            k = (0xc - pl->steps) * 6 / 0xc;
            k = k >= 5 ? 5 : k;
            k = k > 0 ? k : 0;
        } else {
            k = 0;
        }
        q[1] = g_Frog_jump_shadow_offsets_46f248[k];
        q[0] = g_Frog_jump_shadow_textures_46f260[k];
    }
}

/* FUNCTION 0x00444C30 */
void OptionsShutdown_444c30(void)
{
    s32 i;

    OptionClearSpcores_40d3d0();
    MRKill2DSprite_454080(g_48ab20);
    for (i = 0; i < 4; i++)
        g_4968e0[i]->flags |= 0x100;
    for (i = 0; i < 6; i++)
        g_4953f0[i]->flags |= 0x100;
    g_495560->flags |= 0x100;
    for (i = 0; i < 6; i++)
        g_48aa00[i]->flags |= 0x100;
    MRAnimEnvDestroyByDisplay_453d80(g_495548);
    if (g_players_498650[0].field_150)
        g_players_498650[0].field_150->field_0b = 2;
    MRFreeMem_446e00(g_4952f8);
    MRFreeMem_446e00(g_48ac20);
}

/* FUNCTION 0x00444CE0 */
void LanguageSelectionStartup_444ce0(void)
{
    switch (GetUserDefaultLCID() & 0x3ff) {
    case 7:
        g_48a99c = 2;
        return;
    case 10:
        g_48a99c = 4;
        return;
    case 12:
        g_48a99c = 3;
        return;
    case 16:
        g_48a99c = 1;
        return;
    default:
        g_48a99c = 0;
    }
}

/* FUNCTION 0x00444D60 */
void LanguageSelectionUpdate_444d60(void)
{
    g_Option_page_request_g_498500 = 8;
}

/* FUNCTION 0x00444D70 */
void LanguageSelectionShutdown_444d70(void)
{
    MRLoadResource_459120(g_4853e8[g_48a99c]);
    MRProcessResource_4593a0(g_4853e8[g_48a99c]);
    MRUnloadResource_459480(g_4853e8[g_48a99c]);
    Func_45a870();
}

/* Five rows of numbers, their sum, then the next entry of the zone table. */
/* FUNCTION 0x00444DC0 */
void LevelCompleteStartup_444dc0(void)
{
    s32 a;
    u8 *text;
    s32 j;
    ZONE_444 *next;
    s32 i;
    s32 w;
    ZONE_444 *p;
    void *glyph;
    s32 bit;
    s32 c;
    s32 sum;
    s32 off;
    s32 b;
    s32 dx;
    PTR32(PTR32(u8)) *pl;
    s32 y;
    PTR32(u8) *list;

    g_48aa18 = 0x1f;
    g_48abc0 = 0x14;
    w = (g_49509c == 1) ? 0x88 : 0x46;
    y = (g_Game_display_height_49512c >> 1) - w;
    for (i = 0; i < 5; i++) {
        if (g_49509c == 1)
            Func_40e3b0(g_48a890.field_04[i], g_474330[i], (g_Game_display_width_a_4951c8 >> 1) - 0xa4, y);
        else
            Func_40e3b0(g_48a890.field_04[i], g_474318[i], (g_Game_display_width_a_4951c8 >> 1) - 0x69, y);
        y += g_475944 * 20;
    }
    y = (g_Game_display_height_49512c >> 1) - w;
    sum = 0;
    j = 0;
    for (pl = g_48a890.field_18; pl < g_48a890.field_18 + 5; pl++, j++) {
        list = *pl;
        HUDGetDigits_414570(g_4953e0[j], &c, &b, &a);
        sum += g_4953e0[j];
        off = (g_49509c == 1) ? 0x84 : 0x54;
        Func_40e3b0(*list, g_473f30[g_497d20[8]], (g_Game_display_width_a_4951c8 >> 1) - off, y);
        Func_40e3f0(*list);
        list++;
        off -= g_475944 * 16;
        Func_40e3b0(*list, g_473f30[g_497d20[9]], (g_Game_display_width_a_4951c8 >> 1) - off, y);
        Func_40e3f0(*list);
        list++;
        off -= g_475944 * 16;
        glyph = ((PTR32(void) *)g_484780 + 330)[g_495098 * 370 + g_48a99c];
        Func_40e3b0(*list, glyph, (g_Game_display_width_a_4951c8 >> 1) - off, y);
        Func_40e3f0(*list);
        y += g_475944 * 20;
    }
    dx = g_475944 * 16;
    y = (g_Game_display_height_49512c >> 1) - w;
    HUDGetDigits_414570(sum, &c, &b, &a);
    Func_40e3b0(g_48a890.field_2c, ((PTR32(void) *)g_484780 + 30)[g_495098 * 370 + g_48a99c], (g_Game_display_width_a_4951c8 >> 1) + dx, y);
    dx = g_475944 * 16;
    y += g_475944 * 20;
    Func_40e3b0(g_48a890.field_30[0], g_473f30[g_497d20[7]], (g_Game_display_width_a_4951c8 >> 1) + dx, y);
    dx += g_475944 * 16;
    Func_40e3b0(g_48a890.field_30[1], g_473f30[g_497d20[8]], (g_Game_display_width_a_4951c8 >> 1) + dx, y);
    dx += g_475944 * 16;
    Func_40e3b0(g_48a890.field_30[2], g_473f30[g_497d20[9]], (g_Game_display_width_a_4951c8 >> 1) + dx, y);
    dx += g_475944 * 16;
    glyph = ((PTR32(void) *)g_484780 + 330)[g_495098 * 370 + g_48a99c];
    Func_40e3b0(g_48a890.field_30[3], glyph, (g_Game_display_width_a_4951c8 >> 1) + dx, y);
    dx = g_475944 * 16;
    y += g_475944 * 20;
    sum = g_Frog_score_data_495590[g_Game_map_494768][1];
    HUDGetDigits_414570(sum, &c, &b, &a);
    Func_40e3b0(g_48a890.field_40, ((PTR32(void) *)g_484780 + 25)[g_495098 * 370 + g_48a99c], (g_Game_display_width_a_4951c8 >> 1) + dx, y);
    y += g_475944 * 20;
    Func_40e3b0(g_48a890.field_44[0], g_473f30[g_497d20[4]], (g_Game_display_width_a_4951c8 >> 1) + dx, y);
    dx += g_475944 * 16;
    Func_40e3b0(g_48a890.field_44[1], g_473f30[g_497d20[5]], (g_Game_display_width_a_4951c8 >> 1) + dx, y);
    dx += g_475944 * 16;
    Func_40e3b0(g_48a890.field_44[2], g_473f30[g_497d20[6]], (g_Game_display_width_a_4951c8 >> 1) + dx, y);
    dx += g_475944 * 16;
    Func_40e3b0(g_48a890.field_44[3], g_473f30[g_497d20[7]], (g_Game_display_width_a_4951c8 >> 1) + dx, y);
    dx += g_475944 * 16;
    Func_40e3b0(g_48a890.field_44[4], g_473f30[g_497d20[8]], (g_Game_display_width_a_4951c8 >> 1) + dx, y);
    dx += g_475944 * 16;
    Func_40e3b0(g_48a890.field_44[5], g_473f30[g_497d20[9]], (g_Game_display_width_a_4951c8 >> 1) + dx, y);
    if (g_49830c == 0) {
        SelectSetLevelFlags_40eaa0(g_Game_map_494768, 7);
        p = g_Sel_arcade_levels_471cb8;
        if (p->id != -1) {
            u32 id = g_Game_map_494768;

            while (p->id != id) {
                p++;
                if (p->id == -1)
                    break;
            }
        }
        if (p->id != -1) {
            next = p + 1;
            if (next->id == -1) {
                g_48a8ec = 0;
                if (p->id == 0x12)
                    p->id = 0x13;
            } else if (p->field_04 == next->field_04) {
                g_Game_map_494768 = next->id;
                g_48a8ec = 1;
            } else {
                g_48a8ec = 0;
            }
            if (g_48a8ec) {
                if (g_event_bits_496d34 & (1 << g_Game_map_theme_g_495118)) {
                    UpdateSpriteDisplay_40e350(g_48a900[0], (u8 *)g_485400, (g_Game_display_width_a_4951c8 >> 1) - 0x69, (g_Game_display_height_49512c >> 1) + 0x1e);
                    bit = 1 << g_Game_map_theme_g_495118;
                    g_event_bits_496d34 &= ~bit;
                    g_496f3c |= bit;
                }
                text = g_484780[g_495098 * 370 + g_48a99c];
                UpdateSpriteDisplay_40e350(g_48a8f4, text, g_Game_display_width_a_4951c8 >> 1,
                            g_Game_display_height_49512c - g_475944 * 64 - 0x10);
                UpdateSpriteDisplay_40e350(g_48a8f0, next->field_2c, g_Game_display_width_a_4951c8 >> 1, g_Game_display_height_49512c - g_475944 * 48 - 0x10);
                text = (g_484780 + 15)[g_495098 * 370 + g_48a99c];
                UpdateSpriteDisplay_40e350(g_48a8f8, text, g_Game_display_width_a_4951c8 >> 1,
                            g_Game_display_height_49512c - g_475944 * 32);
                text = (g_484780 + 70)[g_495098 * 370 + g_48a99c];
                UpdateSpriteDisplay_40e350(g_48a8fc, text, g_Game_display_width_a_4951c8 >> 1,
                            g_Game_display_height_49512c - g_475944 * 16);
                MRSNDPlaySound_44c290(8, 0, 0, 0);
                Func_430110();
            } else {
                bit = 1 << g_Game_map_theme_g_495118;
                if (g_event_bits_496d34 & bit) {
                    g_event_bits_496d34 &= ~bit;
                    g_496f3c |= bit;
                }
                if (g_496f3c & bit) {
                    UpdateSpriteDisplay_40e350(g_48a900[0], (u8 *)g_485400, (g_Game_display_width_a_4951c8 >> 1) - 0x69, (g_Game_display_height_49512c >> 1) + 0x1e);
                    g_496f3c &= ~(1 << g_Game_map_theme_g_495118);
                }
                if (g_4853dc)
                    MRSNDSetVolumeLevel_44cd40(3, g_4853dc * 127 / 8);
                PlayZoneComplete_43e580();
                text = (g_484780 + 200)[g_495098 * 370 + g_48a99c];
                UpdateSpriteDisplay_40e350(g_48a8f4, text, g_Game_display_width_a_4951c8 >> 1,
                            g_Game_display_height_49512c - g_475944 * 16 - 0x22);
                text = (u8 *)((PTR32(SPRITE_INFO) *)g_484780 + 10)[g_495098 * 370 + g_48a99c];
                UpdateSpriteDisplay_40e350(g_48a8f8, text, g_Game_display_width_a_4951c8 >> 1,
                            g_Game_display_height_49512c - 0x20);
            }
        }
    }
    Func_434dc0(0, 0, g_Game_display_width_a_4951c8, g_Game_display_height_49512c);
    g_4786f0 = 1;
    *(u16 *)(g_48a8f8 + 0xc) |= 1;
    *(u16 *)(g_495094 + 8) |= 4;
}

/* Waits for at least one tick, then runs up to two game frames. */
/* FUNCTION 0x00445660 */
void LevelCompleteUpdate_445660(void)
{
    s32 n;

    n = g_timer_half_ticks_47591c;
    if (n == 0) {
        while (*(volatile s32 *)&g_timer_half_ticks_47591c == 0)
            ;
        n = g_timer_half_ticks_47591c;
    }
    g_timer_half_ticks_47591c = 0;
    if (n > 2)
        n = 2;
    do {
        Func_43ab80();
        OptUpdateGame_445910();
        if (--g_48aa18 == 0 && g_48abc0 > 0x11) {
            g_48aa18 = 0x1f;
            g_48abc0--;
        }
        if (g_48abc0 < 0x13) {
            if (g_48cdf0[0x1c] & 2 || (g_47d070[0].field_00 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198[0]].held & 0x1010))) {
                g_48abc0 = 0;
                g_48aa18 = 0;
                MRSNDPlaySound_44c290(3, 0, 0, 0);
            }
            if (g_MRFrame_number_l_49aa98 & 0x10)
                *(u16 *)(g_48a8f8 + 0xc) |= 1;
            else
                *(u16 *)(g_48a8f8 + 0xc) &= ~1;
        }
        if (g_48cdf0[0x1] & 2 || (g_47d070[0].field_00 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198[0]].held & 0x80))) {
            n = 1;
            g_Option_page_request_g_498500 = 0x10;
            *(u16 *)(g_495094 + 8) &= ~4;
            if (g_48a8ec != 0) {
                if (!(SelectGetLevelFlags_40eb10(g_Game_map_494768) & 2))
                    SelectSetLevelFlags_40eaa0(g_Game_map_494768, 6);
                g_498494 = (s32)ADDR32(SelectGetLevelPointer_40ebb0(g_Game_map_494768));
            }
        } else if (g_48abc0 == 0 && g_48aa18 == 0) {
            n = 1;
            if (g_49830c == 0) {
                if (g_48a8ec == 0) {
                    g_Option_page_request_g_498500 = 0x10;
                } else {
                    g_Option_page_request_g_498500 = 0x1a;
                    SelectSetLevelFlags_40eaa0(g_Game_map_494768, 6);
                    g_498494 = (s32)ADDR32(SelectGetLevelPointer_40ebb0(g_Game_map_494768));
                }
            } else {
                g_Option_page_request_g_498500 = 0x10;
            }
        }
    } while (--n);
    Func_434e70();
    Func_445980();
}

/* Sets bit 0 of the flags of every text item on screen. */
/* FUNCTION 0x00445830 */
void LevelCompleteShutdown_445830(void)
{
    u32 i;
    PTR32(u8) *p;

    g_4786f0 = 0;
    Func_40d2f0();
    for (i = 0; i < 5; i++)
        *(u16 *)(g_48a890.field_04[i] + 0xc) |= 1;
    for (i = 0; i < 5; i++) {
        p = g_48a890.field_18[i];
        *(u16 *)(p[0] + 0xc) |= 1;
        *(u16 *)(p[1] + 0xc) |= 1;
        p++;
        *(u16 *)(p[1] + 0xc) |= 1;
    }
    *(u16 *)(g_48a890.field_2c + 0xc) |= 1;
    *(u16 *)(g_48a890.field_40 + 0xc) |= 1;
    for (i = 0; i < 4; i++)
        *(u16 *)(g_48a890.field_30[i] + 0xc) |= 1;
    for (i = 0; i < 6; i++)
        *(u16 *)(g_48a890.field_44[i] + 0xc) |= 1;
    *(u16 *)(g_48a900[0] + 0xc) |= 1;
    *(u16 *)(g_48a8f8 + 0xc) |= 1;
    *(u16 *)(g_48a8fc + 0xc) |= 1;
    *(u16 *)(g_48a8f4 + 0xc) |= 1;
    *(u16 *)(g_48a8f0 + 0xc) |= 1;
    GameEnd_430560(1);
}

/* FUNCTION 0x00445910 */
void OptUpdateGame_445910(void)
{
    UnlinkEntities_42b5f0();
    UpdatePathRunners_41cd30();
    UpdateLiveEntities_42a530();
    LinkEntities_42b680();
    UpdateFrogs_4054e0();
    UpdateCameras_41a310();
    MRUpdateFrames_458590();
    MRUpdateObjects_458440();
    UpdateFrogAnimationScripts_429260();
    MRAnimUpdateEnvironments_452c60();
    MRUpdateMeshesAnimatedPolys_457d10();
    MRUpdateViewportRenderMatrices_44e9c0();
    MapUpdateAnimatedPolys_419ef0();
    MRUpdateViewport2DSpriteAnims_44ea50(g_495094);
    if (g_497a18.vertices != 0)
        WaterWibbleVertices_427c80(g_497a18.vertices, g_497a18.count);
}

/* FUNCTION 0x00445980 */
void Func_445980(void)
{
    u32 i = 0;

    UpdateScoreSprites_411a20();
    UpdateEffects_401290();
    UpdateHUD_412420();
    for (; g_part_list_count_494764 > i; i++)
        CreateMapViewList_4289f0(i);
    for (i = 0; g_part_list_count_494764 > i; i++)
        CreateMapGroups_4188b0(i);
    UpdateSkyLand_419d00();
    for (i = 0; g_part_list_count_494764 > i; i++) {
        MRRenderViewport_44e470(g_495080[i]);
        MRUpdateViewportMeshInstancesAnimatedPolys_457e90(g_495080[i]);
    }
    for (i = 0; g_part_list_count_494764 > i; i++) {
        MRSetActiveViewport_44ea80(g_495080[i]);
        RenderMap_4188f0(i);
    }
    MRRenderViewport_44e470(g_495094);
}

/* FUNCTION 0x00445a40 */
void OptionsTidyMemory_445a40(s32 a)
{
    s32 n = 3;

    do {
        if (g_488988 == 0)
            MRClearAllViewportOTs_44d380();
        MRClearAllViewportOTs_44d380();
    } while (n--);
}

/* FUNCTION 0x00445a70 */
void LoadOptionsResources_445a70(void)
{
    if (g_49476c == 1)
        Func_445ab0();
    else
        Func_445ba0();
}

/* FUNCTION 0x00445a90 */
void UnloadOptionsResources_445a90(void)
{
    if (g_49476c == 1)
        Func_445b70();
    else
        Func_445c50();
}

/* FUNCTION 0x00445ab0 */
void Func_445ab0(void)
{
    s32 c;
    s32 sn;

    if (MRGetResourceAddr_459500(0x8d) == 0) {
        Func_43f010();
        g_Map_mof_index_48d330 = 0;
        MRLoadResource_459120(0x8d);
        MRProcessResource_4593a0(0x8d);
        Func_45a870();
        c = Func_446f00(0xc00);
        sn = Func_446ee0(0xc00);
        g_4ab6e0.m[0][0] = c;
        g_4ab6e0.m[0][2] = sn;
        g_4ab6e0.m[2][0] = -sn;
        g_4ab6e0.m[2][2] = c;
        MRRotateMOF_44f600(MRGetResourceAddr_459500(0x93), &g_4ab6e0);
        HSInitialiseWater_42d5a0(g_491f60, g_4912b0);
        InitialiseOptionsCamera_445c70();
    }
}

/* FUNCTION 0x00445b70 */
void Func_445b70(void)
{
    if (MRGetResourceAddr_459500(0x8d)) {
        MRUnloadResource_459480(0x8d);
        HSDeinitialiseWater_42dce0();
    }
}

/* FUNCTION 0x00445ba0 */
void Func_445ba0(void)
{
    s32 c;
    s32 sn;

    if (MRGetResourceAddr_459500(0x64) == 0) {
        Func_43f010();
        g_Map_mof_index_48d330 = 0;
        MRLoadResource_459120(0x64);
        MRProcessResource_4593a0(0x64);
        Func_45a870();
        c = Func_446f00(0xc00);
        sn = Func_446ee0(0xc00);
        g_4ab6e0.m[0][0] = c;
        g_4ab6e0.m[0][2] = sn;
        g_4ab6e0.m[2][0] = -sn;
        g_4ab6e0.m[2][2] = c;
        MRRotateMOF_44f600(MRGetResourceAddr_459500(0x6a), &g_4ab6e0);
        HSInitialiseWater_42d5a0(g_491f60, g_4912b0);
        InitialiseOptionsCamera_445c70();
    }
}

/* FUNCTION 0x00445c50 */
void Func_445c50(void)
{
    if (MRGetResourceAddr_459500(0x64)) {
        MRUnloadResource_459480(0x64);
        HSDeinitialiseWater_42dce0();
    }
}

/* FUNCTION 0x00445c70 */
void InitialiseOptionsCamera_445c70(void)
{
    g_Option_viewport_ptr_b_4984e0->field_68 = g_4985e4;
    g_Option_viewport_ptr_b_4984e0->field_ac = 0x100;
    g_488720->field_68 = 0x100;
    InitialiseCamera_41a190(g_Cameras_497120, g_Option_viewport_ptr_b_4984e0);
    g_Cameras_497120[0].target = g_Null_vector_475768;
    OptionsCameraSnapToMain_445d00();
}

/* FUNCTION 0x00445cc0 */
void OptionsCameraMoveToMain_445cc0(void)
{
    SVECTOR *p = &g_Cameras_497120[0].field_2c;

    p->vx = 0;
    p->vy = -0x9c4;
    p->vz = -0x500;
    p = &g_Cameras_497120[0].field_34;
    p->vx = 0;
    p->vy = 0x400;
    p->vz = -0x320;
    g_Cameras_497120[0].count = 0x14;
}

/* FUNCTION 0x00445d00 */
void OptionsCameraSnapToMain_445d00(void)
{
    SVECTOR *p = &g_Cameras_497120[0].off;

    p->vx = 0;
    p->vy = -0x9c4;
    p->vz = -0x500;
    p = &g_Cameras_497120[0].look;
    p->vx = 0;
    p->vy = 0x400;
    p->vz = -0x320;
    g_Cameras_497120[0].count = 0;
    g_High_score_view_flyoff_counter_bz_496850 = 0;
    g_High_score_view_flyon_counter_4952c4 = 0;
}

/* FUNCTION 0x00445d50 */
void OptionsCameraMoveToOptions_445d50(void)
{
    SVECTOR *p = &g_Cameras_497120[0].field_2c;

    p->vx = -0x4b0;
    p->vy = -0x7d0;
    p->vz = -0x708;
    p = &g_Cameras_497120[0].field_34;
    p->vx = 0x12c;
    p->vy = 0x3e8;
    p->vz = 0x1f4;
    g_Cameras_497120[0].count = 0x14;
}

/* FUNCTION 0x00445da0 */
void OptionsCameraSnapToOptions_445da0(void)
{
    SVECTOR *p = &g_Cameras_497120[0].off;

    p->vx = -0x4b0;
    p->vy = -0x7d0;
    p->vz = -0x708;
    p = &g_Cameras_497120[0].look;
    p->vx = 0x12c;
    p->vy = 0x3e8;
    p->vz = 0x1f4;
    g_Cameras_497120[0].count = 0;
    g_High_score_view_flyoff_counter_bz_496850 = 0;
    g_High_score_view_flyon_counter_4952c4 = 0;
}

/* FUNCTION 0x00445df0 */
void ShowWaterStartup_445df0(void)
{
    HSInitialiseWater_42d5a0(g_491f60, g_4912b0);
    OptionsCameraMoveToMain_445cc0();
}

/* Moves the camera presets with the pad buttons. */
/* FUNCTION 0x00445e10 */
void ShowWaterUpdate_445e10(void)
{
    __int64 f = g_slots_499fc0[g_Frog_input_ports_46f198[0]].pressed;

    if (f & 4)
        g_Cameras_497120[0].look.vz += 0x10;
    if (f & 8)
        g_Cameras_497120[0].look.vz -= 0x10;
    if (f & 1)
        g_Cameras_497120[0].look.vx -= 0x10;
    if (f & 2)
        g_Cameras_497120[0].look.vx += 0x10;
    if (f & 0x80)
        g_Cameras_497120[0].off.vy -= 0x10;
    if (f & 0x10)
        g_Cameras_497120[0].off.vy += 0x10;
    HSUpdateScrollyCamera_42e790();
    HSUpdateWater_42d8c0();
    Func_42d970();
    if (g_48cdf0[0x1c] & 2)
        g_Option_page_request_g_498500 = 3;
}

/* FUNCTION 0x00445f00 */
void ShowWaterShutdown_445f00(void)
{
    HSDeinitialiseWater_42dce0();
}

/* Places the three menu text items and the two quads behind them. */
/* FUNCTION 0x00445f10 */
void PlayAgainStartup_445f10(void)
{
    s32 i;
    u32 h;
    u8 *g;
    u8 w;
    QUAD_43F *p;

    g = (g_484780 + 40)[g_495098 * 0x172 + g_48a99c + 225];
    UpdateSpriteDisplay_40e350(g_Playagain_pa_sprite_ptr_48ac54, g, g_Game_display_width_a_4951c8 >> 1, (g_Game_display_height_49512c >> 1) - g_475944 * 24);
    g = (g_484780 + 40)[g_495098 * 0x172 + g_48a99c + 230];
    UpdateSpriteDisplay_40e350(g_Playagain_cc_sprite_ptr_48ac94, g, g_Game_display_width_a_4951c8 >> 1, (g_Game_display_height_49512c >> 1) - g_475944 * 8);
    g = (g_484780 + 40)[g_495098 * 0x172 + g_48a99c + 95];
    UpdateSpriteDisplay_40e350(g_Playagain_ex_sprite_ptr_48ab30, g, g_Game_display_width_a_4951c8 >> 1, (g_Game_display_height_49512c >> 1) + g_475944 * 8);
    g_498510[0] = g_Playagain_pa_sprite_ptr_48ac54;
    g_498510[1] = g_Playagain_cc_sprite_ptr_48ac94;
    g_498510[2] = g_Playagain_ex_sprite_ptr_48ab30;
    g_48aa18 = 0x1e;
    g_498510[3] = 0;
    g_48ab28 = 0;
    g_48abc0 = 0x14;
    w = (g_484780 + 40)[g_495098 * 0x172 + g_48a99c + 230][2];
    w = w > (g_484780 + 40)[g_495098 * 0x172 + g_48a99c + 95][2] ? w : (g_484780 + 40)[g_495098 * 0x172 + g_48a99c + 95][2];
    w = w > (g_484780 + 40)[g_495098 * 0x172 + g_48a99c + 225][2] ? w : (g_484780 + 40)[g_495098 * 0x172 + g_48a99c + 225][2];
    h = w;
    if (g_49509c == 1)
        h = w * 2;
    if (g_495124 & 1) {
        for (i = 0, p = g_48ab40; i < 2; i++, p++) {
            p->r0 = 0x40;
            p->g0 = 0x40;
            p->b0 = 0x40;
            p->code = 0x80;
            p->flags = 0x20003;
            p->field_16 = 1;
            p->field_1e = 1;
            p->field_26 = 1;
            p->field_2e = 1;
            p->flags |= 0x40000;
            p->x0 = (g_Game_display_width_a_4951c8 >> 1) - (h >> 1);
            p->y0 = (g_Game_display_height_49512c >> 1) - g_475944 * 32;
            p->x1 = (g_Game_display_width_a_4951c8 >> 1) + (h >> 1);
            p->y1 = (g_Game_display_height_49512c >> 1) - g_475944 * 32;
            p->x2 = (g_Game_display_width_a_4951c8 >> 1) - (h >> 1);
            p->y2 = (g_Game_display_height_49512c >> 1) + g_475944 * 32;
            p->x3 = (g_Game_display_width_a_4951c8 >> 1) + (h >> 1);
            p->y3 = (g_Game_display_height_49512c >> 1) + g_475944 * 32;
            p->uv0 = g_493300[2];
            p->uv1 = g_493300[4];
            p->field_08 = g_493300[5];
            p->uv2 = g_493300[6];
            p->uv3 = g_493300[7];
        }
    }
}

/* Waits for at least one tick, runs up to two frames, then reads the
 * menu buttons. */
/* FUNCTION 0x004461d0 */
void PlayAgainUpdate_4461d0(void)
{
    s32 n;
    s32 p;

    n = g_timer_half_ticks_47591c;
    if (n == 0) {
        while (*(volatile s32 *)&g_timer_half_ticks_47591c == 0)
            ;
        n = g_timer_half_ticks_47591c;
    }
    g_timer_half_ticks_47591c = 0;
    if (n > 2)
        n = 2;
    do {
        OptUpdateGame_445910();
        if (g_48aa18 == 0 && g_48abc0 != 0) {
            g_48aa18 = 0x1e;
            g_48abc0--;
        }
    } while (--n);
    Func_43ab80();
    if (g_player_count_495180 > 1) {
        if (MNIsNetGameRunning_41b2d0()) {
            if (MNHost_41b300())
                p = g_498620[g_498610].value;
            else
                p = -1;
        } else {
            p = g_498620[g_48ac18].value;
        }
    } else {
        p = g_Frog_input_ports_46f198[0];
    }
    if (g_48abc0 != 0 || g_48aa18 != 0) {
        if (p == -1)
            goto done;
        if ((g_47d070[0].field_00 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198[0]].held & 4)) || g_48cdf0[0xc8] & 2) {
            g_48aa18 = 0x1e;
            g_48abc0 = 0x14;
            if (g_48ab28 != 0) {
                MRSNDPlaySound_44c290(3, 0, 0, 0);
                g_48ab28--;
            }
        }
        if ((g_47d070[0].field_00 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198[0]].held & 8)) || g_48cdf0[0xd0] & 2) {
            g_48aa18 = 0x1e;
            g_48abc0 = 0x14;
            if (g_48ab28 != 2) {
                MRSNDPlaySound_44c290(3, 0, 0, 0);
                g_48ab28++;
            }
        }
        if (!((g_47d070[0].field_00 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198[0]].held & 0x10)) || g_48cdf0[0x1c] & 2))
            goto done;
        MRSNDPlaySound_44c290(3, 0, 0, 0);
    }
    g_Option_page_request_g_498500 = 0x11;
done:
    g_4985e0 = g_48ab28;
    if (g_495124 & 1)
        Func_44ce30(g_Option_viewport_ptr_b_4984e0->field_64 + 0x28, (u8 *)&g_48ab40[g_MRFrame_index_49aaa0]);
    Func_445980();
}

/* FUNCTION 0x00446420 */
void PlayAgainShutdown_446420(void)
{
    Func_40d2f0();
    *(u16 *)(g_Playagain_pa_sprite_ptr_48ac54 + 0xc) |= 1;
    *(u16 *)(g_Playagain_cc_sprite_ptr_48ac94 + 0xc) |= 1;
    *(u16 *)(g_Playagain_ex_sprite_ptr_48ab30 + 0xc) |= 1;
}

/* FUNCTION 0x00446450 */
void PlayOptionsMusic_446450(void)
{
    if (g_485450 == 0) {
        PlayLevelMusic_43e5a0(0xb);
        g_485450 = 1;
    }
}

/* FUNCTION 0x00446470 */
void ShutdownOptionsMusic_446470(void)
{
    if (g_485450 == 1) {
        Func_4300e0();
        g_485450 = 0;
    }
}
/* ---- Variables ---- */
#ifndef FROGGER_PORT
s32 g_48a838;
u8 g_48a840[64];
u32 g_48a880;
s32 g_48a884;
PTR32(OBJ_FLAGS0C) g_48a888;
TEXTS_40D g_48a890;
s32 g_48a8ec;
PTR32(u8) g_48a8f0;
PTR32(u8) g_48a8f4;
PTR32(u8) g_48a8f8;
PTR32(u8) g_48a8fc;
PTR32(u8) g_48a900[39];
s32 g_48a99c;
PTR32(u8) g_48a9a0;
PTR32(void) g_48a9b0[6];
PTR32(u8) g_48a9d0[6];
PTR32(s32) g_48a9e8;
PTR32(u8) g_48a9ec;
PTR32(s32) g_48a9f0;
PTR32(OBJ_FLAGS) g_48aa00[6];
u32 g_48aa18;
u8 g_48aa20[64];
u8 g_48aa60[64];
u8 g_48aaa0[64];
u8 g_48aae0[64];
PTR32(void) g_48ab20;
s16 g_48ab24;
s32 g_48ab28;
PTR32(u8) g_48ab2c;
PTR32(u8) g_Playagain_ex_sprite_ptr_48ab30;
QUAD_43F g_48ab40[2];
PTR32(OBJ_FLAGS0C) g_48aba0;
PTR32(void) g_48abb0[4];
u32 g_48abc0;
PTR32(u8) g_48abd0[4];
s32 g_48abe0;
s32 g_48abe4;
PTR32(u8) g_48abe8;
PTR32(u8) g_48abec;
PTR32(u8) g_48abf0;
PTR32(u8) g_48abf4;
s32 g_48ac00[4];
PTR32(void) g_48ac10;
s32 g_48ac14;
s32 g_48ac18;
s32 g_48ac1c;
PTR32(void) g_48ac20;
s32 g_48ac24;
s32 g_48ac28;
s32 g_48ac2c;
s32 g_48ac30;
s32 g_48ac40[4];
PTR32(OBJ_FLAGS0C) g_48ac50;
PTR32(u8) g_Playagain_pa_sprite_ptr_48ac54;
s32 g_48ac58;
PTR32(OBJ_FLAGS0C) g_48ac5c;
PTR32(void) g_48ac60;
PTR32(void) g_48ac64;
PTR32(TEXINFO_443) g_48ac70[4];
PTR32(void) g_48ac80[4];
PTR32(void) g_48ac90;
PTR32(u8) g_Playagain_cc_sprite_ptr_48ac94;
s32 g_48ac98;
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u43fbc0.h"
PTR32(char) g_4858c0[12] = {
#include "4858c0.h"
};
PTR32(char) g_4858f0[2] = {
#include "4858f0.h"
};
PTR32(char) g_4858f8[3] = {
#include "4858f8.h"
};
PTR32(char) g_485908[3] = {
#include "485908.h"
};
#endif
