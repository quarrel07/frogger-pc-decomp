/* FROGGER.EXE, functions 0x430170 to 0x4357a0. */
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
    u8 pad_2c[0x34 - 0x2c];
    s32 field_34;
    u8 pad_38[0x60 - 0x38];
    s32 field_60;
    s32 field_64;
    s32 field_68;
    s32 field_6c;
    u8 pad_70[0x88 - 0x70];
    PTR32(u8) field_88;
    u8 pad_8c[0xac - 0x8c];
    PTR32(u8) field_ac;
    u8 pad_b0[0xe4 - 0xb0];
    s32 field_e4;
    PTR32(s16) field_e8;
    PTR32(void) field_ec;
    u8 pad_f0[0x134 - 0xf0];
    s32 field_134;
    s32 field_138;
    s32 field_13c;
    s32 field_140;
    s32 field_144;
    s32 score_148[2];    /* games won, games lost */
    u8 pad_150[0x184 - 0x150];
    PTR32(void) field_184;
    u8 pad_188[0x2b4 - 0x188];
    s32 field_2b4;
    u8 pad_2b8[0x2d4 - 0x2b8];
} PLAYER_42F;

/* Model handle: the word at +0x68 is released separately. */
typedef struct MODEL_430 {
    u8 pad_00[0x10];
    s16 field_10;
    s16 field_12;
    u8 pad_14[0x50 - 0x14];
    s32 field_50;
    u8 pad_54[0x64 - 0x54];
    PTR32(u32) field_64;
    PTR32(void) field_68;
} MODEL_430;

/* Records of 0x5c bytes, first word an id; the list ends with id -1. */
typedef struct ENTRY_471CB8 {
    s32 id;
    u8 pad_04[0x58];
} ENTRY_471CB8;

typedef struct LIST_432 {
    u8 pad_00[8];
    u16 count;
    u16 field_0a;
    u16 field_0c;
} LIST_432;

/* Item lists walked below: 0x2c-byte entries ending with a zero first word. */
typedef struct ITEM_431 {
    u16 field_00;
    s16 field_02;
    s16 field_04;
    u16 field_06;
    u8 pad_08[0x2c - 0x08];
} ITEM_431;

/* Map object: id at +4, flags at +6, entity at +8, slot number at +0x38. */
typedef struct MAPOBJ_432 {
    u8 pad_00[4];
    u16 id;
    u16 flags;
    PTR32(void) entity;
    u8 pad_0c[0x38 - 0x0c];
    u16 field_38;
} MAPOBJ_432;

typedef struct SPRITE_430 {
    u8 pad_00[0x0a];
    u16 flags;
} SPRITE_430;

typedef struct PARTS_430 {
    u8 pad_00[0x20];
    PTR32(PTR32(SPRITE_430)) parts;
} PARTS_430;

typedef struct ENT_430 {
    u8 pad_00[0x0c];
    u32 flags;
    u8 pad_10[0x34 - 0x10];
    PTR32(PARTS_430) model;
} ENT_430;

typedef struct VEC_430 {
    s32 x, y, z, pad;
} VEC_430;

/* List of 0x0c-byte-or-larger nodes; byte +0x0a holds flags. */
typedef struct NODE_430 {
    PTR32(struct NODE_430) next;
    u8 pad_04[6];
    u16 flags;
} NODE_430;

typedef struct RECT16 {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} RECT16;

typedef struct WIBBLE_497A18 {
    s32 count;
    PTR32(void) vertices;
} WIBBLE_497A18;

/* Per-player record of 0x5c bytes. */
typedef struct SLOT_496D70 {
    u32 flags;
    u32 field_04;
    s32 field_08;
    u8 pad_0c[0x18 - 0x0c];
    PTR32(void) field_18;
    u8 pad_1c[0x5c - 0x1c];
} SLOT_496D70;

typedef struct LINK_431 {
    u8 pad_00[8];
    s32 field_08;
} LINK_431;

typedef struct ENTITY_431 {
    u8 pad_00[0x58];
    PTR32(LINK_431) field_58;
} ENTITY_431;

typedef struct OWNER_431 {
    u8 pad_00[8];
    PTR32(ENTITY_431) field_08;
} OWNER_431;

/* Per-level best record, 0x50 bytes; 0x5a in the first byte marks it valid. */
typedef struct RECORD_430170 {
    u8 tag;
    u8 pad_01[3];
    s32 time;
    s16 slot[5];
    u8 pad_12[0x50 - 0x12];
} RECORD_430170;

typedef struct COUNTS_431 {
    u8 pad_00[0x0a];
    s16 field_0a;
    u8 pad_0c[4];
    s16 field_10;
} COUNTS_431;

typedef struct KIND_432 {
    s32 kind;
    u8 pad_04[0x1c];
} KIND_432;

typedef struct POS_433 {
    u8 pad_00[0x14];
    s32 x;
    s32 y;
    s32 z;
} POS_433;

typedef struct ACTOR_433 {
    u8 pad_00[8];
    PTR32(u8) field_08;
    u8 pad_0c[4];
    PTR32(POS_433) field_10;
    u8 pad_14[0x34 - 0x14];
    PTR32(u8) field_34;
    u8 pad_38[0x4c - 0x38];
    PTR32(u8) field_4c;
} ACTOR_433;

typedef struct GLYPH_433 {
    u16 flags;
    u8 width;
    u8 height;
} GLYPH_433;

typedef struct XY_433 {
    s16 x, y;
} XY_433;

/* Text sprite: flags at +0x0c, screen position at +0x94. */
typedef struct TEXT_433 {
    u8 pad_00[0x0c];
    u16 flags;
    u8 pad_0e[0x94 - 0x0e];
    s16 x;
    s16 y;
} TEXT_433;

typedef struct PAD_4349D0 {    /* an input slot: SLOT_499FC0 in u44fd00.c */
    u8 field_00[0x40];
    __int64 flags;
    __int64 field_48;
    u8 field_50[0x140];
} PAD_4349D0;

typedef char check_pad_4349d0[sizeof(PAD_4349D0) == 0x190 ? 1 : -1];
typedef void (*MODE_FUNC)(void);

/* Flat four-point screen primitive (36 bytes). */
typedef struct POLY4 {
    u32 tag;
    u8 r;
    u8 g;
    u8 b;
    u8 code;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s16 x2;
    s16 y2;
    s16 x3;
    s16 y3;
    s16 field_18[4];
} POLY4;

typedef struct VIEW_36 {
    u32 field_00;
    POLY4 poly;
} VIEW_36;

typedef struct VIEW_12 {
    u32 field_00[3];
} VIEW_12;

/* Moving sprite: where it starts and its speed (16.16). */
typedef struct PATH_430170 {
    s16 x;
    s16 y;
    s32 dx;
    s32 dy;
    s16 time;
    s16 delay;
    u8 pad_10[0x1c - 0x10];
} PATH_430170;

/* The view that closes in at the end of a level: its size now, and how much it loses per step. */
typedef struct CLOSE_430170 {
    s32 field_00;
    s32 w;
    s32 pad_08[3];
    s32 h;
    s32 pad_18[3];
    u32 step;
} CLOSE_430170;

typedef struct POS_470F20 {
    s32 x;
    s32 y;
} POS_470F20;

typedef struct PLAYER_OBJ {
    u32 field_00[4];
    u16 flags;
} PLAYER_OBJ;

/* One player record (0x128 bytes). */
typedef struct PLAYER {
    u32 field_00[5];
    PTR32(PLAYER_OBJ) field_14;
    s32 field_18;
    u32 field_1c[4];
    s16 field_2c;
    s16 field_2e;
    s16 field_30;
    s16 field_32;
    s16 field_34;
    s16 field_36;
    s16 field_38;
    u16 field_3a;
    u32 field_3c[59];
} PLAYER;

void *Func_40e410(s16 x, s16 y, void *, void *, s32);
s32 MNHost_41b300(void);

#ifndef FROGGER_PORT   /* declared by the system headers */
void *memset(void *d, int c, unsigned int n);
#endif
#ifndef FROGGER_PORT   /* declared by the system headers */
void *memset(void *dst, int value, unsigned int size);
#endif

void SendGenericMessage_438a50(u32);
void GamePauseCreateFadePoly_42fd00(void);
void SetGameMainloopMode_434c40(s32 mode);
void GameInitialise_430170(void);
void LevelStart_4306c0(s32 mode);
void GameSetViewportsPerspective_430e70(void);
s32 Func_423a10(void);
s32 MNIsNetGameRunning_41b2d0(void);
void MRSetDisplayClearColour_44d4f0(u8 r, u8 g, u8 b);
void ClearOptions_40d3c0(void);
void PlayLoadingSfxLoop_40e850(void);
void Func_43ecd0(s32);
void GameCreateViewports_4308b0(void);
void InitialisePathRunners_41cc70(void);
void InitialiseLiveEntities_42a330(void);
void InitialiseMap_41db20(void);
void InitialiseCheckPoints_427e70(void);
void InitialiseMapDisplay_417a80(void);
void InitialiseMapView_428950(void);
void InitialiseGrid_43f070(void);
void CreateMapLights_419880(void);
void InitialiseHUD_412040(void);
void InitialiseScoreSprites_411950(void);
void InitialiseMultiplayerHUDbackgrounds_4145b0(void);
void InitialiseFrogs_404930(void);
void InitialiseCameras_41a090(void);
void InitialiseMapDebugDisplay_436890(void);
void PlayLevelMusic_43e5a0(s32 id);
void StopLoadingSfxLoop_40e860(void);
void Func_40d320(void);
void Func_439a30(void);
u8 *MRCreate2DSprite_453f50(s16 x, s16 y, void *, void *image, s32);
void Func_4389f0(s32);
void Func_439cd0(u8);
s32 MNReceiveMessages_41c9a0(void);
s32 Func_457930(s32);
void MRKill2DSprite_454080(void *p);
void MRSNDKillAllSounds_44c720(void);
void Func_4300e0(void);
void KillAllLiveEntities_42a500(void);
void KillAllPathRunners_41cf30(void);
void MRSNDKillAllMovingSounds_44cd10(void);
void MRSNDCloseVab_44c200(s32);
void MRUnloadResource_459480(s32 id);
void DeinitialiseHUD_4122f0(void);
void DeinitialiseMultiplayerHUDbackgrounds_414800(void);
void KillMapDebugDisplay_4368a0(void);
void DeinitialiseMapDisplay_417f00(void);
void KillScoreSprites_411b50(void);
void __fastcall KillFrog_4053f0(PLAYER_42F *p);
void GameKillViewports_430eb0(void);
void KillAllEffects_401260(void);
void KillMapLightsFrames_4199b0(void);
void Func_423950(void);
void FreeAllPolyGroups_418df0(void);
void ResetCameras_41a1b0(void);
s32 MNClose_41b5c0(void);
void Func_439ac0(void);
void OptionsSaveSaveData_43d0e0(void);
void __cdecl MRFreeMem_446e00(void *p);
void __fastcall ResetFrog_404f10(PLAYER_42F *p, s32 x, s32 z, s32 mode);
void __fastcall UpdateFrogCameraZone_409890(PLAYER_42F *p);
void UpdateFrogAnimationScripts_429260(void);
void UpdateCameras_41a310(void);
void MRUpdateFrames_458590(void);
void RemoveAllFrogsFromDisplay_409840(void);
void ResetEntities_42b710(void);
void GameClearRender_434c60(void);
void MRChangeViewport_44d710(void *, RECT16 *r);
MODEL_430 *MRCreateViewport_44d990(RECT16 *r, s32 mode, s32 shift, s32 prio);
void *MRCreateFrame_4584a0(void *pos, void *rot, s32 parent);
void MRSetViewportViewDistance_44ec00(void *p, s32 shift);
void MRKillFrame_458560(void *p);
void MRKillViewport_44dc80(void *p);
void *MRAddObjectToViewport_44de00(void *obj, void *view, s32 arg);
void *MRAnimAddEnvToViewport_452e20(void *, void *, s32);
void MRUpdateViewportRenderMatrices_44e9c0(void);
void UnlinkEntities_42b5f0(void);
void UpdatePathRunners_41cd30(void);
void UpdateLiveEntities_42a530(void);
void LinkEntities_42b680(void);
void UpdateFrogs_4054e0(void);
void __stdcall MRUpdateObjects_458440(void);
void MRAnimUpdateEnvironments_452c60(void);
void __stdcall MRUpdateMeshesAnimatedPolys_457d10(void);
void MapUpdateAnimatedPolys_419ef0(void);
void MRUpdateViewport2DSpriteAnims_44ea50(void *p);
void UpdateScoreSprites_411a20(void);
void UpdateEffects_401290(void);
void __fastcall WaterWibbleVertices_427c80(void *list, s32 n);
void CreateMapViewList_4289f0(u32 i);
void __fastcall CreateMapGroups_4188b0(u32 i);
void UpdateSkyLand_419d00(void);
void GameSelectReset_42f060(void);
void GamePause_42f200(void);
void CheckJoyPadStillPresent_42fbb0(void);
void GameUpdateWin95_4319e0(void);
void GameMainloopSingleStartUpdate_431a00(void);
void GameMainloopMultiStartUpdate_431ae0(void);
void GameMainloopSingleTriggerCollectedSetup_431af0(void);
void GameMainloopSingleTriggerCollectedUpdate_431b60(void);
void GameMainloopMultiTriggerCollectedUpdate_431d00(void);
void GameMainloopSingleFailedUpdate_431da0(void);
void GameMainloopMultiFailedUpdate_431db0(void);
void GameMainloopSingleFrogDiedSetup_431dd0(void);
void GameMainloopSingleFrogDiedUpdate_431df0(void);
void Func_43ab80(void);
void MRDebugStartDisplay_45b850(void);
void MRSetActiveViewport_44ea80(void *p);
void MRReadInput_450da0(void);
void MRSNDUpdateSound_44c4d0(void);
void Func_4056c0(void);
void UpdateTransparentPolyBackground_434d50(void);
void Func_434e70(void);
void UpdateHUD_412420(void);
void RenderPolyPiecePop_403b00(void *model, s32 owner, u32 index);
void MRRenderViewport_44e470(void *p);
void MRUpdateViewportMeshInstancesAnimatedPolys_457e90(void *p);
void __fastcall RenderMap_4188f0(u32 i);
void Func_438480(void *, s32, s32, s32);
void GameMainloopPlayUpdate_431740(void);
void GameCheckStatus_4317a0(void);
void __fastcall FrogKill_408c50(PLAYER_42F *p, s32 state, s32 v);
s32 rand(void);
void *SetupHUDScript_413270(void *items, s32 player);
void UpdateHUDScript_412460(void *p, u32 i);
void KillHUDScript_4142f0(void *p);
void __fastcall FrogRequestAnimation_429160(PLAYER_42F *p, s32, s32, s32);
void InitTransparentPolyBackground_434ca0(s32 x, s32 y, s32 w, s32 h);
void __fastcall LiveEntityInitPop_42bdd0(ENTITY_431 *e);
void __fastcall LiveEntityStartPolyPiecePop_42be60(ENTITY_431 *e);
void __fastcall LiveEntityFreePop_42c020(ENTITY_431 *e);
s32 MRSNDPlaySound_44c290(s32 id, s16 *pos, s32 flags, s32 pitch);
void *MRAllocMem_446c60(u32 size, const char *name);
void GameGetMultiplayerFrogCheckpointData_434ee0(s32 *counts, s32 *max, s32 *num);
void ProjectMatrixOntoWorldXZ_427bc0(void *src, s32 *m);
void Func_4478f0(void *dst, s32 *m);
void __fastcall FrogStartPolyPiecePop_4096b0(PLAYER_42F *p);
void MRChangeSprite_454160(void *o, void *data);
void Func_439bd0(void);
void Func_432660(void);
void Func_439b00(void);

#ifdef FROGGER_PORT   /* () declares no parameters in C++ */
void Func_4326d0(s32 *ids, s32 me);
#else
void Func_4326d0();
#endif

void ResetCamera_41a210(void *block);
void KillMultiplayerCheckpoints_4329b0(void);
void Func_439b70(u8, u8, u8);
void __fastcall KillLiveEntity_42a470(ENTITY_431 *e);
void *__fastcall GetNextLiveEntityOfType_42ae10(void *list, s16 id);
s32 CheckCoordsInZones_42ef60(s32 x, s32 z, s32, s32 *id, PTR32(s16) *grid);
ACTOR_433 *__fastcall JunFindEntity_4370a0(s32 list, s32 id);
void DampenMusicVolumeTemporarily_40e800(void);
void __fastcall SetTemporaryMusicVolume_40e830(u8);
void ShakeCamera_41ae30(void *m, s32 speed, s32 time, s32 delay);
void JumpFrog_405980(PLAYER_42F *p, s32 dir, s32 mode, s32 steps, s32 speed);
void __fastcall LiveEntitySetAction_42bb20(ACTOR_433 *, s32);
void *MRCreatePgen_44fb80(void *, void *, s32, void *);
void __fastcall JunJumpGoldFrog_436f50(ACTOR_433 *, s32 dir, s16 time);
void Func_435490(s32, u32);
void Func_4354e0(void);
void Func_40d2f0(void);
void UpdateSpriteDisplay_40e350(TEXT_433 *t, GLYPH_433 *g, s32 x, s32 y);
void Func_40e3f0(void *o);
void HUDGetDigits_414570(u32 value, s32 *, s32 *, s32 *);
void Func_434ad0(void);
void InitialisePrimFree_40d380(PTR32(void) *p);
void MRClearAllViewportOTs_44d380(void);
void SetupABRChangeFT3_403250(VIEW_12 *v, s32);
void Func_44ce30(u32 *, void *);
void Func_4357a0(u8 id);

