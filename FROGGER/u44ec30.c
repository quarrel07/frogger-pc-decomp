/* FROGGER.EXE, functions 0x44ec30 to 0x44fb50. */
#include <stddef.h>
#include <string.h>
#include "frogger.h"

typedef struct MODEL_44EC {
    u32 field_00[2];
    u32 field_08;
} MODEL_44EC;

/* Part with a list of primitive groups. */
typedef struct PRIMS_44EC {
    u32 field_00[2];
    u16 field_08;
    u16 field_0a;
    u32 field_0c;
    PTR32(u16) field_10;
} PRIMS_44EC;

extern u32 g_MREnv_strip_d_49a840;
/* Table of pointers to per-object flag bytes. */
extern u32 g_MRTexture_list_ptr_49a838;
extern u16 g_4889e8[];
extern u16 g_488a08[];

void MRAnimResolveMOF_451580(MODEL_44EC *m);
void MRStaticResolveMOF_45bdf0(MODEL_44EC *m);
void MRAnimResolveMOFTextures_452900(MODEL_44EC *m);
void MRStaticResolveMOFTextures_45c020(MODEL_44EC *m);
void MRAnimPatchMOFTranslucency_451770(MODEL_44EC *m, s32 a);
void MRStaticPatchMOFTranslucency_45c6c0(MODEL_44EC *m, s32 a);
void MRSetEnvMap_44ec30(u32 value);
void MRSetTextureList_44ec40(void *value);
void MRResolveMOF_44ec50(MODEL_44EC *m);
void MRResolveMOFTextures_44ec70(MODEL_44EC *m);
void MRPatchMOFTranslucency_44ec90(MODEL_44EC *m, s32 a);
s32 MRCalculatePartPrimSize_44ecc0(PRIMS_44EC *p);
void MRWritePartPrimCodes_44ed10(PRIMS_44EC *p, s32 flag);

/* Unused names: they keep the next functions identical. */
typedef char pad_44ec30_0[1], pad_44ec30_1[1], pad_44ec30_2[1];

/* FUNCTION 0x0044ec30 */
void MRSetEnvMap_44ec30(u32 value)
{
    g_MREnv_strip_d_49a840 = value;
}

/* FUNCTION 0x0044ec40 */
void MRSetTextureList_44ec40(void *value)
{
    g_MRTexture_list_ptr_49a838 = ADDR32(value);
}

/* FUNCTION 0x0044ec50 */
void MRResolveMOF_44ec50(MODEL_44EC *m)
{
    if (m->field_08 & 8) {
        MRAnimResolveMOF_451580(m);
        return;
    }
    MRStaticResolveMOF_45bdf0(m);
}

/* FUNCTION 0x0044ec70 */
void MRResolveMOFTextures_44ec70(MODEL_44EC *m)
{
    if (m->field_08 & 8) {
        MRAnimResolveMOFTextures_452900(m);
        return;
    }
    MRStaticResolveMOFTextures_45c020(m);
}

/* FUNCTION 0x0044ec90 */
void MRPatchMOFTranslucency_44ec90(MODEL_44EC *m, s32 a)
{
    if (m->field_08 & 8) {
        MRAnimPatchMOFTranslucency_451770(m, a);
        return;
    }
    MRStaticPatchMOFTranslucency_45c6c0(m, a);
}

/* FUNCTION 0x0044ecc0 */
s32 MRCalculatePartPrimSize_44ecc0(PRIMS_44EC *p)
{
    s32 total;
    u32 left;
    u16 n;
    u16 *run;

    total = 0;
    left = p->field_08;
    run = p->field_10;
    for (; left != 0; left -= n) {
        n = run[1];
        total += g_4889e8[run[0]] * n;
        run += g_488a08[run[0]] * n * 2 + 2;
    }
    return total;
}

