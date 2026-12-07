/* FROGGER.EXE, functions 0x44fb80 to 0x44fcd0. */
#include <stddef.h>
#include <string.h>
#include "frogger.h"

typedef struct COLOR6 {
    u32 field_00;
    s16 field_04;
} COLOR6;

extern COLOR6 g_488540;

/* Definition copied into a new object by MRCreatePgen_44fb80. */
typedef struct OBJ_DEF {
    u16 type;
    u16 flags;
    u32 field_04;
    FPTR32(void, __cdecl, callback, (void *obj));
    u32 field_0c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u16 count;
    u16 field_1e;
    u16 field_20;
    u16 field_22;
    u32 field_24;
    u32 field_28;
} OBJ_DEF;

typedef struct REC28 {
    u32 field_00[8];
    u32 field_20;
    u32 field_24;
} REC28;

typedef struct REC38 {
    u32 field_00[12];
    u32 field_30;
    u32 field_34;
} REC38;

typedef struct OBJ_DATA {
    u16 type;
    u16 flags;
    FPTR32(void, __cdecl, callback, (void *obj));
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    u32 field_14;
    u16 count;
    u16 field_1a;
    u16 field_1c;
    u16 field_1e;
    PTR32(void) records;
    u32 field_24;
    s16 field_28;
    u16 field_2a;
    u32 field_2c;
    u32 field_30;
    u16 field_34;
    u16 field_36;
    u32 field_38;
    u32 field_3c;
    u32 inline_40[1];
} OBJ_DATA;

typedef struct OBJ_HEAD {
    u32 field_00[7];
    u32 field_1c;
    u32 field_20[3];
    PTR32(OBJ_DATA) field_2c;
} OBJ_HEAD;

OBJ_HEAD *MRCreateObject_4581e0(s32 kind, void *a, u16 b, OBJ_DEF *def);

/* FUNCTION 0x0044fb80 */
OBJ_HEAD *MRCreatePgen_44fb80(OBJ_DEF *def, void *a, u16 b, COLOR6 *color)
{
    OBJ_HEAD *obj = MRCreateObject_4581e0(4, a, b, def);
    OBJ_DATA *d = obj->field_2c;

    d->records = d->inline_40;
    obj->field_1c = def->field_10;
    d->type = def->type;
    d->flags = def->flags;
    d->field_36 = (u16)def->field_04;
    d->callback = def->callback;
    d->field_08 = def->field_0c;
    d->field_0c = def->field_10;
    d->field_10 = def->field_14;
    d->field_14 = def->field_18;
    d->count = def->count;
    d->field_1a = def->field_1e;
    d->field_1c = def->field_20;
    d->field_1e = def->field_22;
    d->field_2c = def->field_24;
    d->field_30 = def->field_28;
    d->field_34 = 0;
    d->field_38 = 0;
    d->field_3c = 0;
    if (!color) {
        d->field_24 = g_488540.field_00;
        d->field_28 = g_488540.field_04;
    } else {
        d->field_24 = color->field_00;
        d->field_28 = color->field_04;
    }
    if (!(d->flags & 0x10)) {
        u32 n = d->count;

        switch (def->type) {
        case 0: {
            REC28 *r = d->records;

            while (n--) {
                r->field_20 = 0;
                r++;
            }
            break;
        }
        case 1: {
            REC38 *r = d->records;

            while (n--) {
                r->field_30 = 0;
                r++;
            }
            break;
        }
        case 2: {
            REC28 *r = d->records;

            while (n--) {
                r->field_20 = 0;
                r++;
            }
            break;
        }
        }
        if (def->callback)
            def->callback(obj);
    }
    return obj;
}
void MRFreeMem_446e00(void *memory);

typedef struct OBJ_2C {
    u32 field_00[0xf];
    PTR32(void) field_3c;
} OBJ_2C;

typedef struct OBJ_44FCD0 {
    u32 field_00[0xb];
    PTR32(OBJ_2C) field_2c;
} OBJ_44FCD0;

void MRKillObject_458390(OBJ_44FCD0 *obj);

/* FUNCTION 0x0044fcd0 */
void MRKillPgen_44fcd0(OBJ_44FCD0 *obj)
{
    if (obj->field_2c->field_3c)
        MRFreeMem_446e00(obj->field_2c->field_3c);
    MRKillObject_458390(obj);
}