extern s32 g_Frog_input_ports_46f198;
extern s32 g_46f890[][3];
extern POS_470F20 g_table_470f20[];
extern ENTRY_471CB8 g_Sel_arcade_levels_471cb8[];
extern PATH_430170 g_473000[5];
extern PATH_430170 g_473090[5];
extern PATH_430170 g_473160[1];
extern ITEM_431 g_4731a0[6];
extern ITEM_431 g_4732a8[6];
extern ITEM_431 g_4733b0[6];
extern ITEM_431 g_4734b8[6];
extern ITEM_431 g_4735c0[6];
extern ITEM_431 g_4736c8[6];
extern ITEM_431 g_4737d0[6];
extern ITEM_431 g_4738d8[];
extern s32 g_47396c;
extern ITEM_431 g_4739b8[];
extern s32 g_473a20;
extern ITEM_431 g_473b18[];
extern PTR32(u8) g_473f00;
extern PTR32(void) g_473f30[];
extern u8 g_Null_vector_475768[];
extern u8 g_475778[];
extern s32 g_timer_half_ticks_47591c;
extern volatile s32 g_475920;
extern s32 g_47592c;
extern s32 g_475938;
extern s32 g_475944;
extern u8 g_476130[];
extern u8 g_4785a0[][4];
extern s32 g_478690;
extern s32 g_478694;
extern s32 g_4786a8;
extern u8 g_4786b0[];
extern PTR32(u8) g_4786c4;
extern PTR32(u8) g_4786cc;
extern PTR32(u8) g_4786d4;
extern PTR32(u8) g_4786dc;
extern PTR32(u8) g_4786e4;
extern XY_433 g_4786e8[];
extern s32 g_4786ec;
extern s32 g_4786f0;
extern PTR32(void) g_478740[];
extern u8 g_478758[][4];

#ifdef FROGGER_PORT   /* 4-byte addresses in the exe's data */
extern FP<void (void)> g_Game_mainloop_setup_functions_478780[];
#else
extern MODE_FUNC g_Game_mainloop_setup_functions_478780[];
#endif

#ifdef FROGGER_PORT   /* 4-byte addresses in the exe's data */
extern FP<void (void)> g_Game_mainloop_update_functions_4787b8[];
#else
extern void (*g_Game_mainloop_update_functions_4787b8[])(void);
#endif

extern s32 g_4787f0;
extern s32 g_4787f4;
extern s32 g_4787f8;
extern s32 g_47c7f4;
extern s32 g_47c7f8[][13];
extern s32 g_47c9d0[];
extern s32 g_47ceec;
extern s32 g_47cef0;
extern u32 g_47d070;
extern s8 g_481400[];
extern s32 g_481450;

/* Text table: 0x172 entries per language. */
extern PTR32(void) g_484780[];
extern u8 g_4853d8;
extern s32 g_488988;
extern s32 g_48a99c;
extern PTR32(s32) g_48a9e8;
extern s32 g_48ac98;
extern s32 g_origin_z_48aca0;
extern s32 g_origin_x_48aca4;
extern u8 g_48cdf0[0x100];
extern s32 g_48cf9c;
extern u8 g_48cfb0[15];
extern s32 g_48cff0[4];
extern s8 g_48d010[];
extern s32 g_Map_mof_index_48d330;
extern u8 g_48ffd0[];
extern u8 g_490370[];
extern s32 g_multiplayer_494760;
extern u32 g_part_list_count_494764;
extern u32 g_Game_map_494768;
extern s32 g_49476c;
extern u8 g_494770;
extern u32 g_Game_flags_494774;
extern PTR32(u8) g_494780[4];
extern s32 g_4947a0[241];

/* Screen layout tables. */
extern s32 g_494b70[321];
extern PTR32(u8) g_495080[5];
extern PTR32(struct MODEL_430) g_495094;
extern s32 g_495098;
extern s32 g_49509c;
extern PTR32(s32) g_4950a0;
extern s32 g_flag_4950a4;
extern PTR32(ITEM_431) g_4950a8;
extern PTR32(MODEL_430) g_4950ac;
extern PTR32(MODEL_430) g_4950b0;
extern PTR32(MODEL_430) g_4950b4;
extern PTR32(MODEL_430) g_4950b8;
extern s32 g_4950bc;
extern s32 g_4950c0;
extern s32 g_Game_timer_4950c4;
extern s32 g_4950c8;
extern VIEW_36 g_4950d0[2];
extern s32 g_Game_map_theme_g_495118;
extern s32 g_49511c;
extern s32 g_495120;
extern s32 g_495124;
extern s32 g_Game_reset_flags_495128;
extern s32 g_Game_display_height_49512c;
extern s32 g_495130;
extern PTR32(void) g_495134;
extern PTR32(void) g_495138;
extern CLOSE_430170 g_495140;
extern PTR32(PTR32(void)) g_495170[4];
extern s32 g_player_count_495180;
extern PTR32(void) g_495184;
extern s32 g_495188;
extern PTR32(void) g_49518c;
extern s32 g_Game_map_timer_speed_495190;
extern s32 g_495194;
extern u32 g_495198;
extern s32 g_49519c;
extern RECT16 g_view_4951a0;
extern VIEW_12 g_4951b0[2];
extern s32 g_Game_display_width_a_4951c8;
extern s32 g_4951cc;
extern s16 g_4953e0[];
extern RECORD_430170 g_Frog_score_data_495590[];
extern s32 g_event_bits_496d34;
extern s32 g_Checkpoint_last_collected_496d38;
extern u32 g_Checkpoints_496d64;
extern s32 g_Gold_frogs_496d68;
extern SLOT_496D70 g_Checkpoint_data_496d70[];
extern s32 g_496f3c;
extern s32 g_496f90[4];
extern s32 g_496fa0[4];
extern s32 g_496fb0[4];
extern PTR32(LIST_432) g_Map_general_header_496fd8;
extern PTR32(PTR32(MAPOBJ_432)) g_496fdc;
extern PTR32(void) g_497000;
extern PTR32(s32) g_497020;
extern PTR32(LIST_432) g_49702c;
extern u8 g_Cameras_497120[][0x128];
extern VEC_430 g_4975e0;
extern WIBBLE_497A18 g_497a18;
extern s32 g_497a30[3];
extern s32 g_497a50[4];
extern u8 g_497d20[10];
extern s32 g_498498, g_4983d0, g_498300, g_4983f0, g_4983ec, g_4983e8, g_497ecc;
extern s32 g_49830c;
extern PTR32(u8) g_4983d4;
extern PTR32(KIND_432) g_4984d8[];
extern PTR32(TEXT_433) g_4984f0[4];
extern s32 g_Option_page_request_g_498500;
extern PTR32(MODEL_430) g_4985bc;
extern PTR32(TEXT_433) g_4985c0[4];
extern PTR32(TEXT_433) g_4985d0[4];
extern s32 g_498610;
extern PLAYER_42F g_players_498650[4];
extern PTR32(PLAYER_42F) g_current_object_4991a0;
extern PTR32(NODE_430) g_MRObject_root_ptr_499d40;
extern PAD_4349D0 g_slots_499fc0[4];
extern s32 g_MRFrame_index_49aaa0;

/* FUNCTION 0x00430170 */
void GameInitialise_430170(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        g_players_498650[i].field_140 = 5;
        g_players_498650[i].field_134 = 0;
        g_players_498650[i].field_138 = 0;
        g_players_498650[i].field_13c = 0;
        g_players_498650[i].field_144 = 10000;
    }
    g_event_bits_496d34 = 0;
    g_496f3c = 0;
}

/* FUNCTION 0x004301C0 */
void GameColdInitialise_4301c0(void)
{
    g_Gold_frogs_496d68 = 0;
}

/* FUNCTION 0x004301D0 */
void GameStart_4301d0(void)
{
    s32 n;
    s32 id;
    ENTRY_471CB8 *e;

    g_47cef0 = 0;
    if (Func_423a10() == 0) {
        g_Option_page_request_g_498500 = -1;
        return;
    }
    if (MNIsNetGameRunning_41b2d0() != 0) {
        g_multiplayer_494760 = 1;
        memset(g_496fb0, -1, sizeof(g_496fb0));
        memset(g_496f90, -1, sizeof(g_496f90));
        g_475920 = 0;
        memset(g_496fa0, -1, sizeof(g_496fa0));
    } else {
        g_multiplayer_494760 = 0;
    }
    g_Game_reset_flags_495128 = 0;
    g_4950bc = 0x100;
    MRSetDisplayClearColour_44d4f0(g_4785a0[g_Game_map_494768][0], g_4785a0[g_Game_map_494768][1], g_4785a0[g_Game_map_494768][2]);
    ClearOptions_40d3c0();
    PlayLoadingSfxLoop_40e850();
    if ((u32)g_player_count_495180 > 1)
        Func_43ecd0(1);
    else
        Func_43ecd0(0);
    GameCreateViewports_4308b0();
    InitialisePathRunners_41cc70();
    InitialiseLiveEntities_42a330();
    g_Map_mof_index_48d330 = 0;
    InitialiseMap_41db20();
    GameSetViewportsPerspective_430e70();
    InitialiseCheckPoints_427e70();
    InitialiseMapDisplay_417a80();
    InitialiseMapView_428950();
    InitialiseGrid_43f070();
    CreateMapLights_419880();
    InitialiseHUD_412040();
    InitialiseScoreSprites_411950();
    InitialiseMultiplayerHUDbackgrounds_4145b0();
    if (g_Game_flags_494774 & 0x400) {
        *(u16 *)((u8 *)g_Map_general_header_496fd8 + 4) = (u16)g_48a9e8[1];
        *(u16 *)((u8 *)g_Map_general_header_496fd8 + 6) = (u16)g_48a9e8[2];
    }
    InitialiseFrogs_404930();
    InitialiseCameras_41a090();
    InitialiseMapDebugDisplay_436890();
    id = g_481400[g_Game_map_494768];
    PlayLevelMusic_43e5a0(id);
    g_495130 = 1;
    g_495120 = 0;
    g_49511c = 0;
    g_4950a8 = 0;
    g_4950a0 = 0;
    *(u16 *)(g_4983d4 + 0xc) |= 1;
    g_timer_half_ticks_47591c = 0;
    g_495194 = 0;
    g_48cf9c = 0;
    if (g_player_count_495180 == 1) {
        n = 0;
        if (g_Game_map_theme_g_495118 == 4) {
            for (e = g_Sel_arcade_levels_471cb8; e->id != -1; e++) {
                if (e->id == 0x13) {
                    n = 12;
                    break;
                }
            }
        }
        SetGameMainloopMode_434c40(n);
        LevelStart_4306c0(n);
    } else {
        SetGameMainloopMode_434c40(5);
        LevelStart_4306c0(5);
    }
    StopLoadingSfxLoop_40e860();
    g_Game_flags_494774 &= ~0x8000;
    GamePauseCreateFadePoly_42fd00();
    g_4951cc = 0;
    Func_40d320();
    if (g_multiplayer_494760 == 0)
        return;
    Func_439a30();
    g_478694 = 0;
    g_48cff0[0] = -1;
    g_48cff0[1] = -1;
    g_48cff0[2] = -1;
    g_48cff0[3] = -1;
    g_47592c = 1;
    g_495134 = Func_40e410(g_Game_display_width_a_4951c8 >> 1, (g_Game_display_height_49512c - ((u8 *)(g_484780 + 40)[g_495098 * 0x172 + g_48a99c + 310])[3]) >> 1, g_495094, (g_484780 + 40)[g_495098 * 0x172 + g_48a99c + 310], 0);
    *(u16 *)((u8 *)g_495134 + 0xc) |= 1;
    g_495184 = MRCreate2DSprite_453f50(0x20, 0x20, g_495094, g_48ffd0, 0);
    *(u16 *)((u8 *)g_495184 + 0xc) |= 1;
    if (g_49509c == 1)
        *(s32 *)((u8 *)g_495184 + 0x14) = 0x10000;
    else
        *(s32 *)((u8 *)g_495184 + 0x14) = 0x8000;
    if (MNHost_41b300() != 0) {
        Func_4389f0(0x1a);
        SendGenericMessage_438a50(0x4a5);
        return;
    }
    g_47cef0 = 1;
    Func_439cd0(0x1a);
    while (g_47ceec == 0) {
        MNReceiveMessages_41c9a0();
        Func_457930(0);
    }
    g_47cef0 = g_47ceec = 0;
}

/* FUNCTION 0x00430560 */
void GameEnd_430560(s32 a)
{
    u32 i;

    Func_4300e0();
    KillAllLiveEntities_42a500();
    KillAllPathRunners_41cf30();
    MRSNDKillAllMovingSounds_44cd10();
    MRSNDKillAllSounds_44c720();
    MRSNDCloseVab_44c200(g_Game_map_theme_g_495118);
    MRUnloadResource_459480(g_46f890[g_Game_map_theme_g_495118][0]);
    DeinitialiseHUD_4122f0();
    DeinitialiseMultiplayerHUDbackgrounds_414800();
    KillMapDebugDisplay_4368a0();
    DeinitialiseMapDisplay_417f00();
    KillScoreSprites_411b50();
    for (i = 0; i < g_player_count_495180; i++)
        KillFrog_4053f0(&g_players_498650[i]);
    GameKillViewports_430eb0();
    KillAllEffects_401260();
    KillMapLightsFrames_4199b0();
    if (g_49476c == 1)
        MRUnloadResource_459480(g_497020[0]);
    else
        MRUnloadResource_459480(g_497020[1]);
    Func_423950();
    if (g_49476c == 1)
        MRUnloadResource_459480(g_497020[6]);
    else
        MRUnloadResource_459480(g_497020[7]);
    MRFreeMem_446e00(g_497000);
    FreeAllPolyGroups_418df0();
    ResetCameras_41a1b0();
    g_495130 = 0;
    if (g_multiplayer_494760 != 0) {
        if (g_478694 == 0) {
            g_multiplayer_494760 = 0;
            MNClose_41b5c0();
        }
        if (MNHost_41b300() != 0) {
            Func_439ac0();
            g_47592c = 0;
        }
        MRKill2DSprite_454080(g_495134);
        MRKill2DSprite_454080(g_495184);
    }
    OptionsSaveSaveData_43d0e0();
    g_4950c8 = 0xe;
}

/* FUNCTION 0x004306C0 */
void LevelStart_4306c0(s32 mode)
{
    s32 n;
    PLAYER_42F *pl;
    PTR32(MAPOBJ_432) *p;
    ENT_430 *e;
    SPRITE_430 *s;
    u32 t;

    pl = g_players_498650;
    n = g_player_count_495180;

    while (n--) {
        ResetFrog_404f10(pl, pl->field_60, pl->field_64, mode);
        UpdateFrogCameraZone_409890(pl);
        pl++;
    }
    UpdateFrogAnimationScripts_429260();
    g_497a50[0] = 0;
    g_497a50[1] = 0;
    g_497a50[2] = 0;
    g_4975e0.x = 0;
    g_4975e0.y = 0;
    g_4975e0.z = 0;
    g_497a30[0] = 0;
    g_497a30[1] = 0;
    g_497a30[2] = 0;
    p = g_496fdc;
    n = g_49702c->count;
    while (n--) {
        if (!((*p)->flags & 2) && (e = (*p)->entity) != 0 && (s = (SPRITE_430 *)e->model) != 0) {
            if (e->flags & 2) {
                if (e->flags & 0x1000)
                    ((PARTS_430 *)s)->parts[0]->flags &= ~0x40;
                else
                    ((PARTS_430 *)s)->parts[1]->flags &= ~0x40;
            } else
                s->flags &= ~0x40;
        }
        p++;
    }
    g_495198 = g_Map_general_header_496fd8->field_0c;
    if (g_Game_map_theme_g_495118 != 5) {
        t = (g_495198 >> 1) + g_495198;
        if (t >= 99)
            t = 99;
        g_495198 = t;
    }
    g_4950c0 = g_495198 * 30;
    g_49519c = 0;
    g_Game_map_timer_speed_495190 = 0x10000;
    g_495188 = 0;
    g_494770 = 1;
    g_4786a8 = 0x3c;
    switch (mode) {
    case 0:
    start:
        g_flag_4950a4 = 0x78;
        break;
    case 3:
    case 6:
    case 10:
        if ((u32)mode < 0)
            goto start;
    default:
        g_flag_4950a4 = 0x1e;
        break;
    }
    ResetCameras_41a1b0();
    UpdateCameras_41a310();
    MRUpdateFrames_458590();
    *(u16 *)((u8 *)g_495094 + 8) &= ~4;
    /* needs a readable rewrite: the goto is never taken (the test is unsigned). It stands for a second way
       into case 0 that the compiler removes late: that puts case 0 last and keeps 3, 6 and 10 in the jump table. */
}