/* FUNCTION 0x0044ed10 */
void MRWritePartPrimCodes_44ed10(PRIMS_44EC *p, s32 flag)
{
    u32 left;
    u16 *run;
    u16 type;
    u16 n;

    left = p->field_08;
    run = p->field_10;
    while (left != 0) {
        type = run[0];
        n = run[1];
        run += 2;
        while (n--) {
            run += g_488a08[type] * 2;
            switch (type) {
            case 0:
            case 1:
            case 4:
            case 5:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
                ((u8 *)run)[-1] = 0;
                break;
            case 2:
                if (flag != 0 && (*PTR_OF(PTR32(u8) *, g_MRTexture_list_ptr_49a838)[run[-3]] & 1))
                    ((u8 *)run)[-1] = 1;
                else
                    ((u8 *)run)[-1] = 0;
                break;
            case 3:
                if (flag != 0 && (*PTR_OF(PTR32(u8) *, g_MRTexture_list_ptr_49a838)[run[-9]] & 1))
                    ((u8 *)run)[-1] = 1;
                else
                    ((u8 *)run)[-1] = 0;
                break;
            case 6:
                if (flag != 0 && (*PTR_OF(PTR32(u8) *, g_MRTexture_list_ptr_49a838)[run[-3]] & 1))
                    ((u8 *)run)[-1] = 1;
                else
                    ((u8 *)run)[-1] = 0;
                break;
            case 7:
                if (flag != 0 && (*PTR_OF(PTR32(u8) *, g_MRTexture_list_ptr_49a838)[run[-4]] & 1))
                    ((u8 *)run)[-1] = 1;
                else
                    ((u8 *)run)[-1] = 0;
                break;
            }
            left--;
        }
    }
}

u32 MRPresetPartPrims_44ee30(PRIMS_44EC *part, u8 *p, s32 mode, s16 arg);

typedef struct STATE_44E {
    u16 field_00[5];
    u16 field_0a;
} STATE_44E;

#define P8(o) (*(u8 *)(p + (o)))
#define P16(o) (*(u16 *)(p + (o)))
#define P32(o) (*(u32 *)(p + (o)))
#define SET_FLAGS(o)              \
    P32(o) |= 0x200;              \
    if (arg != 0)                 \
        P32(o) |= 0x100000;       \
    else                          \
        P32(o) &= ~0x100000

/* Unused names: they keep the next functions identical. */
typedef char pad_44ee30_0[1], pad_44ee30_1[1], pad_44ee30_2[1], pad_44ee30_3[1], pad_44ee30_4[1], pad_44ee30_5[1], pad_44ee30_6[1], pad_44ee30_7[1], pad_44ee30_8[1], pad_44ee30_9[1], pad_44ee30_10[1], pad_44ee30_11[1], pad_44ee30_12[1], pad_44ee30_13[1], pad_44ee30_14[1], pad_44ee30_15[1];

