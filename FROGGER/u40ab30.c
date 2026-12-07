/* FROGGER.EXE, functions 0x40ab30 to 0x40c850. */
#include <stddef.h>
#include "frogger.h"

typedef struct MATRIX {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

/* A vector of words, as on the PlayStation. As a union, its members stay in memory with VC 4.2: 0x40c290 needs
   that. Nothing else shows that the original had a union. */
typedef union VECTOR {
    struct {
        s32 vx, vy, vz, pad;
    };
    s32 v[4];
} VECTOR;

typedef struct SVECTOR {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct FROG {
    u32 flags;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10[4];
    s32 grid_x;          /* 0x20 */
    s32 grid_z;          /* 0x24 */
    u32 field_28;
    s32 field_2c;
    u32 field_30[7];
    s32 field_4c;
    u32 field_50[6];
    u32 field_68;
    u32 field_6c;
    s32 field_70;
    s32 field_74;
    s32 field_78;
    u32 field_7c;
    s16 field_80;
    s16 field_82;
    s16 field_84;
    s16 field_86;
    PTR32(MATRIX) matrix;      /* 0x88 */
    u32 field_8c[8];
    PTR32(void) field_ac;
    PTR32(void) field_b0[8];
    PTR32(void) field_d0[5];
    s32 grid_id;         /* 0xe4 */
    PTR32(s16) grid;           /* 0xe8 */
    PTR32(void) field_ec;
    u32 field_f0;
    u32 field_f4;
    u32 field_f8;
    u32 field_fc;
    u32 field_100;
    s32 field_104;
    s32 field_108;
    MATRIX field_10c;
    u32 field_12c[9];
    PTR32(void) field_150;
    PTR32(void) field_154;
    PTR32(void) field_158;
    PTR32(void) field_15c;
    u32 field_160;
    u32 field_164[73];
    PTR32(struct FROG) field_288;
    PTR32(struct FROG) field_28c;
    MATRIX field_290;
    u32 field_2b0;
    PTR32(void) field_2b4;
    u32 field_2b8;
    u32 field_2bc;
    u32 field_2c0;
    u32 field_2c4;
    u32 field_2c8;
    u32 field_2cc;
    u32 field_2d0;
} FROG;

typedef struct GRID_ENTRY {
    s16 field_00;
    s16 field_02;
    s16 width;   /* 0x04 */
    s16 depth;   /* 0x06 */
    s16 x;       /* 0x08 */
    s16 z;       /* 0x0a */
} GRID_ENTRY;

typedef struct EFFECT {
    u32 field_00[11];
    PTR32(u16) field_2c;
} EFFECT;

typedef struct COLL_ENTRY {
    u32 field_00[3];
    u32 flags;   /* 0x0c */
    u32 field_10;
    s32 radius2; /* 0x14 */
    u32 kind;    /* 0x18 */
    u32 field_1c;
} COLL_ENTRY;

typedef struct HOLDER {
    u32 field_00[4];
    PTR32(MATRIX) matrix;   /* 0x10 */
} HOLDER;

typedef struct MAP_OBJ {
    u16 model;        /* index into g_497028 */
    u16 field_02;
    u16 id;           /* 0x04 */
    u16 flags;        /* 0x06 */
    PTR32(HOLDER) holder;   /* 0x08 */
    u32 field_0c;
    PTR32(struct MAP_OBJ) next;   /* 0x10 */
} MAP_OBJ;

typedef struct MODEL_BOX {
    s16 field_00;
    s16 max_y;   /* 0x02 */
    s16 width;   /* 0x04 */
    s16 depth;   /* 0x06 */
    s16 x;       /* 0x08 */
    s16 z;       /* 0x0a */
    PTR32(s16) field_0c;
} MODEL_BOX;

typedef struct FORM_HEADER {
    u32 field_00;
    u16 id;      /* 0x04 */
} FORM_HEADER;

typedef struct ACTOR {
    u32 field_00[2];
    PTR32(FORM_HEADER) form;   /* 0x08 */
    u32 flags;           /* 0x0c */
    u32 field_10[9];
    PTR32(void) field_34;
} ACTOR;

typedef struct QUERY {
    u32 field_00;
    u16 field_04;
    u16 field_06;
    PTR32(void) field_08;
    u32 field_0c[2];
    u16 field_14;
    u16 field_16;
    PTR32(void) field_18;
    u16 field_1c;
    u16 field_1e;
    u32 field_20[3];
    PTR32(void) field_2c;
    u32 field_30[15];
} QUERY;

typedef struct CALLBACK_HOLDER {
    u32 field_00[4];
    FPTR32(void, __fastcall, callback, (FROG *frog, ACTOR *actor, QUERY *q));   /* 0x10 */
} CALLBACK_HOLDER;

typedef struct LIMB_FLAGS {
    u32 field_00[2];
    u32 flags;   /* 0x08 */
} LIMB_FLAGS;

typedef struct MAP_LIST {
    u32 field_00[4];
    PTR32(MAP_OBJ) first;   /* 0x10 */
} MAP_LIST;

typedef struct MAP_CELL {
    u32 field_00[17];
    PTR32(MAP_LIST) list;   /* 0x44 */
} MAP_CELL;

typedef struct LEVEL_INFO {
    s32 floor_y;
    u32 field_04[9];
} LEVEL_INFO;

typedef struct PLAYER {
    u32 field_00[15];
    s32 active;             /* 0x3c */
    u32 field_40[5];
    MATRIX field_54;
    s32 field_74;
    s32 field_78;
    s32 field_7c;
    u32 field_80[42];
} PLAYER;

#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef struct LIMB {
    u32 field_00[5];
    PTR32(PTR32(u32)) field_14;
} LIMB;

#define HOLDER_MATRIX(h) (*(PTR32(MATRIX) *)(*(PTR32(u8) *)((u8 *)(h) + 8) + 0x10))

typedef struct HIT_QUERY {
    PTR32(s32) ids;
    s32 id_count;
    u32 max_hits;
} HIT_QUERY;

typedef struct HIT {
    PTR32(void) object;
    u32 is_frog;
    u32 field_08;
    s32 x;
    s32 y;
    s32 z;
    u32 field_18;
    u32 first_step;
} HIT;

#define MAX(a, b) ((a) > (b) ? (a) : (b))

void Func_447400(MATRIX *m, SVECTOR *in, VECTOR *out);
void GameAddObjectToViewports_430fb0(EFFECT *e);
void *CreateParticleEffect_404860(FROG *frog, s32 a, void *b);
s32 MRSNDPlaySound_44c290(s32 id, s16 *pos, s32 a, s32 b);
s32 __fastcall GetGridSquareHeight_43f1c0(void *p);
void Func_447860(MATRIX *m, MATRIX *out);
void CollideFrogWithFrogs_40bf80(FROG *frog);
s32 CollideFrogWithCollPrims_40b0f0(FROG *frog, ACTOR *actor, struct CALLBACK_HOLDER *holder);
void __fastcall FrogKill_408c50(FROG *frog, s32 mode, VECTOR *v);
EFFECT *MRCreate3DSprite_4540a0(MATRIX *m, s32 a, char *name);
void ReactFrogWithGridFlags_40b430(FROG *frog, u16 flags);
void __fastcall FrogLandedOnLand_407930(FROG *frog);
void __fastcall UpdateFrogPositionalInfo_4058d0(FROG *frog);
void ReactFrogWithForm_40b6d0(FROG *frog, MODEL_BOX *model, s16 *box, MAP_OBJ *obj, VECTOR *local, MATRIX *m);

#ifndef FROGGER_PORT   /* declared by the system headers */
void *memset(void *dst, int value, unsigned int size);
#endif

s32 MRCollisionCheck_456ba0(QUERY *q, s32 a, u32 flags, s32 b);
void ReactFrogWithCollPrim_40b210(FROG *frog, ACTOR *actor, struct CALLBACK_HOLDER *holder, QUERY *q);
void __fastcall SetFrogUserMode_405960(FROG *frog, s32 state);
int abs(int value);
void ProjectMatrixOntoWorldXZ_427bc0(void *src, MATRIX *out);
void Func_4478f0(void *dst, MATRIX *src);
void __fastcall FrogRequestAnimation_429160(FROG *frog, s32 a, s32 b, s32 c);
void Func_447c70(MATRIX *a, MATRIX *b, MATRIX *out);
void SnapFrogToMatrix_40c7b0(FROG *frog, MATRIX *m);
s32 SnapFrogRotationToMatrix_40c6b0(FROG *frog, MATRIX *out, MATRIX *target);
void SnapFrogToOtherFrog_40c850(FROG *frog, FROG *other, MATRIX *m);
void Func_439770(FROG *frog, FROG *other);
void __fastcall FrogCollectCheckPoint_408480(FROG *frog, MAP_OBJ *obj);
void __fastcall FrogReactToFallDistance_407a10(FROG *frog, s32 value, u16 flags);
s32 Func_446f60(u32 value);
void SetupCameraYRotation_41aec0(PLAYER *player);
s32 CheckFrogStackCollision_40c110(FROG *frog, FROG *other, MATRIX *target);
void Func_447480(MATRIX *m, SVECTOR *in, SVECTOR *out);
void Func_447000(VECTOR *in, VECTOR *out);
s32 ValidForm_40c260(s32 *list, s32 count, s32 value);
void Func_4472c0(VECTOR *a, VECTOR *b, VECTOR *out);
void WriteAxesAsMatrix_427b20(MATRIX *m, VECTOR *a, VECTOR *b, VECTOR *c);
void __fastcall UpdateFrogStackMaster_409430(FROG *frog, FROG *last);

extern PTR32(PTR32(GRID_ENTRY)) g_497028;
extern u32 g_475934;
extern u32 g_Game_map_theme_g_495118;
extern PTR32(COLL_ENTRY) g_4984d8[];
extern u32 g_part_list_count_494764;
extern MATRIX g_4985f0;
extern u32 g_46f2d8[]; /* holds pointers; the element type is a placeholder */
extern s32 g_496a00;
extern s16 g_496a08[3];
extern s32 g_496a10;
extern s32 g_496a14;
extern s32 g_496d30;
extern PTR32(MAP_CELL) g_497024;
extern PLAYER g_Cameras_497120[];
extern s16 g_Fade_top_left_pos_496988[3];
extern s16 g_Fade_bottom_right_pos_a_496908[3];
extern LEVEL_INFO g_47197c[];
extern u32 g_49830c;
extern u32 g_player_count_495180;
extern FROG g_players_498650[];
extern u32 g_multiplayer_494760;
extern s32 g_48cfa0[];
extern u32 g_Game_map_494768;
extern PTR32(FROG) g_current_object_4991a0;
extern MATRIX g_4ab6e0;
extern MATRIX g_4ab600;

/* FUNCTION 0x0040ab30 */
void CollideFrog_40ab30(FROG *frog)
{
    VECTOR v;
    s32 min_z;
    EFFECT *e;
    s32 max_z;
    s32 x;
    s32 gx;
    s32 x0;
    s32 max_x;
    s32 n;
    s32 x1;
    MAP_OBJ *own;
    VECTOR local;
    COLL_ENTRY *entry;
    SVECTOR rel;
    s16 *box;
    s32 gz;
    s32 z1;
    MATRIX *mat;
    MATRIX m;
    PTR32(LIMB_FLAGS) *limb;
    s32 min_x;
    s32 z0;
    HOLDER *holder;
    s32 z;
    MODEL_BOX *model;
    MAP_OBJ *obj;

    switch (frog->field_04) {
    case 0x108:
    case 2:
    case 4:
        return;
    case 3:
        if (g_Cameras_497120[frog->field_08].active == 0)
            return;
        break;
    }
    if (frog->flags & 8)
        return;
    if (frog->matrix->t[0] >= g_Fade_top_left_pos_496988[0] && frog->matrix->t[0] <= g_Fade_bottom_right_pos_a_496908[0]
        && frog->matrix->t[2] >= g_Fade_bottom_right_pos_a_496908[2] && frog->matrix->t[2] <= g_Fade_top_left_pos_496988[2]) {
        if ((frog->flags & 0x80) && frog->field_28 != 0
            && (n = GetGridSquareHeight_43f1c0(PTR_OF(void *, frog->field_28)), frog->matrix->t[1] > n)) {
            FrogLandedOnLand_407930(frog);
            UpdateFrogPositionalInfo_4058d0(frog);
            ReactFrogWithGridFlags_40b430(frog, (u16)*PTR_OF(u32 *, frog->field_28));
            return;
        }
        mat = frog->matrix;
        n = g_47197c[g_Game_map_theme_g_495118].floor_y;
        if (mat->t[1] > n) {
            mat->t[1] = n;
            frog->field_70 = 0;
            frog->field_74 = 0;
            frog->field_78 = 0;
            v.vx = 0;
            v.vz = 0;
            v.vy = 0x10000;
            FrogKill_408c50(frog, 8, &v);
            g_4985f0.m[2][2] = 0x1000;
            ((u32 *)&g_4985f0)[0] = 0x1000;
            ((u32 *)&g_4985f0)[1] = 0;
            ((u32 *)&g_4985f0)[2] = 0x1000;
            ((u32 *)&g_4985f0)[3] = 0;
            g_4985f0.t[0] = frog->matrix->t[0];
            g_4985f0.t[1] = frog->matrix->t[1];
            g_4985f0.t[2] = frog->matrix->t[2];
            e = MRCreate3DSprite_4540a0(&g_4985f0, 0x80, (char *)g_46f2d8);
            e->field_2c[6] |= 0x1000;
            e->field_2c[7] = 0xfff0;
            GameAddObjectToViewports_430fb0(e);
            if (frog->field_15c == NULL)
                frog->field_15c = CreateParticleEffect_404860(frog, 1, NULL);
            if (g_Game_map_theme_g_495118 == 8 || g_Game_map_theme_g_495118 == 1)
                MRSNDPlaySound_44c290(0xc, NULL, 0, 0);
            else
                MRSNDPlaySound_44c290(1, NULL, 0, 0);
            if (g_Game_map_theme_g_495118 == 5 || g_Game_map_theme_g_495118 == 9) {
                n = g_part_list_count_494764;
                limb = (PTR32(LIMB_FLAGS) *)frog->field_d0;
                while (n--)
                    (*limb++)->flags |= 2;
            }
        } else {
            own = PTR_OF(MAP_OBJ *, frog->field_12c[0]);
            gx = (frog->matrix->t[0] - g_496a08[0]) / g_496a14;
            gz = (frog->matrix->t[2] - g_496a08[2]) / g_496a00;
            x0 = (gx - 1 > 0) ? gx - 1 : 0;
            x1 = MIN(g_496a10 - 1, gx + 1);
            z1 = MIN(g_496d30 - 1, gz + 1);
            z0 = (gz - 1 > 0) ? gz - 1 : 0;
            for (z = z0; z <= z1; z++) {
                for (x = x0; x <= x1; x++) {
                    for (obj = g_497024[g_496a10 * z + x].list->first; obj != NULL; obj = obj->next) {
                        holder = obj->holder;
                        if (holder == NULL || (MAP_OBJ *)frog->field_ec == obj || own == obj || (obj->flags & 8))
                            continue;
                        entry = &g_4984d8[(obj->id & 0x9fff) >> 15][obj->id & 0x7fff];
                        rel.vx = (s16)frog->matrix->t[0] - (s16)holder->matrix->t[0];
                        rel.vy = (s16)frog->matrix->t[1] - (s16)holder->matrix->t[1];
                        rel.vz = (s16)frog->matrix->t[2] - (s16)holder->matrix->t[2];
                        if (rel.vy * rel.vy + rel.vz * rel.vz + rel.vx * rel.vx >= entry->radius2 + 400)
                            continue;
                        if (entry->flags & 1) {
                            if (((CALLBACK_HOLDER *)entry)->callback != NULL) {
                                ((CALLBACK_HOLDER *)entry)->callback(frog, (ACTOR *)holder, NULL);
                                goto done;
                            }
                        } else if (CollideFrogWithCollPrims_40b0f0(frog, (ACTOR *)holder, (CALLBACK_HOLDER *)entry) == 0) {
                            model = (MODEL_BOX *)g_497028[obj->model];
                            if (model->field_00 != 0) {
                                box = model->field_0c;
                                Func_447860(holder->matrix, &m);
                                Func_447400(&m, &rel, &local);
                                min_x = model->x;
                                max_x = model->width * 0x100 + min_x;
                                min_z = model->z;
                                max_z = model->depth * 0x100 + min_z;
                                if (local.vx > min_x && local.vx < max_x && local.vz > min_z && local.vz < max_z
                                    && local.vy >= box[1] && local.vy <= model->max_y)
                                    ReactFrogWithForm_40b6d0(frog, model, box, obj, &local, &m);
                            }
                        }
                    }
                }
            }
            obj = (MAP_OBJ *)frog->field_ec;
            if (obj != NULL && (holder = obj->holder) != NULL && (frog->flags & 2) && (frog->flags & 0x10)) {
                model = (MODEL_BOX *)g_497028[obj->model];
                box = model->field_0c;
                rel.vx = (s16)frog->matrix->t[0] - (s16)holder->matrix->t[0];
                rel.vy = (s16)frog->matrix->t[1] - (s16)holder->matrix->t[1];
                rel.vz = (s16)frog->matrix->t[2] - (s16)holder->matrix->t[2];
                Func_447860(holder->matrix, &m);
                Func_447400(&m, &rel, &local);
                if (frog->field_68 == 1) {
                    ReactFrogWithForm_40b6d0(frog, model, box, (MAP_OBJ *)frog->field_ec, &local, &m);
                    if (g_475934 == 0)
                        ((ACTOR *)holder)->flags |= 0x40 << frog->field_08;
                }
            }
done:
            CollideFrogWithFrogs_40bf80(frog);
        }
    } else {
        FrogKill_408c50(frog, 2, NULL);
        MRSNDPlaySound_44c290(0xd, NULL, 0, 0);
    }
}

/* FUNCTION 0x0040b0f0 */
s32 CollideFrogWithCollPrims_40b0f0(FROG *frog, ACTOR *actor, struct CALLBACK_HOLDER *holder)
{
    u16 id;
    QUERY q;
    u32 flags;

    if (frog->flags & 0x10000)
        return 0;
    id = actor->form->id;
    if (g_4984d8[(id & 0x9fff) >> 15][id & 0x7fff].flags & 1)
        return 0;
    memset(&q, 0, sizeof(q));
    q.field_04 = 1;
    q.field_08 = frog->field_ac;
    if (actor->field_34 != NULL) {
        q.field_14 = 1;
        q.field_18 = actor->field_34;
        q.field_1e = 0;
        if (actor->flags & 2) {
            if (actor->flags & 0x1000)
                flags = 0x4800;
            else
                flags = 0x44800;
        } else {
            flags = 0x4400;
        }
        if (MRCollisionCheck_456ba0(&q, 0x8a, flags, 0) == 1) {
            ReactFrogWithCollPrim_40b210(frog, actor, holder, &q);
            if (g_475934 == 0)
                actor->flags |= 0x40 << frog->field_08;
            return 1;
        }
    }
    return 0;
}

/* FUNCTION 0x0040b210 */
void ReactFrogWithCollPrim_40b210(FROG *frog, ACTOR *actor, CALLBACK_HOLDER *holder, QUERY *q)
{
    u16 id;
    VECTOR v;
    u16 type = *(u16 *)((u8 *)q->field_2c + 0x1e);
    u32 i;

    if (frog->field_15c != NULL) {
        *((u8 *)frog->field_15c + 0xb) |= 1;
        frog->field_15c = NULL;
    }
    switch (type) {
    case 0:
    case 1:
        id = actor->form->id;
        switch (g_4984d8[(id & 0x9fff) >> 15][id & 0x7fff].kind) {
        case 0:
            FrogKill_408c50(frog, 2, NULL);
            MRSNDPlaySound_44c290(0xd, NULL, 0, 0);
            if (g_49830c == 0) {
                frog->matrix->m[1][0] = 0;
                frog->matrix->m[1][1] = 0;
                frog->matrix->m[1][2] = 0;
                for (i = 0; i < g_part_list_count_494764; i++)
                    (*((LIMB *)frog->field_b0[i])->field_14)[8] = 0;
            }
            return;
        default:
            FrogKill_408c50(frog, 2, NULL);
            return;
        case 2:
            v.vx = 0;
            v.vy = 0x10000;
            v.vz = 0;
            FrogKill_408c50(frog, 8, &v);
            return;
        case 3:
            FrogKill_408c50(frog, 10, NULL);
            return;
        case 4:
            FrogKill_408c50(frog, 0xc, NULL);
            if (frog->field_150 != NULL)
                *(u16 *)((u8 *)frog->field_150 + 8) |= 4;
            return;
        case 5:
            FrogKill_408c50(frog, 0x17, NULL);
            return;
        case 6:
            FrogKill_408c50(frog, 0x1a, NULL);
            return;
        case 7:
            FrogKill_408c50(frog, 0x21, NULL);
            return;
        }
        break;
    case 2:
        SetFrogUserMode_405960(frog, 0x10c);
        return;
    case 3:
        if (holder->callback != NULL)
            holder->callback(frog, actor, q);
        break;
    }
}

/* FUNCTION 0x0040b430 */
void ReactFrogWithGridFlags_40b430(FROG *frog, u16 flags)
{
    VECTOR v;
    EFFECT *e;
    u32 n;
    PTR32(LIMB_FLAGS) *limb;

    if (!(flags & 1))
        return;
    if (flags & 0x800) {
        if (frog->field_15c != NULL) {
            *(u16 *)((u8 *)frog->field_15c + 0xa) |= 0x100;
            frog->field_15c = NULL;
        }
        if (frog->flags & 0x800)
            SetFrogUserMode_405960(frog, 0x10d);
    } else if (flags & 2) {
        if (frog->field_15c != NULL) {
            *(u16 *)((u8 *)frog->field_15c + 0xa) |= 0x100;
            frog->field_15c = NULL;
        }
    } else if (flags & 4) {
        if (g_Game_map_theme_g_495118 == 3) {
            FrogKill_408c50(frog, 0xc, NULL);
        } else {
            v.vx = 0;
            v.vy = 0x10000;
            v.vz = 0;
            FrogKill_408c50(frog, 8, &v);
        }
        MRSNDPlaySound_44c290(0xc, NULL, 0, 0);
    } else if (flags & 0x1000) {
        FrogKill_408c50(frog, 0x17, NULL);
        MRSNDPlaySound_44c290(0x11, NULL, 0, 0);
    } else if (flags & 8) {
        v.vx = 0;
        v.vy = 0x10000;
        v.vz = 0;
        FrogKill_408c50(frog, 8, &v);
        g_4985f0.m[2][2] = 0x1000;
        ((u32 *)&g_4985f0)[0] = 0x1000;
        ((u32 *)&g_4985f0)[1] = 0;
        ((u32 *)&g_4985f0)[2] = 0x1000;
        ((u32 *)&g_4985f0)[3] = 0;
        g_4985f0.t[0] = frog->matrix->t[0];
        g_4985f0.t[1] = frog->matrix->t[1];
        g_4985f0.t[2] = frog->matrix->t[2];
        e = MRCreate3DSprite_4540a0(&g_4985f0, 0x80, (char *)g_46f2d8);
        e->field_2c[6] |= 0x1000;
        e->field_2c[7] = 0xfff0;
        GameAddObjectToViewports_430fb0(e);
        if (frog->field_15c == NULL)
            frog->field_15c = CreateParticleEffect_404860(frog, 1, NULL);
        MRSNDPlaySound_44c290(2, NULL, 0, 0);
        if (g_Game_map_theme_g_495118 == 5 || g_Game_map_theme_g_495118 == 9) {
            n = g_part_list_count_494764;
            limb = (PTR32(LIMB_FLAGS) *)frog->field_d0;
            while (n--)
                (*limb++)->flags |= 2;
        }
    } else if (flags & 0x10) {
        SetFrogUserMode_405960(frog, 0x102);
    } else if (flags & 0x400) {
        SetFrogUserMode_405960(frog, 0x10b);
    } else if (flags & 0x80) {
        SetFrogUserMode_405960(frog, 0x106);
    } else if (flags & 0x20) {
        if (frog->field_15c != NULL) {
            *(u16 *)((u8 *)frog->field_15c + 0xa) |= 0x100;
            frog->field_15c = NULL;
        }
        SetFrogUserMode_405960(frog, 0x10c);
    }
}

/* FUNCTION 0x0040b6d0 */
void ReactFrogWithForm_40b6d0(FROG *frog, MODEL_BOX *model, s16 *box, MAP_OBJ *obj, VECTOR *local, MATRIX *m)
{
    u32 index = frog->field_08;
    HOLDER *holder = obj->holder;
    PLAYER *player = &g_Cameras_497120[index];
    u16 id = obj->id;
    s32 moved;
    u32 state;
    FROG *other;
    COLL_ENTRY *entry = &g_4984d8[(id & 0x9fff) >> 15][id & 0x7fff];
    s32 dx = local->vx - model->x;
    s32 gx = dx >> 8;
    s32 gz = (local->vz - model->z) >> 8;
    s32 cell = (model->width * gz + gx) * 2;
    u16 flags = *(u16 *)(*(PTR32(u8) *)(box + 2) + cell);
    s32 height;
    s32 b;
    s32 a;
    s32 n;
    s32 steps;
    SVECTOR sv;
    VECTOR v;
    MATRIX m1;
    MATRIX m2;

    switch (*(u16 *)box) {
    case 0:
        height = box[1];
        break;
    case 1:
        height = *(s16 *)(*(PTR32(u8) *)(box + 4) + cell);
        break;
    default:
        height = 0;
        break;
    }
    if (!(flags & 1))
        return;
    if (flags & 0x40) {
        state = frog->field_04;
        if (state != 0 && state != 0x102 && state != 0x106 && state != 0x10b && !(frog->flags & 0x40))
            return;
        if (frog->field_ec != NULL && frog->field_ec != obj && !(frog->flags & 4)) {
            ProjectMatrixOntoWorldXZ_427bc0(HOLDER_MATRIX(frog->field_ec), &m1);
            Func_4478f0(&player->field_54, &m1);
            frog->field_ec = NULL;
        }
        FrogCollectCheckPoint_408480(frog, obj);
        goto done;
    }
    if (flags & 2) {
        a = holder->matrix->m[0][2];
        b = holder->matrix->m[2][2];
        if (a * a + b * b < 0x310000)
            return;
        other = g_players_498650;
        n = g_player_count_495180;
        while (n--) {
            if (frog != other && other->field_ec != NULL && other->field_ec == obj && other->field_04 != 8
                && other->field_104 == gx && other->field_108 == gz) {
                if (g_multiplayer_494760 != 0) {
                    if (other->field_2bc != 0)
                        return;
                    if (frog->field_04 == 1) {
                        Func_439770(frog, other);
                        return;
                    }
                    if (g_48cfa0[other->field_08] < g_48cfa0[index]) {
                        Func_439770(frog, other);
                        return;
                    }
                    return;
                }
                Func_447860(other->matrix, &m1);
                SnapFrogToOtherFrog_40c850(frog, other, &m1);
                return;
            }
            other++;
        }
        if ((frog->flags & 2) && (frog->flags & 0x10))
            goto done;
        if (!(flags & 0x100)) {
            FrogReactToFallDistance_407a10(frog, frog->matrix->t[1] - frog->field_4c, flags);
        } else {
            frog->field_04 = 0;
            FrogRequestAnimation_429160(frog, 0xe, 0, 0);
        }
        frog->field_104 = gx;
        frog->field_108 = gz;
        frog->field_f0 = local->vx << 16;
        frog->field_f4 = height << 16;
        frog->field_f8 = local->vz << 16;
        frog->field_80 = (s16)local->vx;
        frog->field_82 = (s16)height;
        frog->field_84 = (s16)local->vz;
        moved = 0;
        if (!(entry->flags & 0x40) || (model->width - 1) * 0x80 < local->vx || (1 - model->width) * 0x80 > local->vx) {
            frog->field_80 = (s16)gx * 0x100 + model->x + 0x80;
            moved = 1;
        }
        if (!(entry->flags & 0x80) || (model->depth - 1) * 0x80 < local->vz || (1 - model->depth) * 0x80 > local->vz) {
            frog->field_84 = (s16)gz * 0x100 + model->z + 0x80;
            moved = 1;
        }
        if (moved == 1) {
            if (abs(frog->field_80 - local->vx) < 0x60 && abs(frog->field_84 - local->vz) < 0x60)
                FrogRequestAnimation_429160(frog, 0xe, 0, 0);
            else
                FrogRequestAnimation_429160(frog, 5, 0, 0);
            sv.vx = frog->field_80 - (s16)((s32)frog->field_f0 >> 16);
            sv.vy = frog->field_82 - (s16)((s32)frog->field_f4 >> 16);
            sv.vz = frog->field_84 - (s16)((s32)frog->field_f8 >> 16);
            steps = Func_446f60(sv.vx * sv.vx + sv.vy * sv.vy + sv.vz * sv.vz) / 15 + 1;
            frog->field_04 = 5;
            frog->field_68 = steps;
            frog->field_70 = (sv.vx << 16) / steps;
            frog->field_74 = (sv.vy << 16) / steps;
            frog->field_78 = (sv.vz << 16) / steps;
            sv.vx = (s16)((s32)frog->field_f0 >> 16);
            sv.vy = (s16)((s32)frog->field_f4 >> 16);
            sv.vz = (s16)((s32)frog->field_f8 >> 16);
            Func_447400(holder->matrix, &sv, &v);
            frog->field_30[0] = (holder->matrix->t[0] + v.vx) << 16;
            frog->field_30[1] = (holder->matrix->t[1] + v.vy) << 16;
            frog->field_30[2] = (holder->matrix->t[2] + v.vz) << 16;
        }
        UpdateFrogPositionalInfo_4058d0(frog);
        frog->field_4c = frog->field_2c = frog->matrix->t[1];
        if (!(entry->flags & 2)) {
            frog->field_2b8 = frog->field_0c;
            frog->field_0c = SnapFrogRotationToMatrix_40c6b0(frog, holder->matrix, m);
        } else {
            SnapFrogToMatrix_40c7b0(frog, holder->matrix);
        }
        if (!(entry->flags & 4)) {
            sv.vx = player->field_74;
            sv.vy = player->field_78;
            sv.vz = player->field_7c;
            Func_447400(m, &sv, &v);
            if (abs(v.vz) > abs(v.vx)) {
                if (v.vz > 0)
                    frog->field_100 = 0;
                else
                    frog->field_100 = 2;
            } else {
                frog->field_100 = 1;
                if (v.vx <= 0)
                    frog->field_100 = 3;
            }
        }
        frog->flags &= 0xfffebe0d;
        frog->flags |= 4;
        Func_447c70(frog->matrix, m, &frog->field_10c);
        ProjectMatrixOntoWorldXZ_427bc0(&frog->field_10c, &frog->field_10c);
        if (frog->field_ec != NULL) {
            if (frog->field_ec != obj) {
                ProjectMatrixOntoWorldXZ_427bc0(HOLDER_MATRIX(frog->field_ec), &m1);
                Func_4478f0(&player->field_54, &m1);
                ProjectMatrixOntoWorldXZ_427bc0(obj->holder->matrix, &m1);
                Func_447860(&m1, &m2);
                Func_4478f0(&player->field_54, &m2);
            }
        } else {
            ProjectMatrixOntoWorldXZ_427bc0(obj->holder->matrix, &m1);
            Func_447860(&m1, &m2);
            Func_4478f0(&player->field_54, &m2);
        }
        if (!(entry->flags & 2))
            SetupCameraYRotation_41aec0(player);
        frog->field_ec = obj;
        ((ACTOR *)holder)->flags |= 4 << frog->field_08;
    } else if (flags & 0x1000) {
            FrogKill_408c50(frog, 0x17, NULL);
        } else if (flags & 4) {
            switch (entry->kind) {
            case 0:
                FrogKill_408c50(frog, 2, NULL);
                break;
            default:
                FrogKill_408c50(frog, 2, NULL);
                break;
            case 2:
                v.vx = 0;
                v.vy = 0x10000;
                v.vz = 0;
                FrogKill_408c50(frog, 8, &v);
                break;
            case 3:
                FrogKill_408c50(frog, 10, NULL);
                break;
            case 4:
                if (g_Game_map_494768 == 2)
                    FrogKill_408c50(frog, 0xc, (VECTOR *)&frog->field_70);
                else
                    FrogKill_408c50(frog, 0xc, NULL);
                if (frog->field_150 != NULL)
                    *(u16 *)((u8 *)frog->field_150 + 8) |= 4;
                break;
            case 5:
                FrogKill_408c50(frog, 0x17, NULL);
                break;
            case 6:
                FrogKill_408c50(frog, 0x1a, NULL);
                break;
            case 7:
                FrogKill_408c50(frog, 0x21, NULL);
                break;
            }
        } else if (!(flags & 0x10) && (flags & 0x20)) {
            frog->field_12c[0] = ADDR32(obj);
            if (obj->holder != NULL) {
                frog->field_30[0] = obj->holder->matrix->t[0] << 16;
                frog->field_30[2] = obj->holder->matrix->t[2] << 16;
                UpdateFrogPositionalInfo_4058d0(frog);
            }
            SetFrogUserMode_405960(frog, 0x10c);
        }
done:
    if (g_475934 == 0)
        ((ACTOR *)holder)->flags |= 0x40 << frog->field_08;
}

/* FUNCTION 0x0040bf80 */
void CollideFrogWithFrogs_40bf80(FROG *frog)
{
    FROG *other;
    s32 n;
    u32 state;
    MATRIX m;

    if (g_multiplayer_494760 != 0) {
        if (g_current_object_4991a0 == frog && frog->field_28c == NULL && frog->field_288 == NULL) {
            other = g_players_498650;
            n = g_player_count_495180;
            while (n--) {
                if (other != frog) {
                    state = other->field_2bc;
                    if (state != 1 && state != 2 && state != 8) {
                        Func_447860(other->matrix, &m);
                        if (CheckFrogStackCollision_40c110(frog, other, &m) == 1 && other->field_2bc == 0
                            && (frog->field_04 == 1 || g_48cfa0[other->field_08] < g_48cfa0[frog->field_08]))
                            Func_439770(frog, other);
                    }
                }
                other++;
            }
        }
    } else if (frog->field_28c == NULL && frog->field_288 == NULL) {
        other = g_players_498650;
        n = g_player_count_495180;
        while (n--) {
            if (other != frog && frog->field_04 == 1) {
                state = other->field_04;
                if (state != 1 && state != 2 && state != 8 && !(other->flags & 8)) {
                    Func_447860(other->matrix, &m);
                    if (CheckFrogStackCollision_40c110(frog, other, &m) == 1) {
                        SnapFrogToOtherFrog_40c850(frog, other, &m);
                        return;
                    }
                }
            }
            other++;
        }
    }
}

/* FUNCTION 0x0040c110 */
s32 CheckFrogStackCollision_40c110(FROG *frog, FROG *other, MATRIX *target)
{
    VECTOR pos;
    VECTOR dir;
    SVECTOR rel;
    SVECTOR vel;

    rel.vx = (s16)frog->matrix->t[0] - (s16)other->matrix->t[0];
    rel.vy = (s16)frog->matrix->t[1] - (s16)other->matrix->t[1];
    rel.vz = (s16)frog->matrix->t[2] - (s16)other->matrix->t[2];
    Func_447400(target, &rel, &pos);
    if (abs(pos.vy) <= 0xd2 && abs(pos.vx) < 0x40 && abs(pos.vz) < 0x40) {
        if (frog->field_ec == NULL || (frog->flags & 0x40)) {
            vel.vx = (s16)(frog->field_70 >> 16);
            vel.vy = (s16)(frog->field_74 >> 16);
            vel.vz = (s16)(frog->field_78 >> 16);
        } else {
            rel.vx = (s16)(frog->field_70 >> 16);
            rel.vy = (s16)(frog->field_74 >> 16);
            rel.vz = (s16)(frog->field_78 >> 16);
            Func_447480(*(PTR32(MATRIX) *)(*(PTR32(u8) *)((u8 *)frog->field_ec + 8) + 0x10), &rel, &vel);
        }
        Func_447400(target, &vel, &dir);
        if (dir.vz * pos.vz + dir.vx * pos.vx + dir.vy * pos.vy <= 0)
            return 1;
    }
    return 0;
}

/* FUNCTION 0x0040c260 */
s32 ValidForm_40c260(s32 *list, s32 count, s32 value)
{
    while (count--) {
        if (*list++ == value)
            return 1;
    }
    return 0;
}

/* FUNCTION 0x0040c290 */
u32 VisibilityCollisionCheck_40c290(MATRIX *start, VECTOR *dir, HIT_QUERY *query, HIT *hits)
{
    s32 gx;
    VECTOR pos;
    s32 max_z;
    s32 min_x;
    MAP_OBJ *obj;
    s32 max_x;
    HIT *hit = hits;
    MATRIX m;
    GRID_ENTRY *model;
    VECTOR local;
    HOLDER *holder;
    s32 min_z;
    VECTOR step;
    s32 i;
    u32 count = 0;
    s32 steps;
    VECTOR end;
    VECTOR diff;
    s32 gz;
    FROG *frog;
    COLL_ENTRY *entry;
    s32 total;
    SVECTOR rel;

    pos.vx = start->t[0];
    pos.vy = start->t[1];
    pos.vz = start->t[2];
    end.vx = dir->vx + start->t[0];
    end.vy = dir->vy + start->t[1];
    end.vz = dir->vz + start->t[2];
    Func_447000(dir, &step);
    steps = MAX(abs(end.vx - start->t[0]) >> 4, abs(end.vy - start->t[1]) >> 4);
    total = MAX(steps, abs(end.vz - start->t[2]) >> 4);
    steps = total;
    while (steps--) {
        pos.vx += (step.vx << 4) >> 12;
        pos.vy += (step.vy << 4) >> 12;
        pos.vz += (step.vz << 4) >> 12;
        gx = (pos.vx - g_496a08[0]) / g_496a14;
        gz = (pos.vz - g_496a08[2]) / g_496a00;
        if (gx < 0 || gx > g_496a10 - 1 || gz < 0 || gz > g_496d30 - 1)
            return count;
        for (i = 0, frog = g_players_498650; i < 4; i++) {
            if (frog->flags & 1) {
                diff.vx = frog->matrix->t[0] - pos.vx;
                diff.vy = frog->matrix->t[1] - pos.vy;
                diff.vz = frog->matrix->t[2] - pos.vz;
                if (diff.vy * diff.vy + diff.vz * diff.vz + diff.vx * diff.vx <= 10000) {
                    hit->x = pos.vx;
                    hit->y = pos.vy;
                    hit->z = pos.vz;
                    count++;
                    hit->object = frog;
                    hit->is_frog = 1;
                    if (count >= query->max_hits)
                        return count;
                    hit++;
                }
            }
            frog++;
        }
        for (obj = g_497024[gz * g_496a10 + gx].list->first; obj != NULL; obj = obj->next) {
            holder = obj->holder;
            if (holder != NULL && ValidForm_40c260(query->ids, query->id_count, obj->id) && !(obj->flags & 8)) {
                entry = &g_4984d8[(obj->id & 0x9fff) >> 15][obj->id & 0x7fff];
                model = g_497028[obj->model];
                rel.vx = (s16)pos.vx - (s16)holder->matrix->t[0];
                rel.vy = (s16)pos.vy - (s16)holder->matrix->t[1];
                rel.vz = (s16)pos.vz - (s16)holder->matrix->t[2];
                if (rel.vy * rel.vy + rel.vz * rel.vz + rel.vx * rel.vx < entry->radius2 + 400 && model->field_00 != 0) {
                    Func_447860(holder->matrix, &m);
                    Func_447400(&m, &rel, &local);
                    min_x = model->x;
                    max_x = model->width * 0x100 + min_x;
                    min_z = model->z;
                    max_z = model->depth * 0x100 + min_z;
                    if (local.vx >= min_x && local.vx <= max_x && local.vz >= min_z && local.vz <= max_z) {
                        hit->x = pos.vx;
                        hit->y = pos.vy;
                        hit->z = pos.vz;
                        hit->object = obj;
                        hit->is_frog = 0;
                        hit->first_step = 1;
                        if (total != steps)
                            hit->first_step = 0;
                        count++;
                        if (count >= query->max_hits)
                            return count;
                        hit++;
                    }
                }
            }
        }
    }
    return count;
}

/* FUNCTION 0x0040c6b0 */
s32 SnapFrogRotationToMatrix_40c6b0(FROG *frog, MATRIX *out, MATRIX *target)
{
    MATRIX *fm = frog->matrix;
    SVECTOR dir;
    VECTOR v;
    s32 c;
    s32 s;
    s32 result;

    dir.vx = fm->m[0][2];
    dir.vy = fm->m[1][2];
    dir.vz = fm->m[2][2];
    Func_447400(target, &dir, &v);
    v.vy = 0;
    Func_447000(&v, &v);
    if (abs(v.vx) < abs(v.vz)) {
        if (v.vz > 0) {
            c = 0x1000;
            s = 0;
            result = 0;
        } else {
            c = -0x1000;
            s = 0;
            result = 2;
        }
    } else if (v.vx > 0) {
        c = 0;
        s = 0x1000;
        result = 1;
    } else {
        c = 0;
        s = -0x1000;
        result = 3;
    }
    g_4ab6e0.m[0][0] = c;
    g_4ab6e0.m[0][2] = s;
    g_4ab6e0.m[2][0] = -s;
    g_4ab6e0.m[2][2] = c;
    Func_447c70(&g_4ab6e0, out, frog->matrix);
    return result;
}

/* FUNCTION 0x0040c7b0 */
void SnapFrogToMatrix_40c7b0(FROG *frog, MATRIX *m)
{
    VECTOR a;
    VECTOR up;
    VECTOR b;

    a.vx = frog->matrix->m[0][2];
    a.vy = 0;
    a.vz = frog->matrix->m[2][2];
    up.vx = m->m[0][1];
    up.vy = m->m[1][1];
    up.vz = m->m[2][1];
    Func_447000(&a, &a);
    Func_4472c0(&up, &a, &b);
    Func_447000(&b, &b);
    WriteAxesAsMatrix_427b20(frog->matrix, &b, &up, &a);
}

/* Unused names: they keep the next functions identical. */
typedef char pad_40c850_0[1], pad_40c850_1[1];

/* FUNCTION 0x0040c850 */
void SnapFrogToOtherFrog_40c850(FROG *frog, FROG *other, MATRIX *m)
{
    PLAYER *player = &g_Cameras_497120[frog->field_08];
    FROG *p;
    u16 id;
    COLL_ENTRY *entry;
    SVECTOR sv;
    VECTOR v;
    MATRIX m1;
    MATRIX m2;
    MATRIX m3;

    while (other->field_288 != NULL)
        other = other->field_288;
    frog->field_28c = other;
    other->field_288 = frog;
    frog->flags &= 0xfffebe09;
    if (frog->field_ec != NULL) {
        ProjectMatrixOntoWorldXZ_427bc0(HOLDER_MATRIX(frog->field_ec), &g_4ab600);
        Func_4478f0(&player->field_54, &g_4ab600);
        frog->field_ec = NULL;
        frog->flags &= ~4;
    }
    if (other->flags & 4) {
        id = *(u16 *)((u8 *)other->field_ec + 4);
        entry = &g_4984d8[(id & 0x9fff) >> 15][id & 0x7fff];
        Func_447860(HOLDER_MATRIX(other->field_ec), &m3);
        if (!(entry->flags & 2)) {
            frog->field_2b8 = frog->field_0c;
            frog->field_0c = SnapFrogRotationToMatrix_40c6b0(frog, HOLDER_MATRIX(other->field_ec), &m3);
        }
        if (!(entry->flags & 4)) {
            sv.vx = player->field_74;
            sv.vy = player->field_78;
            sv.vz = player->field_7c;
            Func_447400(&m3, &sv, &v);
            if (v.vz >= 0x800)
                frog->field_100 = 0;
            else if (v.vz < -0x800)
                frog->field_100 = 2;
            else if (v.vx >= 0x800)
                frog->field_100 = 1;
            else
                frog->field_100 = 3;
        }
    } else if (g_multiplayer_494760 == 0) {
        SnapFrogRotationToMatrix_40c6b0(frog, other->matrix, m);
    }
    Func_447c70(frog->matrix, m, &frog->field_290);
    if (other->flags & 4) {
        frog->flags |= 4;
        frog->field_f0 = other->field_f0;
        frog->field_f4 = other->field_f4;
        frog->field_f8 = other->field_f8;
        frog->field_104 = other->field_104;
        frog->field_108 = other->field_108;
        Func_447c70(&frog->field_290, &other->field_10c, &frog->field_10c);
        if (frog->field_ec != NULL) {
            if (other->field_ec != frog->field_ec) {
                ProjectMatrixOntoWorldXZ_427bc0(HOLDER_MATRIX(frog->field_ec), &m1);
                Func_4478f0(&player->field_54, &m1);
                ProjectMatrixOntoWorldXZ_427bc0(HOLDER_MATRIX(other->field_ec), &m1);
                Func_447860(&m1, &m2);
                Func_4478f0(&player->field_54, &m2);
            }
        } else {
            ProjectMatrixOntoWorldXZ_427bc0(HOLDER_MATRIX(other->field_ec), &m1);
            Func_447860(&m1, &m2);
            Func_4478f0(&player->field_54, &m2);
        }
        frog->field_ec = other->field_ec;
    }
    if (g_multiplayer_494760 == 0 || (frog == g_current_object_4991a0 && frog->field_04 != 2 && frog->field_04 != 8))
        frog->field_04 = 7;
    frog->field_4c = frog->field_2c = frog->matrix->t[1];
    for (p = other; p->field_28c != NULL; p = p->field_28c)
        ;
    p->field_2b0 = 7;
    UpdateFrogStackMaster_409430(other, p);
    MRSNDPlaySound_44c290(0x1d, NULL, 0, 0);
}

/* ---- Variables ---- */
#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u40ab30.h"
u32 g_46f2d8[34] = {
#include "46f2d8.h"
};
u32 g_46f360[32] = {
#include "46f360.h"
};
u32 g_46f3e0[8] = {
#include "46f3e0.h"
};
u32 g_46f400[20] = {
#include "46f400.h"
};
u32 g_46f450[8] = {
#include "46f450.h"
};
u32 g_46f470[20] = {
#include "46f470.h"
};
u32 g_46f4c0[8] = {
#include "46f4c0.h"
};
u32 g_46f4e0[14] = {
#include "46f4e0.h"
};
u32 g_46f518[4] = {
#include "46f518.h"
};
u32 g_46f528[14] = {
#include "46f528.h"
};
u32 g_46f560[8] = {
#include "46f560.h"
};
u32 g_46f580[16] = {
#include "46f580.h"
};
u32 g_46f5c0[16] = {
#include "46f5c0.h"
};
u32 g_46f600[8] = {
#include "46f600.h"
};
u32 g_46f620[12] = {
#include "46f620.h"
};
u32 g_46f650[12] = {
#include "46f650.h"
};
u32 g_46f680[8] = {
#include "46f680.h"
};
u32 g_46f6a0[20] = {
#include "46f6a0.h"
};
u32 g_46f6f0[8] = {
#include "46f6f0.h"
};
#endif