/* FUNCTION 0x00430870 */
void LevelEnd_430870(void)
{
    NODE_430 *n = g_MRObject_root_ptr_499d40;

    RemoveAllFrogsFromDisplay_409840();
    for (n = n->next; n != 0; n = n->next)
        n->flags |= 0x40;
    ResetEntities_42b710();
    g_Game_reset_flags_495128 = 0;
    GameClearRender_434c60();
}

/* Viewport setup for 1 to 4 players: one split-screen view per player plus
 * the full-screen view in g_495094. */
/* FUNCTION 0x004308B0 */
void GameCreateViewports_4308b0(void)
{
    RECT16 r;
    u32 i;

    g_4950b8 = 0;
    g_4950b4 = 0;
    g_4950b0 = 0;
    g_4950ac = 0;
    switch (g_part_list_count_494764) {
    case 1:
        g_4950b8 = MRCreateViewport_44d990(0, 0, 0xc, 3);
        g_4950b8->field_68 = MRCreateFrame_4584a0(g_Null_vector_475768, g_475778, 0);
        *(s16 *)((u8 *)g_4950b8 + 0xac) = (s16)g_4950bc;
        MRSetViewportViewDistance_44ec00(g_4950b8, 2);
        MRChangeViewport_44d710(g_4950b8, &g_view_4951a0);
        break;
    case 2:
        r.x = (g_Game_display_width_a_4951c8 - g_view_4951a0.w) / 4;
        r.y = (g_Game_display_height_49512c - g_view_4951a0.h) / 2;
        r.w = g_view_4951a0.w / 2 - 1;
        r.h = g_view_4951a0.h;
        g_4950b8 = MRCreateViewport_44d990(&r, 0, 0xc, 3);
        g_4950b8->field_68 = MRCreateFrame_4584a0(g_Null_vector_475768, g_475778, 0);
        *(s16 *)((u8 *)g_4950b8 + 0xac) = (s16)g_4950bc;
        MRSetViewportViewDistance_44ec00(g_4950b8, 2);
        r.x = (g_Game_display_width_a_4951c8 - g_view_4951a0.w) / 4 + g_Game_display_width_a_4951c8 / 2 + 1;
        r.y = (g_Game_display_height_49512c - g_view_4951a0.h) / 2;
        r.w = g_view_4951a0.w / 2 - 1;
        r.h = g_view_4951a0.h;
        g_4950b4 = MRCreateViewport_44d990(&r, 0, 0xc, 3);
        g_4950b4->field_68 = MRCreateFrame_4584a0(g_Null_vector_475768, g_475778, 0);
        *(s16 *)((u8 *)g_4950b4 + 0xac) = (s16)g_4950bc;
        MRSetViewportViewDistance_44ec00(g_4950b4, 2);
        break;
    case 4:
        r.x = (g_Game_display_width_a_4951c8 - g_view_4951a0.w) / 4 + g_Game_display_width_a_4951c8 / 2 + 1;
        r.y = (g_Game_display_height_49512c - g_view_4951a0.h) / 4 + g_Game_display_height_49512c / 2;
        r.w = g_view_4951a0.w / 2 - 1;
        r.h = g_view_4951a0.h / 2 - 1;
        g_4950ac = MRCreateViewport_44d990(&r, 0, 0xb, 3);
        g_4950ac->field_68 = MRCreateFrame_4584a0(g_Null_vector_475768, g_475778, 0);
        *(s16 *)((u8 *)g_4950ac + 0xac) = (s16)g_4950bc;
        MRSetViewportViewDistance_44ec00(g_4950ac, 2);
    case 3:
        r.x = (g_Game_display_width_a_4951c8 - g_view_4951a0.w) / 4;
        r.y = (g_Game_display_height_49512c - g_view_4951a0.h) / 4;
        r.w = g_view_4951a0.w / 2 - 1;
        r.h = g_view_4951a0.h / 2 - 1;
        g_4950b8 = MRCreateViewport_44d990(&r, 0, 0xb, 3);
        g_4950b8->field_68 = MRCreateFrame_4584a0(g_Null_vector_475768, g_475778, 0);
        *(s16 *)((u8 *)g_4950b8 + 0xac) = (s16)g_4950bc;
        MRSetViewportViewDistance_44ec00(g_4950b8, 2);
        r.x = (g_Game_display_width_a_4951c8 - g_view_4951a0.w) / 4 + g_Game_display_width_a_4951c8 / 2 + 1;
        r.y = (g_Game_display_height_49512c - g_view_4951a0.h) / 4;
        r.w = g_view_4951a0.w / 2 - 1;
        r.h = g_view_4951a0.h / 2 - 1;
        g_4950b4 = MRCreateViewport_44d990(&r, 0, 0xb, 3);
        g_4950b4->field_68 = MRCreateFrame_4584a0(g_Null_vector_475768, g_475778, 0);
        *(s16 *)((u8 *)g_4950b4 + 0xac) = (s16)g_4950bc;
        MRSetViewportViewDistance_44ec00(g_4950b4, 2);
        r.x = (g_Game_display_width_a_4951c8 - g_view_4951a0.w) / 4;
        r.y = (g_Game_display_height_49512c - g_view_4951a0.h) / 4 + g_Game_display_height_49512c / 2;
        r.w = g_view_4951a0.w / 2 - 1;
        r.h = g_view_4951a0.h / 2 - 1;
        g_4950b0 = MRCreateViewport_44d990(&r, 0, 0xb, 3);
        g_4950b0->field_68 = MRCreateFrame_4584a0(g_Null_vector_475768, g_475778, 0);
        *(s16 *)((u8 *)g_4950b0 + 0xac) = (s16)g_4950bc;
        MRSetViewportViewDistance_44ec00(g_4950b0, 2);
        break;
    }
    g_495094 = MRCreateViewport_44d990(0, 0, 0xc, 2);
    g_495094->field_68 = MRCreateFrame_4584a0(g_Null_vector_475768, g_475778, 0);
    *(s16 *)((u8 *)g_495094 + 0xac) = (s16)g_4950bc;
    MRSetViewportViewDistance_44ec00(g_495094, 2);
    g_495080[0] = (u8 *)g_4950b8;
    g_495080[1] = (u8 *)g_4950b4;
    g_495080[2] = (u8 *)g_4950b0;
    g_495080[3] = (u8 *)g_4950ac;
    g_495080[4] = 0;
    for (i = 0; i < g_part_list_count_494764; i++)
        ;
    /* needs a readable rewrite: the original saves ebx and never uses it. The empty loop is a stand-in that gives that;
       nothing shows that the original had a loop here */
}

/* FUNCTION 0x00430E70 */
void GameSetViewportsPerspective_430e70(void)
{
    u32 i;

    for (i = 0; i < g_part_list_count_494764; i++)
        *(s16 *)(g_495080[i] + 0xac) = (s16)g_4950bc;
}

/* FUNCTION 0x00430EB0 */
void GameKillViewports_430eb0(void)
{
    if (g_4950b8 != 0) {
        MRKillFrame_458560(g_4950b8->field_68);
        MRKillViewport_44dc80(g_4950b8);
        g_4950b8 = 0;
        g_495080[0] = 0;
    }
    if (g_4950b4 != 0) {
        MRKillFrame_458560(g_4950b4->field_68);
        MRKillViewport_44dc80(g_4950b4);
        g_4950b4 = 0;
        g_495080[1] = 0;
    }
    if (g_4950b0 != 0) {
        MRKillFrame_458560(g_4950b0->field_68);
        MRKillViewport_44dc80(g_4950b0);
        g_4950b0 = 0;
        g_495080[2] = 0;
    }
    if (g_4950ac != 0) {
        MRKillFrame_458560(g_4950ac->field_68);
        MRKillViewport_44dc80(g_4950ac);
        g_4950ac = 0;
        g_495080[3] = 0;
    }
    if (g_495094 != 0) {
        MRKillFrame_458560(g_495094->field_68);
        MRKillViewport_44dc80(g_495094);
        g_495094 = 0;
    }
}

/* FUNCTION 0x00430FB0 */
void GameAddObjectToViewports_430fb0(void *a)
{
    u32 n = g_part_list_count_494764;
    PTR32(u8) *p = g_495080;

    while (n--) {
        MRAddObjectToViewport_44de00(a, *p, 0);
        p++;
    }
}

/* FUNCTION 0x00430FF0 */
void GameAddObjectToViewportsStoreInstances_430ff0(void *a, PTR32(void) *out)
{
    u32 n = g_part_list_count_494764;
    PTR32(u8) *p = g_495080;

    while (n--) {
        *out = MRAddObjectToViewport_44de00(a, *p, 0);
        p++;
        out++;
    }
}

/* FUNCTION 0x00431040 */
void GameAddAnimEnvToViewports_431040(void *a)
{
    u32 n = g_part_list_count_494764;
    PTR32(u8) *p = g_495080;

    while (n--) {
        MRAnimAddEnvToViewport_452e20(a, *p, 0);
        p++;
    }
}

/* FUNCTION 0x00431080 */
void GameAddAnimEnvToViewportsStoreInstances_431080(void *a, PTR32(void) *out)
{
    u32 n = g_part_list_count_494764;
    PTR32(u8) *p = g_495080;

    while (n--) {
        *out = MRAnimAddEnvToViewport_452e20(a, *p, 0);
        p++;
        out++;
    }
}