/* FUNCTION 0x0044ee30 */
u32 MRPresetPartPrims_44ee30(PRIMS_44EC *part, u8 *p, s32 mode, s16 arg)
{
    u16 *d;
    u32 count;
    u32 *src;
    u32 *dst;
    s16 n;
    u16 type;

    count = part->field_08;
    d = part->field_10;
    src = (u32 *)p;
    while (count != 0) {
        type = d[0];
        n = d[1];
        d += 2;
        switch (type) {
        case 0:
            while (n--) {
                P32(4) = 0;
                P16(0x18) = 1;
                P16(0x1a) = 1;
                P16(0x1c) = 1;
                SET_FLAGS(4);
                p += 0x20;
                d += 6;
                count--;
            }
            break;
        case 1:
            while (n--) {
                P32(4) = 1;
                P16(0x1c) = 1;
                P16(0x1e) = 1;
                P16(0x20) = 1;
                P16(0x22) = 1;
                SET_FLAGS(4);
                p += 0x24;
                d += 8;
                count--;
            }
            break;
        case 2:
            while (n--) {
                P32(4) = 0x20002;
                P16(0x16) = 1;
                P16(0x1e) = 1;
                P16(0x26) = 1;
                SET_FLAGS(4);
                P16(0x14) = d[4];
                P16(0x1c) = d[6];
                P16(0x24) = d[8];
                P32(8) = d[7];
                p += 0x28;
                d += 12;
                count--;
            }
            break;
        case 3:
            while (n--) {
                P32(4) = 0x20003;
                P16(0x16) = 1;
                P16(0x1e) = 1;
                P16(0x26) = 1;
                P16(0x2e) = 1;
                SET_FLAGS(4);
                P16(0x14) = d[6];
                P16(0x1c) = d[8];
                P16(0x2c) = d[10];
                P16(0x24) = d[11];
                P32(8) = d[9];
                p += 0x30;
                d += 14;
                count--;
            }
            break;
        case 4:
            while (n--) {
                P32(4) = 0x10004;
                P16(0x20) = 1;
                P16(0x22) = 1;
                P16(0x24) = 1;
                SET_FLAGS(4);
                p += 0x28;
                d += 8;
                count--;
            }
            break;
        case 5:
            while (n--) {
                P32(4) = 0x10005;
                P16(0x28) = 1;
                P16(0x2a) = 1;
                P16(0x2c) = 1;
                P16(0x2e) = 1;
                SET_FLAGS(4);
                p += 0x30;
                d += 10;
                count--;
            }
            break;
        case 6:
            while (n--) {
                P32(4) = 0x30006;
                P16(0x16) = 1;
                P16(0x22) = 1;
                P16(0x2e) = 1;
                SET_FLAGS(4);
                P16(0x14) = d[6];
                P16(0x20) = d[8];
                P16(0x2c) = d[10];
                P32(8) = d[9];
                p += 0x30;
                d += 14;
                count--;
            }
            break;
        case 7:
            while (n--) {
                P32(4) = 0x30007;
                P16(0x16) = 1;
                P16(0x22) = 1;
                P16(0x2e) = 1;
                P16(0x3a) = 1;
                SET_FLAGS(4);
                P16(0x14) = d[8];
                P16(0x20) = d[10];
                P16(0x38) = d[12];
                P16(0x2c) = d[13];
                P32(8) = d[11];
                p += 0x3c;
                d += 18;
                count--;
            }
            break;
        case 8:
            while (n--) {
                P32(4) = 0x20002;
                P16(0x16) = 1;
                P16(0x1e) = 1;
                P16(0x26) = 1;
                SET_FLAGS(4);
                P32(8) = (PTR_OF(STATE_44E *, g_MREnv_strip_d_49a840))->field_0a;
                p += 0x28;
                d += 10;
                count--;
            }
            break;
        case 9:
            while (n--) {
                P32(4) = 0x20003;
                P16(0x16) = 1;
                P16(0x1e) = 1;
                P16(0x26) = 1;
                P16(0x2e) = 1;
                SET_FLAGS(4);
                P32(8) = (PTR_OF(STATE_44E *, g_MREnv_strip_d_49a840))->field_0a;
                p += 0x30;
                d += 12;
                count--;
            }
            break;
        case 0xc:
            while (n--) {
                P32(4) = 0xa;
                P16(0x1c) = 1;
                P16(0x1e) = 1;
                P16(0x20) = 1;
                P16(0x22) = 1;
                SET_FLAGS(4);
                P32(8) = *(u32 *)(d + 4);
                p += 0x24;
                P32(4) = 0;
                P16(0x18) = 1;
                P16(0x1a) = 1;
                P16(0x1c) = 1;
                SET_FLAGS(4);
                p += 0x20;
                d += 6;
                count--;
                P8(-0x18) = 0;
                P8(-0x17) = 0;
                P8(-0x16) = 0;
                P8(-0x15) = 0x80;
            }
            break;
        case 0xd:
            while (n--) {
                P32(4) = 9;
                P16(0x18) = 1;
                P16(0x1a) = 1;
                P16(0x1c) = 1;
                SET_FLAGS(4);
                P32(8) = *(u32 *)(d + 4);
                p += 0x20;
                P32(4) = 9;
                P16(0x18) = 1;
                P16(0x1a) = 1;
                P16(0x1c) = 1;
                SET_FLAGS(4);
                P32(8) = *(u32 *)(d + 4);
                p += 0x20;
                P32(4) = 1;
                P16(0x1c) = 1;
                P16(0x1e) = 1;
                P16(0x20) = 1;
                P16(0x22) = 1;
                SET_FLAGS(4);
                p += 0x24;
                d += 6;
                count--;
                P8(-0x1c) = 0;
                P8(-0x1b) = 0;
                P8(-0x1a) = 0;
                P8(-0x19) = 0x80;
            }
            break;
        case 0xe:
            while (n--) {
                P32(4) = 0x30006;
                P16(0x16) = 1;
                P16(0x22) = 1;
                P16(0x2e) = 1;
                SET_FLAGS(4);
                P32(8) = (PTR_OF(STATE_44E *, g_MREnv_strip_d_49a840))->field_0a;
                p += 0x30;
                d += 12;
                count--;
            }
            break;
        case 0xf:
            while (n--) {
                P32(4) = 0x30007;
                P16(0x16) = 1;
                P16(0x22) = 1;
                P16(0x2e) = 1;
                P16(0x3a) = 1;
                SET_FLAGS(4);
                P32(8) = (PTR_OF(STATE_44E *, g_MREnv_strip_d_49a840))->field_0a;
                p += 0x3c;
                d += 14;
                count--;
            }
            break;
        }
    }
    if (mode == 1) {
        dst = (u32 *)p;
        n = (s16)(dst - src);
        while (n--)
            *dst++ = *src++;
        p = (u8 *)dst;
    }
    return (u32)(p - (u8 *)src) & ~3;
}

