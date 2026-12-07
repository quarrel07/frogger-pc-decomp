/* FROGGER.EXE, functions 0x429630 to 0x42a2f0. */
#include <stddef.h>
#include "frogger.h"
#pragma intrinsic(abs)

void __fastcall ENTSTRCreateStationaryMOF_42a610(u8 *obj);
void __fastcall PlayMovingSound_40e770(u8 *obj, s32 a, s32 b, s32 c);
u8 *__cdecl MRCreatePgen_44fb80(void *def, void *pos, s32 a, void *b);
void __cdecl GameAddObjectToViewportsStoreInstances_430ff0(u8 *o, void *p);
extern u32 g_player_count_495180;

extern s32 g_496990;
extern u8 g_475dc0[];
extern u8 g_475df0[];

/* FUNCTION 0x00429630 */
void __fastcall ENTSTRForCreateHive_429630(u8 *obj)
{
    u8 *s;
    ENTSTRCreateStationaryMOF_42a610(obj);
    s = *(PTR32(u8) *)(obj + 0x4c);
    *(u16 *)(s + 0x6c) = 0;
    *(PTR32(u8) *)(s + 4) = 0;
    if (*(s32 *)(obj + 0x54) == 0)
        PlayMovingSound_40e770(obj, 0x40, 0x200, 0x400);
    g_496990 = 0;
    if (g_player_count_495180 > 1)
        *(PTR32(u8) *)(s + 4) = MRCreatePgen_44fb80(g_475df0, s + 0x24, 0x80, 0);
    else
        *(PTR32(u8) *)(s + 4) = MRCreatePgen_44fb80(g_475dc0, s + 0x24, 0x80, 0);
    *(PTR32(u8) *)(*(PTR32(u8) *)(*(PTR32(u8) *)(s + 4) + 0x2c) + 0x38) = s;
    *(u16 *)(*(PTR32(u8) *)(s + 4) + 0xa) |= 0x40;
    GameAddObjectToViewportsStoreInstances_430ff0(*(PTR32(u8) *)(s + 4), s + 8);
}

int __cdecl abs(int);
int __cdecl rand(void);

s32 __cdecl Func_446ee0(s32 angle);

