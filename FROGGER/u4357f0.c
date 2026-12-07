/* FROGGER.EXE, functions 0x4357f0 to 0x436870. */
#include <stddef.h>
#include <string.h>
#include "frogger.h"

/* Rotation and translation. */
typedef struct MATRIX {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

/* Map form data the entity points at. */
typedef struct FORM {
    u32 field_00[2];
    u32 flags;
    u32 field_0c[10];
    s32 field_34;
    u32 field_38[6];
} FORM;

/* Entity record from the map file. */
typedef struct MAPENT {
    u16 field_00[3];
    u16 flags;
    u32 field_08;
    PTR32(FORM) form;
    u32 field_10[10];
    s32 field_38;
} MAPENT;

/* Displayed object (mesh or sprite instance). */
typedef struct OBJECT {
    u32 field_00[2];
    u16 flags;
    u8 field_0a;
    u8 field_0b;
    u32 field_0c[5];
    PTR32(PTR32(void)) field_20;
} OBJECT;

/* Live map entity. */
typedef struct ENTITY {
    PTR32(struct ENTITY) next;
    u32 field_04;
    PTR32(MAPENT) mapent;
    u32 flags;
    PTR32(MATRIX) mat;
    u32 field_14[8];
    PTR32(OBJECT) object;
    u32 field_38[5];
    PTR32(void) field_4c;
    u32 field_50;
    s32 field_54;
} ENTITY;
void __fastcall ENTSTRCreateDynamicMOF_42a6b0(ENTITY *e);

/* Moving object with a 16.16 position and velocity. */
typedef struct MOVER {
    s32 pos[3];
    u32 field_0c;
    s32 vel[3];
    u32 field_1c[6];
    PTR32(OBJECT) object;
    u32 field_38[13];
    s8 field_6c[3];
    s8 target;
} MOVER;

/* One path point: position and travel time. */
typedef struct SVEC {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} SVEC;

typedef struct PATH_POINT {
    SVEC pos;
    u16 time;
    u16 field_0a;
} PATH_POINT;

typedef struct PATH {
    MATRIX mat;
    PATH_POINT points[12];
    u16 field_b0;
    u8 count;
    u8 field_b3;
    s32 ready;
} PATH;

s16 __fastcall GetHeightFromWorldXYZ_43f3d0(s32 x, s32 y, s32 z, s32 d);
extern u8 g_4920b0[];
extern char g_47c428[];
OBJECT *CreateShadow_4010d0(u8 *a, MATRIX *b, char *c);
extern s32 g_part_list_count_494764;
extern s32 g_part_list_count_494764;
void MRAnimEnvFlipbookSetAction_451510(void *a, s32 b);
void __fastcall PlaySoundDistance_40e620(ENTITY *e, s32 b, s32 c);

typedef struct PART_436D80 {
    u32 field_00[2];
    u16 field_08;
    u16 field_0a;
} PART_436D80;

extern MATRIX g_MRRot_matrix_X_e_4ab6a0;
s32 Func_446f00(s32 angle);
s32 Func_446ee0(s32 angle);
void Func_4478f0(MATRIX *dst, MATRIX *src);

typedef struct ANIM_STATE {
    u16 field_00[3];
    s16 field_06;
    s16 field_08;
    s16 field_0a;
    s16 field_0c;
    s16 field_0e;
    s16 field_10;
} ANIM_STATE;

typedef struct ANIM {
    u32 field_00[8];
    PTR32(ANIM_STATE) state;
} ANIM;

typedef struct ANIM_DEF {
    u32 field_00[2];
    u32 flags;
} ANIM_DEF;

typedef struct LINK_436510 {
    u32 field_00[2];
    PTR32(PART_436D80) part;
} LINK_436510;

extern PTR32(ANIM_DEF) g_Map_mof_ptrs_48d030[];
ANIM *MRAnimEnvFlipbookCreateWhole_4514d0(ANIM_DEF *a, s32 b, void *c);
ANIM *MRAnimEnvSingleCreateWhole_452f40(ANIM_DEF *a, s32 b, s32 c, void *d);
void GameAddAnimEnvToViewports_431040(ANIM *a);
void MRAnimEnvDestroyByDisplay_453d80(ANIM *a);

typedef struct VEC {
    s32 x;
    s32 y;
    s32 z;
    s32 pad;
} VEC;

/* Path follower state (shares its layout with MOVER). */
typedef struct DATA_435920 {
    s32 pos[3];
    u32 field_0c;
    s32 vel[3];
    u32 field_1c;
    PTR32(ANIM) anim;
    u32 field_24[4];
    PTR32(OBJECT) object;
    u32 field_38[10];
    u32 angle;
    u32 field_64[2];
    s16 timer;
    s8 state;
    s8 target;
} DATA_435920;

void __fastcall UpdateEntityWithVelocity_42adb0(MAPENT *m, MATRIX *mat, s32 *pos, s32 *vel);
void Func_447000(VEC *in, VEC *out);
void Func_4472c0(VEC *a, VEC *b, VEC *out);
void WriteAxesAsMatrix_427b20(MATRIX *m, VEC *a, VEC *b, VEC *c);
extern VEC g_Game_y_axis_pos_478580;
void MRAnimEnvFlipbookSetAction_451510(void *a, s32 b);
void __fastcall ENTSTRDesFallingRockCalculateInitialVelocity_436460(s32 unused, PATH *path, MOVER *m);
void __fastcall ENTSTRCreateMovingMOF_42a780(ENTITY *e);

typedef struct DATA_435CF0 {
    u32 field_00[3];
    s32 field_0c;
    s16 field_10;
    s16 field_12;
} DATA_435CF0;
void MNSetGameMessageHandlerCallback_41b1b0(void (*f)(void));

void __fastcall ENTSTRUpdateMovingMOF_42a920(ENTITY *e);
s32 __fastcall LiveEntityCheckAnimationFinished_42bb60(ENTITY *e);
void __fastcall LiveEntitySetAction_42bb20(ENTITY *e, s32 a);
s32 __fastcall DistanceToFrogger_42b860(ENTITY *e, s32 b, s32 c);
s32 MRSNDPlaySound_44c290(s32 id, s16 *pos, s32 a, s32 b);
s16 __fastcall LiveEntityGetAction_42bba0(ENTITY *e);
/* 0x2d4-byte player record. Only the fields used here are named. */
typedef struct PLAYER_436AD0 {
    u32 field_00[34];
    PTR32(MATRIX) matrix;   /* +0x88 */
    u32 field_8c[24];
    PTR32(MAPENT) field_ec;
    u8 field_f0[0x2d4 - 0xf0];
} PLAYER_436AD0;
extern PLAYER_436AD0 g_players_498650[4];
int abs(int);

typedef struct VEC4_435FA0 {
    s32 x;
    s32 y;
    s32 z;
    s32 pad;
} VEC4_435FA0;

typedef struct DATA_435FA0 {
    u32 field_00[3];
    s32 field_0c;
    u16 field_10;
} DATA_435FA0;

void __fastcall PlayMovingSound_40e770(ENTITY *e, s32 b, s32 c, s32 d);

void __fastcall PlayMovingSound_40e770(ENTITY *e, s32 b, s32 c, s32 d);

typedef struct DATA_436060 {
    s16 field_00;
    s16 field_02;
    s32 field_04;
    s32 field_08;
} DATA_436060;

/* Map entity data seen from its matrix at +0x18. */
typedef struct MAPENT_MAT {
    u32 field_00[6];
    MATRIX mat;
    s32 field_38;
} MAPENT_MAT;


void __fastcall FrogKill_408c50(PLAYER_436AD0 *p, s32 b, s32 c);
void MRAnimEnvSingleSetAction_453e00(OBJECT *o, s32 b);

/* Lift data seen from the map entity matrix. */
typedef struct LIFT {
    MATRIX mat;
    u16 top;
    u16 speed;
    u16 wait_top;
    u16 wait_bottom;
    u16 mode;
    u16 wait_start;
} LIFT;

typedef struct DATA_4360A0 {
    u16 state;
    u16 top;
    s32 timer;
    s32 active;
} DATA_4360A0;
void __fastcall LiveEntitySetCel_42bb40(ENTITY *e, s32 b);

typedef struct DATA_436280 {
    s16 field_00;
    u8 field_02;
    u8 field_03;
    s32 field_04;
} DATA_436280;

typedef struct TRIGGER {
    MATRIX mat;
    u16 delay;
    u16 needed;
} TRIGGER;
void __fastcall FROG_FALL_409970(PLAYER_436AD0 *p);
void __fastcall SetLiveEntityScaleColours_42af80(ENTITY *e, s32 b, s32 c, s32 d);

typedef struct ITEM_4362C0 {
    s16 field_00;
    s16 field_02;
    u32 field_04;
} ITEM_4362C0;

typedef struct MODEL_4362C0 {
    u32 field_00[2];
    u16 field_08;
    u16 count;
    PTR32(ITEM_4362C0) items;
} MODEL_4362C0;

typedef struct PART_4362C0 {
    u32 field_00[11];
    PTR32(MODEL_4362C0) model;
} PART_4362C0;

typedef struct DATA_4362C0 {
    u16 timer;
    u8 state;
    u8 count;
    s32 vel;
    s32 y;
} DATA_4362C0;

typedef struct DATA_4364D0 {
    s32 field_00;
    u32 field_04[4];
    s32 field_14;
    s32 field_18;
    s32 field_1c;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s16 field_2c;
} DATA_4364D0;

typedef struct DATA_436510 {
    PTR32(ANIM) anim;
    u32 field_04[4];
    u32 angle;
    s32 state;
    u32 field_1c[5];
    s32 saved[3];
} DATA_436510;

typedef struct DATA_436700 {
    s32 field_00;
    s32 field_04;
    s32 field_08;
    s32 field_0c;
    u32 field_10;
    s32 field_14;
    PTR32(OBJECT) field_18;
} DATA_436700;

typedef struct DATA_436760 {
    u32 angle;
    s32 field_04;
    s32 vel;
    s32 field_0c;
    s32 field_10;
    s32 timer;
    PTR32(OBJECT) object;
    s32 y;
} DATA_436760;

extern s32 g_origin_z_48aca0;
extern s32 g_origin_x_48aca4;
extern s32 g_48acb4;
extern s32 g_48acb8;
int rand(void);

typedef struct DATA_436870 {
    u32 field_00[6];
    PTR32(OBJECT) field_18;
} DATA_436870;

void __fastcall ENTSTRDesCreateFallingRock_4357f0(ENTITY *e);
void __fastcall ENTSTRDesUpdateFallingRock_435920(ENTITY *e);
void __fastcall ENTSTRDesUpdateCrocHead_4360a0(ENTITY *e);
void __fastcall ENTSTRDesUpdateCrack_4362c0(ENTITY *e);

/* FUNCTION 0x004357f0 */
void __fastcall ENTSTRDesCreateFallingRock_4357f0(ENTITY *e)
{
    PATH *path = (PATH *)&e->mapent->field_10[2];
    PATH_POINT *pt;
    MOVER *m;
    u32 n;

    if (path->ready != 1) {
        pt = path->points;
        n = path->count;
        while (n--) {
            pt->pos.x = (pt->pos.x & 0xff00) + 0x80;
            pt->pos.z = (pt->pos.z & 0xff00) + 0x80;
            pt->pos.y = GetHeightFromWorldXYZ_43f3d0(pt->pos.x, pt->pos.y, pt->pos.z, 0);
            if (path->count - n == 1)
                pt->pos.y -= 0x80;
            pt++;
        }
        path->ready = 1;
    }
    ENTSTRCreateDynamicMOF_42a6b0(e);
    m = (MOVER *)e->field_4c;
    m->pos[0] = path->mat.t[0] << 16;
    m->pos[1] = path->mat.t[1] << 16;
    m->pos[2] = path->mat.t[2] << 16;
    m->vel[0] = 0;
    m->vel[1] = 0;
    m->vel[2] = 0;
    m->field_6c[2] = 0;
    m->target = 0;
    m->field_1c[1] = 0;
    m->object = CreateShadow_4010d0(g_4920b0, e->mat, g_47c428);
    m->object->flags |= 0x46;
    *(u32 *)&e->mat->m[0][0] = *(u32 *)&path->mat.m[0][0];
    *(u32 *)&e->mat->m[0][2] = *(u32 *)&path->mat.m[0][2];
    *(u32 *)&e->mat->m[1][1] = *(u32 *)&path->mat.m[1][1];
    *(u32 *)&e->mat->m[2][0] = *(u32 *)&path->mat.m[2][0];
    e->mat->m[2][2] = path->mat.m[2][2];
    e->mat->t[0] = path->mat.t[0];
    e->mat->t[1] = path->mat.t[1];
    e->mat->t[2] = path->mat.t[2];
}
/* FUNCTION 0x00435920 */
void __fastcall ENTSTRDesUpdateFallingRock_435920(ENTITY *e)
{
    s32 co;
    u32 i;
    s32 si;
    DATA_435920 *d = (DATA_435920 *)e->field_4c;
    VEC b;
    VEC v;
    PATH *path = (PATH *)&e->mapent->field_10[2];
    VEC c;
    ANIM_DEF *def;

    switch (d->state) {
    case 0:
        d->timer = path->field_b0;
        d->state = 1;
        d->object->flags &= ~6;
        return;
    case 1:
        if (d->timer-- == 0) {
            ENTSTRDesFallingRockCalculateInitialVelocity_436460((s32)ADDR32(e), path, (MOVER *)d);
            d->timer = path->points[d->target].time;
            d->state = 3;
            for (i = 0; i < (u32)g_part_list_count_494764; i++)
                ((PTR32(LINK_436510) *)&e->field_38[1])[i]->part->field_0a &= ~0x40;
            d->object->flags &= ~6;
            return;
        }
        break;
    case 3:
        UpdateEntityWithVelocity_42adb0(e->mapent, e->mat, d->pos, d->vel);
        e->mat->t[1] -= 0x80;
        v.x = d->vel[0] >> 16;
        v.y = d->vel[1] >> 16;
        v.z = d->vel[2] >> 16;
        Func_447000(&v, &v);
        Func_4472c0(&g_Game_y_axis_pos_478580, &v, &b);
        Func_447000(&b, &b);
        Func_4472c0(&v, &b, &c);
        WriteAxesAsMatrix_427b20(e->mat, &b, &c, &v);
        d->angle = (d->angle - 0x60) & 0xfff;
        co = Func_446f00(d->angle);
        si = Func_446ee0(d->angle);
        g_MRRot_matrix_X_e_4ab6a0.m[1][1] = co;
        g_MRRot_matrix_X_e_4ab6a0.m[1][2] = -si;
        g_MRRot_matrix_X_e_4ab6a0.m[2][1] = si;
        g_MRRot_matrix_X_e_4ab6a0.m[2][2] = co;
        Func_4478f0(e->mat, &g_MRRot_matrix_X_e_4ab6a0);
        if (d->timer-- == 0) {
            if (++d->target < path->count) {
                d->pos[0] = path->points[d->target - 1].pos.x << 16;
                d->pos[2] = path->points[d->target - 1].pos.z << 16;
                ENTSTRDesFallingRockCalculateInitialVelocity_436460((s32)ADDR32(e), path, (MOVER *)d);
                d->timer = path->points[d->target].time;
                PlaySoundDistance_40e620(e, 0x32, 0x1e);
            } else {
                d->state = 4;
                PlaySoundDistance_40e620(e, 0x33, 0x1e);
            }
        }
        d->object->flags &= ~6;
        return;
    case 4:
        def = g_Map_mof_ptrs_48d030[1];
        if (def->flags & 0x20) {
            d->anim = MRAnimEnvFlipbookCreateWhole_4514d0(def, 0x80, e->mat);
            MRAnimEnvFlipbookSetAction_451510(d->anim, 0);
        } else {
            d->anim = MRAnimEnvSingleCreateWhole_452f40(def, 0, 0x80, e->mat);
            MRAnimEnvFlipbookSetAction_451510(d->anim, 0);
        }
        GameAddAnimEnvToViewports_431040(d->anim);
        ((u32 *)e->mat)[0] = 0x1000;
        ((u32 *)e->mat)[1] = 0;
        ((u32 *)e->mat)[2] = 0x1000;
        ((u32 *)e->mat)[3] = 0;
        e->mat->m[2][2] = 0x1000;
        for (i = 0; i < (u32)g_part_list_count_494764; i++)
            ((PTR32(LINK_436510) *)&e->field_38[1])[i]->part->field_0a |= 0x40;
        d->state = 5;
        d->object->flags |= 6;
        return;
    case 5:
        if (g_Map_mof_ptrs_48d030[1]->flags & 0x20) {
            if (d->anim->state->field_06 - 1 > d->anim->state->field_0c)
                return;
        } else {
            if (d->anim->state->field_0a - 1 > d->anim->state->field_10)
                return;
        }
        d->timer = 0;
        d->state = 1;
        d->target = 0;
        MRAnimEnvDestroyByDisplay_453d80(d->anim);
        d->anim = NULL;
        d->pos[0] = path->mat.t[0] << 16;
        d->pos[1] = path->mat.t[1] << 16;
        d->pos[2] = path->mat.t[2] << 16;
        e->mat->t[0] = path->mat.t[0];
        e->mat->t[1] = path->mat.t[1];
        e->mat->t[2] = path->mat.t[2];
        break;
    }
}

/* FUNCTION 0x00435cb0 */
void __fastcall ENTSTRDesKillFallingRock_435cb0(ENTITY *e)
{
    MAPENT *me = e->mapent;
    MOVER *m = (MOVER *)e->field_4c;

    if (!(me->flags & 2))
        e->object->field_0b |= 1;
    if (m->field_1c[1] != 0) {
        MRAnimEnvDestroyByDisplay_453d80(PTR_OF(ANIM *, m->field_1c[1]));
        m->field_1c[1] = 0;
    }
    if (m->object != NULL)
        m->object->field_0b = 2;
}

/* FUNCTION 0x00435cf0 */
void __fastcall ENTSTRDesCreateSnake_435cf0(ENTITY *e)
{
    DATA_435CF0 *d;
    FORM *f;

    ENTSTRCreateMovingMOF_42a780(e);
    d = (DATA_435CF0 *)e->field_4c;
    d->field_0c = 0;
    d->field_10 = 0;
    d->field_12 = 0;
    e->mapent->flags &= ~4;
    f = e->mapent->form;
    if (f != NULL)
        f->flags |= 1;
}
/* FUNCTION 0x00435d30 */
void __fastcall ENTSTRDesUpdateSnake_435d30(ENTITY *e)
{
    DATA_435CF0 *d = (DATA_435CF0 *)e->field_4c;
    MATRIX *m;
    s32 dist;

    ENTSTRUpdateMovingMOF_42a920(e);
    dist = DistanceToFrogger_42b860(e, 2, 0x200);
    switch (LiveEntityGetAction_42bba0(e)) {
    case 0:
        if (dist < 0x100) {
            m = e->mat;
            if (abs(m->m[0][2]) > abs(m->m[2][2])) {
                if (m->t[2] - 0x40 < g_players_498650[0].matrix->t[2] && m->t[2] + 0x40 > g_players_498650[0].matrix->t[2]) {
                    d->field_0c = 1;
                    d->field_10 = 1;
                }
            } else if (m->t[0] - 0x40 < g_players_498650[0].matrix->t[0] && m->t[0] + 0x40 > g_players_498650[0].matrix->t[0]) {
                d->field_0c = 1;
                d->field_10 = 1;
            }
        }
        if (dist > 0x100 && dist < 0x200) {
            d->field_0c = 1;
            d->field_10 = 3;
        }
        break;
    case 1:
        if (dist > 0x100) {
            d->field_0c = 1;
            d->field_10 = 0;
        }
        break;
    case 2:
        if (d->field_12 == 0) {
            d->field_0c = 1;
            d->field_10 = 0;
            e->mapent->flags &= ~4;
            if (e->mapent->form != NULL)
                e->mapent->form->flags |= 1;
        } else
            d->field_12--;
        break;
    case 3:
        if (dist < 0x100) {
            MRSNDPlaySound_44c290(0x3b, 0, 0, 0);
            m = e->mat;
            if (abs(m->m[0][2]) > abs(m->m[2][2])) {
                if (m->t[2] - 0x40 < g_players_498650[0].matrix->t[2] && m->t[2] + 0x40 > g_players_498650[0].matrix->t[2]) {
                    d->field_0c = 1;
                    d->field_10 = 1;
                }
            } else if (m->t[0] - 0x40 < g_players_498650[0].matrix->t[0] && m->t[0] + 0x40 > g_players_498650[0].matrix->t[0]) {
                d->field_0c = 1;
                d->field_10 = 1;
            }
        }
        if (dist > 0x200) {
            d->field_0c = 1;
            d->field_10 = 0;
        } else if (LiveEntityCheckAnimationFinished_42bb60(e))
            MRSNDPlaySound_44c290(0x3b, 0, 0, 0);
        break;
    }
    if (e->mapent->form->flags & 0x10000 || e->mapent->form->flags & 0x20000) {
        MRAnimEnvFlipbookSetAction_451510(e->object, 2);
        d->field_12 = 0x13;
        e->mapent->flags |= 4;
        if (e->mapent->form != NULL)
            e->mapent->form->flags &= ~1;
    }
    if (d->field_0c == 1 && LiveEntityCheckAnimationFinished_42bb60(e)) {
        LiveEntitySetAction_42bb20(e, (u16)d->field_10);
        d->field_0c = 0;
    }
}

/* FUNCTION 0x00435f80 */
void __fastcall ENTSTRDesCreateVulture_435f80(ENTITY *e)
{
    DATA_435CF0 *d;

    ENTSTRCreateMovingMOF_42a780(e);
    d = (DATA_435CF0 *)e->field_4c;
    d->field_0c = 0;
    d->field_10 = 0;
}

/* FUNCTION 0x00435fa0 */
void __fastcall ENTSTRDesUpdateVulture_435fa0(ENTITY *e)
{
    DATA_435FA0 *d = (DATA_435FA0 *)e->field_4c;
    VEC4_435FA0 v;

    ENTSTRUpdateMovingMOF_42a920(e);
    v = *(VEC4_435FA0 *)&e->mapent->form->field_38[2];
    switch (d->field_10) {
    case 0:
        if (v.y > -0x80) {
            d->field_0c = 1;
            d->field_10 = 1;
            PlayMovingSound_40e770(e, 0x3c, 0x400, 0x800);
        }
        break;
    case 1:
        if (v.y < -0x80) {
            d->field_0c = 1;
            d->field_10 = 0;
        }
        break;
    }
    if (d->field_0c == 1 && LiveEntityCheckAnimationFinished_42bb60(e)) {
        LiveEntitySetAction_42bb20(e, d->field_10);
        d->field_0c = 0;
    }
}

/* FUNCTION 0x00436060 */
void __fastcall ENTSTRDesCreateCrocHead_436060(ENTITY *e)
{
    DATA_436060 *d;

    ENTSTRCreateDynamicMOF_42a6b0(e);
    d = (DATA_436060 *)e->field_4c;
    d->field_00 = 0;
    d->field_02 = (s16)e->mat->t[1];
    d->field_04 = 0;
    d->field_08 = 1;
    e->object->flags |= 0x100;
}

/* FUNCTION 0x004360a0 */
void __fastcall ENTSTRDesUpdateCrocHead_4360a0(ENTITY *e)
{
    LIFT *l = (LIFT *)&((MAPENT_MAT *)e->mapent)->mat;
    DATA_4360A0 *d = (DATA_4360A0 *)e->field_4c;
    PLAYER_436AD0 *p;
    s32 y;
    s32 i;

    switch (d->state) {
    case 0:
        if (++d->timer == l->wait_start) {
            d->timer = 0;
            d->state = 1;
            d->active = 0;
        }
        break;
    case 1:
        e->mat->t[1] -= l->speed;
        y = d->top - l->top;
        if (e->mat->t[1] < y) {
            e->mat->t[1] = y;
            d->timer = 0;
            d->state = 2;
        }
        break;
    case 2:
        if (++d->timer == l->wait_top) {
            if (l->mode == 1) {
                d->timer = 0;
                d->state = 3;
                d->active = 1;
            } else {
                d->timer = 0;
                d->state = 4;
            }
        }
        break;
    case 3:
        if (++d->timer == 1)
            MRAnimEnvSingleSetAction_453e00(e->object, 0);
        if (d->timer == 10) {
            d->timer = 0;
            d->state = 4;
            d->active = 0;
            if (e->field_54 == 0)
                PlayMovingSound_40e770(e, 0x3e, 0x200, 0x600);
        }
        break;
    case 4:
        if (++d->timer == l->wait_bottom) {
            d->timer = 0;
            d->state = 5;
        }
        break;
    case 5:
        e->mat->t[1] += l->speed;
        if (d->top < e->mat->t[1]) {
            d->state = 0;
            d->active = 1;
        }
        break;
    }
    if (d->active == 1 && (e->flags & 0x3c)) {
        for (i = 0, p = g_players_498650; p < &g_players_498650[4]; p++, i++) {
            if (e->flags & (4 << i)) {
                FrogKill_408c50(p, 10, 0);
                MRSNDPlaySound_44c290(0x3f, 0, 0, 0);
            }
        }
    }
}

/* FUNCTION 0x00436280 */
void __fastcall ENTSTRDesCreateCrack_436280(ENTITY *e)
{
    DATA_436280 *d;

    ENTSTRCreateDynamicMOF_42a6b0(e);
    d = (DATA_436280 *)e->field_4c;
    d->field_02 = 0;
    d->field_00 = 0;
    d->field_03 = 0;
    d->field_04 = 0;
    e->object->flags &= ~0x400;
    LiveEntitySetCel_42bb40(e, 0);
    e->mapent->flags &= ~8;
}

/* FUNCTION 0x004362c0 */
void __fastcall ENTSTRDesUpdateCrack_4362c0(ENTITY *e)
{
    TRIGGER *t = (TRIGGER *)&((MAPENT_MAT *)e->mapent)->mat;
    MODEL_4362C0 *m = ((PART_4362C0 *)e->object->field_20[0])->model;
    DATA_4362C0 *d = (DATA_4362C0 *)e->field_4c;
    PLAYER_436AD0 *p;
    ITEM_4362C0 *it;
    s32 i;
    s32 v;
    u16 c;

    switch (d->state) {
    case 0:
        if (e->flags & 0x3c0) {
            it = m->items;
            for (i = 0; i < m->count; i++)
                it++->field_02 = d->count - t->needed + 3;
            d->count++;
            MRSNDPlaySound_44c290(0x30, 0, 0, 0);
            c = d->count;
            if (t->needed <= c) {
                d->timer = 2;
                d->state = 1;
            }
        }
        break;
    case 1:
        if (--d->timer != 0) {
            e->object->flags |= 0x500;
            PlaySoundDistance_40e620(e, 0x35, 0x1e);
            d->state = 2;
            d->y = e->mat->t[1] << 16;
        }
        break;
    case 2:
        if (LiveEntityCheckAnimationFinished_42bb60(e)) {
            if (d->timer != 0) {
                if (--d->timer == 0) {
                    e->mapent->flags |= 8;
                    p = g_players_498650;
                    i = 4;
                    while (i--) {
                        if (p->field_ec == e->mapent)
                            FROG_FALL_409970(p);
                        p++;
                    }
                }
            } else {
                d->vel += 0x140000;
                if (e->mat->t[1] < 0x400) {
                    d->y += d->vel;
                    e->mat->t[1] = d->y >> 16;
                } else
                    d->state = 3;
                e->flags |= 0x10000;
                v = ((t->mat.t[1] - e->mat->t[1]) >> 3) + 0x80;
                if (v <= 0)
                    v = 0;
                SetLiveEntityScaleColours_42af80(e, v, v, v);
            }
        }
        break;
    }
}

/* FUNCTION 0x00436460 */
void __fastcall ENTSTRDesFallingRockCalculateInitialVelocity_436460(s32 unused, PATH *path, MOVER *m)
{
    SVEC *v = &path->points[m->target].pos;
    s32 time = path->points[m->target].time;

    s32 *pos = m->pos;

    m->vel[0] = ((v->x << 16) - pos[0]) / time;
    m->vel[2] = ((v->z << 16) - pos[2]) / time;
    m->vel[1] = ((v->y << 16) - pos[1]) / time - (u32)(time & ~1) * 0x16c00;
}

/* FUNCTION 0x004364d0 */
void __fastcall ENTSTRDesCreateRollingRock_4364d0(ENTITY *e)
{
    DATA_4364D0 *d;

    ENTSTRCreateMovingMOF_42a780(e);
    d = (DATA_4364D0 *)e->field_4c;
    d->field_00 = 0;
    d->field_18 = 0;
    d->field_14 = 0;
    d->field_1c = 0x1000;
    d->field_20 = 0;
    d->field_24 = 0x1000;
    d->field_28 = 0;
    d->field_2c = 0x1000;
    e->mapent->flags &= ~8;
}

/* FUNCTION 0x00436510 */
void __fastcall ENTSTRDesUpdateRollingRock_436510(ENTITY *e)
{
    DATA_436510 *d = (DATA_436510 *)e->field_4c;
    ANIM_DEF *def;
    ANIM *a;
    s32 c;
    s32 s;
    u32 i;

    ENTSTRUpdateMovingMOF_42a920(e);
    switch (d->state) {
    case 0:
        d->angle = (d->angle - 0x40) & 0xfff;
        c = Func_446f00(d->angle);
        s = Func_446ee0(d->angle);
        g_MRRot_matrix_X_e_4ab6a0.m[1][1] = c;
        g_MRRot_matrix_X_e_4ab6a0.m[1][2] = -s;
        g_MRRot_matrix_X_e_4ab6a0.m[2][1] = s;
        g_MRRot_matrix_X_e_4ab6a0.m[2][2] = c;
        Func_4478f0(e->mat, &g_MRRot_matrix_X_e_4ab6a0);
        if (!(e->mapent->form->flags & 0xc0000)) {
            d->saved[0] = e->mat->t[0];
            d->saved[1] = e->mat->t[1];
            d->saved[2] = e->mat->t[2];
            return;
        }
        d->state = 1;
        def = g_Map_mof_ptrs_48d030[1];
        if (def->flags & 0x20)
            a = MRAnimEnvFlipbookCreateWhole_4514d0(def, 0x80, d->field_1c);
        else
            a = MRAnimEnvSingleCreateWhole_452f40(def, 0, 0x80, d->field_1c);
        d->anim = a;
        MRAnimEnvFlipbookSetAction_451510(a, 0);
        e->mapent->form->flags &= ~1;
        GameAddAnimEnvToViewports_431040(d->anim);
        e->mapent->flags |= 8;
        for (i = 0; i < (u32)g_part_list_count_494764; i++)
            ((PTR32(LINK_436510) *)&e->field_38[1])[i]->part->field_0a |= 0x40;
        break;
    case 1:
        if (g_Map_mof_ptrs_48d030[1]->flags & 0x20) {
            if (d->anim->state->field_06 - 1 > d->anim->state->field_0c)
                return;
        } else {
            if (d->anim->state->field_0a - 1 > d->anim->state->field_10)
                return;
        }
        d->state = 0;
        d->angle = 0;
        MRAnimEnvDestroyByDisplay_453d80(d->anim);
        d->anim = NULL;
        e->mapent->form->flags |= 1;
        e->mapent->flags &= ~8;
        for (i = 0; i < (u32)g_part_list_count_494764; i++)
            ((PTR32(LINK_436510) *)&e->field_38[1])[i]->part->field_0a &= ~0x40;
        break;
    }
}

/* FUNCTION 0x004366d0 */
void __fastcall ENTSTRDesKillRollingRock_4366d0(ENTITY *e)
{
    DATA_436510 *d = (DATA_436510 *)e->field_4c;

    if (!(e->mapent->flags & 2))
        e->object->field_0b |= 1;
    if (d->anim != NULL) {
        MRAnimEnvDestroyByDisplay_453d80(d->anim);
        d->anim = NULL;
    }
}

/* FUNCTION 0x00436700 */
void __fastcall ENTSTRDesCreateTumbleWeed_436700(ENTITY *e)
{
    DATA_436700 *d;

    ENTSTRCreateMovingMOF_42a780(e);
    d = (DATA_436700 *)e->field_4c;
    d->field_00 = 0;
    d->field_14 = 0;
    d->field_04 = 0;
    d->field_08 = 0;
    d->field_0c = 0;
    d->field_18 = CreateShadow_4010d0(g_4920b0, e->mat, g_47c428);
    d->field_18->flags |= 0x46;
    if (e->field_54 == 0)
        PlayMovingSound_40e770(e, 0x3d, 0x200, 0x400);
}

/* FUNCTION 0x00436760 */
void __fastcall ENTSTRDesUpdateTumbleWeed_436760(ENTITY *e)
{
    DATA_436760 *d = (DATA_436760 *)e->field_4c;
    s32 x;
    s32 z;
    s32 c;
    s32 s;

    ENTSTRUpdateMovingMOF_42a920(e);
    x = (e->mat->t[0] - g_origin_x_48aca4) >> 8;
    z = (e->mat->t[2] - g_origin_z_48aca0) >> 8;
    if (x >= 1 && x < g_48acb4 - 1 && z >= 1 && z < g_48acb8 - 1)
        d->object->flags &= ~0x46;
    else
        d->object->flags |= 0x46;
    d->angle = (d->angle - 0x60) & 0xfff;
    c = Func_446f00(d->angle);
    s = Func_446ee0(d->angle);
    g_MRRot_matrix_X_e_4ab6a0.m[1][1] = c;
    g_MRRot_matrix_X_e_4ab6a0.m[1][2] = -s;
    g_MRRot_matrix_X_e_4ab6a0.m[2][1] = s;
    g_MRRot_matrix_X_e_4ab6a0.m[2][2] = c;
    Func_4478f0(e->mat, &g_MRRot_matrix_X_e_4ab6a0);
    if (d->timer-- == 0) {
        d->timer = rand() % 4 + 6;
        d->vel = -(((d->timer + 1) << 20) >> 1);
        d->y = e->mat->t[1];
        return;
    }
    d->vel += 0x100000;
    d->y += d->vel >> 16;
    e->mat->t[1] = d->y;
}

/* FUNCTION 0x00436870 */
void __fastcall ENTSTRDesKillTumbleWeed_436870(ENTITY *e)
{
    DATA_436870 *d = (DATA_436870 *)e->field_4c;

    if (!(e->mapent->flags & 2))
        e->object->field_0b |= 1;
    if (d->field_18 != NULL)
        d->field_18->field_0b = 2;
}

/* ---- Variables ---- */
#ifndef FROGGER_PORT
PTR32(ANIM_DEF) g_Map_mof_ptrs_48d030[192];
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u4357f0.h"
u32 g_478858[1858] = {
#include "478858.h"
};
u32 g_47a560[26] = {
#include "47a560.h"
};
u32 g_47a5c8[42] = {
#include "47a5c8.h"
};
u32 g_47a670[24] = {
#include "47a670.h"
};
u32 g_47a6d0[28] = {
#include "47a6d0.h"
};
u32 g_47a740[40] = {
#include "47a740.h"
};
u32 g_47a7e0[32] = {
#include "47a7e0.h"
};
u32 g_47a860[16] = {
#include "47a860.h"
};
u32 g_47a8a0[42] = {
#include "47a8a0.h"
};
u32 g_47a948[18] = {
#include "47a948.h"
};
u32 g_47a990[26] = {
#include "47a990.h"
};
u32 g_47a9f8[46] = {
#include "47a9f8.h"
};
u32 g_47aab0[42] = {
#include "47aab0.h"
};
u32 g_47ab58[36] = {
#include "47ab58.h"
};
u32 g_47abe8[50] = {
#include "47abe8.h"
};
u32 g_47acb0[8] = {
#include "47acb0.h"
};
u32 g_47acd0[8] = {
#include "47acd0.h"
};
u32 g_47acf0[8] = {
#include "47acf0.h"
};
u32 g_47ad10[8] = {
#include "47ad10.h"
};
u32 g_47ad30[8] = {
#include "47ad30.h"
};
u32 g_47ad50[36] = {
#include "47ad50.h"
};
u32 g_47ade0[6] = {
#include "47ade0.h"
};
u32 g_47adf8[6] = {
#include "47adf8.h"
};
u32 g_47ae10[2] = {
#include "47ae10.h"
};
u32 g_47ae18[6] = {
#include "47ae18.h"
};
u32 g_47ae30[30] = {
#include "47ae30.h"
};
u32 g_47aea8[26] = {
#include "47aea8.h"
};
u32 g_47af10[20] = {
#include "47af10.h"
};
u32 g_47af60[48] = {
#include "47af60.h"
};
u16 g_47b020[76] = {
#include "47b020.h"
};
u32 g_47b0b8[16] = {
#include "47b0b8.h"
};
u32 g_47b0f8[6] = {
#include "47b0f8.h"
};
u32 g_47b110[18] = {
#include "47b110.h"
};
u32 g_47b158[4] = {
#include "47b158.h"
};
u32 g_47b168[22] = {
#include "47b168.h"
};
u32 g_47b1c0[36] = {
#include "47b1c0.h"
};
u32 g_47b250[32] = {
#include "47b250.h"
};
u32 g_47b2d0[16] = {
#include "47b2d0.h"
};
u32 g_47b310[42] = {
#include "47b310.h"
};
u32 g_47b3b8[16] = {
#include "47b3b8.h"
};
u32 g_47b3f8[24] = {
#include "47b3f8.h"
};
u32 g_47b458[16] = {
#include "47b458.h"
};
u32 g_47b498[46] = {
#include "47b498.h"
};
u32 g_47b550[48] = {
#include "47b550.h"
};
u32 g_47b610[42] = {
#include "47b610.h"
};
u32 g_47b6b8[36] = {
#include "47b6b8.h"
};
u32 g_47b748[50] = {
#include "47b748.h"
};
u32 g_47b810[6] = {
#include "47b810.h"
};
u32 g_47b828[6] = {
#include "47b828.h"
};
u32 g_47b840[6] = {
#include "47b840.h"
};
u32 g_47b858[6] = {
#include "47b858.h"
};
u32 g_47b870[6] = {
#include "47b870.h"
};
u32 g_47b888[6] = {
#include "47b888.h"
};
u32 g_47b8a0[30] = {
#include "47b8a0.h"
};
u32 g_47b918[30] = {
#include "47b918.h"
};
u32 g_47b990[14] = {
#include "47b990.h"
};
u32 g_47b9c8[14] = {
#include "47b9c8.h"
};
u32 g_47ba00[54] = {
#include "47ba00.h"
};
u32 g_47bad8[24] = {
#include "47bad8.h"
};
u32 g_47bb38[50] = {
#include "47bb38.h"
};
u32 g_47bc00[26] = {
#include "47bc00.h"
};
u32 g_47bc68[42] = {
#include "47bc68.h"
};
u32 g_47bd10[24] = {
#include "47bd10.h"
};
u32 g_47bd70[26] = {
#include "47bd70.h"
};
u32 g_47bdd8[38] = {
#include "47bdd8.h"
};
u32 g_47be70[4] = {
#include "47be70.h"
};
u32 g_47be80[8] = {
#include "47be80.h"
};
u32 g_47bea0[6] = {
#include "47bea0.h"
};
u32 g_47beb8[4] = {
#include "47beb8.h"
};
u32 g_47bec8[8] = {
#include "47bec8.h"
};
u32 g_47bee8[18] = {
#include "47bee8.h"
};
u32 g_47bf30[26] = {
#include "47bf30.h"
};
u32 g_47bf98[20] = {
#include "47bf98.h"
};
u32 g_47bfe8[18] = {
#include "47bfe8.h"
};
u32 g_47c030[22] = {
#include "47c030.h"
};
u32 g_47c088[36] = {
#include "47c088.h"
};
u32 g_47c118[36] = {
#include "47c118.h"
};
u32 g_47c1a8[54] = {
#include "47c1a8.h"
};
u32 g_47c280[46] = {
#include "47c280.h"
};
u32 g_47c338[60] = {
#include "47c338.h"
};
char g_47c428[32] = {
#include "47c428.h"
};
u32 g_47c448[14] = {
#include "47c448.h"
};
u32 g_47c480[14] = {
#include "47c480.h"
};
u32 g_47c4b8[24] = {
#include "47c4b8.h"
};
u32 g_47c518[8] = {
#include "47c518.h"
};
u32 g_47c538[8] = {
#include "47c538.h"
};
u32 g_47c558[8] = {
#include "47c558.h"
};
u32 g_47c578[8] = {
#include "47c578.h"
};
PTR32(s32) g_Scripts_47c598[9] = {
#include "47c598.h"
};
s32 g_47c5bc = {
#include "47c5bc.h"
};
u32 g_47c5c0[116] = {
#include "47c5c0.h"
};
PTR32(void) g_callbacks_47c790[25] = {
#include "47c790.h"
};
s32 g_47c7f4 = {
#include "47c7f4.h"
};
s32 g_47c7f8[9][13] = {
#include "47c7f8.h"
};
s32 g_47c9d0[14] = {
#include "47c9d0.h"
};
u32 g_47ca08[2] = {
#include "47ca08.h"
};
u32 g_47ca10[12] = {
#include "47ca10.h"
};
u32 g_47ca40[54] = {
#include "47ca40.h"
};
u32 g_47cb18[20] = {
#include "47cb18.h"
};
u32 g_47cb68[8] = {
#include "47cb68.h"
};
u32 g_47cb88[12] = {
#include "47cb88.h"
};
u32 g_47cbb8[20] = {
#include "47cbb8.h"
};
u32 g_47cc08[8] = {
#include "47cc08.h"
};
u32 g_47cc28[8] = {
#include "47cc28.h"
};
u32 g_47cc48[22] = {
#include "47cc48.h"
};
u32 g_47cca0[8] = {
#include "47cca0.h"
};
u32 g_47ccc0[24] = {
#include "47ccc0.h"
};
u32 g_47cd20[8] = {
#include "47cd20.h"
};
u32 g_47cd40[6] = {
#include "47cd40.h"
};
#endif