/* FUNCTION 0x004310D0 */
void GameUpdateLogic_4310d0(void)
{
    u32 i;

    if (!(g_Game_flags_494774 & 0x100)) {
        g_475920++;
        if (g_multiplayer_494760 != 0) {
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
            MapUpdateAnimatedPolys_419ef0();
            MRUpdateViewport2DSpriteAnims_44ea50(g_495094);
            MRUpdateViewportRenderMatrices_44e9c0();
            UpdateScoreSprites_411a20();
            UpdateEffects_401290();
            if (g_497a18.vertices != 0)
                WaterWibbleVertices_427c80(g_497a18.vertices, g_497a18.count);
        } else {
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
            MapUpdateAnimatedPolys_419ef0();
            MRUpdateViewport2DSpriteAnims_44ea50(g_495094);
            MRUpdateViewportRenderMatrices_44e9c0();
            UpdateScoreSprites_411a20();
            UpdateEffects_401290();
            if (g_497a18.vertices != 0)
                WaterWibbleVertices_427c80(g_497a18.vertices, g_497a18.count);
        }
        if (g_flag_4950a4 != 0)
            g_flag_4950a4--;
    }
    for (i = 0; i < g_part_list_count_494764; i++)
        CreateMapViewList_4289f0(i);
    for (i = 0; i < g_part_list_count_494764; i++)
        CreateMapGroups_4188b0(i);
    if (!(g_Game_flags_494774 & 0x100))
        UpdateSkyLand_419d00();
    if ((g_Game_flags_494774 & 0x400) && g_48ac98 > 0)
        g_48ac98--;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_431240_0[1], pad_431240_1[1];

/* FUNCTION 0x00431240 */
void GameMainloop_431240(void)
{
    u32 best;
    volatile s32 diff;
    u32 j;
    volatile s32 again;
    PLAYER_42F *p;
    u32 c;
    s32 n;
    s32 d;
    u32 i;

    diff = 0;
    again = 0;
    if (!(g_Game_flags_494774 & 0x400) && g_4950a8 == 0 && !(g_Game_flags_494774 & 0x8000)) {
        Func_43ab80();
        CheckJoyPadStillPresent_42fbb0();
        GamePause_42f200();
        GameSelectReset_42f060();
    }
    MRDebugStartDisplay_45b850();
    MRSetActiveViewport_44ea80(g_4950b8);
    if (g_495130 == 1 && g_47c7f4 == 0) {
        GameUpdateWin95_4319e0();
        if (g_multiplayer_494760 == 0) {
            n = g_timer_half_ticks_47591c;
            if (n == 0) {
                while (*(volatile s32 *)&g_timer_half_ticks_47591c == 0)
                    ;
                n = g_timer_half_ticks_47591c;
            }
            g_timer_half_ticks_47591c = 0;
            if (n > 2)
                n = 2;
            GameUpdateLogic_4310d0();
            if ((u32)g_4950c8 < 14 && g_Game_mainloop_update_functions_4787b8[g_4950c8] != 0)
                g_Game_mainloop_update_functions_4787b8[g_4950c8]();
            while (--n) {
                if (!(g_Game_flags_494774 & 0x400))
                    MRReadInput_450da0();
                MRSNDUpdateSound_44c4d0();
                GameUpdateLogic_4310d0();
                if ((u32)g_4950c8 < 14 && g_Game_mainloop_update_functions_4787b8[g_4950c8] != 0)
                    g_Game_mainloop_update_functions_4787b8[g_4950c8]();
            }
        } else {
            n = g_timer_half_ticks_47591c;
            if (n == 0) {
                while (*(volatile s32 *)&g_timer_half_ticks_47591c == 0)
                    ;
                n = g_timer_half_ticks_47591c;
            }
            g_timer_half_ticks_47591c = 0;
            if (n > 2)
                n = 2;
            best = 0xffffff;
            for (i = 0; g_player_count_495180 > i; i++) {
                if (*(volatile s32 *)&g_498610 != i) {
                    if (((volatile s32 *)g_496fa0)[i] != -1) {
                        ((volatile s32 *)g_496fb0)[i] = ((volatile s32 *)g_496fa0)[i];
                    } else {
                        if (g_496f90[i] == -1) {
                            diff = 1;
                            break;
                        }
                        ((volatile s32 *)g_496fb0)[i]++;
                        ((volatile s32 *)g_496fa0)[i] = ((volatile s32 *)g_496fb0)[i];
                    }
                }
            }
            if (diff == 0) {
                for (i = 0; g_player_count_495180 > i; i++)
                    if (*(volatile s32 *)&g_498610 != i && ((volatile u32 *)g_496fa0)[i] < best)
                        best = ((volatile u32 *)g_496fa0)[i];
                d = g_475920 - best;
            } else {
                d = diff;
            }
            if (best == 0xffffff || best == 0xffffffff) {
                n = 0;
                for (i = 0; g_part_list_count_494764 > i; i++)
                    CreateMapViewList_4289f0(i);
                for (i = 0; g_part_list_count_494764 > i; i++)
                    CreateMapGroups_4188b0(i);
                if (g_4787f0++ > 10)
                    again = 1;
            } else if (d < 0) {
                g_4787f0 = 0;
                *(u16 *)((u8 *)g_495184 + 0xc) |= 1;
            } else if (d > 7) {
                n = 0;
                for (j = 0; g_part_list_count_494764 > j; j++)
                    CreateMapViewList_4289f0(j);
                for (i = 0; g_part_list_count_494764 > i; i++)
                    CreateMapGroups_4188b0(i);
                if (g_4787f0++ > 10)
                    again = 1;
            } else if (d > 3) {
                n = 1;
                g_4787f0 = 0;
                *(u16 *)((u8 *)g_495184 + 0xc) |= n;
            } else {
                g_4787f0 = 0;
                *(u16 *)((u8 *)g_495184 + 0xc) |= 1;
            }
            if (again == 1) {
                if (g_4787f4 > 3) {
                    *(u16 *)((u8 *)g_495184 + 0xc) &= ~1;
                    g_4787f4 = 0;
                } else {
                    g_4787f4++;
                    *(u16 *)((u8 *)g_495184 + 0xc) |= 1;
                }
            }
            if (n != 0) {
                Func_4056c0();
                GameUpdateLogic_4310d0();
                if ((u32)g_4950c8 < 14 && g_Game_mainloop_update_functions_4787b8[g_4950c8] != 0)
                    g_Game_mainloop_update_functions_4787b8[g_4950c8]();
                while (--n) {
                    MRReadInput_450da0();
                    Func_4056c0();
                    GameUpdateLogic_4310d0();
                    if ((u32)g_4950c8 < 14 && g_Game_mainloop_update_functions_4787b8[g_4950c8] != 0)
                        g_Game_mainloop_update_functions_4787b8[g_4950c8]();
                }
            } else {
                Func_4056c0();
                if (!(g_Game_flags_494774 & 0x8000)) {
                    Func_43ab80();
                    CheckJoyPadStillPresent_42fbb0();
                    GamePause_42f200();
                    GameSelectReset_42f060();
                }
            }
        }
        p = g_players_498650;
        UpdateTransparentPolyBackground_434d50();
        Func_434e70();
        UpdateHUD_412420();
        c = g_player_count_495180;
        while (c--) {
            if (p->field_2b4 != 0 && (PTR_OF(s32 *, p->field_2b4))[2] != 0)
                for (j = 0; j < g_part_list_count_494764; j++)
#ifdef FROGGER_PORT   /* the owner is a stored 32-bit address: read it through PTR_OF */
                    ((void (*)(void *, void *, u32))RenderPolyPiecePop_403b00)(PTR_OF(void *, p->field_2b4),
                                PTR_OF(void *, **(PTR32(s32) *)(((PTR32(u8) *)((u8 *)p + 0xb0))[j] + 0x14)), j);
#else
                    RenderPolyPiecePop_403b00(PTR_OF(void *, p->field_2b4),
                                **(PTR32(s32) *)(((PTR32(u8) *)((u8 *)p + 0xb0))[j] + 0x14), j);
#endif
            p++;
        }
        for (i = 0; i < g_part_list_count_494764; i++) {
            MRRenderViewport_44e470(g_495080[i]);
            MRUpdateViewportMeshInstancesAnimatedPolys_457e90(g_495080[i]);
        }
        for (i = 0; i < g_part_list_count_494764; i++) {
            MRSetActiveViewport_44ea80(g_495080[i]);
            RenderMap_4188f0(i);
        }
        MRRenderViewport_44e470(g_495094);
    }
    if (g_multiplayer_494760 != 0) {
        if (g_4787f8++ > 4) {
            g_4787f8 = 0;
            if (MNHost_41b300() != 0)
                Func_438480(g_current_object_4991a0, 9, 0, 0);
            else
                Func_438480(g_current_object_4991a0, 1, 0, 0);
        }
        memset(g_496fa0, 0xff, sizeof(g_496fa0));
    }
}

/* FUNCTION 0x00431740 */
void GameMainloopPlayUpdate_431740(void)
{
    if (!(g_Game_flags_494774 & 0x100)) {
        g_Game_timer_4950c4++;
        if (g_49830c == 0) {
            if (g_475938 == 0 && g_4950c0 != 0) {
                g_4950c0 -= g_Game_map_timer_speed_495190 >> 16;
                if (g_4950c0 <= 0)
                    g_4950c0 = 0;
            }
            if (g_4950c0 != 0)
                g_49519c += g_Game_map_timer_speed_495190 >> 16;
        }
    }
    GameCheckStatus_4317a0();
}

/* FUNCTION 0x004317A0 */
void GameCheckStatus_4317a0(void)
{
    s32 n;
    u8 *img;
    s32 any;
    PLAYER_42F *p;

    if (g_Game_flags_494774 & 0x400)
        return;
    if (g_Checkpoints_496d64 == 0x1f) {
        if (g_player_count_495180 == 1) {
            SetGameMainloopMode_434c40(4);
            return;
        }
        if (g_multiplayer_494760 == 0) {
            SetGameMainloopMode_434c40(9);
            return;
        }
        if (MNHost_41b300() != 0)
            SetGameMainloopMode_434c40(9);
        return;
    }
    if (g_478690 == 0 && g_4950c0 == 0) {
        p = g_players_498650;
        n = g_player_count_495180;
        while (n--) {
            p->flags &= ~0x800;
            p++;
        }
        if (g_players_498650[0].field_04 != 1) {
            if (g_4786a8 != 0) {
                if (g_4786a8 == 0x3b) {
                    img = PTR_OF(u8 *, ((s32 *)g_484780 + 225)[g_495098 * 370 + g_48a99c + 60]);
                    g_4786c4 = img;
                    g_4786cc = img;
                    g_4786d4 = img;
                    g_4786dc = img;
                    g_4786e4 = img;
                    if (g_49509c == 1)
                        Func_40e410((g_Game_display_width_a_4951c8 >> 1) - img[2], (g_Game_display_height_49512c >> 1) - (img[3] >> 1),
                                    g_495094, g_4786b0, 0);
                    else
                        Func_40e410((g_Game_display_width_a_4951c8 >> 1) - (img[2] >> 1), (g_Game_display_height_49512c >> 1) - (img[3] >> 1),
                                    g_495094, g_4786b0, 0);
                    p = g_players_498650;
                    n = g_player_count_495180;
                    while (n--) {
                        p->field_6c = 0x46;
                        FrogKill_408c50(p, 4, 0);
                        p++;
                    }
                }
                g_4786a8--;
            } else {
                g_4786a8 = 0x3c;
                g_Game_reset_flags_495128 |= 4;
                if (g_player_count_495180 == 1)
                    SetGameMainloopMode_434c40(3);
                else
                    SetGameMainloopMode_434c40(8);
            }
        }
    }
    p = g_players_498650;
    any = 0;
    n = g_player_count_495180;
    while (n--) {
        if (p->flags & 1) {
            any = 1;
            break;
        }
        p++;
    }
    if (!any) {
        g_Option_page_request_g_498500 = 0x12;
        g_Game_reset_flags_495128 |= 8;
    }
}

/* FUNCTION 0x004319E0 */
void GameUpdateWin95_4319e0(void)
{
    if ((g_48cdf0[0x38] & 1) && (g_48cdf0[0x3e] & 2))
        g_Option_page_request_g_498500 = -1;
}

/* FUNCTION 0x00431A00 */
void GameMainloopSingleStartUpdate_431a00(void)
{
    ITEM_431 *e;
    s32 done;

    if (!(g_players_498650[0].flags & 0x8000))
        return;
    if (g_4950a8 == 0) {
        g_47396c = ((s32 *)g_484780 + 225)[(g_495098 * 74 + rand() % 6) * 5 + g_48a99c];
        g_4950a8 = SetupHUDScript_413270(g_4738d8, 0);
        g_4950c0 = 0x1e;
    }
    if (g_4950a8 == 0)
        return;
    UpdateHUDScript_412460(g_4950a8, 0);
    done = 1;
    for (e = g_4950a8; e->field_00 != 0; e++) {
        if (!(e->field_06 & 0x40))
            done = 0;
    }
    if (done) {
        SetGameMainloopMode_434c40(10);
        KillHUDScript_4142f0(g_4950a8);
        g_4950a8 = 0;
        g_players_498650[0].field_04 = 3;
    }
}

/* FUNCTION 0x00431AE0 */
void GameMainloopMultiStartUpdate_431ae0(void)
{
    SetGameMainloopMode_434c40(10);
}

/* FUNCTION 0x00431AF0 */
void GameMainloopSingleTriggerCollectedSetup_431af0(void)
{
    FrogRequestAnimation_429160(g_players_498650, 7, 0, 0);
    if (g_49509c == 1)
        InitTransparentPolyBackground_434ca0((g_Game_display_width_a_4951c8 >> 1) - 0x7c, (g_Game_display_height_49512c >> 1) - 0x2e, 0x11e, 0x64);
    else
        InitTransparentPolyBackground_434ca0((g_Game_display_width_a_4951c8 >> 1) - 100, (g_Game_display_height_49512c >> 1) - 0x1e, 200, 0x3c);
}

/* FUNCTION 0x00431B60 */
void GameMainloopSingleTriggerCollectedUpdate_431b60(void)
{
    OWNER_431 *o = g_Checkpoint_data_496d70[g_Checkpoint_last_collected_496d38].field_18;
    s32 ready;
    s32 done;
    ITEM_431 *e;

    if (o->field_08->field_58 == 0) {
        LiveEntityInitPop_42bdd0(o->field_08);
        LiveEntityStartPolyPiecePop_42be60(o->field_08);
    }
    ready = 1;
    if (o->field_08->field_58 != 0 && o->field_08->field_58->field_08 != 0)
        ready = 0;
    if (*(s32 *)(g_Cameras_497120[g_players_498650[0].field_08] + 0x18) != 0 || *(s32 *)(g_Cameras_497120[g_players_498650[0].field_08] + 0x3c) != 0
        || ready != 1)
        return;
    if (g_4950a8 == 0) {
        g_473a20 = ((s32 *)g_484780 + 225)[g_495098 * 370 + g_48a99c + 65];
        g_4950a8 = SetupHUDScript_413270(g_4739b8, 0);
    }
    done = 1;
    g_4786ec = 1;
    UpdateHUDScript_412460(g_4950a8, 0);
    for (e = g_4739b8; e->field_00 != 0; e++) {
        if (!(e->field_06 & 0x40))
            done = 0;
    }
    if (!done)
        return;
    KillHUDScript_4142f0(g_4950a8);
    g_4950a8 = 0;
    g_4786ec = 0;
    g_Checkpoint_data_496d70[g_Checkpoint_last_collected_496d38].flags &= ~0x20;
    if (g_Checkpoints_496d64 != 0x1f) {
        g_Game_reset_flags_495128 |= 2;
        LiveEntityFreePop_42c020(o->field_08);
        LevelEnd_430870();
        LevelStart_4306c0(10);
        SetGameMainloopMode_434c40(10);
        return;
    }
    LiveEntityFreePop_42c020(o->field_08);
    SetGameMainloopMode_434c40(4);
}

/* FUNCTION 0x00431D00 */
void GameMainloopMultiTriggerCollectedUpdate_431d00(void)
{
    s32 n;
    PLAYER_42F *p;
    s32 all;

    p = g_players_498650;
    n = 3;
    all = 1;

    do {
        if ((p->flags & 1) && (p->flags & 0x800)) {
            if (*(s32 *)(g_Cameras_497120[p->field_08] + 0x18) != 0
                || *(s32 *)(g_Cameras_497120[p->field_08] + 0x3c) != 0)
                all = 0;
        }
        p++;
    } while (n--);
    if (all) {
        g_Game_reset_flags_495128 |= 2;
        g_Checkpoint_data_496d70[g_Checkpoint_last_collected_496d38].flags &= ~0x20;
        LevelEnd_430870();
        LevelStart_4306c0(10);
        SetGameMainloopMode_434c40(10);
    }
}

/* FUNCTION 0x00431DA0 */
void GameMainloopSingleFailedUpdate_431da0(void)
{
    LevelEnd_430870();
    g_Option_page_request_g_498500 = 0x12;
}

/* FUNCTION 0x00431DB0 */
void GameMainloopMultiFailedUpdate_431db0(void)
{
    SetGameMainloopMode_434c40(10);
    LevelEnd_430870();
    LevelStart_4306c0(10);
}

/* FUNCTION 0x00431DD0 */
void GameMainloopSingleFrogDiedSetup_431dd0(void)
{
    if (g_players_498650[0].field_140 == 0)
        SetGameMainloopMode_434c40(2);
}

/* FUNCTION 0x00431DF0 */
void GameMainloopSingleFrogDiedUpdate_431df0(void)
{
    g_Game_reset_flags_495128 |= 8;
    LevelEnd_430870();
    LevelStart_4306c0(10);
    SetGameMainloopMode_434c40(10);
}

/* FUNCTION 0x00431E20 */
void GameMainloopMultiFrogDiedUpdate_431e20(void)
{
    LevelEnd_430870();
    LevelStart_4306c0(10);
    SetGameMainloopMode_434c40(10);
}

/* FUNCTION 0x00431E40 */
void GameMainloopSingleCompleteUpdate_431e40(void)
{
    COUNTS_431 *c = *(PTR32(COUNTS_431) *)(g_players_498650[0].field_ac + 0x20);
    s32 t;

    if (c->field_0a - 1 > c->field_10)
        return;
    if (g_Game_map_theme_g_495118 == 4) {
        SetGameMainloopMode_434c40(12);
    } else {
        LevelEnd_430870();
        g_Option_page_request_g_498500 = 0x1b;
    }
    if (g_Frog_score_data_495590[g_Game_map_494768].tag == 0x5a) {
        t = g_players_498650[0].field_134 - g_players_498650[0].field_13c;
        if (g_Frog_score_data_495590[g_Game_map_494768].time < t) {
            g_Frog_score_data_495590[g_Game_map_494768].time = t;
            g_Frog_score_data_495590[g_Game_map_494768].slot[0] = g_4953e0[0];
            g_Frog_score_data_495590[g_Game_map_494768].slot[1] = g_4953e0[1];
            g_Frog_score_data_495590[g_Game_map_494768].slot[2] = g_4953e0[2];
            g_Frog_score_data_495590[g_Game_map_494768].slot[3] = g_4953e0[3];
            g_Frog_score_data_495590[g_Game_map_494768].slot[4] = g_4953e0[4];
        }
    } else {
        g_Frog_score_data_495590[g_Game_map_494768].tag = 0x5a;
        g_Frog_score_data_495590[g_Game_map_494768].time = g_players_498650[0].field_134 - g_players_498650[0].field_13c;
        g_Frog_score_data_495590[g_Game_map_494768].slot[0] = g_4953e0[0];
        g_Frog_score_data_495590[g_Game_map_494768].slot[1] = g_4953e0[1];
        g_Frog_score_data_495590[g_Game_map_494768].slot[2] = g_4953e0[2];
        g_Frog_score_data_495590[g_Game_map_494768].slot[3] = g_4953e0[3];
        g_Frog_score_data_495590[g_Game_map_494768].slot[4] = g_4953e0[4];
    }
    g_players_498650[0].field_13c = g_players_498650[0].field_134;
}

/* FUNCTION 0x00431F70 */
void GameMainloopFastStartUpdate_431f70(void)
{
    LevelEnd_430870();
    LevelStart_4306c0(10);
    SetGameMainloopMode_434c40(10);
}

/* Start of the game-complete sequence: reset the frogs, allocate the state
 * block, rank the players by score and place their result sprites. */
/* FUNCTION 0x00431F90 */
void GameMainloopMultiCompleteSetup_431f90(void)
{
    s32 j;
    s32 k2;
    s32 found;
    void *t;
    u32 n;
    PLAYER_42F *p;
    SLOT_496D70 *s;
    s32 counts[4];
    s32 k;
    s32 rank;
    s32 ranks[4];
    s32 *o;
    s32 left;
    u8 *e;
    s32 max;
    s32 i;
    s32 num;
    s32 m[8];

    g_Game_flags_494774 |= 0x8000;
    g_4950c8 = 0;
    p = g_players_498650;
    n = g_player_count_495180;
    while (n--) {
        p->flags &= ~0x800;
        if (p->field_ec != 0) {
            e = *(PTR32(u8) *)((u8 *)p->field_ec + 8);
            if (e != 0) {
                ProjectMatrixOntoWorldXZ_427bc0(*(PTR32(void) *)(e + 0x10), m);
                Func_4478f0(g_Cameras_497120[p->field_08] + 0x54, m);
            }
            p->field_ec = 0;
        }
        if ((p->flags & 1) && p->field_2b4 != 0)
            FrogStartPolyPiecePop_4096b0(p);
        p->flags = 0;
        p->field_04 = 8;
        p++;
    }
    o = g_4950a0 = MRAllocMem_446c60(0x48, "GAME_MULTI_COMPLETE");
    for (i = 0; i < (s32)g_part_list_count_494764; i++) {
        o[i + 1] = (s32)ADDR32(MRCreate2DSprite_453f50(0, 0, g_495094, g_490370, 0));
        *(s32 *)(PTR_OF(u8 *, o[i + 1]) + 0x14) = 0;
    }
    if (g_multiplayer_494760 == 0 || MNHost_41b300() != 0) {
        GameGetMultiplayerFrogCheckpointData_434ee0(counts, &max, &num);
        rank = 1;
        left = max;
        memset(ranks, 0, sizeof(ranks));
        j = 0;
        do {
            found = 0;
            for (k = 0; k < 4; k++) {
                if (counts[k] == left) {
                    found = 1;
                    ranks[k] = rank;
                    counts[k] = -1;
                }
            }
            if (found == 1)
                rank++;
        } while (--left >= 0 && ++j < 4);
    }
    if (g_multiplayer_494760 != 0) {
        if (MNHost_41b300() != 0) {
            for (k2 = 0; k2 < 4; k2++) {
                g_48d010[13 + k2] = (s8)ranks[k2];
                g_48d010[9 + k2] = (s8)counts[k2];
            }
            g_48d010[17] = (s8)max;
            g_48d010[18] = (s8)num;
            Func_439bd0();
        } else {
            for (k2 = 0; k2 < 4; k2++) {
                ranks[k2] = g_48d010[13 + k2];
                counts[k2] = g_48d010[9 + k2];
            }
            max = g_48d010[17];
            num = g_48d010[18];
        }
    }
    if (g_multiplayer_494760 != 0) {
        MRChangeSprite_454160(PTR_OF(void *, o[1]), g_478740[ranks[g_498610]]);
        o[5] = 0;
        o[6] = ranks[g_498610] * 15;
    } else {
        for (i = 0; i < (s32)g_part_list_count_494764; i++) {
            MRChangeSprite_454160(PTR_OF(void *, o[i + 1]), g_478740[ranks[i]]);
            k = ranks[i];
            o[i * 3 + 5] = 0;
            o[i * 3 + 6] = k * 15;
        }
    }
    switch (g_part_list_count_494764) {
    case 1:
        ((s16 *)o)[14] = (s16)(g_Game_display_width_a_4951c8 >> 1);
        ((s16 *)o)[15] = (s16)(g_Game_display_height_49512c >> 1);
        break;
    case 2:
        ((s16 *)o)[14] = (s16)(g_Game_display_width_a_4951c8 >> 2);
        ((s16 *)o)[15] = (s16)(g_Game_display_height_49512c >> 1);
        ((s16 *)o)[20] = (s16)(g_Game_display_width_a_4951c8 >> 2) * 3;
        ((s16 *)o)[21] = (s16)(g_Game_display_height_49512c >> 1);
        break;
    case 3:
    case 4:
        ((s16 *)o)[14] = (s16)(g_Game_display_width_a_4951c8 >> 2);
        ((s16 *)o)[15] = (s16)(g_Game_display_height_49512c >> 2);
        ((s16 *)o)[20] = (s16)(g_Game_display_width_a_4951c8 >> 2) * 3;
        ((s16 *)o)[21] = (s16)(g_Game_display_height_49512c >> 2);
        ((s16 *)o)[26] = (s16)(g_Game_display_width_a_4951c8 >> 2);
        ((s16 *)o)[27] = (s16)(g_Game_display_height_49512c >> 2) * 3;
        ((s16 *)o)[32] = (s16)(g_Game_display_width_a_4951c8 >> 2) * 3;
        ((s16 *)o)[33] = (s16)(g_Game_display_height_49512c >> 2) * 3;
        break;
    }
    o[0] = 1;
    if (num == 1) {
        MRSNDPlaySound_44c290(8, 0, 0, 0);
        g_49518c = 0;
    } else {
        t = (g_484780 + 40)[g_495098 * 0x172 + g_48a99c + 0x127];
        g_49518c = Func_40e410(g_Game_display_width_a_4951c8 >> 1, g_Game_display_height_49512c - 0x46, g_495094, t, 0);
    }
    s = g_Checkpoint_data_496d70;
    n = 4;
    do {
        if (s->field_18 != 0 && (e = *(PTR32(u8) *)((u8 *)s->field_18 + 8)) != 0)
            *(u16 *)(**(PTR32(PTR32(u8)) *)(*(PTR32(u8) *)(e + 0x34) + 0x20) + 10) |= 0x40;
        s++;
    } while (n--);
}

/* Game-complete sequence (state block "GAME_MULTI_COMPLETE" at g_4950a0):
 * wait for the frogs to settle, scroll the result sprites in, wait, then
 * show the ranking. */
/* FUNCTION 0x004323C0 */
void GameMainloopMultiCompleteUpdate_4323c0(void)
{
    s32 n;
    s32 ok;
    s32 max;
    u32 i;
    s32 counts[4];
    s32 num;
    PLAYER_42F *p;
    s32 left;
    s32 *o;

    if (g_player_count_495180 != 0) {
        p = g_players_498650;
        left = g_player_count_495180;
        do {
            p->flags &= ~0x800;
            p++;
        } while (--left);
    }
    o = g_4950a0;
    if (g_Game_flags_494774 & 0x100)
        return;
    switch (o[0]) {
    case 0:
        p = g_players_498650;
        ok = 1;
        if (g_multiplayer_494760 != 0) {
            if (*(s32 *)(g_Cameras_497120[g_current_object_4991a0->field_08] + 0x18) != 0
                || *(s32 *)(g_Cameras_497120[g_current_object_4991a0->field_08] + 0x3c) != 0)
                ok = 0;
        } else {
            n = 3;
            do {
                if ((p->flags & 1) && (p->flags & 0x800)) {
                    if (*(s32 *)(g_Cameras_497120[p->field_08] + 0x18) != 0
                        || *(s32 *)(g_Cameras_497120[p->field_08] + 0x3c) != 0)
                        ok = 0;
                }
                p++;
            } while (n--);
        }
        if (ok) {
            g_4950a0[0] = 1;
            return;
        }
        break;
    case 1:
        ok = 1;
        for (i = 0; i < g_part_list_count_494764; i++) {
            switch (o[i * 3 + 5]) {
            case 0:
                if (o[i * 3 + 6]-- == 0) {
                    o[i * 3 + 5] = 1;
                    o[i * 3 + 6] = 0x1e;
                }
                ok = 0;
                break;
            case 1:
                if (o[i * 3 + 6]-- == 0) {
                    o[i * 3 + 5] = 2;
                } else {
                    *(s32 *)(*(PTR32(u8) *)&o[i + 1] + 0x14) += 0x1000;
                    *(s16 *)(*(PTR32(u8) *)&o[i + 1] + 0x94) = *(s16 *)&o[i * 3 + 7]
                        - (s16)((s32)((u8)(g_473f00[2] >> 1) * *(s32 *)(*(PTR32(u8) *)&o[i + 1] + 0x14)) / 0x10000);
                    *(s16 *)(*(PTR32(u8) *)&o[i + 1] + 0x96) = *((s16 *)&o[i * 3 + 7] + 1)
                        - (s16)((s32)((u8)(g_473f00[3] >> 1) * *(s32 *)(*(PTR32(u8) *)&o[i + 1] + 0x14)) / 0x10000);
                }
                ok = 0;
                break;
            }
        }
        if (ok == 1) {
            o[0] = 2;
            o[0x11] = 0x1e;
            return;
        }
        break;
    case 2:
        if (o[0x11]-- == 0) {
            o[0] = 3;
            return;
        }
        break;
    case 3:
        g_Game_flags_494774 &= ~0x8000;
        if (g_multiplayer_494760 == 0 || MNHost_41b300() != 0) {
            GameGetMultiplayerFrogCheckpointData_434ee0(counts, &max, &num);
            if (num == 1) {
                SetGameMainloopMode_434c40(0xd);
                Func_439b00();
            } else {
                Func_4326d0(counts, max VC_ARG(num));
            }
            Func_432660();
        }
        break;
    }
}

/* FUNCTION 0x00432660 */
void Func_432660(void)
{
    s32 *p = g_4950a0;
    u32 i;

    if (g_49518c != 0)
        MRKill2DSprite_454080(g_49518c);
    for (i = 0; i < g_part_list_count_494764; i++) {
        if (p[i + 1] != 0)
            MRKill2DSprite_454080(PTR_OF(void *, p[i + 1]));
    }
    if (g_4950a0 != 0) {
        MRFreeMem_446e00(g_4950a0);
        g_4950a0 = 0;
    }
}

/* FUNCTION 0x004326D0 */
void Func_4326d0(s32 *ids, s32 me)
{
    u8 first = 0xff;
    s8 second = -1;
    s32 found = 0;
    u8 slot;
    PLAYER_42F *p = g_players_498650;
    u32 i;
    u32 j;
    SLOT_496D70 *s;
    PLAYER_42F *q;

    for (i = 0; g_player_count_495180 > i; i++) {
        if (*ids != me) {
            *(u16 *)(**(PTR32(PTR32(u8)) *)(p->field_ac + 0x20) + 10) |= 0x40;
            p->flags &= ~0x800;
            p->flags &= ~1;
            if (!found) {
                s = g_Checkpoint_data_496d70;
                for (j = 0; j < 5; j++) {
                    if (s->field_08 != -1 && p->field_08 == s->field_08) {
                        found = 1;
                        s->field_08 = -1;
                        g_Checkpoints_496d64 &= ~(1 << j);
                        slot = j;
                        s->flags &= ~1;
                        break;
                    }
                    s++;
                }
            }
            if (g_multiplayer_494760 == 0) {
                *(u16 *)(g_494780[p->field_08] + 0xc) &= ~1;
                *(u16 *)(g_495080[p->field_08] + 8) |= 4;
            }
            p->field_04 = 8;
            p->flags = 0;
        } else {
            ResetFrog_404f10(p, p->field_60, p->field_64, 0xb);
            ResetCamera_41a210(g_Cameras_497120[p->field_08]);
            SetGameMainloopMode_434c40(10);
        }
        p++;
        ids++;
    }
    KillMultiplayerCheckpoints_4329b0();
    q = g_players_498650;
    while (i--) {
        if (!(q->flags & 1)) {
            *(u16 *)(**(PTR32(PTR32(u8)) *)(q->field_ac + 0x20) + 10) |= 0x40;
            q->field_04 = 8;
            q->flags = 0;
            *(s32 *)(q->field_88 + 0x18) = 20000;
            q->field_28 = 0;
            q->field_20 = 0;
            q->field_24 = 0;
        } else if (first == 0xff) {
            first = (u8)q->field_08;
        } else if (second == -1) {
            second = (s8)q->field_08;
        }
        q++;
    }
    if (g_multiplayer_494760 != 0)
        Func_439b70(first, second, slot);
}

/* FUNCTION 0x004328B0 */
void Func_4328b0(u8 a, u8 b, u8 slot)
{
    SLOT_496D70 *s;
    PLAYER_42F *p = g_players_498650;
    u32 i;

    for (i = 0; i < g_player_count_495180; i++) {
        if (a == p->field_08 || b == p->field_08) {
            ResetFrog_404f10(p, p->field_60, p->field_64, 0xb);
            ResetCamera_41a210(g_Cameras_497120[p->field_08]);
        } else {
            *(u16 *)(**(PTR32(PTR32(u8)) *)(p->field_ac + 0x20) + 10) |= 0x40;
            p->flags &= ~0x800;
            p->flags &= ~1;
            p->field_04 = 8;
            p->flags = 0;
            *(s32 *)(p->field_88 + 0x18) = 20000;
            p->field_28 = 0;
            p->field_20 = 0;
            p->field_24 = 0;
        }
        p++;
    }
    s = &g_Checkpoint_data_496d70[slot];
    s->field_08 = -1;
    g_Checkpoints_496d64 &= ~(1 << slot);
    s->flags &= ~1;
    KillMultiplayerCheckpoints_4329b0();
    SetGameMainloopMode_434c40(10);
}

/* FUNCTION 0x004329B0 */
void KillMultiplayerCheckpoints_4329b0(void)
{
    SLOT_496D70 *s;
    u32 i;
    PTR32(MAPOBJ_432) *p;
    MAPOBJ_432 *m;
    u32 n;
    s32 kind;

    s = g_Checkpoint_data_496d70;
    for (i = 0; i < 5; i++, s++) {
        if (s->field_18 != 0) {
            if (s->field_08 == -1) {
                ((MAPOBJ_432 *)s->field_18)->flags &= ~2;
                ((MAPOBJ_432 *)s->field_18)->flags &= ~8;
                ((MAPOBJ_432 *)s->field_18)->flags &= ~1;
                if (((MAPOBJ_432 *)s->field_18)->entity != 0)
                    KillLiveEntity_42a470(((MAPOBJ_432 *)s->field_18)->entity);
            } else {
                if (((MAPOBJ_432 *)s->field_18)->entity != 0)
                    KillLiveEntity_42a470(((MAPOBJ_432 *)s->field_18)->entity);
                ((MAPOBJ_432 *)s->field_18)->flags |= 2;
                ((MAPOBJ_432 *)s->field_18)->flags |= 8;
                ((MAPOBJ_432 *)s->field_18)->flags |= 1;
            }
        } else {
            p = g_496fdc;
            n = g_49702c->count;
            while (n--) {
                m = *p;
                kind = g_4984d8[(m->id & 0x9fff) >> 15][m->id & 0x7fff].kind;
                if ((kind == 2 || kind == 0x1a) && m->field_38 == s->field_04) {
                    if (s->field_08 == -1) {
                        m->flags &= ~2;
                        m->flags &= ~8;
                        m->flags &= ~1;
                        if (m->entity != 0)
                            KillLiveEntity_42a470(m->entity);
                    } else {
                        if (m->entity != 0)
                            KillLiveEntity_42a470(m->entity);
                        m->flags |= 2;
                        m->flags |= 8;
                        m->flags |= 1;
                    }
                    break;
                }
                p++;
            }
        }
    }
}

/* Block of 0x54 bytes allocated as "Game outro data". */
typedef struct OUTRO_432 {
    s32 field_00;
    PTR32(void) field_04;
    u8 pad_08[0x34 - 0x08];
    s32 field_34;
    s32 field_38;
    s32 field_3c;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4c;
    s32 field_50;
} OUTRO_432;

/* FUNCTION 0x00432AF0 */
void GameMainloopEndOfGameSetup_432af0(void)
{
    OUTRO_432 *o;
    ENTRY_471CB8 *e;
    s32 *v;
    u8 *src;
    s32 x;
    s32 z;

    g_4950a0 = MRAllocMem_446c60(0x54, "Game outro data");
    o = (OUTRO_432 *)g_4950a0;
    o->field_00 = 0;
    o->field_04 = *(PTR32(void) *)((u8 *)GetNextLiveEntityOfType_42ae10(0, 0x3a) + 8);
    o->field_4c = 0;
    o->field_50 = 0;
    src = (u8 *)o->field_04 + 0x18;
    for (e = g_Sel_arcade_levels_471cb8; e->id != -1; e++) {
        if (e->id == 0x13) {
            o->field_00 = 3;
            return;
        }
    }
    v = &o->field_34;
    o->field_00 = 0;
    o->field_44 = 0x3c;
    v[0] = *(s16 *)(src + 0x20);
    o->field_38 = *(s16 *)(src + 0x22);
    o->field_3c = *(s16 *)(src + 0x24);
    (*(PTR32(void) *)(g_Cameras_497120[0] + 4)) = v;
    x = (v[0] - g_origin_x_48aca4) >> 8;
    z = (o->field_3c - g_origin_z_48aca0) >> 8;
    CheckCoordsInZones_42ef60(x, z, 0, &g_players_498650[0].field_e4, &g_players_498650[0].field_e8);
    g_players_498650[0].flags &= ~0x800;
    g_players_498650[0].flags |= 0x100000;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_432be0_2[1], pad_432be0_3[1], pad_432be0_4[1], pad_432be0_5[1], pad_432be0_6[1], pad_432be0_7[1];

typedef struct POINT_433 {
    s16 x;
    s16 y;
    s16 z;
    s16 pad_06[3];
} POINT_433;

typedef struct OUTRO_433 {
    s32 state;
    PTR32(u8) data;
    PTR32(ACTOR_433) field_08;
    PTR32(ACTOR_433) field_0c;
    PTR32(ACTOR_433) field_10;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 pad_20;
    s32 tx;
    s32 ty;
    s32 tz;
    s32 pad_30;
    s32 x;
    s32 y;
    s32 z;
    s32 pad_40;
    s32 timer;
    s32 index;
    PTR32(u8) field_4c;
    PTR32(void) field_50;
} OUTRO_433;

/* FUNCTION 0x00432BE0 */
void GameMainloopEndOfGameUpdate_432be0(void)
{
    OUTRO_433 *o = (OUTRO_433 *)g_4950a0;
    u8 *d = o->data + 0x18;
    s32 *t;
    s32 count;
    s32 *v;
    ACTOR_433 *actor;
    u8 *e;
    s16 pos[4];
    s32 x;
    s32 z;

    if (g_Game_flags_494774 & 0x100)
        return;
    switch (o->state) {
    case 0:
        if (o->timer-- == 0) {
            o->state = 1;
            return;
        }
        break;
    case 1:
        actor = (ACTOR_433 *)GetNextLiveEntityOfType_42ae10(0, 0x3b);
        o->field_08 = actor;
        o->state = 2;
        o->timer = 0x3c;
        MRSNDPlaySound_44c290(0x5b, 0, 0, 0);
        DampenMusicVolumeTemporarily_40e800();
        ShakeCamera_41ae30(g_Cameras_497120, 0x40, 0x3c, 0x8000);
        return;
    case 2:
        if (o->timer-- == 0) {
            SetTemporaryMusicVolume_40e830(g_4853d8);
            o->state = 3;
            o->field_08->field_08[6] |= 8;
            o->field_08 = 0;
            g_Game_reset_flags_495128 = 8;
            LevelEnd_430870();
            LevelStart_4306c0(10);
            return;
        }
        o->field_08->field_10->y -= 10;
        return;
    case 3:
        actor = JunFindEntity_4370a0(0x3f, 8);
        o->field_08 = actor;
        if (!(*(u32 *)((u8 *)actor + 0xc) & 0x3c0))
            return;
        g_players_498650[0].flags &= ~0x800;
        g_players_498650[0].flags |= 0x100000;
        g_Game_flags_494774 |= 0x8000;
        g_Gold_frogs_496d68 |= 0x10;
        if (g_Game_map_494768 == 0x13) {
            if (g_Frog_score_data_495590[0x12].tag == 0x5a) {
                x = g_players_498650[0].field_134 - g_players_498650[0].field_13c;
                if (x > g_Frog_score_data_495590[0x12].time) {
                    g_Frog_score_data_495590[0x12].time = x;
                    g_Frog_score_data_495590[0x12].slot[0] = 0;
                    g_Frog_score_data_495590[0x12].slot[1] = 0;
                    g_Frog_score_data_495590[0x12].slot[2] = 0;
                    g_Frog_score_data_495590[0x12].slot[3] = 0;
                    g_Frog_score_data_495590[0x12].slot[4] = 0;
                }
            } else {
                g_Frog_score_data_495590[0x12].tag = 0x5a;
                g_Frog_score_data_495590[0x12].time = g_players_498650[0].field_134 - g_players_498650[0].field_13c;
                g_Frog_score_data_495590[0x12].slot[0] = 0;
                g_Frog_score_data_495590[0x12].slot[1] = 0;
                g_Frog_score_data_495590[0x12].slot[2] = 0;
                g_Frog_score_data_495590[0x12].slot[3] = 0;
                g_Frog_score_data_495590[0x12].slot[4] = 0;
            }
            g_players_498650[0].field_13c = g_players_498650[0].field_134;
        }
        *(s32 *)(g_players_498650[0].field_88 + 0x18) = o->field_08->field_10->y;
        g_players_498650[0].field_34 = o->field_08->field_10->y << 16;
        JumpFrog_405980(g_players_498650, 2, 2, 1, 6);
        o->state = 4;
        o->timer = 0x1e;
        return;
    case 4:
        count = o->timer--;
        if (count == 0) {
            o->state = 5;
            o->index = -1;
            return;
        }
        break;
    case 5:
        if (++o->index >= 8) {
            o->state = 8;
            return;
        }
        o->state = 6;
        o->field_08 = JunFindEntity_4370a0(0x3d, o->index);
        t = &o->timer;
        *t = 0x1e;
        o->tx = ((POINT_433 *)(d + 0x2c))[o->index].x;
        o->ty = ((POINT_433 *)(d + 0x2c))[o->index].y;
        o->tz = ((POINT_433 *)(d + 0x2c))[o->index].z;
        v = &o->x;
        v[0] = ((s32 *)(*(PTR32(void) *)(g_Cameras_497120[0] + 4)))[0];
        o->y = ((s32 *)(*(PTR32(void) *)(g_Cameras_497120[0] + 4)))[1];
        o->z = ((s32 *)(*(PTR32(void) *)(g_Cameras_497120[0] + 4)))[2];
        (*(PTR32(void) *)(g_Cameras_497120[0] + 4)) = v;
        o->dx = ((o->tx - v[0]) << 16) / *t;
        o->dy = ((o->ty - o->y) << 16) / *t;
        o->dz = ((o->tz - o->z) << 16) / *t;
        o->field_0c = JunFindEntity_4370a0(0x40, o->index);
        o->field_10 = JunFindEntity_4370a0(0x3f, o->index);
        return;
    case 6:
        t = &o->timer;
        if ((*t)-- == 0) {
            o->x = o->tx;
            o->y = o->ty;
            o->z = o->tz;
            x = (o->x - g_origin_x_48aca4) >> 8;
            z = (o->z - g_origin_z_48aca0) >> 8;
            CheckCoordsInZones_42ef60(x, z, 0, &g_players_498650[0].field_e4, &g_players_498650[0].field_e8);
            g_players_498650[0].flags |= 0x100000;
            o->state = 7;
            *t = 0x3c;
            MRSNDPlaySound_44c290(0x5b, 0, 0, 0);
            ShakeCamera_41ae30(g_Cameras_497120, 0x20, 0x3c, 0x8000);
            o->dx = 0;
            o->dy = -0x80000;
            o->dz = 0;
            return;
        }
        o->x += o->dx >> 16;
        o->y += o->dy >> 16;
        o->z += o->dz >> 16;
        return;
    case 7:
        t = &o->timer;
        if (o->timer == 0x1e && (g_Gold_frogs_496d68 & (1 << g_478758[o->index][0]))) {
            LiveEntityInitPop_42bdd0((ENTITY_431 *)o->field_0c);
            LiveEntityStartPolyPiecePop_42be60((ENTITY_431 *)o->field_0c);
            MRSNDPlaySound_44c290(0x59, 0, 0, 0);
            o->field_10->field_34[9] |= 4;
            *(u16 *)(**(PTR32(PTR32(u8)) *)(o->field_10->field_34 + 0x20) + 10) &= ~0x40;
            LiveEntitySetAction_42bb20(o->field_10, 3);
            e = o->field_10->field_4c;
            if (*(PTR32(void) *)(e + 0x28) == 0 && g_49476c == 1 && (g_495124 & 1)) {
                pos[0] = 0;
                pos[1] = -50;
                pos[2] = 20;
                *(PTR32(void) *)(e + 0x28) = MRCreatePgen_44fb80(g_476130, o->field_10->field_10, 0x80, pos);
                GameAddObjectToViewports_430fb0(*(PTR32(void) *)(e + 0x28));
            }
        }
        if ((*t)-- == 0) {
            o->state = 5;
            if (o->field_4c != 0) {
                o->field_4c[0xb] |= 1;
                o->field_4c = 0;
            }
            if (o->field_50 != 0) {
                MRFreeMem_446e00(o->field_50);
                o->field_50 = 0;
                return;
            }
            break;
        }
        o->field_08->field_10->x += o->dx >> 16;
        o->field_08->field_10->y += o->dy >> 16;
        o->field_08->field_10->z += o->dz >> 16;
        o->field_0c->field_10->x += o->dx >> 16;
        o->field_0c->field_10->y += o->dy >> 16;
        o->field_0c->field_10->z += o->dz >> 16;
        o->field_10->field_10->x += o->dx >> 16;
        o->field_10->field_10->y += o->dy >> 16;
        o->field_10->field_10->z += o->dz >> 16;
        return;
    case 8:
        if (g_Gold_frogs_496d68 == 0x7be) {
            o->state = 0xc;
            return;
        }
        o->timer = 0x3c;
        o->state = 0x12;
        return;
    case 10:
        if (o->timer-- == 0) {
            o->state = 0xb;
            o->index = -1;
            return;
        }
        o->field_08->field_10->y -= 10;
        return;
    case 0xb:
        if (++o->index >= 9) {
            o->state = 0xf;
            o->timer = 0;
            return;
        }
        o->state = 0xe;
        o->field_08 = JunFindEntity_4370a0(0x3f, o->index);
        o->timer = 0;
        return;
    case 0xc:
        t = &o->timer;
        o->state = 0xd;
        *t = 0x1e;
        o->tx = ((POINT_433 *)(d + 0x2c))[8].x;
        o->ty = ((POINT_433 *)(d + 0x2c))[8].y;
        o->tz = ((POINT_433 *)(d + 0x2c))[8].z;
        v = &o->x;
        v[0] = ((s32 *)(*(PTR32(void) *)(g_Cameras_497120[0] + 4)))[0];
        o->y = ((s32 *)(*(PTR32(void) *)(g_Cameras_497120[0] + 4)))[1];
        o->z = ((s32 *)(*(PTR32(void) *)(g_Cameras_497120[0] + 4)))[2];
        (*(PTR32(void) *)(g_Cameras_497120[0] + 4)) = v;
        x = (v[0] - g_origin_x_48aca4) >> 8;
        z = (o->z - g_origin_z_48aca0) >> 8;
        CheckCoordsInZones_42ef60(x, z, 0, &g_players_498650[0].field_e4, &g_players_498650[0].field_e8);
        o->dx = ((o->tx - v[0]) << 16) / *t;
        o->dy = ((o->ty - o->y) << 16) / *t;
        o->dz = ((o->tz - o->z) << 16) / *t;
        return;
    case 0xd:
        t = &o->timer;
        if ((*t)-- == 0) {
            o->state = 10;
            o->field_08 = JunFindEntity_4370a0(0x3e, -1);
            *t = 0x3c;
            ShakeCamera_41ae30(g_Cameras_497120, 0x40, 0x3c, 0x8000);
            return;
        }
        o->x += o->dx >> 16;
        o->y += o->dy >> 16;
        o->z += o->dz >> 16;
        return;
    case 0xe:
        t = &o->timer;
        if (o->timer < 0xd) {
          if (*(s16 *)o->field_08->field_4c == 0) {
            if (g_47c7f8[o->index][o->timer] == -1)
                o->state = 0xb;
            (*(s32 *)(g_Cameras_497120[0] + 8)) = 4;
            if (g_47c7f8[o->index][*t + 1] == -1) {
                JunJumpGoldFrog_436f50(o->field_08, g_47c7f8[o->index][*t], 0xc);
                (*t)++;
                return;
            }
            JunJumpGoldFrog_436f50(o->field_08, g_47c7f8[o->index][*t], 6);
            (*t)++;
            return;
          }
          break;
        }
        o->state = 0xb;
        *(u16 *)(**(PTR32(PTR32(u8)) *)(o->field_08->field_34 + 0x20) + 10) &= ~0x40;
        return;
    case 0xf:
        t = &o->timer;
        if (o->timer < 0xd) {
          if (g_47c9d0[o->timer] == -1) {
            o->state = 0x10;
            *t = 0x3c;
            Func_435490(0, 0xf);
        }
        if (g_players_498650[0].field_04 == 0) {
            if (g_47c9d0[*t] == -1) {
                o->state = 0x10;
                *t = 0x3c;
                Func_435490(0, 0xf);
            }
            if (g_47c9d0[*t + 1] == -1) {
                JumpFrog_405980(g_players_498650, g_47c9d0[*t], 0, 1, 0xc);
                (*t)++;
                return;
            }
            JumpFrog_405980(g_players_498650, g_47c9d0[*t], 0, 1, 6);
            (*t)++;
            return;
          }
          break;
        }
        o->state = 0x10;
        *t = 0x3c;
        Func_435490(0, 0xf);
        return;
    case 0x10:
        if (o->timer-- == 0)
            o->state = 0x11;
        Func_4354e0();
        return;
    case 0x11:
        Func_40d2f0();
        g_Option_page_request_g_498500 = 0x13;
        if (g_Gold_frogs_496d68 != 0x7be)
            g_Option_page_request_g_498500 = 0x14;
        MRFreeMem_446e00(g_4950a0);
        g_4950a0 = 0;
        LevelEnd_430870();
        {
            ENTRY_471CB8 *n;
            for (n = g_Sel_arcade_levels_471cb8; n->id != -1; n++) {
                if (n->id == 0x12) {
                    n->id = 0x13;
                    return;
                }
            }
        }
        break;
    case 0x12:
        o->tx = ((POINT_433 *)(d + 0x2c))[9].x;
        o->ty = ((POINT_433 *)(d + 0x2c))[9].y;
        o->tz = ((POINT_433 *)(d + 0x2c))[9].z;
        v = &o->x;
        v[0] = ((s32 *)(*(PTR32(void) *)(g_Cameras_497120[0] + 4)))[0];
        o->y = ((s32 *)(*(PTR32(void) *)(g_Cameras_497120[0] + 4)))[1];
        o->z = ((s32 *)(*(PTR32(void) *)(g_Cameras_497120[0] + 4)))[2];
        (*(PTR32(void) *)(g_Cameras_497120[0] + 4)) = v;
        t = &o->timer;
        *t = 0x1e;
        o->state = 0x13;
        o->dx = ((o->tx - v[0]) << 16) / *t;
        o->dy = ((o->ty - o->y) << 16) / *t;
        o->dz = ((o->tz - o->z) << 16) / *t;
        return;
    case 0x13:
        t = &o->timer;
        if ((*t)-- == 0) {
            o->x = o->tx;
            o->y = o->ty;
            o->z = o->tz;
            x = (o->x - g_origin_x_48aca4) >> 8;
            z = (o->z - g_origin_z_48aca0) >> 8;
            CheckCoordsInZones_42ef60(x, z, 0, &g_players_498650[0].field_e4, &g_players_498650[0].field_e8);
            g_players_498650[0].flags |= 0x100000;
            o->state = 0x14;
            *t = 0x3c;
            return;
        }
        o->x += o->dx >> 16;
        o->y += o->dy >> 16;
        o->z += o->dz >> 16;
        return;
    case 0x14:
        t = &o->timer;
        if ((*t)-- == 0) {
            o->state = 0x10;
            *t = 0x3c;
            Func_435490(0, 0xf);
            return;
        }
        break;
    }
}

/* Game-over scores screen for multiplayer: tally wins and lay out texts. */
/* FUNCTION 0x00433790 */
void GameMainloopEndOfMultiplayerGameSetup_433790(void)
{
    s32 n;
    PLAYER_42F *p;
    SLOT_496D70 *slot;
    u32 k;
    u32 i;
    GLYPH_433 *g;

    if (g_player_count_495180 != 0) {
        n = g_player_count_495180;
        p = g_players_498650;
        do {
            p->flags &= ~0x800;
            p++;
        } while (--n != 0);
    }
    if (g_multiplayer_494760 == 0 || MNHost_41b300() != 0) {
        u32 count[4];
        s32 win[4];

        memset(win, 0, sizeof(win));
        for (k = 0; k < 4; k++)
            count[k] = 0;
        slot = g_Checkpoint_data_496d70;
        n = 4;
        do {
            if (slot->field_08 != -1)
                count[slot->field_08]++;
            slot++;
        } while (n--);
        if (count[0] > count[1] && count[0] > count[2] && count[0] > count[3])
            win[0] = 1;
        if (count[1] > count[0] && count[1] > count[2] && count[1] > count[3])
            win[1] = 1;
        if (count[2] > count[0] && count[2] > count[1] && count[2] > count[3])
            win[2] = 1;
        if (count[3] > count[0] && count[3] > count[1] && count[3] > count[2])
            win[3] = 1;
        for (k = 0; k != g_player_count_495180; k++) {
            if (win[k] == 1)
                g_players_498650[k].score_148[0]++;
            else
                g_players_498650[k].score_148[1]++;
        }
    } else if (g_multiplayer_494760 != 0) {
        for (i = 0; i < 4; i++) {
            g_players_498650[i].score_148[0] = g_48cfb0[i + 7];
            g_players_498650[i].score_148[1] = g_48cfb0[i + 11];
        }
    }
    switch (g_part_list_count_494764) {
    case 1:
        g_4786e8[4].x = g_Game_display_width_a_4951c8 >> 1;
        g_4786e8[4].y = (g_Game_display_height_49512c >> 1);
        break;
    case 2:
        g_4786e8[8].x = (g_Game_display_width_a_4951c8 >> 2);
        g_4786e8[8].y = (g_Game_display_height_49512c >> 1);
        g_4786e8[9].x = (g_Game_display_width_a_4951c8 >> 2) * 3;
        g_4786e8[9].y = (g_Game_display_height_49512c >> 1);
        break;
    case 3:
        g_4786e8[12].x = (g_Game_display_width_a_4951c8 >> 2);
        g_4786e8[12].y = g_Game_display_height_49512c >> 2;
        g_4786e8[13].x = (g_Game_display_width_a_4951c8 >> 2) * 3;
        g_4786e8[13].y = g_Game_display_height_49512c >> 2;
        g_4786e8[14].x = (g_Game_display_width_a_4951c8 >> 2);
        g_4786e8[14].y = (g_Game_display_height_49512c >> 2) * 3;
        break;
    case 4:
        g_4786e8[16].x = (g_Game_display_width_a_4951c8 >> 2);
        g_4786e8[16].y = g_Game_display_height_49512c >> 2;
        g_4786e8[17].x = (g_Game_display_width_a_4951c8 >> 2) * 3;
        g_4786e8[17].y = g_Game_display_height_49512c >> 2;
        g_4786e8[18].x = (g_Game_display_width_a_4951c8 >> 2);
        g_4786e8[18].y = (g_Game_display_height_49512c >> 2) * 3;
        g_4786e8[19].x = (g_Game_display_width_a_4951c8 >> 2) * 3;
        g_4786e8[19].y = (g_Game_display_height_49512c >> 2) * 3;
        break;
    }
    if (g_multiplayer_494760 != 0) {
        g_495170[0] = MRAllocMem_446c60(0xb0, "game over multiplayer");
        g = (g_484780 + 40)[g_495098 * 0x172 + g_48a99c + 5];
        UpdateSpriteDisplay_40e350(g_4984f0[0], g, g_4786e8[4].x - ((g->width + 0x30) >> 1), g_4786e8[4].y - g_475944 * 0x14);
        if (g_49509c != 0)
            g_4984f0[0]->x = g_4786e8[4].x - g->width - 0x30;
        else
            g_4984f0[0]->x = g_4786e8[4].x - ((g->width + 0x30) >> 1);
        g = (g_484780 + 40)[g_495098 * 0x172 + g_48a99c + 10];
        UpdateSpriteDisplay_40e350(g_4985c0[0], g, g_4786e8[4].x - ((g->width + 0x30) >> 1), g_4786e8[4].y);
        if (g_49509c != 0)
            g_4985c0[0]->x = g_4786e8[4].x - g->width - 0x30;
        else
            g_4985c0[0]->x = g_4786e8[4].x - ((g->width + 0x30) >> 1);
        g = (g_484780 + 40)[g_495098 * 0x172 + g_48a99c];
        UpdateSpriteDisplay_40e350(g_4985d0[0], g, g_4786e8[4].x - ((g->width + 0x30) >> 1), g_4786e8[4].y + g_475944 * 0x14);
        if (g_49509c != 0)
            g_4985d0[0]->x = g_4786e8[4].x - g->width - 0x30;
        else
            g_4985d0[0]->x = g_4786e8[4].x - ((g->width + 0x30) >> 1);

        HUDGetDigits_414570(g_current_object_4991a0->score_148[0] + g_current_object_4991a0->score_148[1], 0, 0, 0);
        if (g_49509c != 0) {
            g_495170[0][0] = MRCreate2DSprite_453f50(g_4786e8[4].x + g->width - 0x10, g_4786e8[4].y - g_475944 * 0x15, g_495094, g_473f30[g_497d20[8]], 0);
            g_495170[0][1] = MRCreate2DSprite_453f50(g_4786e8[4].x + g->width + 0x10, g_4786e8[4].y - g_475944 * 0x15, g_495094, g_473f30[g_497d20[9]], 0);

        } else {
            g_495170[0][0] = MRCreate2DSprite_453f50(g_4786e8[4].x - ((g->width + 0x30) >> 1) + g->width + 0x10, g_4786e8[4].y - g_475944 * 0x15, g_495094, g_473f30[g_497d20[8]], 0);
            g_495170[0][1] = MRCreate2DSprite_453f50(g_4786e8[4].x - ((g->width + 0x30) >> 1) + g->width + 0x20, g_4786e8[4].y - g_475944 * 0x15, g_495094, g_473f30[g_497d20[9]], 0);

        }
        Func_40e3f0(g_495170[0][0]);
        Func_40e3f0(g_495170[0][1]);

        HUDGetDigits_414570(g_current_object_4991a0->score_148[0], 0, 0, 0);
        if (g_49509c != 0) {
            g_495170[0][2] = MRCreate2DSprite_453f50(g_4786e8[4].x + g->width - 0x10, g_4786e8[4].y - g_475944, g_495094, g_473f30[g_497d20[8]], 0);
            g_495170[0][3] = MRCreate2DSprite_453f50(g_4786e8[4].x + g->width + 0x10, g_4786e8[4].y - g_475944, g_495094, g_473f30[g_497d20[9]], 0);

        } else {
            g_495170[0][2] = MRCreate2DSprite_453f50(g_4786e8[4].x - ((g->width + 0x30) >> 1) + g->width + 0x10, g_4786e8[4].y - g_475944, g_495094, g_473f30[g_497d20[8]], 0);
            g_495170[0][3] = MRCreate2DSprite_453f50(g_4786e8[4].x - ((g->width + 0x30) >> 1) + g->width + 0x20, g_4786e8[4].y - g_475944, g_495094, g_473f30[g_497d20[9]], 0);

        }
        Func_40e3f0(g_495170[0][2]);
        Func_40e3f0(g_495170[0][3]);

        HUDGetDigits_414570(g_current_object_4991a0->score_148[1], 0, 0, 0);
        if (g_49509c == 1) {
            g_495170[0][4] = MRCreate2DSprite_453f50(g_4786e8[4].x + g->width - 0x10, g_4786e8[4].y + g_475944 * 0x13, g_495094, g_473f30[g_497d20[8]], 0);
            g_495170[0][5] = MRCreate2DSprite_453f50(g_4786e8[4].x + g->width + 0x10, g_4786e8[4].y + g_475944 * 0x13, g_495094, g_473f30[g_497d20[9]], 0);

        } else {
            g_495170[0][4] = MRCreate2DSprite_453f50(g_4786e8[4].x - ((g->width + 0x30) >> 1) + g->width + 0x10, g_4786e8[4].y + g_475944 * 0x13, g_495094, g_473f30[g_497d20[8]], 0);
            g_495170[0][5] = MRCreate2DSprite_453f50(g_4786e8[4].x - ((g->width + 0x30) >> 1) + g->width + 0x20, g_4786e8[4].y + g_475944 * 0x13, g_495094, g_473f30[g_497d20[9]], 0);

        }
        Func_40e3f0(g_495170[0][4]);
        Func_40e3f0(g_495170[0][5]);
    } else {
        for (i = 0; i < g_part_list_count_494764; i++) {
            g_495170[i] = MRAllocMem_446c60(0xb0, "game over multiplayer");
            g = (g_484780 + 40)[g_495098 * 0x172 + g_48a99c + 5];
            UpdateSpriteDisplay_40e350(g_4984f0[i], g, g_4786e8[i + g_part_list_count_494764 * 4].x - ((g->width + 0x30) >> 1), g_4786e8[i + g_part_list_count_494764 * 4].y - g_475944 * 0x14);
            if (g_49509c != 0)
                g_4984f0[i]->x = g_4786e8[i + g_part_list_count_494764 * 4].x - g->width - 0x30;
            else
                g_4984f0[i]->x = g_4786e8[i + g_part_list_count_494764 * 4].x - ((g->width + 0x30) >> 1);
            g = (g_484780 + 40)[g_495098 * 0x172 + g_48a99c + 10];
            UpdateSpriteDisplay_40e350(g_4985c0[i], g, g_4786e8[i + g_part_list_count_494764 * 4].x - ((g->width + 0x30) >> 1), g_4786e8[i + g_part_list_count_494764 * 4].y);
            if (g_49509c != 0)
                g_4985c0[i]->x = g_4786e8[i + g_part_list_count_494764 * 4].x - g->width - 0x30;
            else
                g_4985c0[i]->x = g_4786e8[i + g_part_list_count_494764 * 4].x - ((g->width + 0x30) >> 1);
            g = (g_484780 + 40)[g_495098 * 0x172 + g_48a99c];
            UpdateSpriteDisplay_40e350(g_4985d0[i], g, g_4786e8[i + g_part_list_count_494764 * 4].x - ((g->width + 0x30) >> 1), g_4786e8[i + g_part_list_count_494764 * 4].y + g_475944 * 0x14);
            if (g_49509c != 0)
                g_4985d0[i]->x = g_4786e8[i + g_part_list_count_494764 * 4].x - g->width - 0x30;
            else
                g_4985d0[i]->x = g_4786e8[i + g_part_list_count_494764 * 4].x - ((g->width + 0x30) >> 1);

            HUDGetDigits_414570(g_players_498650[i].score_148[0] + g_players_498650[i].score_148[1], 0, 0, 0);
            if (g_49509c != 0) {
                g_495170[i][0] = MRCreate2DSprite_453f50(g_4786e8[i + g_part_list_count_494764 * 4].x + g->width - 0x10, g_4786e8[i + g_part_list_count_494764 * 4].y - g_475944 * 0x15, g_495094, g_473f30[g_497d20[8]], 0);
                g_495170[i][1] = MRCreate2DSprite_453f50(g_4786e8[i + g_part_list_count_494764 * 4].x + g->width + 0x10, g_4786e8[i + g_part_list_count_494764 * 4].y - g_475944 * 0x15, g_495094, g_473f30[g_497d20[9]], 0);

            } else {
                g_495170[i][0] = MRCreate2DSprite_453f50(g_4786e8[i + g_part_list_count_494764 * 4].x - ((g->width + 0x30) >> 1) + g->width + 0x10, g_4786e8[i + g_part_list_count_494764 * 4].y - g_475944 * 0x15, g_495094, g_473f30[g_497d20[8]], 0);
                g_495170[i][1] = MRCreate2DSprite_453f50(g_4786e8[i + g_part_list_count_494764 * 4].x - ((g->width + 0x30) >> 1) + g->width + 0x20, g_4786e8[i + g_part_list_count_494764 * 4].y - g_475944 * 0x15, g_495094, g_473f30[g_497d20[9]], 0);

            }
            Func_40e3f0(g_495170[i][0]);
            Func_40e3f0(g_495170[i][1]);

            HUDGetDigits_414570(g_players_498650[i].score_148[0], 0, 0, 0);
            if (g_49509c != 0) {
                g_495170[i][2] = MRCreate2DSprite_453f50(g_4786e8[i + g_part_list_count_494764 * 4].x + g->width - 0x10, g_4786e8[i + g_part_list_count_494764 * 4].y - g_475944, g_495094, g_473f30[g_497d20[8]], 0);
                g_495170[i][3] = MRCreate2DSprite_453f50(g_4786e8[i + g_part_list_count_494764 * 4].x + g->width + 0x10, g_4786e8[i + g_part_list_count_494764 * 4].y - g_475944, g_495094, g_473f30[g_497d20[9]], 0);

            } else {
                g_495170[i][2] = MRCreate2DSprite_453f50(g_4786e8[i + g_part_list_count_494764 * 4].x - ((g->width + 0x30) >> 1) + g->width + 0x10, g_4786e8[i + g_part_list_count_494764 * 4].y - g_475944, g_495094, g_473f30[g_497d20[8]], 0);
                g_495170[i][3] = MRCreate2DSprite_453f50(g_4786e8[i + g_part_list_count_494764 * 4].x - ((g->width + 0x30) >> 1) + g->width + 0x20, g_4786e8[i + g_part_list_count_494764 * 4].y - g_475944, g_495094, g_473f30[g_497d20[9]], 0);

            }
            Func_40e3f0(g_495170[i][2]);
            Func_40e3f0(g_495170[i][3]);

            HUDGetDigits_414570(g_players_498650[i].score_148[1], 0, 0, 0);
            if (g_49509c != 0) {
                g_495170[i][4] = MRCreate2DSprite_453f50(g_4786e8[i + g_part_list_count_494764 * 4].x + g->width - 0x10, g_4786e8[i + g_part_list_count_494764 * 4].y + g_475944 * 0x13, g_495094, g_473f30[g_497d20[8]], 0);
                g_495170[i][5] = MRCreate2DSprite_453f50(g_4786e8[i + g_part_list_count_494764 * 4].x + g->width + 0x10, g_4786e8[i + g_part_list_count_494764 * 4].y + g_475944 * 0x13, g_495094, g_473f30[g_497d20[9]], 0);

            } else {
                g_495170[i][4] = MRCreate2DSprite_453f50(g_4786e8[i + g_part_list_count_494764 * 4].x - ((g->width + 0x30) >> 1) + g->width + 0x10, g_4786e8[i + g_part_list_count_494764 * 4].y + g_475944 * 0x13, g_495094, g_473f30[g_497d20[8]], 0);
                g_495170[i][5] = MRCreate2DSprite_453f50(g_4786e8[i + g_part_list_count_494764 * 4].x - ((g->width + 0x30) >> 1) + g->width + 0x20, g_4786e8[i + g_part_list_count_494764 * 4].y + g_475944 * 0x13, g_495094, g_473f30[g_497d20[9]], 0);

            }
            Func_40e3f0(g_495170[i][4]);
            Func_40e3f0(g_495170[i][5]);
        }
    }
    if (g_multiplayer_494760 == 0 || MNHost_41b300() != 0) {
        g = (g_484780 + 40)[g_495098 * 0x172 + g_48a99c - 30];
        g_495138 = Func_40e410(g_Game_display_width_a_4951c8 >> 1, g_Game_display_height_49512c - 0x32, g_4985bc, g, 0);
    }
    if (g_player_count_495180 != 0) {
        p = g_players_498650;
        k = g_player_count_495180;
        do {
            p->flags &= ~0x800;
            p->flags &= ~1;
            p++;
        } while (--k != 0);
    }
    g_Game_flags_494774 |= 0x8000;
}

/* FUNCTION 0x004349d0 */
void GameMainloopEndOfMultiplayerGameUpdate_4349d0(void)
{
    s32 n;
    PLAYER_42F *p;
    s32 go;

    n = g_player_count_495180;
    if (n != 0) {
        p = g_players_498650;
        do {
            p->flags &= ~0x800;
            p++;
        } while (--n);
    }
    go = 0;
    Func_43ab80();
    if (g_multiplayer_494760 != 0) {
        if (MNHost_41b300() != 0 &&
            ((g_47d070 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198].flags & 0x10)) || (g_48cdf0[0x1c] & 2)))
            go = 1;
    } else {
        for (n = g_player_count_495180; n != 0; n--)
            if ((g_47d070 > 1 && (g_slots_499fc0[g_Frog_input_ports_46f198].flags & 0x10)) || (g_48cdf0[0x1c] & 2))
                go = 1;
    }
    if (go) {
        Func_434ad0();
        g_Option_page_request_g_498500 = 0x1d;
        g_Game_flags_494774 = *(s32 *)&g_Game_flags_494774 & ~0x8000;
    }
    /* needs a readable rewrite: read as signed and written as unsigned, the flags are not changed in place, so the
       load, the and and the store stay apart. `return g_Game_flags_494774 &= ~0x8000;` gives the same bytes, but this function
       is in a table of void functions. */
}

