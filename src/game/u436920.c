/* FROGGER.EXE, functions 0x436920 to 0x437100. */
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
void __fastcall Func_42a6b0(ENTITY *e);
void __fastcall Func_42bb40(ENTITY *e, s32 b);
void Func_4534b0(OBJECT *o);

typedef struct DATA_436920 {
    s16 field_00;
    s16 field_02;
    s32 field_04;
} DATA_436920;

/* FUNCTION 0x00436920 */
void __fastcall Func_436920(ENTITY *e)
{
    DATA_436920 *d;

    Func_42a6b0(e);
    d = (DATA_436920 *)e->field_4c;
    d->field_00 = 0;
    d->field_02 = 0;
    d->field_04 = 0;
    Func_42bb40(e, 0);
    if (!(e->flags & 0x1000))
        Func_4534b0(e->object);
}
s32 __fastcall Func_42bb60(ENTITY *e);
s32 __fastcall Func_42b860(ENTITY *e, s32 b, s32 c);

/* Map entity data seen from its matrix at +0x18. */
typedef struct MAPENT_MAT {
    u32 field_00[6];
    MATRIX mat;
    s32 field_38;
} MAPENT_MAT;

typedef struct TRIGGER {
    MATRIX mat;
    u16 delay;
    u16 needed;
} TRIGGER;
void __fastcall Func_40e620(ENTITY *e, s32 b, s32 c);

typedef struct DATA_436960 {
    s16 state;
    u16 timer;
    s32 sound;
} DATA_436960;


/* FUNCTION 0x00436960 */
void __fastcall Func_436960(ENTITY *e)
{
    TRIGGER *t = (TRIGGER *)&((MAPENT_MAT *)e->mapent)->mat;
    DATA_436960 *d = (DATA_436960 *)e->field_4c;

    switch (d->state) {
    case 0:
        e->object->flags &= ~0x400;
        if (Func_42b860(e, 2, 0) < 0x164) {
            d->state = 1;
            d->timer = t->delay;
        }
        break;
    case 1:
        if (d->timer-- == 0) {
            e->object->flags |= 0x400;
            d->state = 2;
            Func_40e620(e, 0x5d, 0x1e);
            d->sound = 0xf;
        }
        break;
    case 2:
        if (Func_42bb60(e)) {
            d->state = 3;
            d->timer = t->needed;
        }
        if (d->sound == 0) {
            Func_40e620(e, 0x5d, 0x1e);
            d->sound = 0xf;
        } else
            d->sound--;
        break;
    case 3:
        if (d->timer-- == 0) {
            Func_42bb40(e, 0);
            e->object->flags &= ~0x400;
            d->state = 0;
        }
        if (d->sound == 0) {
            Func_40e620(e, 0x5d, 0x1e);
            d->sound = 0xf;
        } else
            d->sound--;
        break;
    }
}

typedef struct DATA_436280 {
    s16 field_00;
    u8 field_02;
    u8 field_03;
    s32 field_04;
} DATA_436280;

/* FUNCTION 0x00436a90 */
void __fastcall Func_436a90(ENTITY *e)
{
    DATA_436280 *d;

    Func_42a6b0(e);
    d = (DATA_436280 *)e->field_4c;
    d->field_02 = 0;
    d->field_00 = 0;
    d->field_03 = 0;
    e->object->flags &= ~0x400;
    e->object->flags |= 0x100;
    e->mapent->flags &= ~8;
}

typedef struct PLAYER_436AD0 {
    u32 field_00[59];
    PTR32(MAPENT) field_ec;
    u8 field_f0[0x2d4 - 0xf0];
} PLAYER_436AD0;

extern PLAYER_436AD0 g_players_498650[4];
void __fastcall Func_409970(PLAYER_436AD0 *p);

typedef struct DATA_436AD0 {
    u16 timer;
    u8 state;
    u8 count;
} DATA_436AD0;