typedef struct SVECTOR {
    s16 vx, vy, vz, pad;
} SVECTOR;

/* Three vertex lists of a part record. */
typedef struct PART_REC {
    PTR32(SVECTOR) field_00;
    PTR32(SVECTOR) field_04;
    PTR32(SVECTOR) field_08;
    u32 field_0c;
} PART_REC;

/* A part record walked by MRCalculateMOFAnimatedPolys_44fb50 (0x2c bytes, flags first). */
typedef struct PART {
    u16 flags;
    u16 field_02;
    s16 field_04;
    s16 field_06;
    u32 field_08;
    PTR32(PART_REC) field_0c;
    PTR32(struct ANIM_BLOCK) field_10;
    u8 field_14[0x10];
    PTR32(s32) field_24;
    u32 field_28;
} PART;

typedef struct PART_SET {
    u32 field_00[3];
    u32 count;      /* 0x0c */
    PART parts[1];  /* 0x10 */
} PART_SET;

void Func_447480(void *matrix, SVECTOR *src, SVECTOR *dst);

/* Unused names: they keep the next functions identical. */
typedef char pad_44f600_0[1], pad_44f600_1[1];

/* FUNCTION 0x0044f600 */
void MRRotateMOF_44f600(PART_SET *set, void *matrix)
{
    u16 j;
    u16 i = 0;
    PART *part = set->parts;

    if (set->count) {
        do {
            PART_REC *rec;

            rec = part->field_0c;
            for (j = 0; j < part->field_02; j++, rec++) {
                s16 n;
                SVECTOR *v;

                v = rec->field_00;
                n = part->field_04;
                while (n--) {
                    Func_447480(matrix, v, v);
                    v++;
                }
                v = rec->field_04;
                n = part->field_06;
                while (n--) {
                    Func_447480(matrix, v, v);
                    v++;
                }
                v = rec->field_08;
                if (v) {
                    n = 8;
                    while (n--) {
                        Func_447480(matrix, v, v);
                        v++;
                    }
                }
            }
            i++;
            part++;
        } while (i < set->count);
    }
}

extern PTR32(u32) g_48871c;
extern u16 g_49a84c;
extern u16 g_49a858;
void Func_448860(void);

typedef struct SXY_ {
    s16 x, y;
} SXY_;

/* Projects eight corners and returns 0 (none on screen), 1 (some) or 2 (all). */
/* FUNCTION 0x0044f710 */
s32 MRCheckBoundingBoxOnScreen_44f710(SVECTOR *v, u32 *z)
{
    u32 flags;
    s32 n;
    u32 bit;
    SVECTOR *base;
    SVECTOR mid;
    SXY_ xy[3];
    SXY_ *q;
    s32 k;

    flags = 0;
    base = v;
    bit = 1;
    n = 2;
    do {
        g_48871c[0] = *(u32 *)&v->vx;
        g_48871c[1] = *(u32 *)&v->vz;
        v++;
        g_48871c[2] = *(u32 *)&v->vx;
        g_48871c[3] = *(u32 *)&v->vz;
        v++;
        if (n == 0) {
            mid.vx = (base[7].vx + base[0].vx) >> 1;
            mid.vy = (base[0].vy + base[7].vy) >> 1;
            mid.vz = (base[0].vz + base[7].vz) >> 1;
            g_48871c[4] = *(u32 *)&mid.vx;
            g_48871c[5] = *(u32 *)&mid.vz;
        } else {
            g_48871c[4] = *(u32 *)&v->vx;
            g_48871c[5] = *(u32 *)&v->vz;
            v++;
        }
        Func_448860();
        q = xy;
        *(u32 *)&xy[0] = g_48871c[0xc];
        *(u32 *)&xy[1] = g_48871c[0xd];
        if (n == 0)
            *z = g_48871c[0x13];
        *(u32 *)&xy[2] = g_48871c[0xe];
        k = 2;
        do {
            if (q->x >= 0 && q->x < g_49a84c) {
                s16 y = q->y;

                if (y >= 0 && y < g_49a858)
                    flags |= bit;
            }
            bit += bit;
            q++;
        } while (k--);
    } while (n--);
    if (!flags)
        return 0;
    flags -= 0xff;
    return flags ? 1 : 2;
}