/* A rotation matrix with a translation (as on the PlayStation). */
typedef struct MATRIX {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
/* A vector of words, as on the PlayStation. As a union, its members stay in memory with VC 4.2: 0x4296c0 needs
   that. Nothing else shows that the original had a union. */
typedef union VECTOR {
    struct {
        s32 vx;
        s32 vy;
        s32 vz;
        s32 pad;
    };
    s32 v[4];
} VECTOR;
typedef struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

/* Player record (0x2d4 bytes). */
typedef struct PLAYER {
    u32 flags;
    s32 field_04;
    u32 field_08[0x20];
    PTR32(MATRIX) mat;      /* +0x88 */
    u32 field_8c[0x92];
} PLAYER;

/* The parts of the objects at 0x429630 that the code reads. */
typedef struct CHASE_OBJECT {
    u16 field_00[5];
    u16 flags;              /* +0x0a */
} CHASE_OBJECT;
typedef struct CHASE_SOUND {
    u32 field_00[3];
    PTR32(s32) pos;         /* +0x0c */
    u32 field_10[5];
    s32 id;                 /* +0x24 */
} CHASE_SOUND;
typedef struct CHASE_DEF {
    u32 field_00[8];
    s32 range;              /* +0x20 */
    s32 speed;
} CHASE_DEF;

/* State block: the chasing thing, with three points circling it. */
typedef struct CHASE_STATE {
    PTR32(PLAYER) target;
    PTR32(CHASE_OBJECT) object;
    u32 field_08[5];
    s32 speed;              /* +0x1c */
    u32 timer;
    MATRIX mat;             /* +0x24 */
    SVECTOR pos[3];         /* +0x44 */
    s32 ang[3];             /* +0x5c */
    u32 field_68;
    u16 state;              /* +0x6c */
} CHASE_STATE;
typedef struct CHASER {
    u32 field_00[2];
    PTR32(u8) mapent;       /* +0x08 */
    u32 field_0c;
    PTR32(MATRIX) mat;      /* +0x10 */
    u32 field_14[14];
    PTR32(CHASE_STATE) state; /* +0x4c */
    u32 field_50;
    PTR32(CHASE_SOUND) sound; /* +0x54 */
} CHASER;

s32 __cdecl Func_446f00(s32 angle);

void __cdecl Func_447000(VECTOR *in, VECTOR *out);

extern s32 g_MRFrame_number_l_49aa98;
void __cdecl MRSNDPitchBend_44c5d0(s32 id, s32 v);

void __fastcall FrogKill_408c50(u32 *obj, s32 a, s32 b);

extern s32 g_48acb4;
extern s32 g_48acb8;

/* A map grid cell: polygon count and first polygon index. */
typedef struct MAP_CELL {
    u8 count;
    u8 field_1;
    u16 poly;               /* +0x2 */
} MAP_CELL;
typedef struct MAP_POLY {
    u32 flags;
    PTR32(u16) verts;             /* +0x4 */
} MAP_POLY;
extern PTR32(MAP_POLY) g_48ac9c;
extern s32 g_origin_x_48aca4;
extern s32 g_origin_z_48aca0;
extern PLAYER g_players_498650[];

void __cdecl MRSNDPlaySound_44c290(s32 id, s16 *pos, s32 a, s32 b);
MAP_CELL *__fastcall GetGridStack_43f080(s32 x, s32 z);
s32 __fastcall GetGridSquareHeight_43f1c0(MAP_POLY *p);

s32 __cdecl Func_446f60(s32 n);
s32 __cdecl VisibilityCollisionCheck_40c290(void *a, VECTOR *v, void *b, void *c);
struct ENTITY;
void __fastcall ENTSTRHiveResetSwarm_42a2f0(struct ENTITY *a, struct ENTITY *b);
extern u32 g_4770b0[]; /* holds pointers; the element type is a placeholder */
typedef struct HIT {            /* as in u40ab30.c */
    PTR32(void) object;
    u32 is_frog;
    u32 field_08;
    s32 x;
    s32 y;
    s32 z;
    u32 field_18;
    u32 first_step;
} HIT;
extern HIT g_4969a0[3];         /* the query at 0x4770b0 allows 3 hits */

/* FUNCTION 0x004296c0 */
void __fastcall ENTSTRForUpdateHive_4296c0(CHASER *obj)
{
    CHASE_DEF *g = (CHASE_DEF *)(obj->mapent + 0x18);
    s32 n;
    s32 n1;
    s32 dist;
    s32 id;
    CHASE_STATE *s = obj->state;
    s32 i;
    s32 vol;
    s32 z;
    s32 k;
    PLAYER *p;
    s32 x;
    u32 pm;
    PLAYER *p1;
    VECTOR d;
    VECTOR v;
    VECTOR out;
    s32 j;
    PLAYER *pl = s->target;
    s32 l;
    MAP_CELL *cell;
    switch (s->state) {
    case 0:
        p = g_players_498650;
        n = 4;
        while (n--) {
            if ((p->flags & 1) && (p->flags & 0x800) && p->field_04 != 8) {
                d.vx = obj->mat->t[0] - p->mat->t[0];
                d.vy = obj->mat->t[1] - p->mat->t[1];
                d.vz = obj->mat->t[2] - p->mat->t[2];
                dist = Func_446f60(d.vx * d.vx + d.vy * d.vy + d.vz * d.vz);
                if (dist < g->range) {
                    s->target = p;
                    s->speed = 0;
                    ((u32 *)&s->mat)[0] = ((u32 *)obj->mat)[0];
                    ((u32 *)&s->mat)[1] = ((u32 *)obj->mat)[1];
                    ((u32 *)&s->mat)[2] = ((u32 *)obj->mat)[2];
                    ((u32 *)&s->mat)[3] = ((u32 *)obj->mat)[3];
                    s->mat.m[2][2] = obj->mat->m[2][2];
                    s->mat.t[0] = obj->mat->t[0];
                    s->mat.t[1] = obj->mat->t[1];
                    s->mat.t[2] = obj->mat->t[2];
                    for (i = 0; i < 3; i++)
                        s->ang[i] = i * 0x500;
                    s->state = 1;
                    g_496990++;
                    if (obj->sound)
                        obj->sound->pos = s->mat.t;
                }
            }
            p++;
        }
        break;
    case 1:
        if (pl->field_04 == 2 || pl->field_04 == 4 || pl->field_04 == 8) {
            s->state = 3;
            return;
        }
        if (s->speed < g->speed)
            s->speed += 0x80;
        v.vx = pl->mat->t[0] - s->mat.t[0];
        v.vy = pl->mat->t[1] - s->mat.t[1];
        v.vz = pl->mat->t[2] - s->mat.t[2];
        v.vy = 0;
        Func_447000(&v, &out);
        s->mat.m[0][2] = out.vx;
        s->mat.m[1][2] = out.vy;
        s->mat.m[2][2] = out.vz;
        s->mat.t[0] += ((s->speed >> 8) * out.vx) >> 12;
        s->mat.t[2] += ((s->speed >> 8) * out.vz) >> 12;
        x = (s->mat.t[0] - g_origin_x_48aca4) >> 8;
        z = (s->mat.t[2] - g_origin_z_48aca0) >> 8;
        if (x >= 0 && g_48acb4 > x && z >= 0 && g_48acb8 > z) {
            cell = GetGridStack_43f080(x, z);
            s->mat.t[1] = GetGridSquareHeight_43f1c0(&g_48ac9c[cell->poly + cell->count - 1]);
        }
        for (j = 0; j < 3; j++) {
            s->pos[j].vx = (Func_446f00(s->ang[j]) >> 7) + s->mat.t[0];
            s->pos[j].vy = s->mat.t[1] - j * 0x40;
            s->pos[j].vz = (Func_446ee0(s->ang[j]) >> 7) + s->mat.t[2];
            s->ang[j] += 0x200;
        }
        p1 = g_players_498650;
        n1 = 4;
        while (n1--) {
            if ((p1->flags & 1) && p1->field_04 != 8) {
                d.vx = p1->mat->t[0] - s->mat.t[0];
                d.vy = p1->mat->t[1] - s->mat.t[1];
                d.vz = p1->mat->t[2] - s->mat.t[2];
                if (d.vx * d.vx + d.vy * d.vy + d.vz * d.vz <= 10000) {
                    FrogKill_408c50((u32 *)p1, 0xc, 0);
                    s->state = 3;
                    MRSNDPlaySound_44c290(0x41, 0, 0, 0);
                }
            }
            p1++;
        }
        if (VisibilityCollisionCheck_40c290(&s->mat, &v, (u8 *)g_4770b0, g_4969a0) && g_4969a0[0].is_frog == 0) {
            s->state = 2;
            s->timer = 0;
        }
        s->object->flags &= ~0x40;
        break;
    case 2:
        if (pl->field_04 == 2 || pl->field_04 == 4 || pl->field_04 == 8) {
            s->state = 3;
            return;
        }
        if (s->speed < 0x200)
            s->speed = 0;
        else
            s->speed -= 0x100;
        if (s->timer++ > 0x3c) {
            s->state = 3;
            break;
        }
        s->mat.t[0] += ((s->speed >> 8) * s->mat.m[0][2]) >> 12;
        s->mat.t[2] += ((s->speed >> 8) * s->mat.m[2][2]) >> 12;
        x = (s->mat.t[0] - g_origin_x_48aca4) >> 8;
        z = (s->mat.t[2] - g_origin_z_48aca0) >> 8;
        if (x >= 0 && g_48acb4 > x && z >= 0 && g_48acb8 > z) {
            cell = GetGridStack_43f080(x, z);
            s->mat.t[1] = GetGridSquareHeight_43f1c0(&g_48ac9c[cell->poly + cell->count - 1]);
        }
        for (k = 0; k < 3; k++) {
            s->pos[k].vx = (Func_446f00(s->ang[k]) >> 7) + s->mat.t[0];
            s->pos[k].vy = s->mat.t[1] - k * 0x40;
            s->pos[k].vz = (Func_446ee0(s->ang[k]) >> 7) + s->mat.t[2];
            s->ang[k] += 0x100;
        }
        pm = ADDR32(&pl->mat);
        v.vx = (*PTR_OF(PTR32(MATRIX) *, pm))->t[0] - s->mat.t[0];
        v.vy = (*PTR_OF(PTR32(MATRIX) *, pm))->t[1] - s->mat.t[1];
        v.vz = (*PTR_OF(PTR32(MATRIX) *, pm))->t[2] - s->mat.t[2];
        if (VisibilityCollisionCheck_40c290(&s->mat, &v, (u8 *)g_4770b0, g_4969a0)) {
            if (g_4969a0[0].is_frog)
                s->state = 1;
            else if (g_4969a0[0].first_step == 1)
                s->speed = 0;
        }
        s->object->flags &= ~0x40;
        break;
    case 3:
        if (s->speed < g->speed << 8)
            s->speed += 0x100;
        v.vx = obj->mat->t[0] - s->mat.t[0];
        v.vy = obj->mat->t[1] - s->mat.t[1];
        v.vz = obj->mat->t[2] - s->mat.t[2];
        Func_447000(&v, &out);
        s->mat.m[0][2] = out.vx;
        s->mat.m[1][2] = out.vy;
        s->mat.m[2][2] = out.vz;
        s->mat.t[0] += ((s->speed >> 8) * out.vx) >> 12;
        s->mat.t[1] += out.vy >> 11;
        s->mat.t[2] += ((s->speed >> 8) * out.vz) >> 12;
        for (l = 0; l < 3; l++) {
            s->pos[l].vx = (Func_446f00(s->ang[l]) >> 7) + s->mat.t[0];
            s->pos[l].vy = s->mat.t[1] - l * 0x40;
            s->pos[l].vz = (Func_446ee0(s->ang[l]) >> 7) + s->mat.t[2];
            s->ang[l] += 0x80;
        }
        if (abs(v.vx) < 0x80 && abs(v.vy) < 0x80 && abs(v.vz) < 0x80)
            ENTSTRHiveResetSwarm_42a2f0((struct ENTITY *)s, (struct ENTITY *)obj);
        break;
    }
    if (obj->sound && (id = obj->sound->id) != -1) {
        vol = 0x48 - (rand() & 0xf);
        vol += g_496990 * 8;
        vol -= Func_446ee0(g_MRFrame_number_l_49aa98 << 7) >> 9;
        MRSNDPitchBend_44c5d0(id, vol);
    }
    /* needs a readable rewrite: pm, the address of pl->mat kept in a number */
}
void __fastcall ENTSTRKillStationaryMOF_42a670(void *obj);

/* FUNCTION 0x00429e20 */
void __fastcall ENTSTRForKillHive_429e20(u8 *obj)
{
    u8 *p = *(PTR32(u8) *)(obj + 0x4c);
    u8 *e = *(PTR32(u8) *)(p + 4);
    if (e != 0)
        *(u16 *)(e + 0xa) |= 0x100;
    *(PTR32(u8) *)(p + 4) = 0;
    ENTSTRKillStationaryMOF_42a670(obj);
}

void __fastcall ENTSTRCreateDynamicMOF_42a6b0(u8 *obj);

/* FUNCTION 0x00429e40 */
void __fastcall ENTSTRForCreateBreakingBranch_429e40(u8 *obj)
{
    u8 *e = *(PTR32(u8) *)(obj + 8);
    u8 *t;
    ENTSTRCreateDynamicMOF_42a6b0(obj);
    t = *(PTR32(u8) *)(obj + 0x4c);
    *(u16 *)t = *(u16 *)(e + 0x38);
    *(u16 *)(t + 2) = 0;
    *(s32 *)(t + 0x10) = 0;
    *(s32 *)(t + 8) = 0;
    *(u16 *)(t + 0xc) = 0;
    *(u16 *)(*(PTR32(u8) *)(obj + 8) + 6) &= ~8;
}

void __fastcall LiveEntityInitPop_42bdd0(u8 *obj);
void __fastcall LiveEntityStartPolyPiecePop_42be60(u8 *obj);

void __fastcall FROG_FALL_409970(u32 *obj);
extern PTR32(MAP_CELL) g_48acc0;

/* State block at +0x4c of the object handled at 0x429e80. */
typedef struct RISE_STATE {
    s16 timer;
    u16 state;
    u8 field_4[0xc];
    s32 top;                /* +0x10 */
    s32 speed;
} RISE_STATE;
void __cdecl Func_4478f0(MATRIX *dst, MATRIX *src);
extern MATRIX g_4ab6c0;

/* FUNCTION 0x00429e80 */
void __fastcall ENTSTRForUpdateBreakingBranch_429e80(u8 *obj)
{
    RISE_STATE *s = *(PTR32(RISE_STATE) *)(obj + 0x4c);
    switch (s->state) {
    case 0:
        if (*(u32 *)(obj + 0xc) & 0x3c0) {
            s->state = 1;
            MRSNDPlaySound_44c290(0x42, 0, 0, 0);
        }
        return;
    case 1:
        if (s->timer-- == 0) {
            u8 *p;
            u32 n;
            s32 x;
            s32 z;
            s->state = 2;
            MRSNDPlaySound_44c290(0x42, 0, 0, 0);
            x = ((*(PTR32(MATRIX) *)(obj + 0x10))->t[0] - g_origin_x_48aca4) >> 8;
            z = ((*(PTR32(MATRIX) *)(obj + 0x10))->t[2] - g_origin_z_48aca0) >> 8;
            s->top = GetGridSquareHeight_43f1c0(&g_48ac9c[GetGridStack_43f080(x, z)->poly]);
            *(u16 *)(*(PTR32(u8) *)(obj + 8) + 6) |= 8;
            s->speed = 0;
            p = (u8 *)g_players_498650;
            n = 4;
            while (n--) {
                if (*(PTR32(u8) *)(p + 0xec) == *(PTR32(u8) *)(obj + 8)) {
                    MAP_CELL *cell;
                    FROG_FALL_409970((u32 *)p);
                    *(s32 *)(p + 0x20) = ((*(PTR32(MATRIX) *)(p + 0x88))->t[0] - g_origin_x_48aca4) >> 8;
                    *(s32 *)(p + 0x24) = ((*(PTR32(MATRIX) *)(p + 0x88))->t[2] - g_origin_z_48aca0) >> 8;
                    cell = &g_48acc0[g_48acb4 * *(s32 *)(p + 0x24) + *(s32 *)(p + 0x20)];
                    if (cell->count != 0) {
                        *(PTR32(MAP_POLY) *)(p + 0x28) = &g_48ac9c[cell->poly];
                        *(u32 *)p |= 0x80;
                    }
                }
                p += 0x2d4;
            }
        }
        return;
    case 2: {
        s32 *y = &(*(PTR32(MATRIX) *)(obj + 0x10))->t[1];
        if (*y < s->top) {
            s32 c;
            s32 sn;
            s->speed += 0x40000;
            (*(PTR32(MATRIX) *)(obj + 0x10))->t[1] += s->speed >> 16;
            c = Func_446f00(0x20);
            sn = Func_446ee0(0x20);
            g_4ab6c0.m[0][0] = c;
            g_4ab6c0.m[0][1] = -sn;
            g_4ab6c0.m[1][0] = sn;
            g_4ab6c0.m[1][1] = c;
            Func_4478f0(*(PTR32(MATRIX) *)(obj + 0x10), &g_4ab6c0);
        } else {
            *y = s->top - 0x14;
            if (*(s32 *)(obj + 0x58) == 0) {
                LiveEntityInitPop_42bdd0(obj);
                LiveEntityStartPolyPiecePop_42be60(obj);
            }
        }
        return;
    }
    }
}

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

/* The data block of the entities at 0x42a180: how long each state lasts. */
typedef struct GATE_DATA {
    u32 field_00[3];
    s16 field_0c;
    s16 field_0e;
    u16 field_10;
    u16 field_12;
} GATE_DATA;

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

void __fastcall ENTSTRCreateMovingMOF_42a780(ENTITY *e);
void __fastcall LiveEntitySetAction_42bb20(ENTITY *e, s32 a);
void __fastcall ENTSTRForUpdateSquirrel_42a0f0(ENTITY *e);
void __fastcall ENTSTRForCreateHedgehog_42a180(ENTITY *e);
void __fastcall ENTSTRForUpdateHedgehog_42a1c0(ENTITY *e);

/* FUNCTION 0x0042a070 */
void __fastcall ENTSTRForCreateSquirrel_42a070(ENTITY *e)
{
    ENT_DATA *m = ENT_DATA_OF(e->mapent);
    s16 *d;
    u16 n;
    ENTSTRCreateMovingMOF_42a780(e);
    d = e->field_4c;
    LiveEntitySetAction_42bb20(e, 0);
    d[0] = 0;
    d[1] = 0;
    if (e->flags & 0x1000)
        n = e->object->field_20[3];
    else
        n = e->object->field_20[5];
    if (m->field_0c < n)
        d[0] = 0;
    else
        d[0] = m->field_0c / n - 1;
    e->object->field_0e = 0;
}

void __fastcall ENTSTRUpdateMovingMOF_42a920(ENTITY *e);
s32 __fastcall LiveEntityCheckAnimationFinished_42bb60(ENTITY *e);

/* FUNCTION 0x0042a0f0 */
void __fastcall ENTSTRForUpdateSquirrel_42a0f0(ENTITY *e)
{
    s16 *d = e->field_4c;
    ENTSTRUpdateMovingMOF_42a920(e);
    switch ((u16)d[1]) {
    case 0:
        if (e->mapent->form->flags & 0x10000 || e->mapent->form->flags & 0x20000) {
            LiveEntitySetAction_42bb20(e, 1);
            d[1] = 1;
            e->mapent->form->flags &= ~1;
            return;
        }
        break;
    case 1:
        if (LiveEntityCheckAnimationFinished_42bb60(e) != 0) {
            LiveEntitySetAction_42bb20(e, 0);
            e->object->field_0e = 0;
            d[1] = 0;
            e->mapent->form->flags |= 1;
        }
        break;
    }
}

/* Unused names: they keep the next functions identical. */
typedef char pad_42a180_0[1], pad_42a180_1[1], pad_42a180_2[1], pad_42a180_3[1], pad_42a180_4[1], pad_42a180_5[1], pad_42a180_6[1], pad_42a180_7[1], pad_42a180_8[1];

/* FUNCTION 0x0042a180 */
void __fastcall ENTSTRForCreateHedgehog_42a180(ENTITY *e)
{
    GATE_DATA *m = (GATE_DATA *)((u8 *)(e->mapent) + 0x18);
    s16 *d;
    ENTSTRCreateMovingMOF_42a780(e);
    d = e->field_4c;
    LiveEntitySetAction_42bb20(e, 0);
    d[0] = 0;
    d[1] = m->field_0c;
    e->mapent->form->field_2c = m->field_10;
}

/* FUNCTION 0x0042a1c0 */
void __fastcall ENTSTRForUpdateHedgehog_42a1c0(ENTITY *e)
{
    GATE_DATA *m = (GATE_DATA *)((u8 *)(e->mapent) + 0x18);
    u16 *d = e->field_4c;
    s16 *anim;
    ENTSTRUpdateMovingMOF_42a920(e);
    switch (d[0]) {
    case 0:
        if (d[1]-- == 0) {
            d[0] = 2;
            return;
        }
        break;
    case 1:
        if (d[1]-- == 0)
            d[0] = 3;
        if (e->mapent->form->flags & 0x40000 || e->mapent->form->flags & 0x80000) {
            LiveEntitySetAction_42bb20(e, 0);
            d[0] = 0;
            d[1] = m->field_0c;
            e->mapent->form->field_2c = m->field_10;
            return;
        }
        break;
    case 2:
        anim = e->object->field_20;
        if (anim[3] - 1 <= anim[6]) {
            LiveEntitySetAction_42bb20(e, 1);
            d[0] = 1;
            d[1] = m->field_0e;
            e->mapent->form->field_2c = m->field_12;
            return;
        }
        break;
    case 3:
        anim = e->object->field_20;
        if (anim[3] - 1 <= anim[6]) {
            LiveEntitySetAction_42bb20(e, 0);
            d[0] = 0;
            d[1] = m->field_0c;
            e->mapent->form->field_2c = m->field_10;
        }
        break;
    }
}

/* FUNCTION 0x0042a2f0 */
void __fastcall ENTSTRHiveResetSwarm_42a2f0(ENTITY *a, ENTITY *b)
{
    if (b->field_54 != 0)
        b->field_54->field_0c = b->mat->t;
    if (g_496990-- < 0)
        g_496990 = 0;
    a->field_04[10] |= 0x40;
    a->field_6c = 0;
}
/* ---- Variables ---- */
#ifndef FROGGER_PORT
s32 g_496990;
HIT g_4969a0[3];
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u429630.h"
u32 g_4770a0[4] = {
#include "4770a0.h"
};
u32 g_4770b0[4] = {
#include "4770b0.h"
};
u32 g_4770c0[14] = {
#include "4770c0.h"
};
u32 g_4770f8[8] = {
#include "4770f8.h"
};
u32 g_477118[20] = {
#include "477118.h"
};
u32 g_477168[20] = {
#include "477168.h"
};
u32 g_4771b8[14] = {
#include "4771b8.h"
};
u32 g_4771f0[8] = {
#include "4771f0.h"
};
u32 g_477210[18] = {
#include "477210.h"
};
#endif