/* FUNCTION 0x00436ad0 */
void __fastcall Func_436ad0(ENTITY *e)
{
    TRIGGER *t = (TRIGGER *)&((MAPENT_MAT *)e->mapent)->mat;
    DATA_436AD0 *d = (DATA_436AD0 *)e->field_4c;
    PLAYER_436AD0 *p;
    s32 n;

    switch (d->state) {
    case 0:
        if (e->flags & 0x3c0) {
            if (t->needed <= ++d->count) {
                d->timer = t->delay;
                d->state = 1;
            }
        }
        break;
    case 1:
        if (d->timer-- == 0) {
            d->state = 2;
            e->object->flags |= 0x400;
            e->mapent->flags |= 8;
            p = g_players_498650;
            n = 4;
            while (n--) {
                if (p->field_ec == e->mapent)
                    Func_409970(p);
                p++;
            }
        }
        break;
    }
}
void __fastcall Func_42a780(ENTITY *e);

void __fastcall Func_415f40(void *script, s32 index, ENTITY *e);

/* FUNCTION 0x00436b70 */
void __fastcall Func_436b70(ENTITY *e)
{
    MAPENT *m = e->mapent;

    Func_42a780(e);
    if (m->field_10[7] == 1)
        Func_415f40(PTR_OF(void *, e->field_50), 0x52, e);
}
s32 Func_44c290(s32 id, s16 *pos, s32 a, s32 b);
void __fastcall Func_42af80(ENTITY *e, s32 b, s32 c, s32 d);

void __fastcall Func_408c50(PLAYER_436AD0 *p, s32 b, s32 c);

void __fastcall Func_42b110(ENTITY *e, s32 b, s32 c, s32 d);
extern s16 g_496908[3];
/* Unused name: it keeps the next functions identical. */
typedef char pad_49690c_d2[1];
extern s16 g_496988[3];
/* Unused name: it keeps the next functions identical. */
typedef char pad_49698c_d2[1];


/* FUNCTION 0x00436ba0 */
void __fastcall Func_436ba0(ENTITY *e)
{
    MAPENT *m = e->mapent;
    MATRIX *mat;
    PLAYER_436AD0 *p;
    s32 dy;
    s32 a;
    s32 b;
    s32 i;
    u32 bit;

    if (m->flags & 2)
        return;
    mat = e->mat;
    if (mat->t[0] >= g_496988[0] && mat->t[0] <= g_496908[0] && mat->t[2] >= g_496908[2] && mat->t[2] <= g_496988[2]) {
        e->flags |= 0x10000;
        dy = m->form->field_34 - mat->t[1];
        a = dy + 0xc0;
        if (a >= 0xff)
            a = 0xff;
        b = 0xbf - dy;
        if (b >= 0xff)
            b = 0xff;
        Func_42af80(e, a, a, b);
        Func_42b110(e, 0x40, 0x40, 0xc0);
    } else
        e->flags &= ~0x10000;
    if ((e->flags & 0x3c) && e->mat->t[1] - e->mapent->form->field_34 >= 0x80) {
        for (i = 0, p = g_players_498650; p < &g_players_498650[4]; p++, i++) {
            bit = 4 << i;
            if (e->flags & bit) {
                Func_408c50(p, 8, 0);
                if (p->field_00[1] != 2)
                    Func_44c290(2, 0, 0, 0);
                e->flags &= ~bit;
            }
        }
    }
}

/* FUNCTION 0x00436cc0 */
void Func_436cc0(void)
{
}


/* FUNCTION 0x00436cd0 */
void __fastcall Func_436cd0(ENTITY *e)
{
    if (!(e->mapent->flags & 2)) {
        if (e->mapent->form->field_34 == 0) {
            Func_42af80(e, 0x40, 0x60, 0xa0);
            Func_42b110(e, 0x40, 0x40, 0xd0);
        } else {
            Func_42af80(e, 0x80, 0x80, 0x80);
            Func_42b110(e, 0x40, 0x40, 0x40);
        }
        e->flags |= 0x6000;
    }
}

typedef struct MAT_ID {
    MATRIX mat;
    s32 id;
} MAT_ID;

