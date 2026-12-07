/* FROGGER.EXE, functions 0x458830 to 0x4589c0. */
#include <stddef.h>
#include "frogger.h"

void *MRCreateObject_4581e0(u16 type, void *a, u16 b, s16 *c);

#ifdef FROGGER_PORT   /* the definition's parameter types */
struct NODE;
void MRKillObject_458390(struct NODE *n);
#else
void MRKillObject_458390(void *obj);
#endif

typedef struct NODE {
    PTR32(struct NODE) next;
    PTR32(struct NODE) prev;
    s16 type;
    u16 flags;
    PTR32(u8) field_c;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    FPTR32(void, __cdecl, update, (struct NODE *));
    s32 field_20;
    FPTR32(void, __cdecl, kill, (struct NODE *));
    s32 field_28;
    PTR32(void) field_2c;
} NODE;


/* FUNCTION 0x00458830 */
NODE *MRCreateLight_458830(s32 a, s32 b, void *c, u16 d)
{
    NODE *n = (NODE *)MRCreateObject_4581e0(2, c, d, 0);
    s16 *p;

    if (n) {
        p = n->field_2c;
        p[0] = a;
        p[1] = 0;
        *(s32 *)(p + 2) = b;
        return n;
    }
    return 0;
}

/* FUNCTION 0x00458870 */
void MRKillLight_458870(void *obj)
{
    MRKillObject_458390((NODE *)obj);
}

typedef struct LNODE {
    PTR32(struct LNODE) next;
    PTR32(struct LNODE) prev;
    s32 field_8;
    s32 field_c;
    s32 field_10;
} LNODE;

/* FUNCTION 0x00458880 */
void MRUpdateViewportColourMatrix_458880(u8 *obj)
{
    u16 i = 0;
    LNODE *n = **(PTR32(PTR32(LNODE)) *)(obj + 0xf0);
    u8 *c;

    while (n) {
        if (i >= 3)
            return;
        c = *(PTR32(u8) *)(PTR_OF(u8 *, n->field_8) + 0x2c);
        switch (*(u16 *)c) {
        case 2:
        case 4:
            *(u16 *)(obj + i * 2 + 0x134) = c[4] << 4;
            *(u16 *)(obj + i * 2 + 0x13a) = c[5] << 4;
            *(u16 *)(obj + i * 2 + 0x140) = c[6] << 4;
            i++;
        }
        n = n->next;
    }
    for (; i < 3; i++) {
        *(u16 *)(obj + i * 2 + 0x134) = 0;
        *(u16 *)(obj + i * 2 + 0x13a) = 0;
        *(u16 *)(obj + i * 2 + 0x140) = 0;
    }
}


/* FUNCTION 0x00458940 */
void MRUpdateViewportLightMatrix_458940(u8 *obj)
{
    u16 i = 0;
    LNODE *n = **(PTR32(PTR32(LNODE)) *)(obj + 0xf0);

    while (n && i < 3) {
        switch (**(PTR32(u16) *)(PTR_OF(u8 *, n->field_8) + 0x2c)) {
        case 2:
            *(s16 *)(obj + i * 6 + 0x114) = *(s16 *)(*(PTR32(u8) *)(PTR_OF(u8 *, n->field_8) + 0xc) + 0x64);
            *(s16 *)(obj + i * 6 + 0x116) = *(s16 *)(*(PTR32(u8) *)(PTR_OF(u8 *, n->field_8) + 0xc) + 0x6a);
            *(s16 *)(obj + i * 6 + 0x118) = *(s16 *)(*(PTR32(u8) *)(PTR_OF(u8 *, n->field_8) + 0xc) + 0x70);
        case 4:
            i++;
        }
        n = n->next;
    }
}

