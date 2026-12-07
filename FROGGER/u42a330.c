/* FROGGER.EXE, functions 0x42a330 to 0x42c020. */
#include <stddef.h>
#include "frogger.h"

/* Translation part of a matrix block (rotation first). */
typedef struct MATRIX {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

/* Map form data the entity points at. */
typedef struct FORM {
    u32 field_00[2];
    u32 flags;
    u32 field_0c[8];
    u32 field_2c;
    s32 pos[3];
    u32 field_3c;
    s32 rot[3];
} FORM;

/* Entity record from the map file. */
typedef struct MAPENT {
    u16 field_00;
    s16 field_02;
    u16 field_04;
    u16 flags;
    PTR32(struct ENTITY) entity;
    PTR32(FORM) form;
    PTR32(struct MAPENT) next;
    PTR32(struct MAPENT) prev;
    u32 field_18[3];
    s32 field_24;
    u16 field_28;
    u16 field_2a;
    u32 field_2c[4];
    s16 field_3c[10];
} MAPENT;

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

/* Sound emitter attached to an entity. */
typedef struct SOUND {
    u32 field_00[3];
    PTR32(s32) field_0c;
    u32 field_10[5];
    u32 id;
    u32 field_28[3];
    u16 flags;
} SOUND;

/* Extra block owned by some entities (freed with its buffer). */
typedef struct EXTRA {
    u32 field_00[2];
    s32 field_08;
    u32 field_0c[7];
    PTR32(void) field_28;
    s32 field_2c;
    s32 field_30;
} EXTRA;

/* Live entity in the list at g_496910. */
typedef struct ENTITY {
    PTR32(struct ENTITY) next;
    PTR32(u8) field_04;
    PTR32(MAPENT) mapent;
    u32 flags;
    PTR32(MATRIX) mat;
    MATRIX mat_store;
    PTR32(OBJECT) object;
    u32 field_38;
    s32 field_3c[4];
    PTR32(void) field_4c;
    u32 field_50;
    PTR32(struct SOUND) field_54;
    PTR32(struct EXTRA) field_58;
    s32 field_5c;
    PTR32(u16) field_60;
    u32 field_64[2];
    u16 field_6c;
} ENTITY;

/* List head: an entity (0x64 bytes) of which only the first two fields are used. */
typedef struct LIST_HEAD {
    PTR32(ENTITY) next;
    u32 field_04;
    u32 field_08[23];
} LIST_HEAD;

/* 0x20-byte entry of the per-bank entity type tables. */
typedef struct TYPE_ENTRY {
    s32 kind;
    s32 model;
    u32 field_08;
    u32 flags;
    u32 field_10[4];
} TYPE_ENTRY;

#define TYPE_OF(id) (&g_4984d8[((id) & 0x9fff) >> 15][(id) & 0x7fff])

/* Callbacks and flags per entity kind (0x14 bytes each). */
typedef struct KIND_INFO {
#ifdef FROGGER_PORT
    FPTR32(void, __fastcall, field_00, (ENTITY *e));
#else
    u32 field_00;
#endif
    FPTR32(void, __fastcall, update, (ENTITY *e));
    FPTR32(void, __fastcall, kill, (ENTITY *e));
    u32 flags;
    u32 field_10;
} KIND_INFO;

/* Entity kept updating while off screen (field_08 is the entity). */
typedef struct FOCUS {
    u32 field_00[2];
    PTR32(ENTITY) entity;
} FOCUS;

/* 0x2d4-byte player record. */
typedef struct PLAYER {
    u32 flags;
    u8 field_04[0x84];
    PTR32(MATRIX) field_88;
    u8 field_8c[0x60];
    PTR32(FOCUS) focus;     /* +0xec */
    u8 field_f0[0x1e4];
} PLAYER;

/* Type-specific data block at MAPENT + 0x18. */
typedef struct ENT_DATA {
    u32 field_00[3];
    s32 field_0c;
    u16 field_10;
    u16 field_12;
    u32 field_14[4];
    s16 field_24[10];
} ENT_DATA;

#define ENT_DATA_OF(m) ((ENT_DATA *)((u8 *)(m) + 0x18))

/* Ground height with two slope vectors. */
typedef struct GROUND {
    s32 h;
    s32 a[4];
    s32 b[4];
} GROUND;

/* Model header: piece count at +0x18. */
typedef struct MODEL {
    u32 field_00[6];
    u16 count;
} MODEL;

typedef struct MAPHDR {
    u32 field_00[2];
    u16 count;
} MAPHDR;

/* Per-level settings (0x24 bytes each). */
typedef struct LEVEL_INFO {
    u32 flags;
    u32 field_04[8];
} LEVEL_INFO;

/* Drawable primitive: color at 0x14, dirty flags at 0x1e. */
typedef struct PRIM {
    u32 field_00[5];
    u8 rgb[4];
    u8 field_18[6];
    u16 field_1e;
} PRIM;

typedef struct PRIM_HOLDER {
    u32 field_00[5];
    PTR32(PTR32(PRIM)) prim;
} PRIM_HOLDER;

/* Polygon with its color at 0x10. */
typedef struct POLY {
    u32 field_00[4];
    u8 rgb[4];
    u8 field_14[10];
    u16 field_1e;
} POLY;

/* 0x44-byte part record of a multi-part entity. */
typedef struct PART_DEF {
    u32 field_00[2];
    u32 flags;
} PART_DEF;

typedef struct PART {
    u16 kind;
    s16 field_02;
    PTR32(PART_DEF) def;
    PTR32(s16) field_08;
    MATRIX mat;
    PTR32(OBJECT) object;
    u32 field_30[5];
} PART;

/* Mesh part: primitive count and list (0x2c bytes). */
typedef struct MESH_PART {
    u32 field_00[2];
    u16 field_08;
    u16 count;
    u32 field_0c[2];
    PTR32(u8) prims;
    u32 field_18[5];
} MESH_PART;

typedef struct MESH {
    u32 field_00[3];
    s32 nparts;
    MESH_PART parts[1];
} MESH;

/* Longword vector with padding. */
typedef struct VECTOR {
    s32 x;
    s32 y;
    s32 z;
    s32 pad;
} VECTOR;

/* Map grid cell (0x48 bytes); field_44 heads its entity list. */
typedef struct GRID_CELL {
    u32 field_00[17];
    PTR32(MAPENT) head;
} GRID_CELL;

typedef struct SVEC {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} SVEC;

/* Particle emitter state hung off an entity. */
typedef struct PSRC {
    u32 field_00[8];
    s16 rot[4];
    u32 field_28[4];
} PSRC;

typedef struct PDST {
    s32 pos[3];
    s32 field_0c;
    s32 vel[3];
    s32 field_1c;
} PDST;

typedef struct PSYS {
    u32 field_00;
    s32 count;
    s32 field_08;
    s32 field_0c;
    s32 field_10;
    PTR32(MATRIX) mat;
    s32 field_18;
    s16 field_1c;
    s16 field_1e;
    s32 field_20;
    s16 field_24;
    s16 field_26;
    PTR32(PSRC) src;
    PTR32(PDST) dst;
    s32 field_30;
} PSYS;

#ifdef FROGGER_PORT   /* the definition's parameter types */
void *MRAllocMem_446c60(u32 size, char *name);
#else
void *MRAllocMem_446c60(u32 size, const char *name);
#endif

void __fastcall StartScript_415f40(void *script, s32 index, ENTITY *e);
void __fastcall CreateLiveEntitySpecials_42b200(ENTITY *e);
void __fastcall FadeLiveEntity_42ae80(ENTITY *e);
void __fastcall KillLiveEntity_42a470(ENTITY *e);
void MRFreeMem_446e00(void *memory);
void __fastcall KillLiveEntitySpecials_42b500(ENTITY *e);
void __fastcall LiveEntityFreePop_42c020(ENTITY *e);
void MRSNDKillMovingSound_44c860(SOUND *s);
void __fastcall UpdateScriptInfo_415be0(ENTITY *e);
void __fastcall UpdateLiveEntitySpecials_42b400(ENTITY *e);
s32 __fastcall LiveEntityUpdatePolyPiecePop_42bfb0(ENTITY *e);
void __fastcall ENTSTRCreateMOF_42ac20(ENTITY *e, u32 t);
void MRAnimEnvDestroyByDisplay_453d80(OBJECT *o);
void __fastcall ENTSTRCreateMovingMOF_42a780(ENTITY *e);
void Func_4472c0(s32 *a, s32 *b, s32 *out);
void Func_447000(s32 *in, s32 *out);
void WriteAxesAsMatrix_427b20(s16 *m, s32 *a, s32 *b, s32 *c);
void __fastcall ENTSTRUpdateMovingMOF_42a920(ENTITY *e);
void __fastcall GetGridInfoFromWorldXZ_43f550(s32 x, s32 z, GROUND *out);
int abs(int);

void MRAnimEnvFlipbookSetAction_451510(OBJECT *o, s32 a);
void MRAnimEnvSingleSetAction_453e00(OBJECT *o, s32 a);
void MRAnimEnvFlipbookSetCel_451560(OBJECT *o, s32 a);
void MRAnimEnvSingleSetCel_453e50(OBJECT *o, s32 a);
void GameAddObjectToViewportsStoreInstances_430ff0(OBJECT *o, s32 *out);
OBJECT *MRAnimEnvSingleCreateWhole_452f40(MODEL *model, s32 a, s32 n, MATRIX *m);
OBJECT *MRAnimEnvFlipbookCreateWhole_4514d0(MODEL *model, s32 n, MATRIX *m);
OBJECT *MRCreateMesh_457be0(MODEL *model, MATRIX *m, s32 n, s32 kind);
void GameAddAnimEnvToViewportsStoreInstances_431080(OBJECT *o, s32 *out);
void __fastcall SetLiveEntityScaleColours_42af80(ENTITY *e, s32 r, s32 g, s32 b);
OBJECT *MRCreate3DSprite_4540a0(MATRIX *mat, s32 flags, void *data);
void *MRAllocMem_446c60(u32 size, char *name);
OBJECT *MRCreatePgen_44fb80(void *def, void *a, s32 n, s16 *pos);
void MRAnimEnvGetPartTransform_452f80(OBJECT *o, MATRIX *out, s32 a, s16 part);
void Func_447c70(MATRIX *a, MATRIX *b, MATRIX *out);
void Func_447400(MATRIX *m, s16 *in, VECTOR *out);
void ResetPathRunners_41d350(void);
void GameClearRender_434c60(void);
void Func_447480(MATRIX *m, SVEC *in, SVEC *out);
s32 Func_446f60(u32 v);

void __fastcall ENTSTRCreateStationaryMOF_42a610(ENTITY *e);
ENTITY *__fastcall GetNextLiveEntityWithUniqueId_42ae30(s16 id);
void __fastcall LiveEntitySetAction_42bb20(ENTITY *e, s32 a);
s32 __fastcall LiveEntityCheckAnimationFinished_42bb60(ENTITY *e);
void __fastcall KillMovingSound_40e7e0(ENTITY *e);
void __fastcall PlayMovingSound_40e770(ENTITY *e, s32 b, s32 c, s32 d);
void MRSNDChangeVolume_44c600(u32 id, s16 *vol);
void *CreateMeshPolyPieces_403730(MODEL *model);
void Func_447660(s16 *rot, VECTOR *out);
void UpdatePolyPiecePop_403a70(EXTRA *x);
void RenderPolyPiecePop_403b00(EXTRA *x, void *v, s32 i);

extern PTR32(ENTITY) g_496910;
extern LIST_HEAD g_496920;
extern PTR32(TYPE_ENTRY) g_4984d8[];
extern KIND_INFO g_476180[];
extern s32 g_Game_map_theme_g_495118;
extern s32 g_part_list_count_494764;
extern PLAYER g_players_498650[4];
extern PTR32(u32) g_497028;
extern s32 g_Game_y_axis_pos_478580[4];
extern u8 g_Cameras_497120[];
extern s32 g_478570[4];
extern s32 g_478590[4];
extern PTR32(MODEL) g_Map_mof_ptrs_48d030[];
extern PTR32(MAPHDR) g_49702c;
extern PTR32(PTR32(MAPENT)) g_496fdc;
extern LEVEL_INFO g_Map_library_471110[];
extern s32 g_Game_map_494768;
extern s16 g_Fade_top_left_pos_496988[3];
extern s16 g_Fade_bottom_right_pos_a_496908[3];
extern u32 g_Map_light_min_r2_a_497a60;
extern u32 g_Map_light_max_r2_497a10;
extern PTR32(void) g_477258[];
extern PTR32(void) g_477278[];
extern s16 g_496a08[3];
extern s32 g_496a14;
extern s32 g_496a00;
extern s32 g_496a10;
extern s32 g_496d30;
extern PTR32(GRID_CELL) g_497024;
extern u32 g_Game_reset_flags_495128;
extern s32 g_49509c;
extern u32 g_4772c8[]; /* holds pointers; the element type is a placeholder */
extern u32 g_4772a0[]; /* holds pointers; the element type is a placeholder */
extern PTR32(MATRIX) g_488720;
extern s32 g_MRFrame_number_l_49aa98;

void InitialiseLiveEntities_42a330(void);
ENTITY *__fastcall CreateLiveEntity_42a350(MAPENT *m);
void KillAllLiveEntities_42a500(void);
void UpdateLiveEntities_42a530(void);
void __fastcall ENTSTRKillStationaryMOF_42a670(ENTITY *e);
void __fastcall ENTSTRCreateDynamicMOF_42a6b0(ENTITY *e);
void __fastcall ENTSTRKillDynamicMOF_42a740(ENTITY *e);
void __fastcall ENTSTRKillMovingMOF_42a8e0(ENTITY *e);
void __fastcall UpdateEntityWithVelocity_42adb0(MAPENT *m, MATRIX *mat, s32 *pos, s32 *vel);
ENTITY *__fastcall GetNextLiveEntityOfType_42ae10(ENTITY *e, s16 id);
MAPENT *__fastcall GetNextEntityWithUniqueId_42ae50(s16 id);
void __fastcall SetLiveEntityCustomAmbient_42b110(ENTITY *e, s32 r, s32 g, s32 b);
void __fastcall EntityLinkToMapGroup_42b560(MAPENT *m, s32 *pos);
void UnlinkEntities_42b5f0(void);
void LinkEntities_42b680(void);
void ResetEntities_42b710(void);
s32 __fastcall DistanceToFrogger_42b860(ENTITY *e, s8 axis, s32 offset);
void __fastcall ENTSTRCreateTrigger_42b980(ENTITY *e);
void __fastcall ENTSTRUpdateTrigger_42b9a0(ENTITY *e);
void __fastcall TriggerEntityCallback_42ba00(volatile u32 *h, ENTITY *e, s32 unused);
void __fastcall LiveEntitySetCel_42bb40(ENTITY *e, s32 a);
s16 __fastcall LiveEntityGetAction_42bba0(ENTITY *e);
void __fastcall ENTSTRCreateSprite_42bbc0(ENTITY *e, u32 t);
void __fastcall ENTSTRCreateMovingSprite_42bc10(ENTITY *e);
void __fastcall ENTSTRKillMovingSprite_42bd10(ENTITY *e);
void __fastcall ENTSTRUpdateMovingPlatformMOF_42bd20(ENTITY *e);
void __fastcall LiveEntityChangeVolume_42bd60(u8 level, s32 mode);
void __fastcall LiveEntityInitPop_42bdd0(ENTITY *e);
void __fastcall LiveEntityStartPolyPiecePop_42be60(ENTITY *e);

/* Unused names: they keep the next functions identical. */
typedef char pad_42a330_0[1], pad_42a330_1[1], pad_42a330_2[1], pad_42a330_3[1], pad_42a330_4[1];

/* Empties the list of live entities. */
/* FUNCTION 0x0042a330 */
void InitialiseLiveEntities_42a330(void)
{
    g_496910 = (ENTITY *)&g_496920;
    g_496910->next = 0;
    g_496910->field_04 = 0;
}

/* Creates the live entity for a map entity and links it into the list. */
/* FUNCTION 0x0042a350 */
ENTITY *__fastcall CreateLiveEntity_42a350(MAPENT *m)
{
    u32 script;
    TYPE_ENTRY *t;
    ENTITY *e;
    KIND_INFO *k;
    u32 size;
    u32 i;

    t = TYPE_OF(m->field_04);
    k = &g_476180[t->kind];
    script = t->field_08;
    size = k->field_10 + 100;
    if (script != 0)
        size += 0x98;
    e = (ENTITY *)MRAllocMem_446c60(size, "LIVE ENTITY");
    m->entity = e;
    e->next = g_496910->next;
    if (e->next != 0)
        g_496910->next->field_04 = (u8 *)e;
    g_496910->next = e;
    e->field_04 = (u8 *)g_496910;
    e->mapent = m;
    e->flags = 0;
    e->mat = &e->mat_store;
    e->object = 0;
    e->field_38 = 0;
    e->field_54 = 0;
    e->field_58 = 0;
    for (i = 0; i < (u32)g_part_list_count_494764; i++)
        e->field_3c[i] = 0;
    e->field_4c = e->field_64;
    e->field_50 = 0;
    if (script != 0) {
        e->field_50 = ADDR32(((u8 *)e->field_4c + k->field_10));
        StartScript_415f40(PTR_OF(void *, e->field_50), script, e);
    }
    if (k->field_00 != 0)
        ((void (__fastcall *)(ENTITY *))PORT_CAST(void (*)(ENTITY *))k->field_00)(e);
    CreateLiveEntitySpecials_42b200(e);
    if (g_Game_map_theme_g_495118 != 1 && !(e->flags & 0x10000))
        FadeLiveEntity_42ae80(e);
    return e;
}

/* Takes a live entity out of the list, ends it and frees it. */
/* FUNCTION 0x0042a470 */
void __fastcall KillLiveEntity_42a470(ENTITY *e)
{
    KIND_INFO *k;
    KillLiveEntitySpecials_42b500(e);
    k = &g_476180[TYPE_OF(e->mapent->field_04)->kind];
    *(PTR32(ENTITY) *)e->field_04 = e->next;
    if (e->next != 0)
        e->next->field_04 = e->field_04;
    if (k->kill != 0)
        k->kill(e);
    e->mapent->entity = 0;
    if (e->field_54 != 0)
        MRSNDKillMovingSound_44c860(e->field_54);
    LiveEntityFreePop_42c020(e);
    MRFreeMem_446e00(e);
}

/* Ends and frees all live entities. */
/* FUNCTION 0x0042a500 */
void KillAllLiveEntities_42a500(void)
{
    while (g_496910->next != 0)
        KillLiveEntity_42a470(g_496910->next);
}

/* FUNCTION 0x0042a530 */
void UpdateLiveEntities_42a530(void)
{
    ENTITY *e;
    KIND_INFO *k;
    u32 *flags;
    for (e = g_496910->next; e != 0; e = e->next) {
        flags = &e->flags;
        if (!(*flags & 1) || (g_players_498650[0].focus != 0 && g_players_498650[0].focus->entity == e)) {
            k = &g_476180[TYPE_OF(e->mapent->field_04)->kind];
            if (k->update != 0)
                k->update(e);
            if (e->field_50 != 0)
                UpdateScriptInfo_415be0(e);
            if (!(k->flags & 2))
                *flags |= 1;
            if (!(*flags & 0x10000))
                FadeLiveEntity_42ae80(e);
            UpdateLiveEntitySpecials_42b400(e);
            if (e->field_58 != 0)
                LiveEntityUpdatePolyPiecePop_42bfb0(e);
            *flags &= 0xffff9c03;
        } else {
            e = (ENTITY *)e->field_04;
            KillLiveEntity_42a470(e->next);
        }
    }
}

/* FUNCTION 0x0042a610 */
void __fastcall ENTSTRCreateStationaryMOF_42a610(ENTITY *e)
{
    MAPENT *m = e->mapent;
    u32 t = g_497028[e->mapent->field_00];
    MATRIX *mat = (MATRIX *)ENT_DATA_OF(m);
    u16 id;
    e->mat = mat;
    id = m->field_04;
    if (!(g_4984d8[(id & 0x9fff) >> 15][id & 0x7fff].flags & 1))
        ENTSTRCreateMOF_42ac20(e, t);
}

/* FUNCTION 0x0042a670 */
void __fastcall ENTSTRKillStationaryMOF_42a670(ENTITY *e)
{
    OBJECT *o;
    if (e->flags & 2) {
        if ((o = e->object) != 0) {
            MRAnimEnvDestroyByDisplay_453d80(o);
            e->object = 0;
        }
    } else if ((o = e->object) != 0) {
        ((u8 *)o)[0xb] |= 1;
        e->object = 0;
    }
}

/* FUNCTION 0x0042a6b0 */
void __fastcall ENTSTRCreateDynamicMOF_42a6b0(ENTITY *e)
{
    MAPENT *m = e->mapent;
    u32 t = g_497028[m->field_00];
    MATRIX *src = (MATRIX *)ENT_DATA_OF(m);
    e->mat = &e->mat_store;
    *(u32 *)&e->mat_store.m[0][0] = *(u32 *)&src->m[0][0];
    *(u32 *)&e->mat_store.m[0][2] = *(u32 *)&src->m[0][2];
    *(u32 *)&e->mat_store.m[1][1] = *(u32 *)&src->m[1][1];
    *(u32 *)&e->mat_store.m[2][0] = *(u32 *)&src->m[2][0];
    e->mat_store.m[2][2] = src->m[2][2];
    e->mat_store.t[0] = src->t[0];
    e->mat_store.t[1] = src->t[1];
    e->mat_store.t[2] = src->t[2];
    if (!(TYPE_OF(m->field_04)->flags & 1))
        ENTSTRCreateMOF_42ac20(e, t);
}

/* FUNCTION 0x0042a740 */
void __fastcall ENTSTRKillDynamicMOF_42a740(ENTITY *e)
{
    OBJECT *o = e->object;
    if (o != 0) {
        if (e->flags & 2) {
            MRAnimEnvDestroyByDisplay_453d80(o);
            e->object = 0;
            return;
        }
        o->flags |= 0x100;
        e->object = 0;
    }
}

/* FUNCTION 0x0042a780 */
void __fastcall ENTSTRCreateMovingMOF_42a780(ENTITY *e)
{
    MAPENT *me = e->mapent;
    u32 t = g_497028[e->mapent->field_00];
    s32 rot[4];
    s32 v[4];
    s32 a[4];
    e->mat = &e->mat_store;
    *(u32 *)&e->mat->m[0][0] = 0x1000;
    *(u32 *)&e->mat->m[0][2] = 0;
    *(u32 *)&e->mat->m[1][1] = 0x1000;
    *(u32 *)&e->mat->m[2][0] = 0;
    e->mat->m[2][2] = 0x1000;
    e->mat->t[0] = me->form->pos[0];
    e->mat->t[1] = me->form->pos[1];
    e->mat->t[2] = me->form->pos[2];
    if (!(me->flags & 0x10)) {
        rot[0] = me->form->rot[0];
        rot[1] = me->form->rot[1];
        rot[2] = me->form->rot[2];
        if (!(me->flags & 0x40)) {
            Func_4472c0(g_Game_y_axis_pos_478580, rot, a);
        } else {
            v[0] = e->mat->m[0][1];
            v[1] = e->mat->m[1][1];
            v[2] = e->mat->m[2][1];
            Func_4472c0(v, rot, a);
        }
        Func_447000(a, a);
        Func_4472c0(rot, a, v);
        WriteAxesAsMatrix_427b20(&e->mat->m[0][0], a, v, rot);
    }
    if (!(TYPE_OF(e->mapent->field_04)->flags & 1))
        ENTSTRCreateMOF_42ac20(e, t);
}

/* Same body as ENTSTRKillStationaryMOF_42a670. */
/* FUNCTION 0x0042a8e0 */
void __fastcall ENTSTRKillMovingMOF_42a8e0(ENTITY *e)
{
    OBJECT *o;
    if (e->flags & 2) {
        if ((o = e->object) != 0) {
            MRAnimEnvDestroyByDisplay_453d80(o);
            e->object = 0;
        }
    } else if ((o = e->object) != 0) {
        ((u8 *)o)[0xb] |= 1;
        e->object = 0;
    }
}

/* Unused names: they keep the next functions identical. */
typedef char pad_42a920_0[1], pad_42a920_1[1], pad_42a920_2[1], pad_42a920_3[1], pad_42a920_4[1], pad_42a920_5[1], pad_42a920_6[1], pad_42a920_7[1], pad_42a920_8[1], pad_42a920_9[1], pad_42a920_10[1];

/* FUNCTION 0x0042a920 */
void __fastcall ENTSTRUpdateMovingMOF_42a920(ENTITY *e)
{
    s32 a[4];
    s32 b[4];
    s32 c[4];
    GROUND g;
    s32 p;
    MAPENT *m = e->mapent;
    s16 *cm = *(PTR32(s16) *)g_Cameras_497120;
    e->mat->t[0] = m->form->pos[0];
    e->mat->t[1] = m->form->pos[1];
    e->mat->t[2] = m->form->pos[2];
    if (!(m->flags & 0x10)) {
        if (m->flags & 0x20) {
            s32 q;
            GetGridInfoFromWorldXZ_43f550(e->mat->t[0], e->mat->t[2], &g);
            e->mat->t[1] = g.h;
            p = (g.a[1] * m->form->rot[1] + g.a[2] * m->form->rot[2] + g.a[0] * m->form->rot[0]) >> 12;
            q = (g.b[2] * m->form->rot[2] + g.b[1] * m->form->rot[1] + g.b[0] * m->form->rot[0]) >> 12;
            a[0] = (q * g.b[0] + p * g.a[0]) >> 12;
            a[1] = (q * g.b[1] + p * g.a[1]) >> 12;
            a[2] = (q * g.b[2] + p * g.a[2]) >> 12;
        } else {
            a[0] = m->form->rot[0];
            a[1] = m->form->rot[1];
            a[2] = m->form->rot[2];
        }
        if (!(m->flags & 0x40)) {
            if (g_476180[TYPE_OF(m->field_04)->kind].flags & 0x40) {
                s32 q;
                p = (cm[0] * a[0] + cm[3] * a[1] + cm[6] * a[2]) >> 12;
                q = (cm[4] * a[1] + cm[7] * a[2] + cm[1] * a[0]) >> 12;
                c[0] = -(q * cm[1] + p * cm[0]) >> 12;
                c[1] = -(cm[4] * q + cm[3] * p) >> 12;
                c[2] = -(cm[7] * q + cm[6] * p) >> 12;
                a[0] = cm[2];
                a[1] = cm[5];
                a[2] = cm[8];
                Func_4472c0(c, a, b);
                WriteAxesAsMatrix_427b20(&e->mat->m[0][0], b, c, a);
                return;
            }
            Func_4472c0(g_Game_y_axis_pos_478580, a, b);
        } else {
            c[0] = e->mat->m[0][1];
            c[1] = e->mat->m[1][1];
            c[2] = e->mat->m[2][1];
            if (abs(e->mat->m[2][0]) > 0x800) {
                b[0] = g_478590[0];
                b[1] = g_478590[1];
                b[2] = g_478590[2];
            } else {
                b[0] = g_478570[0];
                b[1] = g_478570[1];
                b[2] = g_478570[2];
            }
        }
        Func_447000(b, b);
        Func_4472c0(a, b, c);
        WriteAxesAsMatrix_427b20(&e->mat->m[0][0], b, c, a);
    }
}

/* FUNCTION 0x0042ac20 */
void __fastcall ENTSTRCreateMOF_42ac20(ENTITY *e, u32 t)
{
    TYPE_ENTRY *type = TYPE_OF(e->mapent->field_04);
    MODEL *model;
    if (!(e->mapent->flags & 2)) {
        model = g_Map_mof_ptrs_48d030[type->model];
        if (model->field_00[2] & 8) {
            e->object = MRAnimEnvSingleCreateWhole_452f40(model, 0, 0x80, e->mat);
            MRAnimEnvSingleSetAction_453e00(e->object, 0);
            MRAnimEnvSingleSetCel_453e50(e->object, 0);
            GameAddAnimEnvToViewportsStoreInstances_431080(e->object, e->field_3c);
            e->flags |= 2;
            return;
        }
        if (model->field_00[2] & 0x20) {
            e->object = MRAnimEnvFlipbookCreateWhole_4514d0(model, 0x80, e->mat);
            MRAnimEnvFlipbookSetAction_451510(e->object, 0);
            MRAnimEnvFlipbookSetCel_451560(e->object, 0);
            GameAddAnimEnvToViewportsStoreInstances_431080(e->object, e->field_3c);
            e->flags |= 0x1002;
            if (type->flags & 0x400)
                **(PTR32(u32) *)(*(PTR32(u8) *)e->object->field_20 + 0x2c) |= 0x10;
            return;
        }
        e->object = MRCreateMesh_457be0(model, e->mat, 0x80, 0);
        if (type->flags & 0x400)
            **(PTR32(u32) *)((u8 *)e->object + 0x2c) |= 0x10;
        GameAddObjectToViewportsStoreInstances_430ff0(e->object, e->field_3c);
        e->flags &= ~2;
    } else {
        model = g_Map_mof_ptrs_48d030[type->model];
        if (!(model->field_00[2] & 8)) {
            e->object = MRCreateMesh_457be0(model, e->mat, 0x80, 0);
            e->object->flags |= 0x40;
            GameAddObjectToViewportsStoreInstances_430ff0(e->object, e->field_3c);
            e->flags &= ~2;
        }
    }
}

/* Unless the map entity has flag 4: adds gravity to the speed, moves pos by it (both 16.16) and sets the matrix position. */
/* FUNCTION 0x0042adb0 */
void __fastcall UpdateEntityWithVelocity_42adb0(MAPENT *m, MATRIX *mat, s32 *pos, s32 *vel)
{
    if (!(m->flags & 4)) {
        vel[1] += 0x2d800;
        pos[0] = vel[0] + pos[0];
        pos[1] += vel[1];
        pos[2] += vel[2];
        mat->t[0] = pos[0] >> 16;
        mat->t[1] = pos[1] >> 16;
        mat->t[2] = pos[2] >> 16;
    }
}

/* Returns the next live entity after e (from the start of the list when e is 0) whose type id is id. */
/* FUNCTION 0x0042ae10 */
ENTITY *__fastcall GetNextLiveEntityOfType_42ae10(ENTITY *e, s16 id)
{
    ENTITY *p = e;
    if (e == 0)
        p = g_496910;
    for (;;) {
        p = p->next;
        if (p == 0)
            return 0;
        if ((s16)p->mapent->field_04 == id)
            return p;
    }
}

/* Returns the live entity whose map entity has this field_02. */
/* FUNCTION 0x0042ae30 */
ENTITY *__fastcall GetNextLiveEntityWithUniqueId_42ae30(s16 id)
{
    ENTITY *e = g_496910;
    for (;;) {
        e = e->next;
        if (e == 0)
            return 0;
        if (e->mapent->field_02 == id)
            return e;
    }
}

/* Returns the map entity with this field_02. */
/* FUNCTION 0x0042ae50 */
MAPENT *__fastcall GetNextEntityWithUniqueId_42ae50(s16 id)
{
    PTR32(MAPENT) *p = g_496fdc;
    u32 n = g_49702c->count;
    MAPENT *m;
    while (n--) {
        m = *p;
        if (m->field_02 == id)
            return m;
        p++;
    }
    return 0;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_42ae80_0[1], pad_42ae80_1[1];

/* FUNCTION 0x0042ae80 */
void __fastcall FadeLiveEntity_42ae80(ENTITY *e)
{
    s32 v;
    s32 dx;
    s32 dz;
    if (e->mapent->flags & 2)
        return;
    if (!(g_Map_library_471110[g_Game_map_494768].flags & 1)) {
        dx = 0;
        dz = 0;
        if (e->mat->t[0] < g_Fade_top_left_pos_496988[0])
            dx = g_Fade_top_left_pos_496988[0] - e->mat->t[0];
        else if (e->mat->t[0] > g_Fade_bottom_right_pos_a_496908[0])
            dx = e->mat->t[0] - g_Fade_bottom_right_pos_a_496908[0];
        if (e->mat->t[2] < g_Fade_bottom_right_pos_a_496908[2])
            dz = g_Fade_bottom_right_pos_a_496908[2] - e->mat->t[2];
        else if (e->mat->t[2] > g_Fade_top_left_pos_496988[2])
            dz = e->mat->t[2] - g_Fade_top_left_pos_496988[2];
        v = 0x80 - ((u32)(dx + dz) >> 2);
        v = v > 0 ? v : 0;
    } else {
        dx = g_players_498650[0].field_88->t[0] - e->mat->t[0];
        dz = g_players_498650[0].field_88->t[2] - e->mat->t[2];
        dx = dx * dx + dz * dz;
        if ((s32)g_Map_light_min_r2_a_497a60 >= dx)
            v = 0x80;
        else if (dx >= (s32)g_Map_light_max_r2_497a10)
            v = 0;
        else {
            dx = dx - g_Map_light_min_r2_a_497a60;
            dx = (0x800000 / (s32)(g_Map_light_max_r2_497a10 - g_Map_light_min_r2_a_497a60)) * dx;
            v = 0x80 - (dx >> 16);
            v = v > 0 ? v : 0;
        }
    }
    SetLiveEntityScaleColours_42af80(e, v, v, v);
}

/* FUNCTION 0x0042af80 */
void __fastcall SetLiveEntityScaleColours_42af80(ENTITY *e, s32 r, s32 g, s32 b)
{
    s32 color = (b * 0x100 + g) * 0x100 + r;
    s32 *list;
    u32 n;
    POLY *p;
    u32 tf;
    u8 *c;
    s32 cr;
    s32 cg;
    s32 cb;
    if (e->flags & 2) {
        list = e->field_3c;
        n = g_part_list_count_494764;
        while (n--) {
            p = (POLY *)*(PTR_OF(PRIM_HOLDER *, *list))->prim;
            if (p == 0)
                return;
            p->field_1e |= 2;
            if (e->flags & 0x2000) {
                p->rgb[0] = (p->rgb[0] * r) >> 7;
                p->rgb[1] = (p->rgb[1] * g) >> 7;
                p->rgb[2] = (p->rgb[2] * b) >> 7;
            } else {
                *(s32 *)p->rgb = color;
            }
            list++;
        }
    } else {
        tf = TYPE_OF(e->mapent->field_04)->flags;
        if (tf & 1) {
            if (!(tf & 0x100) && !(e->flags & 0x8000)) {
                c = *(PTR32(u8) *)((u8 *)e->object + 0x2c);
                cr = r * 4;
                if (cr > 0x80)
                    cr = 0x80;
                cg = g * 4;
                if (cg > 0x80)
                    cg = 0x80;
                cb = b * 4;
                if (cb > 0x80)
                    cb = 0x80;
                c[0x10] = cr;
                c[0x11] = cg;
                c[0x12] = cb;
            }
        } else {
            list = e->field_3c;
            n = g_part_list_count_494764;
            while (n--) {
                p = PTR_OF(POLY *, *list);
                if (p == 0)
                    return;
                p->field_1e |= 2;
                if (e->flags & 0x2000) {
                    p->rgb[0] = (p->rgb[0] * r) >> 7;
                    p->rgb[1] = (p->rgb[1] * g) >> 7;
                    p->rgb[2] = (p->rgb[2] * b) >> 7;
                } else {
                    *(s32 *)p->rgb = color;
                }
                list++;
            }
        }
    }
}

/* FUNCTION 0x0042b110 */
void __fastcall SetLiveEntityCustomAmbient_42b110(ENTITY *e, s32 r, s32 g, s32 b)
{
    u32 n;
    s32 color = (b * 0x100 + g) * 0x100 + r;
    s32 *list;
    PRIM *p;
    if (e->flags & 2) {
        n = g_part_list_count_494764;
        list = e->field_3c;
        while (n--) {
            p = *(PTR_OF(PRIM_HOLDER *, *list))->prim;
            if (p == 0)
                return;
            p->field_1e |= 1;
            if (e->flags & 0x4000) {
                p->rgb[0] = (p->rgb[0] * r) >> 7;
                p->rgb[1] = (p->rgb[1] * g) >> 7;
                p->rgb[2] = (p->rgb[2] * b) >> 7;
            } else {
                *(s32 *)p->rgb = color;
            }
            list++;
        }
    } else {
        n = g_part_list_count_494764;
        list = e->field_3c;
        while (n--) {
            p = PTR_OF(PRIM *, *list);
            if (p == 0)
                return;
            p->field_1e |= 1;
            if (e->flags & 0x4000) {
                p->rgb[0] = (p->rgb[0] * r) >> 7;
                p->rgb[1] = (p->rgb[1] * g) >> 7;
                p->rgb[2] = (p->rgb[2] * b) >> 7;
            } else {
                *(s32 *)p->rgb = color;
            }
            list++;
        }
    }
}

/* FUNCTION 0x0042b200 */
void __fastcall CreateLiveEntitySpecials_42b200(ENTITY *e)
{
    TYPE_ENTRY *type;
    MODEL *model;
    MESH *mesh;
    MESH_PART *parts;
    MESH_PART *mp;
    s32 total;
    s32 n;
    PART *p;
    s32 i;
    u32 k;
    u8 *pr;
    e->field_60 = 0;
    e->field_5c = 0;
    type = TYPE_OF(e->mapent->field_04);
    model = g_Map_mof_ptrs_48d030[type->model];
    if (!(type->flags & 1)) {
        if (model->field_00[2] & 8)
            mesh = **(PTR32(PTR32(MESH)) *)((u8 *)model + 0x18);
        else
            mesh = (MESH *)model;
        total = 0;
        n = mesh->nparts;
        parts = mesh->parts;
        mp = parts;
        while (n--) {
            total += mp->count;
            mp++;
        }
        if (total != 0) {
            e->field_5c = total;
            e->field_60 = MRAllocMem_446c60(total * 0x44, "ENTITY SPECIALS");
            p = (PART *)e->field_60;
            mp = parts;
            for (i = 0; i < mesh->nparts; i++) {
                pr = mp->prims;
                k = mp->count;
                while (k--) {
                    switch (pr[0]) {
                    case 1:
                    case 2:
                        p->kind = 0;
                        p->field_02 = i;
                        p->field_08 = *(PTR32(s16) *)(pr + 4);
                        p->field_30[4] = (u32)e->mapent;
                        p->object = MRCreate3DSprite_4540a0(&p->mat, 0x80, g_477258[pr[0]]);
                        GameAddObjectToViewportsStoreInstances_430ff0(p->object, (s32 *)p->field_30);
                        break;
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                        p->kind = 1;
                        p->field_02 = i;
                        p->field_08 = *(PTR32(s16) *)(pr + 4);
                        p->field_30[4] = (u32)e->mapent;
                        p->object = MRCreatePgen_44fb80(g_477278[pr[0]], 0, 0x80, p->field_08);
                        *(PTR32(PART) *)(*(PTR32(u8) *)((u8 *)p->object + 0x2c) + 0x38) = p;
                        GameAddObjectToViewportsStoreInstances_430ff0(p->object, (s32 *)p->field_30);
                        break;
                    }
                    p->def = (PART_DEF *)model;
                    p++;
                    pr += 0xc;
                }
                mp++;
            }
        }
    }
}

/* FUNCTION 0x0042b400 */
void __fastcall UpdateLiveEntitySpecials_42b400(ENTITY *e)
{
    PART *p;
    s32 n;
    MATRIX *m;
    VECTOR v;
    MATRIX tmp;
    n = e->field_5c;
    if (n != 0) {
        p = (PART *)e->field_60;
        while (n--) {
            switch (p->kind) {
            case 0:
            case 1:
                m = &p->mat;
                if (p->def->flags & 8) {
                    MRAnimEnvGetPartTransform_452f80(e->object, &tmp, 0, p->field_02);
                    Func_447c70(e->mat, &tmp, m);
                    Func_447400(m, p->field_08, &v);
                    m->t[0] = e->mat->t[0] + v.x;
                    m->t[1] = e->mat->t[1] + v.y;
                    m->t[2] = e->mat->t[2] + v.z;
                } else {
                    *(u32 *)&m->m[0][0] = *(u32 *)&e->mat->m[0][0];
                    *(u32 *)&m->m[0][2] = *(u32 *)&e->mat->m[0][2];
                    *(u32 *)&m->m[1][1] = *(u32 *)&e->mat->m[1][1];
                    *(u32 *)&m->m[2][0] = *(u32 *)&e->mat->m[2][0];
                    m->m[2][2] = e->mat->m[2][2];
                    Func_447400(m, p->field_08, &v);
                    m->t[0] = e->mat->t[0] + v.x;
                    m->t[1] = e->mat->t[1] + v.y;
                    m->t[2] = e->mat->t[2] + v.z;
                }
                break;
            }
            p++;
        }
    }
}

/* Sets flag 0x100 in the objects of the entity's parts of kind 0 and 1, then frees the parts. */
/* FUNCTION 0x0042b500 */
void __fastcall KillLiveEntitySpecials_42b500(ENTITY *e)
{
    PART *p;
    s32 n = e->field_5c;
    if (n != 0) {
        p = (PART *)e->field_60;
        while (n--) {
            switch (p->kind) {
            case 0:
            case 1:
                p->object->flags |= 0x100;
                break;
            }
            p++;
        }
        MRFreeMem_446e00(e->field_60);
        e->field_60 = 0;
        e->field_5c = 0;
    }
}

/* Unused names: they keep the next functions identical. */
typedef char pad_42b560_0[1], pad_42b560_1[1], pad_42b560_2[1], pad_42b560_3[1], pad_42b560_4[1], pad_42b560_5[1], pad_42b560_6[1];

/* Puts the map entity first in the list of the grid cell that holds pos (the nearest cell when pos is off the grid). */
/* FUNCTION 0x0042b560 */
void __fastcall EntityLinkToMapGroup_42b560(MAPENT *m, s32 *pos)
{
    GRID_CELL *c;
    s32 x = (pos[0] - g_496a08[0]) / g_496a14;
    s32 z = (pos[2] - g_496a08[2]) / g_496a00;
    MAPENT *first;
    if (x < 0)
        x = 0;
    if (x >= g_496a10)
        x = g_496a10 - 1;
    if (z < 0)
        z = 0;
    if (z >= g_496d30)
        z = g_496d30 - 1;
    c = &g_497024[z * g_496a10 + x];
    first = c->head->next;
    m->next = first;
    if (first != 0)
        first->prev = m;
    c->head->next = m;
    m->prev = c->head;
}

/* Takes the map entities of kinds without flag 8 out of their cell lists. */
/* FUNCTION 0x0042b5f0 */
void UnlinkEntities_42b5f0(void)
{
    u32 n;
    PTR32(MAPENT) *p;
    MAPENT *m;

    p = g_496fdc;
    n = g_49702c->count;
    while (n--) {
        m = *p;
        if (!(g_476180[TYPE_OF(m->field_04)->kind].flags & 8) && m->prev != 0) {
            m->prev->next = m->next;
            if (m->next != 0)
                m->next->prev = m->prev;
            m->prev = 0;
            m->next = 0;
        }
        p++;
    }
}

/* Puts the map entities of kinds without flag 8 in the list of their cell, except those with flag 1. */
/* FUNCTION 0x0042b680 */
void LinkEntities_42b680(void)
{
    PTR32(MAPENT) *p = g_496fdc;
    u32 n = g_49702c->count;
    MAPENT *m;
    while (n--) {
        m = *p;
        if (!(g_476180[TYPE_OF(m->field_04)->kind].flags & 8) && !(m->flags & 1)) {
            if (m->form != 0)
                EntityLinkToMapGroup_42b560(m, m->form->pos);
            else
                EntityLinkToMapGroup_42b560(m, m->entity->mat->t);
        }
        p++;
    }
}

/* FUNCTION 0x0042b710 */
void ResetEntities_42b710(void)
{
    PTR32(MAPENT) *p;
    MAPENT *m;
    TYPE_ENTRY *t;
    ENTITY *e;
    s32 kind;
    u32 n;
    ENT_DATA *d;
    KIND_INFO *k;
    u16 v;
    ResetPathRunners_41d350();
    p = g_496fdc;
    n = g_49702c->count;
    while (n--) {
        m = *p;
        v = m->field_04;
        t = &g_4984d8[(v & 0x9fff) >> 15][v & 0x7fff];
        e = m->entity;
        if (e != 0) {
            if (g_Game_reset_flags_495128 & 2) {
                if (t->flags & 8)
                    KillLiveEntity_42a470(e);
            } else if (!(g_Game_reset_flags_495128 & 8) || (t->flags & 0x10))
                KillLiveEntity_42a470(e);
        }
        p++;
    }
    GameClearRender_434c60();
    p = g_496fdc;
    n = g_49702c->count;
    while (n--) {
        m = *p;
        kind = TYPE_OF(m->field_04)->kind;
        k = &g_476180[kind];
        if (m->entity == 0) {
            if (!(k->flags & 2)) {
                if (kind != 0xb)
                    goto next2;
                d = ENT_DATA_OF(m);
                if (*(u16 *)&d->field_14[3] < 10 || *(u16 *)&d->field_14[3] > 12)
                    goto next2;
                m->flags &= ~1;
                m->flags &= ~2;
                m->flags &= ~4;
            }
            CreateLiveEntity_42a350(m);
        }
next2:
        p++;
    }
}

/* Distance from an offset point on the entity to the nearest active player. */
/* FUNCTION 0x0042b860 */
s32 __fastcall DistanceToFrogger_42b860(ENTITY *e, s8 axis, s32 offset)
{
    u16 i = 0;
    s32 best = 9999999;
    PLAYER *pp;
    SVEC v;
    MATRIX *pl;
    s16 dx;
    s16 dz;
    s16 dy;
    u32 d2;
    do {
        pp = &g_players_498650[i++];
        if (pp->flags & 1) {
            v.x = 0;
            v.y = 0;
            v.z = 0;
            switch (axis) {
            case 0:
                v.x = offset;
                break;
            case 1:
                v.y = offset;
                break;
            case 2:
                v.z = offset;
                break;
            }
            Func_447480(e->mat, &v, &v);
            v.x += (s16)e->mat->t[0];
            v.y += (s16)e->mat->t[1];
            v.z += (s16)e->mat->t[2];
            pl = pp->field_88;
            dx = (s16)((s16)pl->t[0] - v.x);
            dy = (s16)((s16)pl->t[1] - v.y);
            dz = (s16)((s16)pl->t[2] - v.z);
            d2 = dx * dx + dy * dy + dz * dz;
            if (Func_446f60(d2) <= best)
                best = Func_446f60(d2);
        }
    } while (i < 4);
    return best;
}

/* FUNCTION 0x0042b980 */
void __fastcall ENTSTRCreateTrigger_42b980(ENTITY *e)
{
    s32 *p;
    ENTSTRCreateStationaryMOF_42a610(e);
    p = (s32 *)e->field_4c;
    p[0] = 0;
    p[1] = 1;
}

/* FUNCTION 0x0042b9a0 */
void __fastcall ENTSTRUpdateTrigger_42b9a0(ENTITY *e)
{
    ENT_DATA *m;
    ENTITY *t;
    s32 i;
    s32 *d;

    d = (s32 *)e->field_4c;
    m = ENT_DATA_OF(e->mapent);
    if (d[1] == 1) {
        for (i = 0; i < 10; i++) {
            if (m->field_24[i] != -1) {
                t = GetNextLiveEntityWithUniqueId_42ae30(m->field_24[i]);
                if (t != 0) {
                    t->mapent->flags |= 4;
                    if (t->mapent->form != 0)
                        t->mapent->form->flags &= ~1;
                }
            }
        }
        d[1] = 0;
    }
}

/* FUNCTION 0x0042ba00 */
void __fastcall TriggerEntityCallback_42ba00(volatile u32 *h, ENTITY *e, s32 unused)
{
    ENT_DATA *m = ENT_DATA_OF(e->mapent);
    MAPENT *me = e->mapent;
    ENTITY *t;
    u16 *f;
    u32 *p;
    s32 i;
    switch (m->field_14[3]) {
    case 0:
    case 2:
        for (i = 0; i < 10; i++) {
            if (m->field_24[i] != -1) {
                t = GetNextLiveEntityWithUniqueId_42ae30(m->field_24[i]);
                f = &t->mapent->flags;
                if (*f & 4) {
                    *f &= ~4;
                    if (t->mapent->form != 0)
                        t->mapent->form->flags |= 1;
                } else {
                    *f |= 4;
                    if (t->mapent->form != 0)
                        t->mapent->form->flags &= ~1;
                }
            }
        }
        break;
    case 1:
        for (i = 0; i < 10; i++) {
            if (m->field_24[i] != -1) {
                t = GetNextLiveEntityWithUniqueId_42ae30(m->field_24[i]);
                p = &t->mapent->form->flags;
                if (*p & 2)
                    *p &= ~2;
                else
                    *p &= ~2;
            }
        }
        break;
    case 3:
        for (i = 0; i < 10; i++) {
            if (m->field_24[i] != -1) {
                t = GetNextLiveEntityWithUniqueId_42ae30(m->field_24[i]);
                if (t->mapent->flags & 4) {
                    t->mapent->flags &= ~4;
                    if (t->mapent->form != 0)
                        t->mapent->form->flags |= 1;
                }
            }
        }
        break;
    }
    h[0x4b] = ADDR32(me);
    h[0] |= 0x10000;
}

/* FUNCTION 0x0042bb20 */
void __fastcall LiveEntitySetAction_42bb20(ENTITY *e, s32 a)
{
    if (e->flags & 0x1000) {
        MRAnimEnvFlipbookSetAction_451510(e->object, a);
        return;
    }
    MRAnimEnvSingleSetAction_453e00(e->object, a);
}

/* FUNCTION 0x0042bb40 */
void __fastcall LiveEntitySetCel_42bb40(ENTITY *e, s32 a)
{
    if (e->flags & 0x1000) {
        MRAnimEnvFlipbookSetCel_451560(e->object, a);
        return;
    }
    MRAnimEnvSingleSetCel_453e50(e->object, a);
}

/* FUNCTION 0x0042bb60 */
s32 __fastcall LiveEntityCheckAnimationFinished_42bb60(ENTITY *e)
{
    s16 *anim;
    if (e->flags & 0x1000) {
        anim = e->object->field_20;
        if (anim[3] - 1 <= anim[6])
            return 1;
    } else {
        anim = e->object->field_20;
        if (anim[5] - 1 <= anim[8])
            return 1;
    }
    return 0;
}

/* FUNCTION 0x0042bba0 */
s16 __fastcall LiveEntityGetAction_42bba0(ENTITY *e)
{
    s16 *anim;
    if (e->flags & 0x1000) {
        anim = e->object->field_20;
        return anim[7];
    }
    anim = e->object->field_20;
    return anim[9];
}

/* FUNCTION 0x0042bbc0 */
void __fastcall ENTSTRCreateSprite_42bbc0(ENTITY *e, u32 t)
{
    if (g_49509c == 1)
        e->object = MRCreate3DSprite_4540a0(e->mat, 0x80, (u8 *)g_4772c8);
    else
        e->object = MRCreate3DSprite_4540a0(e->mat, 0x80, (u8 *)g_4772a0);
    e->object->flags &= 0xfff8;
    GameAddObjectToViewportsStoreInstances_430ff0(e->object, e->field_3c);
}

/* FUNCTION 0x0042bc10 */
void __fastcall ENTSTRCreateMovingSprite_42bc10(ENTITY *e)
{
    MAPENT *me = e->mapent;
    u32 t = g_497028[e->mapent->field_00];
    s32 rot[4];
    s32 a[4];
    s32 b[4];
    e->mat = &e->mat_store;
    *(u32 *)&e->mat->m[0][0] = 0x1000;
    *(u32 *)&e->mat->m[0][2] = 0;
    *(u32 *)&e->mat->m[1][1] = 0x1000;
    *(u32 *)&e->mat->m[2][0] = 0;
    e->mat->m[2][2] = 0x1000;
    e->mat->t[0] = me->form->pos[0];
    e->mat->t[1] = me->form->pos[1];
    e->mat->t[2] = me->form->pos[2];
    if (!(me->flags & 0x10)) {
        rot[0] = me->form->rot[0];
        rot[1] = me->form->rot[1];
        rot[2] = me->form->rot[2];
        Func_4472c0(g_Game_y_axis_pos_478580, rot, a);
        Func_447000(a, a);
        Func_4472c0(rot, a, b);
        WriteAxesAsMatrix_427b20(&e->mat->m[0][0], a, b, rot);
    }
    ENTSTRCreateSprite_42bbc0(e, t);
}

/* FUNCTION 0x0042bd10 */
void __fastcall ENTSTRKillMovingSprite_42bd10(ENTITY *e)
{
    ((u8 *)e->object)[0xb] |= 1;
}

/* FUNCTION 0x0042bd20 */
void __fastcall ENTSTRUpdateMovingPlatformMOF_42bd20(ENTITY *e)
{
    ENTSTRUpdateMovingMOF_42a920(e);
    if (g_Game_map_theme_g_495118 == 10) {
        if (e->mapent->flags & 4) {
            KillMovingSound_40e7e0(e);
            return;
        }
        PlayMovingSound_40e770(e, 0xa6, 0x400, 0x800);
    }
}

/* FUNCTION 0x0042bd60 */
void __fastcall LiveEntityChangeVolume_42bd60(u8 level, s32 mode)
{
    s16 vol[2];
    ENTITY *e;
    SOUND *s;
    vol[0] = (level * 0x7f) / 8;
    vol[1] = vol[0];
    for (e = g_496910->next; e != 0; e = e->next) {
        s = e->field_54;
        if (s != 0) {
            if (mode == 1)
                s->flags |= 3;
            else
                s->flags &= 0xfffc;
            if (e->field_54->id != 0xffffffff)
                MRSNDChangeVolume_44c600(e->field_54->id, vol);
        }
    }
}

/* FUNCTION 0x0042bdd0 */
void __fastcall LiveEntityInitPop_42bdd0(ENTITY *e)
{
    u16 id;
    MODEL *model;
    s32 *x;
    if (e->field_58 == 0) {
        id = e->mapent->field_04;
        model = g_Map_mof_ptrs_48d030[TYPE_OF(id)->model];
        x = (s32 *)(e->field_58 = MRAllocMem_446c60(model->count * 0x20 + 0x34, "FROG POLY PIECE POP"));
        x[0] = (s32)ADDR32(model);
        x[1] = model->count;
        x[2] = 0;
        x[5] = (s32)e->mat;
        x[10] = (s32)ADDR32(CreateMeshPolyPieces_403730(model));
        x[11] = (s32)ADDR32((x + 13));
    }
}

/* FUNCTION 0x0042be60 */
void __fastcall LiveEntityStartPolyPiecePop_42be60(ENTITY *e)
{
    PSYS *p = (PSYS *)e->field_58;
    s32 n;
    PSRC *src;
    PDST *dst;
    VECTOR v;
    if (e->flags & 2)
        ((PTR32(OBJECT) *)e->object->field_20)[0]->flags |= 0x40;
    else
        e->object->flags |= 0x40;
    p->field_08 = 0x20;
    p->field_0c = 0x20;
    p->field_10 = 2;
    p->field_30 = -1;
    p->field_18 = 0;
    p->field_1c = 0;
    p->field_20 = 0;
    p->field_24 = 0;
    n = p->count;
    src = p->src;
    dst = p->dst;
    *(u32 *)&g_488720->m[0][0] = *(u32 *)&p->mat->m[0][0];
    *(u32 *)&g_488720->m[0][2] = *(u32 *)&p->mat->m[0][2];
    *(u32 *)&g_488720->m[1][1] = *(u32 *)&p->mat->m[1][1];
    *(u32 *)&g_488720->m[2][0] = *(u32 *)&p->mat->m[2][0];
    *(u32 *)&g_488720->m[2][2] = *(u32 *)&p->mat->m[2][2];
    while (n--) {
        Func_447660(src->rot, &v);
        dst->pos[0] = (p->mat->t[0] + v.x) << 16;
        dst->pos[1] = (p->mat->t[1] + v.y) << 16;
        dst->pos[2] = (p->mat->t[2] + v.z) << 16;
        v.y -= 0x80;
        Func_447000(&v.x, &v.x);
        dst->vel[0] = v.x << 10;
        dst->vel[1] = v.y << 10;
        dst->vel[2] = v.z << 10;
        src++;
        dst++;
    }
}

/* FUNCTION 0x0042bfb0 */
s32 __fastcall LiveEntityUpdatePolyPiecePop_42bfb0(ENTITY *e)
{
    EXTRA *x = e->field_58;
    if (x != 0 && x->field_08 != 0) {
        UpdatePolyPiecePop_403a70(x);
        if (x->field_30 != g_MRFrame_number_l_49aa98) {
            s32 i;

            x->field_30 = g_MRFrame_number_l_49aa98;
            for (i = 0; i < g_part_list_count_494764; i++) {
                if (!(e->flags & 0x1000))
                    RenderPolyPiecePop_403b00(x, PTR_OF(void *, e->field_3c[i]), i);
                else
                    RenderPolyPiecePop_403b00(x, PTR_OF(void *, **PTR_OF(PTR32(s32) *, (e->field_3c[i] + 0x14))), i);
            }
        }
        return 0;
    }
    return 1;
}

/* FUNCTION 0x0042c020 */
void __fastcall LiveEntityFreePop_42c020(ENTITY *e)
{
    if (e->field_58 != 0) {
        EXTRA *x = e->field_58;

        MRFreeMem_446e00(x->field_28);
        MRFreeMem_446e00(e->field_58);
    }
    e->field_58 = 0;
}

/* ---- Variables ---- */
#ifndef FROGGER_PORT
u8 g_4968e0[40];
s16 g_Fade_bottom_right_pos_a_496908[3];
PTR32(ENTITY) g_496910;
LIST_HEAD g_496920;
s16 g_Fade_top_left_pos_496988[3];
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u42a330.h"
PTR32(void) g_477258[8] = {
#include "477258.h"
};
PTR32(void) g_477278[10] = {
#include "477278.h"
};
u32 g_4772a0[10] = {
#include "4772a0.h"
};
u32 g_4772c8[10] = {
#include "4772c8.h"
};
#endif