typedef struct COLOR6 {
    u32 field_00;
    s16 field_04;
} COLOR6;

extern COLOR6 g_488540;

/* Unused names: they keep the next functions identical. */
typedef char pad_44f8a0_0[1], pad_44f8a0_1[1], pad_44f8a0_2[1];

/* Counts how many of eight projected corners are inside each screen edge: 0 (none), 1 (some) or 2 (all). */
/* FUNCTION 0x0044f8a0 */
s32 MRCheckBoundingBoxOnScreenUsingEdges_44f8a0(SVECTOR *v, u32 *z)
{
    s32 n = 2;
    u32 *p;
    s16 xy[16];
    s32 j, k, l, m;
    s16 *px, *py;
    s32 a, b, c, d;

    p = (u32 *)xy;
    do {
        g_48871c[0] = *(u32 *)&v->vx;
        g_48871c[1] = *(u32 *)&v->vz;
        v++;
        g_48871c[2] = *(u32 *)&v->vx;
        g_48871c[3] = *(u32 *)&v->vz;
        v++;
        if (n == 0) {
            g_48871c[4] = ((u32 *)&g_488540)[0];
            g_48871c[5] = ((u32 *)&g_488540)[1];
        } else {
            g_48871c[4] = *(u32 *)&v->vx;
            g_48871c[5] = *(u32 *)&v->vz;
            v++;
        }
        Func_448860();
        *p++ = g_48871c[0xc];
        *p++ = g_48871c[0xd];
        if (n == 0)
            *z = g_48871c[0x13];
        else
            *p++ = g_48871c[0xe];
    } while (n--);

    a = 0;
    px = xy;
    j = 8;
    do {
        a += *px >= 0;
        px += 2;
    } while (--j);
    if (!a)
        return 0;
    b = 0;
    px = xy;
    k = 8;
    do {
        b += *px < g_49a84c;
        px += 2;
    } while (--k);
    if (!b)
        return 0;
    a += b;
    c = 0;
    py = xy + 1;
    l = 8;
    do {
        c += *py >= 0;
        py += 2;
    } while (--l);
    if (!c)
        return 0;
    a += c;
    d = 0;
    py = xy + 1;
    m = 8;
    do {
        d += *py <= g_49a858;
        py += 2;
    } while (--m);
    if (!d)
        return 0;
    a += d;
    a -= 32;
    return a ? 1 : 2;
}

/* A block of keys: a type, a count, then count records of a type-sized
 * number of words. */
typedef struct ANIM_BLOCK {
    u16 type;
    u16 count;
} ANIM_BLOCK;

/* FUNCTION 0x0044fa50 */
u32 *MRPartGetPrim_44fa50(PART_SET *set, u16 part, u16 index)
{
    ANIM_BLOCK *blk = set->parts[part].field_10;
    u32 *data;
    u16 type;
    s32 i = index;
    s32 count;

    while (i >= 0) {
        type = blk->type;
        count = blk->count;
        data = (u32 *)(blk + 1);

        if (count > i)
            return data + g_488a08[type] * i;
        blk = (ANIM_BLOCK *)(data + g_488a08[type] * count);
        i -= count;
    }
}

/* FUNCTION 0x0044fad0 */
s32 MRPartGetPrimOffset_44fad0(PART_SET *set, u16 part, u16 index)
{
    ANIM_BLOCK *blk = set->parts[part].field_10;
    u32 type;
    s32 count;
    s32 i = index;
    s32 total = 0;

    while (i >= 0) {
        type = blk->type;
        count = blk->count;

        blk++;
        if (i < count)
            return g_4889e8[type] * i + total;
        blk = (ANIM_BLOCK *)((u32 *)blk + g_488a08[type] * count);
        total += g_4889e8[type] * count;
        i -= count;
    }
}

/* FUNCTION 0x0044fb50 */
s32 MRCalculateMOFAnimatedPolys_44fb50(PART_SET *set)
{
    PART *part = set->parts;
    s32 total = 0;
    s32 n = set->count;

    while (n--) {
        if (part->flags & 1)
            total += *part->field_24;
        part++;
    }
    return total;
}
/* ---- Variables ---- */
#ifndef FROGGER_PORT
u32 g_MRTexture_list_ptr_49a838;
s32 g_49a83c;
u32 g_MREnv_strip_d_49a840;
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u44ec30.h"
u16 g_4889e8[16] = {
#include "4889e8.h"
};
u16 g_488a08[16] = {
#include "488a08.h"
};
#endif
