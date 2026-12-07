/* FROGGER.EXE, functions 0x4584a0 to 0x4587d0. */
#include <stddef.h>
#include "frogger.h"
void *MRAllocMem_446c60(u32 size, const char *name);
extern s16 g_499cb4;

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

extern PTR32(NODE) g_499cb0;
void Func_447170(s16 *rot, void *out);
#ifdef FROGGER_PORT   /* the definition's parameter types */
struct FRAME;
void MRUpdateFrameLWTransform_4586f0(struct FRAME *f);
#else
void MRUpdateFrameLWTransform_4586f0(void *frame);
#endif

/* FUNCTION 0x004584a0 */
s32 *MRCreateFrame_4584a0(s32 *pos, s16 *rot, void *parent)
{
    s32 *f = (s32 *)MRAllocMem_446c60(0x80, "MR_FRAME");

    *(u16 *)(f + 2) = 0;
    f[0] = (s32)g_499cb0->next;
    if (f[0])
        g_499cb0->next->prev = (NODE *)f;
    g_499cb0->next = (NODE *)f;
    f[1] = (s32)g_499cb0;
    g_499cb4++;
    Func_447170(rot, f + 3);
    f[8] = pos[0];
    f[9] = pos[1];
    f[10] = pos[2];
    f[11] = (s32)ADDR32(parent);
    f[12] = rot[0] << 16;
    f[13] = rot[1] << 16;
    f[14] = rot[2] << 16;
    f[16] = 0;
    f[17] = 0;
    f[18] = 0;
    f[20] = 0;
    f[21] = 0;
    f[22] = 0;
    *(u16 *)((u8 *)f + 10) = 0;
    MRUpdateFrameLWTransform_4586f0(PORT_CAST(struct FRAME *)f);
    return f;
}

void MRFreeMem_446e00(void *memory);
void MRKillFrame_458560(NODE *n);


/* FUNCTION 0x00458560 */
void MRKillFrame_458560(NODE *n)
{
    n->prev->next = n->next;
    if (n->next)
        n->next->prev = n->prev;
    if (!(n->type & 0x800))
        MRFreeMem_446e00(n);
    g_499cb4--;
}

typedef struct SVEC {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVEC;

typedef struct MAT33 {
    s16 m[3][3];
} MAT33;

/* Linked transform frame (allocated as "MR_FRAME"). */
typedef struct FRAME {
    PTR32(struct FRAME) next;
    PTR32(struct FRAME) prev;
    u16 flags;
    s16 count;
    MAT33 local;
    s16 pad_1e;
    s32 t[3];
    PTR32(struct FRAME) parent;
    s32 rot[4];
    s32 field_40[4];
    s32 field_50[4];
    MAT33 world;
    s16 pad_72;
    s32 wt[3];
} FRAME;

/* FUNCTION 0x00458590 */
void MRUpdateFrames_458590(void)
{
    FRAME *f;
    FRAME *p;
    FRAME **sp;
    SVEC sv;
    FRAME *stack[8];

    for (f = (FRAME *)g_499cb0->next; f; f = f->next) {
        f->flags &= ~0x10;
        if (!(f->flags & 2)) {
            f->t[0] += f->field_40[0] >> 16;
            f->t[1] += f->field_40[1] >> 16;
            f->t[2] += f->field_40[2] >> 16;
            if (f->field_50[0] || f->field_50[1] || f->field_50[2]) {
                f->rot[0] += f->field_50[0];
                f->rot[1] += f->field_50[1];
                f->rot[2] += f->field_50[2];
                f->flags |= 1;
            }
            if (f->flags & 1) {
                sv.vx = f->rot[0] >> 16;
                sv.vy = f->rot[1] >> 16;
                sv.vz = f->rot[2] >> 16;
                Func_447170(&sv.vx, &f->local);
                f->flags &= ~1;
                f->flags |= 0x10;
            }
        }
        f->flags &= ~8;
    }
    for (f = (FRAME *)g_499cb0->next; f; f = f->next) {
        if (!(f->flags & 2)) {
            sp = stack;
            for (p = f; p; p = p->parent)
                if (!(p->flags & 8))
                    *sp++ = p;
            while (sp > stack) {
                MRUpdateFrameLWTransform_4586f0(*--sp);
                (*sp)->flags |= 8;
            }
        } else {
            f->flags &= ~2;
        }
    }
}

/* PSX-style vector. */
typedef struct VEC {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VEC;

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
void Func_447400(MATRIX_ *m, void *in, VECTOR_ *out);
void Func_447ab0(MAT33 *a, MAT33 *b);

/* FUNCTION 0x004586f0 */
void MRUpdateFrameLWTransform_4586f0(FRAME *f)
{
    FRAME *p;
    SVEC sv;
    VEC v;

    /* Matrix copy as four words and a halfword. */
    *(u32 *)&f->world.m[0][0] = *(u32 *)&f->local.m[0][0];
    *(u32 *)&f->world.m[0][2] = *(u32 *)&f->local.m[0][2];
    *(u32 *)&f->world.m[1][1] = *(u32 *)&f->local.m[1][1];
    *(u32 *)&f->world.m[2][0] = *(u32 *)&f->local.m[2][0];
    f->world.m[2][2] = f->local.m[2][2];
    f->wt[0] = 0;
    f->wt[1] = 0;
    f->wt[2] = 0;
    p = f;
    while (p->parent) {
        sv.vx = (s16)p->t[0];
        sv.vy = (s16)p->t[1];
        sv.vz = (s16)p->t[2];
        Func_447400(PORT_CAST(struct MATRIX_ *)&p->parent->world, PORT_CAST(struct VECTOR_ *)&sv, PORT_CAST(struct VECTOR_ *)&v);
        f->wt[0] += v.vx;
        f->wt[1] += v.vy;
        f->wt[2] += v.vz;
        Func_447ab0(&p->parent->local, &f->world);
        p = p->parent;
    }
    f->wt[0] += p->t[0];
    f->wt[1] += p->t[1];
    f->wt[2] += p->t[2];
}
void Func_447000(VECTOR_ *in, VECTOR_ *out);


void MRGenerateMatrixFromZAxisAndZYPlane_45b040(void *obj, VEC *v, u32 *out);

/* FUNCTION 0x004587d0 */
void MRPointMatrixAtVector_4587d0(u8 *obj, s32 *pos, u32 *out)
{
    VEC d;

    d.vx = pos[0] - *(s32 *)(obj + 0x14);
    d.vy = pos[1] - *(s32 *)(obj + 0x18);
    d.vz = pos[2] - *(s32 *)(obj + 0x1c);
    Func_447000(PORT_CAST(struct VECTOR_ *)&d, PORT_CAST(struct VECTOR_ *)&d);
    MRGenerateMatrixFromZAxisAndZYPlane_45b040(obj, &d, out);
}
/* ---- Variables ---- */
#ifndef FROGGER_PORT
PTR32(NODE) g_499cb0;
s16 g_499cb4;
#endif