/* Unused names: they keep the next functions identical. */
typedef char pad_434ad0_8[1], pad_434ad0_9[1], pad_434ad0_10[1], pad_434ad0_11[1], pad_434ad0_12[1], pad_434ad0_13[1], pad_434ad0_14[1], pad_434ad0_15[1], pad_434ad0_16[1], pad_434ad0_17[1], pad_434ad0_18[1], pad_434ad0_19[1], pad_434ad0_20[1], pad_434ad0_21[1], pad_434ad0_22[1], pad_434ad0_23[1], pad_434ad0_24[1], pad_434ad0_25[1], pad_434ad0_26[1], pad_434ad0_27[1], pad_434ad0_28[1], pad_434ad0_29[1], pad_434ad0_30[1], pad_434ad0_31[1], pad_434ad0_32[1], pad_434ad0_33[1], pad_434ad0_34[1];

/* FUNCTION 0x00434ad0 */
void Func_434ad0(void)
{
    u32 i;
    u32 j;

    if (g_multiplayer_494760) {
        g_4984f0[0]->flags |= 1;
        g_4985c0[0]->flags |= 1;
        g_4985d0[0]->flags |= 1;
        if (MNHost_41b300())
            MRKill2DSprite_454080(g_495138);
        for (j = 0; j < 2; j++) {
            MRKill2DSprite_454080(g_495170[0][j]);
            MRKill2DSprite_454080(g_495170[0][j + 2]);
            MRKill2DSprite_454080(g_495170[0][j + 4]);
        }
        InitialisePrimFree_40d380(g_495170[0]);
        return;
    }
    for (i = 0; i < g_part_list_count_494764; i++) {
        g_4984f0[i]->flags |= 1;
        g_4985c0[i]->flags |= 1;
        g_4985d0[i]->flags |= 1;
        MRKill2DSprite_454080(g_495138);
        for (j = 0; j < 2; j++) {
            MRKill2DSprite_454080(g_495170[i][j]);
            MRKill2DSprite_454080(g_495170[i][j + 2]);
            MRKill2DSprite_454080(g_495170[i][j + 4]);
        }
        InitialisePrimFree_40d380(g_495170[i]);
    }
}