extern u8 g_47cd58[];
extern PTR32(void) g_48d030[];
OBJECT *Func_457be0(void *src, MATRIX *m, u16 n, s32 kind);
void Func_430ff0(OBJECT *o, void *p);

/* FUNCTION 0x00436d30 */
void __fastcall Func_436d30(ENTITY *e)
{
    MAT_ID *m = (MAT_ID *)&((MAPENT_MAT *)e->mapent)->mat;
    u32 i;

    e->mat = &m->mat;
    i = g_47cd58[m->id];
    e->object = Func_457be0(g_48d030[i], &m->mat, 0x80, 0);
    Func_430ff0(e->object, &e->field_38[1]);
    e->flags &= ~2;
}

void __fastcall Func_42a610(ENTITY *e);

extern u32 g_495124;

/* One path point: position and travel time. */
typedef struct SVEC {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} SVEC;
void __fastcall Func_42bb20(ENTITY *e, s32 a);

typedef struct PART_436D80 {
    u32 field_00[2];
    u16 field_08;
    u16 field_0a;
} PART_436D80;

typedef struct DATA_436D80 {
    s16 field_00;
    s16 field_02;
    u32 field_04[9];
    PTR32(void) field_28;
} DATA_436D80;

extern s32 g_49476c;
extern char g_476130[];
void *Func_44fb80(char *a, MATRIX *m, s32 n, SVEC *v);
void Func_430fb0(void *p);

/* FUNCTION 0x00436d80 */
void __fastcall Func_436d80(ENTITY *e)
{
    DATA_436D80 *d;
    SVEC v;

    e->mapent->flags &= ~2;
    Func_42a610(e);
    d = (DATA_436D80 *)e->field_4c;
    d->field_02 = 0;
    d->field_00 = 0;
    d->field_28 = NULL;
    Func_42bb20(e, 4);
    if (e->mapent->field_38 != 8) {
        ((PART_436D80 *)e->object->field_20[0])->field_0a |= 0x40;
        e->object->flags &= ~0x1000;
        e->object->flags &= ~0x400;
        e->mapent->flags |= 2;
        return;
    }
    Func_42bb20(e, 3);
    if (d->field_28 == NULL && g_49476c == 1 && (g_495124 & 1)) {
        v.x = 0;
        v.y = -100;
        v.z = 0x1e;
        d->field_28 = Func_44fb80(g_476130, e->mat, 0x80, &v);
        Func_430fb0(d->field_28);
    }
}

typedef struct DATA_436E60 {
    s16 state;
    s16 timer;
    s32 vel[3];
    u32 field_10;
    s32 saved[3];
    u32 field_20;
    s32 field_24;
} DATA_436E60;

typedef struct SVEC8 {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} SVEC8;

extern SVEC8 g_475230[];
void Func_447170(SVEC8 *v, MATRIX *m);

/* FUNCTION 0x00436e60 */
void __fastcall Func_436e60(ENTITY *e)
{
    DATA_436E60 *d = (DATA_436E60 *)e->field_4c;

    switch (d->state) {
    case 1:
        if (d->timer-- == 0) {
            e->mat->t[0] = d->saved[0];
            e->mat->t[1] = d->saved[1];
            e->mat->t[2] = d->saved[2];
            d->state = 0;
            Func_42bb40(e, 0);
            e->object->flags &= ~0x400;
        } else {
            d->vel[1] += 0x100000;
            e->mat->t[0] += d->vel[0] >> 16;
            e->mat->t[1] += d->vel[1] >> 16;
            e->mat->t[2] += d->vel[2] >> 16;
        }
        Func_447170(&g_475230[d->field_24], e->mat);
        break;
    }
}

typedef struct DATA_436F20 {
    u32 field_00[10];
    PTR32(OBJECT) field_28;
} DATA_436F20;
void __fastcall Func_42a670(ENTITY *e);