/* PSX-style vector. */
typedef struct VEC {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VEC;

typedef struct SVEC {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVEC;

typedef struct MAT33 {
    s16 m[3][3];
} MAT33;

#ifdef FROGGER_PORT   /* the definition's parameter types */
struct MATRIX_; struct VECTOR_;
void Func_447400(struct MATRIX_ *m, void *in, struct VECTOR_ *out);
#else
void Func_447400(MAT33 *m, SVEC *in, VEC *out);
#endif
#ifdef FROGGER_PORT   /* the definition's parameter types */
struct VECTOR_;
void Func_447000(struct VECTOR_ *in, struct VECTOR_ *out);
#else
void Func_447000(VEC *in, VEC *out);
#endif

typedef struct MATRIX_ {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX_;
typedef struct VECTOR_ {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR_;
extern MATRIX_ g_4ab650;
extern PTR32(u8) g_488720;
void Func_447400(MATRIX_ *m, void *in, VECTOR_ *out);
u32 MRCalculateCustomInstanceLights_4589c0(u8 *obj, u32 mode, u8 *col, u8 *amb);
extern MATRIX_ g_4ab600;
void Func_447000(VECTOR_ *in, VECTOR_ *out);

extern PTR32(u8) g_49a850;
extern PTR32(MATRIX_) g_4ab670;
void Func_4478f0(void *dst, MATRIX_ *src);


/* Sets up the lighting for one object: up to three light directions (or
 * the scene's fixed light matrix), ambient and color matrices. Returns
 * bit 1 when the ambient color was set and bit 0 when the color matrix was. */
/* FUNCTION 0x004589c0 */
u32 MRCalculateCustomInstanceLights_4589c0(u8 *obj, u32 mode, u8 *col, u8 *amb)
{
    PTR32(u8) *slot;
    s32 k;
    s32 d;
    PTR32(LNODE) *list = *(PTR32(PTR32(LNODE)) *)(g_49a850 + 0xf0);
    u8 *f;
    u32 r = 0;
    u16 type;
    MATRIX_ *lm = g_4ab670;
    u16 i = 0;
    u8 *o;
    u16 *lf;
    VECTOR_ v;
    u8 *frame;
    LNODE *n;

    if ((*(s16 *)(g_49a850 + 0x106) == 0 || !(*(u16 *)(obj + 0xa) & 4)) && *(u16 *)(obj + 0xa) & 2) {
        *(u32 *)&g_4ab650.m[0][0] = *(u32 *)(g_49a850 + 0x114);
        *(u32 *)&g_4ab650.m[0][2] = *(u32 *)(g_49a850 + 0x118);
        *(u32 *)&g_4ab650.m[1][1] = *(u32 *)(g_49a850 + 0x11c);
        *(u32 *)&g_4ab650.m[2][0] = *(u32 *)(g_49a850 + 0x120);
        g_4ab650.m[2][2] = *(s16 *)(g_49a850 + 0x124);
    } else {
        if (*(u16 *)(obj + 0xa) & 0x80)
            frame = *(PTR32(u8) *)(obj + 0xc);
        else
            frame = *(PTR32(u8) *)(obj + 0xc) + 0x60;
        slot = (PTR32(u8) *)(obj + 0xc);
        n = *list;
        while (n && i < 3) {
            o = PTR_OF(u8 *, n->field_8);
            lf = *(PTR32(u16) *)(o + 0x2c);
            type = *lf;
            if (*(u16 *)(obj + 0xa) & type) {
                switch (type) {
                case 2:
                    if (*(u16 *)(o + 0xa) & 0x80)
                        f = *(PTR32(u8) *)(o + 0xc);
                    else
                        f = *(PTR32(u8) *)(o + 0xc) + 0x60;
                    lm->m[i][0] = *(s16 *)(f + 4);
                    lm->m[i][1] = *(s16 *)(f + 0xa);
                    lm->m[i][2] = *(s16 *)(f + 0x10);
                    break;
                case 4:
                    if (*(u16 *)(o + 0xa) & 0x80)
                        f = *(PTR32(u8) *)(o + 0xc);
                    else
                        f = *(PTR32(u8) *)(o + 0xc) + 0x60;
                    Func_447400((MATRIX_ *)(*slot + 0x60), obj + 0x10, &v);
                    v.vx = (*(s32 *)(frame + 0x14) - *(s32 *)(f + 0x14) + v.vx) >> 4;
                    v.vy = (*(s32 *)(frame + 0x18) - *(s32 *)(f + 0x18) + v.vy) >> 4;
                    v.vz = (*(s32 *)(frame + 0x1c) - *(s32 *)(f + 0x1c) + v.vz) >> 4;
                    d = (s32)((*(s32 *)(lf + 6) - *(u32 *)(lf + 4)) >> 8);
                    k = ((s32)(((*(u32 *)(lf + 4) >> 8) - v.vz * v.vz - v.vy * v.vy - v.vx * v.vx) * 0x100) / d + 0x100) * 0x10;
                    if (k <= 0)
                        k = 0;
                    if (k >= 0x1000)
                        k = 0x1000;
                    Func_447000(&v, &v);
                    lm->m[i][0] = (v.vx * k) >> 12;
                    lm->m[i][1] = (v.vy * k) >> 12;
                    lm->m[i][2] = (v.vz * k) >> 12;
                    break;
                default:
                    goto next;
                }
                i++;
            } else if (type & 6) {
                lm->m[i][0] = 0;
                lm->m[i][1] = 0;
                lm->m[i][2] = 0;
                i++;
            }
        next:
            n = n->next;
        }
    }
    if (!(*(u16 *)(obj + 0xa) & 1)) {
        *(u32 *)(g_488720 + 0x34) = 0;
        r = 2;
        *(u32 *)(g_488720 + 0x38) = 0;
        *(u32 *)(g_488720 + 0x3c) = 0;
    } else if (mode & 1 && !(mode & 2)) {
        *(u32 *)(g_488720 + 0x34) = amb[0] << 4;
        *(u32 *)(g_488720 + 0x38) = amb[1] << 4;
        *(u32 *)(g_488720 + 0x3c) = amb[2] << 4;
        r = 2;
    }
    if (mode & 2) {
        g_4ab600.m[2][2] = 0;
        *(u32 *)&g_4ab600.m[0][0] = 0;
        *(u32 *)&g_4ab600.m[0][2] = 0;
        *(u32 *)&g_4ab600.m[1][1] = 0;
        *(u32 *)&g_4ab600.m[2][0] = 0;
        g_4ab600.m[0][0] = col[0] << 5;
        g_4ab600.m[1][1] = col[1] << 5;
        g_4ab600.m[2][2] = col[2] << 5;
        Func_4478f0(&g_4ab600, (MATRIX_ *)(g_49a850 + 0x134));
        *(u32 *)(g_488720 + 0x40) = *(u32 *)&g_4ab600.m[0][0];
        *(u32 *)(g_488720 + 0x44) = *(u32 *)&g_4ab600.m[0][2];
        *(u32 *)(g_488720 + 0x48) = *(u32 *)&g_4ab600.m[1][1];
        *(u32 *)(g_488720 + 0x4c) = *(u32 *)&g_4ab600.m[2][0];
        *(u32 *)(g_488720 + 0x50) = *(u32 *)&g_4ab600.m[2][2];
        if (*(u16 *)(obj + 0xa) & 1) {
            if (mode & 1) {
                *(u32 *)(g_488720 + 0x34) = ((amb[0] * col[0]) >> 3) & ~0xf;
                *(u32 *)(g_488720 + 0x38) = ((amb[1] * col[1]) >> 3) & ~0xf;
                *(u32 *)(g_488720 + 0x3c) = ((amb[2] * col[2]) >> 3) & ~0xf;
            } else {
                *(u32 *)(g_488720 + 0x34) = ((g_49a850[0x154] * col[0]) >> 3) & ~0xf;
                *(u32 *)(g_488720 + 0x38) = ((g_49a850[0x155] * col[1]) >> 3) & ~0xf;
                *(u32 *)(g_488720 + 0x3c) = ((g_49a850[0x156] * col[2]) >> 3) & ~0xf;
            }
            r |= 2;
        }
        r |= 1;
    }
    return r;
}