/* FUNCTION 0x00434c40 */
void SetGameMainloopMode_434c40(s32 mode)
{
    if (g_Game_mainloop_setup_functions_478780[mode] != NULL)
        g_Game_mainloop_setup_functions_478780[mode]();
    g_4950c8 = mode;
}

/* FUNCTION 0x00434c60 */
void GameClearRender_434c60(void)
{
    s32 n = 3;

    do {
        if (g_488988 == 0)
            MRClearAllViewportOTs_44d380();
        MRClearAllViewportOTs_44d380();
    } while (n--);
}

/* FUNCTION 0x00434c90 */
void GameUpdateControllers_434c90(void)
{
}

/* FUNCTION 0x00434ca0 */
void InitTransparentPolyBackground_434ca0(s32 x, s32 y, s32 w, s32 h)
{
    POLY4 *p;
    VIEW_12 *q;
    s32 i;

    if (g_495124 & 1) {
        for (i = 0; i < 2; i++) {
            p = &g_4950d0[i].poly;
            p->tag = 1;
            p->field_18[0] = 1;
            p->field_18[1] = 1;
            p->field_18[2] = 1;
            p->field_18[3] = 1;
            p->r = 0x40;
            p->g = 0x40;
            p->b = 0x40;
            p->code = 0x80;
            p->tag |= 0x40000;
            p->x0 = x;
            p->y0 = y;
            p->x1 = x + w;
            p->y1 = y;
            p->x2 = x;
            p->y2 = y + h;
            p->x3 = x + w;
            p->y3 = y + h;
        }
        for (q = g_4951b0; q < &g_4951b0[2]; q++)
            SetupABRChangeFT3_403250(q, 0);
    }
}