/* FUNCTION 0x00436f20 */
void __fastcall Func_436f20(ENTITY *e)
{
    OBJECT *o;

    if (e->object != NULL)
        e->mapent->flags &= ~2;
    o = ((DATA_436F20 *)e->field_4c)->field_28;
    if (o != NULL)
        o->field_0b |= 1;
    Func_42a670(e);
}

extern s32 g_origin_z_48aca0;
extern s32 g_origin_x_48aca4;

typedef struct CELL_436F50 {
    u8 count;
    u8 field_01;
    u16 index;
} CELL_436F50;

typedef struct ENTRY_436F50 {
    u32 flags;
    PTR32(void) field_04;
} ENTRY_436F50;

extern PTR32(ENTRY_436F50) g_48ac9c;
CELL_436F50 *__fastcall Func_43f080(s32 x, s32 z);
#ifdef FROGGER_PORT   /* the definition's parameter types */
s32 __fastcall Func_43f1c0(void *p);
#else
s32 __fastcall Func_43f1c0(ENTRY_436F50 *p);
#endif
#ifdef FROGGER_PORT   /* the definition's parameter types */
s32 __fastcall Func_43f1c0(void *p);
void __fastcall Func_43f0a0(void *p, s16 *out);
#else
s32 __fastcall Func_43f1c0(s32 p);
void __fastcall Func_43f0a0(s32 p, s16 *out);
#endif

/* FUNCTION 0x00436f50 */
void __fastcall Func_436f50(ENTITY *e, s32 dir, s16 time)
{
    CELL_436F50 *cell;
    s32 x;
    ENTRY_436F50 *p;
    u32 n;
    s32 z;
    s32 y;
    s32 vx;
    DATA_436E60 *d;

    Func_44c290(0x1b, 0, 0, 0);
    d = (DATA_436E60 *)e->field_4c;
    d->state = 0;
    x = (e->mat->t[0] - g_origin_x_48aca4) >> 8;
    z = (e->mat->t[2] - g_origin_z_48aca0) >> 8;
    switch (dir) {
    case 0:
        z++;
        break;
    case 1:
        x++;
        break;
    case 2:
        z--;
        break;
    case 3:
        x--;
        break;
    }
    cell = Func_43f080(x, z);
    n = cell->count;
    if (n == 0)
        return;
    p = &g_48ac9c[cell->index];
    do {
        if (n-- == 0)
            return;
    } while (!(p->flags & 1));
    y = Func_43f1c0(PORT_PTR_OF(void *, ADDR32(p)));
    d->saved[0] = (x << 8) + g_origin_x_48aca4 + 0x80;
    d->saved[1] = y;
    d->saved[2] = (z << 8) + g_origin_z_48aca0 + 0x80;
    d->timer = time;
    y -= e->mat->t[1];
    y = (y << 16) / (time + 1) - (((time + 1) << 20) >> 1);
    vx = ((d->saved[0] - e->mat->t[0]) << 16) / time;
    d->vel[0] = vx;
    d->vel[1] = y;
    d->vel[2] = ((d->saved[2] - e->mat->t[2]) << 16) / d->timer;
    d->state = 1;
    d->field_24 = dir;
    e->object->flags |= 0x500;
    Func_42bb20(e, 0);
}
ENTITY *__fastcall Func_42ae10(ENTITY *prev, s32 list);

/* FUNCTION 0x004370a0 */
ENTITY *__fastcall Func_4370a0(s32 list, s32 id)
{
    ENTITY *e = NULL;

    if (id == -1)
        return Func_42ae10(NULL, list);
    while ((e = Func_42ae10(e, list)) != NULL && e->mapent->field_38 != id)
        ;
    return e;
}

/* FUNCTION 0x004370e0 */
void __fastcall Func_4370e0(ENTITY *e)
{
    Func_42a610(e);
    e->object->flags |= 0x100;
}

/* FUNCTION 0x00437100 */
void __fastcall Func_437100(ENTITY *e)
{
    Func_42a780(e);
    Func_4534b0(e->object);
}
/* ---- Variables ---- */
#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u436920.h"
u8 g_47cd58[404] = {
#include "47cd58.h"
};
#endif