/* FUNCTION 0x00434d50 */
void UpdateTransparentPolyBackground_434d50(void)
{
    if ((g_495124 & 1) && g_4786ec == 1) {
        Func_44ce30(&g_495094->field_64[g_495094->field_50 - 1], &g_4950d0[g_MRFrame_index_49aaa0]);
        Func_44ce30(&g_495094->field_64[g_495094->field_50 - 1], &g_4951b0[g_MRFrame_index_49aaa0]);
    }
}

/* FUNCTION 0x00434dc0 */
void Func_434dc0(s32 x, s32 y, s32 w, s32 h)
{
    POLY4 *p;
    VIEW_12 *q;
    s32 i;

    if (g_495124 & 1) {
        for (i = 0; i < 2; i++) {
            p = &g_4950d0[i].poly;
            p->tag = 1;
            p->field_18[0] = 1;
            p->field_18[1] = 1;
            p->field_18[2] = 1;
            p->field_18[3] = 1;
            p->r = 0x40;
            p->g = 0x40;
            p->b = 0x40;
            p->code = 0x80;
            p->tag |= 0x40000;
            p->x0 = x;
            p->y0 = y;
            p->x1 = x + w;
            p->y1 = y;
            p->x2 = x;
            p->y2 = y + h;
            p->x3 = x + w;
            p->y3 = y + h;
        }
        for (q = g_4951b0; q < &g_4951b0[2]; q++)
            SetupABRChangeFT3_403250(q, 0);
    }
}

/* FUNCTION 0x00434e70 */
void Func_434e70(void)
{
    if ((g_495124 & 1) && g_4786f0 == 1) {
        Func_44ce30(&g_4985bc->field_64[g_4985bc->field_50 - 1], &g_4950d0[g_MRFrame_index_49aaa0]);
        Func_44ce30(&g_4985bc->field_64[g_4985bc->field_50 - 1], &g_4951b0[g_MRFrame_index_49aaa0]);
    }
}

/* FUNCTION 0x00434ee0 */
void GameGetMultiplayerFrogCheckpointData_434ee0(s32 *counts, s32 *max, s32 *num)
{
    s32 i;
    s32 n;
    s32 j;
    SLOT_496D70 *r;

    memset(counts, 0, 16);
    r = g_Checkpoint_data_496d70;
    n = 4;
    do {
        if (r->field_08 != -1)
            counts[r->field_08]++;
        r++;
    } while (n--);
    *max = 0;
    for (i = 0; i < 4; i++)
        *max = (*max > counts[i]) ? *max : counts[i];
    *num = 0;
    for (j = 0; j < 4; j++)
        if (*max == counts[j])
            (*num)++;
}

/* FUNCTION 0x00434f60 */
void Func_434f60(void)
{
    s32 cy;
    s32 w = g_Game_display_width_a_4951c8;
    s32 h;
    s32 i;
    s32 cx;
    s32 hw;

    for (i = 0; i <= 320; i++)
        g_494b70[i] = i * w / 320;
    h = g_Game_display_height_49512c;
    for (i = 0; i <= 240; i++)
        g_4947a0[i] = i * h / 240;
    g_498498 = 0xc0;
    g_4983d0 = (w - 0xc0) * 13 / 16;
    g_498300 = h * 280 / 480;
    g_4983f0 = h * 320 / 480;
    g_4983ec = h * 340 / 480;
    g_4983e8 = h * 360 / 480;
    g_497ecc = h * 400 / 480;
    cx = w >> 1;
    cy = h >> 1;
    g_473000[0].x = cx;
    g_473000[0].y = cy;
    g_473000[0].dx = ((0x60 - cx) << 16) / 30;
    g_473000[0].dy = ((h - cy - 0x54) << 16) / 30;
    g_473000[1].x = cx;
    g_473000[1].y = cy;
    g_473000[1].dx = ((0x48 - cx) << 16) / 30;
    g_473000[1].dy = ((h - cy - 0x54) << 16) / 30;
    g_473000[2].x = cx;
    g_473000[2].y = cy;
    g_473000[2].dx = ((0x30 - cx) << 16) / 30;
    g_473000[2].dy = ((h - cy - 0x54) << 16) / 30;
    g_473000[3].x = cx;
    g_473000[3].y = cy;
    g_473000[3].dx = ((0x18 - cx) << 16) / 30;
    g_473000[3].dy = ((h - cy - 0x54) << 16) / 30;
    g_473000[4].x = cx;
    g_473000[4].y = cy;
    g_473000[4].dx = (cx << 16) / -30;
    g_473000[4].dy = ((h - cy - 0x54) << 16) / 30;
    g_473090[0].x = 0x10;
    g_473090[0].y = h - 0x2c;
    g_473090[0].dx = 0;
    g_473090[0].dy = 0x20000;
    g_473090[1].x = 0x20;
    g_473090[1].y = h - 0x2c;
    g_473090[1].dx = 0;
    g_473090[1].dy = 0x20000;
    g_473090[2].x = 0x30;
    g_473090[2].y = h - 0x2c;
    g_473090[2].dx = 0;
    g_473090[2].dy = 0x20000;
    g_473090[3].x = 0x40;
    g_473090[3].y = h - 0x2c;
    g_473090[3].dx = 0;
    g_473090[3].dy = 0x20000;
    g_473090[4].x = 0x50;
    g_473090[4].y = h - 0x2c;
    g_473090[4].dx = 0;
    g_473090[4].dy = 0x20000;
    hw = w / 2;
    g_473160[0].x = hw;
    g_473160[0].y = (h / 2);
    g_473160[0].dx = (hw << 16) / 10;
    g_473160[0].dy = ((h / 2) << 16) / 10;
    g_4731a0[0].field_02 = w - 0x50;
    g_4731a0[0].field_04 = 0x10;
    g_4731a0[1].field_02 = (w - 100) / 2;
    g_4731a0[1].field_04 = h - 0x1d;
    g_4731a0[2].field_02 = (w - 0xa0) / 2;
    g_4731a0[2].field_04 = h - 0x2c;
    g_4731a0[3].field_02 = 0x10;
    g_4731a0[3].field_04 = h - 0x2c;
    g_4731a0[4].field_02 = w - 0x10;
    g_4731a0[4].field_04 = h - 0x1c;
    g_4732a8[2].field_02 = w / 4 - 0x50;
    g_4732a8[2].field_04 = h - 0x24;
    g_4732a8[3].field_02 = 0x10;
    g_4732a8[3].field_04 = h - 0x2c;
    g_4733b0[0].field_02 = w - 0x30;
    g_4733b0[0].field_04 = 0x10;
    g_4733b0[2].field_02 = w * 3 / 4 - 0x50;
    g_4733b0[2].field_04 = h - 0x24;
    g_4733b0[3].field_02 = w - 0x10;
    g_4733b0[3].field_04 = h - 0x2c;
    g_4734b8[2].field_02 = w / 4 - 0x50;
    g_4734b8[2].field_04 = (h / 2) - 0x18;
    g_4734b8[3].field_02 = 0x10;
    g_4734b8[3].field_04 = (h / 2) - 0x20;
    g_4735c0[0].field_02 = w - 0x30;
    g_4735c0[0].field_04 = 0x10;
    g_4735c0[2].field_02 = w * 3 / 4 - 0x50;
    g_4735c0[2].field_04 = (h / 2) - 0x18;
    g_4735c0[3].field_02 = w - 0x10;
    g_4735c0[3].field_04 = (h / 2) - 0x20;
    g_4736c8[0].field_02 = 0x10;
    g_4736c8[0].field_04 = (h / 2) + 0x10;
    g_4736c8[2].field_02 = w / 4 - 0x50;
    g_4736c8[2].field_04 = h - 0x18;
    g_4736c8[3].field_02 = 0x10;
    g_4736c8[3].field_04 = h - 0x20;
    g_4737d0[0].field_02 = w - 0x30;
    g_4737d0[0].field_04 = (h / 2) + 0x10;
    g_4737d0[2].field_02 = w * 3 / 4 - 0x50;
    g_4737d0[2].field_04 = h - 0x18;
    g_4737d0[3].field_02 = w - 0x10;
    g_4737d0[3].field_04 = h - 0x20;
    g_473b18[0].field_02 = 0x10;
    g_473b18[0].field_04 = h - 0x2c;
    if (g_49509c == 1) {
        g_4738d8[2].field_04 = h - 0x23;
        g_4738d8[3].field_04 = h - 99;
    } else {
        g_4738d8[2].field_04 = h - 0x23;
        g_4738d8[3].field_04 = h - 0x53;
    }
    g_4738d8[2].field_02 = cx;
    g_4738d8[3].field_02 = cx + 5;
    g_4739b8[1].field_02 = (w - 100) >> 1;
    g_4739b8[1].field_04 = ((h - 7) >> 1) - g_475944 * 15;
    g_4739b8[2].field_02 = cx - 0x3c;
    g_4739b8[2].field_04 = cy + g_475944 * 8;
    g_4739b8[3].field_02 = (w - 100) >> 1;
    g_4739b8[3].field_04 = g_475944 * 10 + ((h - 7) >> 1);
}

/* FUNCTION 0x00435490 */
void Func_435490(s32 a, u32 div)
{
    g_495140.field_00 = a;
    if (a == 0 && g_part_list_count_494764 == 1) {
        g_495140.w = ((MODEL_430 *)g_495080[0])->field_10;
        g_495140.h = ((MODEL_430 *)g_495080[0])->field_12;
        g_495140.step = (u32)(s32)((MODEL_430 *)g_495080[0])->field_12 / div;
    }
}

/* FUNCTION 0x004354e0 */
void Func_4354e0(void)
{
    RECT16 r;
    s32 n;

    if (g_495140.field_00 == 0 && g_part_list_count_494764 == 1) {
        n = g_495140.w - g_495140.step;
        g_495140.w = n > 0 ? n : 0;
        g_495140.h = (g_view_4951a0.h * g_495140.w) / g_view_4951a0.w;
        r.w = g_495140.w;
        r.h = g_495140.h;
        r.x = (g_Game_display_width_a_4951c8 - g_495140.w) >> 1;
        r.y = (g_Game_display_height_49512c - g_495140.h) >> 1;
        MRChangeViewport_44d710(g_4950b8, &r);
    }
}

/* Unused names: they keep the next functions identical. */
typedef char pad_435590_35[1], pad_435590_36[1], pad_435590_37[1], pad_435590_38[1], pad_435590_39[1], pad_435590_40[1], pad_435590_41[1], pad_435590_42[1];

/* Team marker entity. */
typedef struct TEAM_ENT {
    u16 field_00[3];
    u16 flags;
    PTR32(ENTITY_431) field_08;
} TEAM_ENT;

/* FUNCTION 0x00435590 */
void Func_435590(u8 team, u8 player)
{
    s32 counts[4];
    s32 max;
    s32 num;
    SLOT_496D70 *r;
    PLAYER_42F *p;

    g_Checkpoint_data_496d70[team].field_08 = player;
    g_Checkpoints_496d64 |= 1 << team;
    g_Checkpoint_last_collected_496d38 = team;
    if (g_multiplayer_494760 == 0) {
        p = &g_players_498650[player];
        p->field_04 = 4;
        p->field_68 = 0x5a;
        p->field_184 = g_Checkpoint_data_496d70[team].field_18;
        FrogRequestAnimation_429160(p, 9, 0, 0);
        Func_4357a0(player);
    } else if (g_498610 == player) {
        FrogRequestAnimation_429160(g_current_object_4991a0, 9, 0, 0);
        if (g_Checkpoints_496d64 != 0x1f) {
            g_current_object_4991a0->field_04 = 4;
            g_current_object_4991a0->field_68 = 0x5a;
            g_current_object_4991a0->field_184 = g_Checkpoint_data_496d70[team].field_18;
            Func_4357a0(player);
        } else
            g_current_object_4991a0->field_04 = 0;
    } else {
        r = &g_Checkpoint_data_496d70[team];
        if (r->field_18 != 0) {
            if (((TEAM_ENT *)r->field_18)->field_08 != NULL) {
                KillLiveEntity_42a470(((TEAM_ENT *)r->field_18)->field_08);
                ((TEAM_ENT *)r->field_18)->field_08 = NULL;
            }
            ((TEAM_ENT *)r->field_18)->flags |= 2;
            ((TEAM_ENT *)r->field_18)->flags |= 8;
            ((TEAM_ENT *)r->field_18)->flags |= 1;
        }
    }
    if (g_Checkpoints_496d64 == 0x1f) {
        if (g_multiplayer_494760 == 0 || MNHost_41b300())
            SetGameMainloopMode_434c40(9);
        DampenMusicVolumeTemporarily_40e800();
        g_481450 = 1;
        return;
    }
    MRSNDPlaySound_44c290(9, 0, 0, g_table_470f20[g_Game_map_494768].x << 7);
    if (g_multiplayer_494760 == 0) {
        GameGetMultiplayerFrogCheckpointData_434ee0(counts, &max, &num);
        if (max == 3) {
            SetGameMainloopMode_434c40(9);
            return;
        }
    } else if (MNHost_41b300()) {
        GameGetMultiplayerFrogCheckpointData_434ee0(counts, &max, &num);
        if (max == 3)
            SetGameMainloopMode_434c40(9);
    }
}

/* FUNCTION 0x004357a0 */
void Func_4357a0(u8 id)
{
    PLAYER *p = (PLAYER *)g_Cameras_497120[id];

    if (p->field_14 == NULL || !(p->field_14->flags & 0x10)) {
        p->field_2c = 0;
        p->field_2e = -1000;
        p->field_30 = -100;
        p->field_34 = 0;
        p->field_36 = 0;
        p->field_38 = 0;
        p->field_18 = 0x2d;
    }
}
/* ---- Variables ---- */
#ifndef FROGGER_PORT
s32 g_Map_mof_index_48d330;
u8 g_48d340[1104];
u8 g_48d790[1520];
u8 g_48dd80[1488];
u8 g_48e350[384];
u8 g_48e4d0[448];
u8 g_48e690[2544];
u8 g_48f080[1008];
u8 g_48f470[1344];
u8 g_48f9b0[800];
u8 g_48fcd0[768];
u8 g_48ffd0[928];
u8 g_490370[32];
u8 g_490390[2208];
u8 g_490c30[1072];
u8 g_491060[560];
u8 g_491290[32];
u8 g_4912b0[3248];
u8 g_491f60[336];
u8 g_4920b0[2592];
u8 g_492ad0[672];
u8 g_492d70[48];
u8 g_492da0[80];
u8 g_492df0[1296];
u16 g_493300[8];
u8 g_493310[1120];
u8 g_493770[1412];
u8 g_493cf4[4];
u8 g_493d00[64];
u8 g_493d40[2288];
u8 g_494630[304];
s32 g_multiplayer_494760;
u32 g_part_list_count_494764;
u32 g_Game_map_494768;
s32 g_49476c;
u8 g_494770;
u32 g_Game_flags_494774;
PTR32(u8) g_494780[4];
u32 g_494790;
s32 g_4947a0[241];
s32 g_494b70[321];
PTR32(u8) g_495080[5];
PTR32(struct MODEL_430) g_495094;
s32 g_495098;
s32 g_49509c;
PTR32(s32) g_4950a0;
s32 g_flag_4950a4;
PTR32(ITEM_431) g_4950a8;
PTR32(MODEL_430) g_4950ac;
PTR32(MODEL_430) g_4950b0;
PTR32(MODEL_430) g_4950b4;
PTR32(MODEL_430) g_4950b8;
s32 g_4950bc;
s32 g_4950c0;
s32 g_Game_timer_4950c4;
s32 g_4950c8;
s32 g_4950cc;
VIEW_36 g_4950d0[2];
s32 g_Game_map_theme_g_495118;
s32 g_49511c;
s32 g_495120;
s32 g_495124;
s32 g_Game_reset_flags_495128;
s32 g_Game_display_height_49512c;
s32 g_495130;
PTR32(void) g_495134;
PTR32(void) g_495138;
CLOSE_430170 g_495140;
PTR32(PTR32(void)) g_495170[4];
s32 g_player_count_495180;
PTR32(void) g_495184;
s32 g_495188;
PTR32(void) g_49518c;
s32 g_Game_map_timer_speed_495190;
s32 g_495194;
u32 g_495198;
s32 g_49519c;
RECT16 g_view_4951a0;
VIEW_12 g_4951b0[2];
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u430170.h"
s32 g_478560 = {
#include "478560.h"
};
s32 g_478564 = {
#include "478564.h"
};
s32 g_478568 = {
#include "478568.h"
};
s32 g_47856c = {
#include "47856c.h"
};
s32 g_478570[4] = {
#include "478570.h"
};
u8 g_Game_y_axis_pos_478580 = {
#include "478580.h"
};
u32 g_478584[1] = {
#include "478584.h"
};
u32 g_478588[2] = {
#include "478588.h"
};
s32 g_478590[4] = {
#include "478590.h"
};
u8 g_4785a0[60][4] = {
#include "4785a0.h"
};
s32 g_478690 = {
#include "478690.h"
};
s32 g_478694 = {
#include "478694.h"
};
u32 g_478698[1] = {
#include "478698.h"
};
PTR32(void) g_47869c = {
#include "47869c.h"
};
u32 g_4786a0[2] = {
#include "4786a0.h"
};
s32 g_4786a8 = {
#include "4786a8.h"
};
u8 g_4786b0[20] = {
#include "4786b0.h"
};
PTR32(u8) g_4786c4 = {
#include "4786c4.h"
};
u32 g_4786c8[1] = {
#include "4786c8.h"
};
PTR32(u8) g_4786cc = {
#include "4786cc.h"
};
u32 g_4786d0[1] = {
#include "4786d0.h"
};
PTR32(u8) g_4786d4 = {
#include "4786d4.h"
};
u32 g_4786d8[1] = {
#include "4786d8.h"
};
PTR32(u8) g_4786dc = {
#include "4786dc.h"
};
u32 g_4786e0[1] = {
#include "4786e0.h"
};
PTR32(u8) g_4786e4 = {
#include "4786e4.h"
};
XY_433 g_4786e8[1] = {
#include "4786e8.h"
};
s32 g_4786ec = {
#include "4786ec.h"
};
s32 g_4786f0 = {
#include "4786f0.h"
};
u32 g_4786f4[1] = {
#include "4786f4.h"
};
u32 g_4786f8[16] = {
#include "4786f8.h"
};
s32 g_478738 = {
#include "478738.h"
};
PTR32(void) g_478740[6] = {
#include "478740.h"
};
u8 g_478758[10][4] = {
#include "478758.h"
};
MODE_FUNC g_Game_mainloop_setup_functions_478780[14] = {
#include "478780.h"
};
void (*g_Game_mainloop_update_functions_4787b8[14])(void) = {
#include "4787b8.h"
};
s32 g_4787f0 = {
#include "4787f0.h"
};
s32 g_4787f4 = {
#include "4787f4.h"
};
s32 g_4787f8 = {
#include "4787f8.h"
};
u32 g_4787fc[1] = {
#include "4787fc.h"
};
u32 g_478800[6] = {
#include "478800.h"
};
#endif
