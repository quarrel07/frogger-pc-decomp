/* FROGGER.EXE, functions 0x424fd0 to 0x4278b0. */
#include <stddef.h>
#include "frogger.h"

/* Entity owner passed to the update callbacks. */
typedef struct ENTITY {
    u32 field_00;
    u32 field_04;
    PTR32(u8) field_08;
    u32 field_0c;
    PTR32(u8) field_10;
    u32 field_14[8];
    PTR32(u8) field_34;
    u32 field_38[5];
    PTR32(void) field_4c;
    u32 field_50;
    u32 field_54;
} ENTITY;

typedef struct TEXTURE_INFO {
    u32 field_00;
    u16 field_04;
    u16 field_06;
    u16 field_08;
    u16 field_0a;
    u16 field_0c;
    u16 field_0e;
} TEXTURE_INFO;

/* 0x30-byte textured quad primitive. */
typedef struct QUAD_PRIM {
    u32 tag;
    u32 flags;
    u32 texture;
    u8 r, g, b, code;
    u32 field_10;
    u16 u0;
    u16 field_16;
    u32 field_18;
    u16 u1;
    u16 field_1e;
    u32 field_20;
    u16 u2;
    u16 field_26;
    u32 field_28;
    u16 u3;
    u16 field_2e;
} QUAD_PRIM;

typedef struct SVEC {
    s16 x, y, z, pad;
} SVEC;

/* A rotation matrix with a translation (as on the PlayStation). */
typedef struct MATRIX {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

/* A screen-space quad primitive: header and four vertices. */
typedef struct SPRITE_PRIM {
    u32 tag;
    u32 flags;
    u32 texture;
    u8 r, g, b, code;       /* +0xc */
    struct {
        s16 x, y;
        u16 uv;
        s16 z;
    } v[4];                 /* +0x10 */
} SPRITE_PRIM;

/* Geometry transform registers used here. */
typedef struct GTE_IO {
    u32 v0[2];
    u8 field_8[0x30];
    u32 sxy2;               /* +0x38 */
    u8 field_3c[0x10];
    s32 otz;                /* +0x4c */
} GTE_IO;

/* Store a GTE result in the caller's variable as a 32-bit word, as the PlayStation's
   gte_stsxy, gte_stsz and gte_stsz4c do. The fourth screen depth is the otz field. */
#define GTE_STSXY(p) (*(u32 *)(p) = g_48871c->sxy2)
#define GTE_STSZ(p) (*(u32 *)(p) = g_48871c->otz)

#define GTE_STSZ4(p) (((u32 *)(p))[0] = ((u32 *)g_48871c)[0x10], ((u32 *)(p))[1] = ((u32 *)g_48871c)[0x11], \
                      ((u32 *)(p))[2] = ((u32 *)g_48871c)[0x12], ((u32 *)(p))[3] = ((u32 *)g_48871c)[0x13])

typedef struct PARTICLE {
    s32 x, y, z;
    s32 field_c;
    s32 vx, vy, vz;
    s32 field_1c;
    s32 life;
    s32 field_24;
} PARTICLE;

typedef struct PART_GROUP {
    u16 field_0;
    u16 flags;
    u8 field_4[0x10];
    s32 gravity;
    u16 count;
    s16 timer;
    u16 field_1c;
    u16 life;
    PTR32(PARTICLE) parts;
    u8 field_24[0x10];
    u16 next;
    u16 field_36;
    PTR32(u8) src;
} PART_GROUP;

/* A 0x30-byte four-color primitive (colors at +0x8, +0x10, +0x18, +0x20). */
typedef struct G4_PRIM {
    u32 tag;
    u32 flags;
    u8 r0, g0, b0, code0;   /* +0x8 */
    u32 field_c;
    u8 r1, g1, b1, code1;   /* +0x10 */
    u32 field_14;
    u8 r2, g2, b2, code2;   /* +0x18 */
    u32 field_1c;
    u8 r3, g3, b3, code3;   /* +0x20 */
    u32 field_24;
    u16 field_28;
    u16 field_2a;
    u16 field_2c;
    u16 field_2e;
} G4_PRIM;

typedef struct VECTOR {
    s32 x, y, z, pad;
} VECTOR;

extern TEXTURE_INFO g_48f9b0;
extern s32 g_MRFrame_index_49aaa0;
extern u32 g_part_list_count_494764;
extern s32 g_49476c;
extern u32 g_495124;
extern PTR32(GTE_IO) g_48871c;
extern PTR32(MATRIX) g_488720;
extern PTR32(MATRIX) g_4ab700;
extern s16 g_49aa66;
extern u16 g_49aa5c;
extern PTR32(u32) g_49a85c;
extern s32 g_Game_display_width_a_4951c8;
extern s32 g_Game_display_height_49512c;
extern u32 g_475778[2];
extern PTR32(u8) g_MRWorldtrans_ptr_4ab620;
extern s32 g_Game_timer_4950c4;
extern MATRIX g_476028;
extern u32 g_475fa8[];
extern u32 g_476020[2];
extern u32 g_476160[6];
extern u32 g_476178[2];

void __cdecl Func_44ce50(void *a, void *b);
int __cdecl abs(int);
s32 __cdecl Func_446ee0(s32 angle);
void __cdecl Func_447660(SVEC *in, s32 *out);
void __cdecl Func_448600(void);
void __cdecl Func_44ce30(u32 *ot, SPRITE_PRIM *p);
void __cdecl SetupABRChangeFT3_403250(G4_PRIM *p, s32 a);
s32 __cdecl Func_446f00(s32 angle);
void __cdecl Func_448860(void);
int __cdecl rand(void);
void __cdecl Func_447400(MATRIX *m, SVEC *v, VECTOR *out);
void __cdecl Hilite_exhaust_add_425ea0(u8 *obj);
void WriteAxesAsMatrix_427b20(s16 *m, s32 *a, s32 *b, s32 *c);
void __cdecl Func_4472c0(s32 *a, s32 *b, s32 *out);
void __cdecl Func_447c70(MATRIX *a, MATRIX *b, MATRIX *out);

#pragma intrinsic(abs)

/* FUNCTION 0x00424fd0 */
void Pickup_prim_init_424fd0(ENTITY *e)
{
    u8 *g = *(PTR32(u8) *)(e->field_08 + 0x2c);
    QUAD_PRIM *p = PTR_OF(QUAD_PRIM *, e->field_0c);
    u32 n = 2;

    while (n--) {
        *(u32 *)&p->r = **(PTR32(u32) *)(g + 0x2c);
        p->flags = 0x20003;
        p->field_16 = 1;
        p->field_1e = 1;
        p->field_26 = 1;
        p->field_2e = 1;
        p->flags |= 0x40000;
        p->u0 = g_48f9b0.field_04;
        p->u1 = g_48f9b0.field_08;
        p->texture = g_48f9b0.field_0a;
        p->code = 0x80;
        p->u2 = g_48f9b0.field_0c;
        p->u3 = g_48f9b0.field_0e;
        Func_44ce50(p, p + 1);
        p++;
        *(u32 *)&p->r = 0x808080;
        p->flags = 0x20003;
        p->field_16 = 1;
        p->field_1e = 1;
        p->field_26 = 1;
        p->field_2e = 1;
        p++;
    }
}

/* FUNCTION 0x00425090 */
void Pickup_move_425090(u8 *obj)
{
    u8 *g = *(PTR32(u8) *)(obj + 0x2c);
    u8 *s = *(PTR32(u8) *)(g + 0x20);
    if (g_MRFrame_index_49aaa0 == 0) {
        if ((*(PTR32(s32) *)(g + 0x2c))[++*(s32 *)(s + 0x20) + 2] == 0)
            *(s32 *)(s + 0x20) = 0;
    }
    s += 0x28;
    *(s32 *)(s + 0x20) = (*(s32 *)(s + 0x20) + 0x100) & 0xfff;
}
/* FUNCTION 0x004250e0 */
void Pickup_disp_4250e0(u8 *obj, u8 *cam)
{
    SVEC v;
    u8 *g = *(PTR32(u8) *)(*(PTR32(u8) *)(obj + 8) + 0x2c);
    s32 shift;
    u32 r;
    s32 otz;
    u32 sxy;
    if (!(*(u16 *)(g + 2) & 4)) {
        u8 *s;
        MATRIX *m;
        SPRITE_PRIM *p;
        TEXTURE_INFO *t;
        u16 w;
        u16 h;
        v.x = -(s16)*(s32 *)(cam + 0xa0);
        v.y = -(s16)*(s32 *)(cam + 0xa4);
        v.z = -(s16)*(s32 *)(cam + 0xa8);
        ((u32 *)g_488720)[0] = *(u32 *)(cam + 0x8c);
        ((u32 *)g_488720)[1] = *(u32 *)(cam + 0x90);
        ((u32 *)g_488720)[2] = *(u32 *)(cam + 0x94);
        ((u32 *)g_488720)[3] = *(u32 *)(cam + 0x98);
        ((u32 *)g_488720)[4] = *(u32 *)(cam + 0x9c);
        Func_447660(&v, g_4ab700->t);
        g_488720->t[0] = g_4ab700->t[0];
        g_488720->t[1] = g_4ab700->t[1];
        g_488720->t[2] = g_4ab700->t[2];
        p = *(PTR32(SPRITE_PRIM) *)(obj + 0xc + g_MRFrame_index_49aaa0 * 4);
        s = *(PTR32(u8) *)(g + 0x20);
        t = ((PTR32(TEXTURE_INFO) *)(*(PTR32(u8) *)(g + 0x2c) + 8))[*(s32 *)(s + 0x20)];
        s += 0x28;
        m = *(PTR32(MATRIX) *)(*(PTR32(u8) *)(obj + 8) + 0xc);
        if (!(*(u16 *)(*(PTR32(u8) *)(obj + 8) + 0xa) & 0x80))
            m = (MATRIX *)((u8 *)m + 0x60);
        v.x = (s16)m->t[0];
        v.y = (s16)m->t[1];
        v.z = (s16)m->t[2];
        g_48871c->v0[0] = ((u32 *)&v)[0];
        g_48871c->v0[1] = ((u32 *)&v)[1];
        Func_448600();
        GTE_STSZ(&otz);
        otz >>= g_49aa66;
        otz -= 0x10;
        if (otz > 0 && otz < g_49aa5c) {
            GTE_STSXY(&sxy);
            if (abs(((s16 *)&sxy)[1]) < 0x300) {
                if (g_part_list_count_494764 > 2)
                    shift = 9;
                else
                    shift = 8;
                if (g_49476c == 1 && (g_495124 & 1)) {
                    r = Func_446ee0(*(s32 *)(s + 0x20)) * 8 + 0x1c000;
                    w = (*(s16 *)(cam + 0x10) * ((u8 *)&g_48f9b0)[2] * r / g_Game_display_width_a_4951c8 / otz) >> shift;
                    h = (*(s16 *)(cam + 0x12) * ((u8 *)&g_48f9b0)[3] * r / g_Game_display_height_49512c / otz) >> shift;
                    p->v[0].x = ((s16 *)&sxy)[0] - w;
                    p->v[2].x = ((s16 *)&sxy)[0] - w;
                    p->v[1].x = w + ((s16 *)&sxy)[0];
                    p->v[3].x = w + ((s16 *)&sxy)[0];
                    p->v[0].y = ((s16 *)&sxy)[1] - h;
                    p->v[1].y = ((s16 *)&sxy)[1] - h;
                    p->v[3].y = h + ((s16 *)&sxy)[1];
                    p->v[2].y = h + ((s16 *)&sxy)[1];
                    Func_44ce30(g_49a85c + otz, p);
                    p++;
                }
                Func_44ce30(g_49a85c + otz, p);
                r = *(u32 *)(*(PTR32(u8) *)(g + 0x2c) + 4);
                w = (((u8 *)t)[2] * *(s16 *)(cam + 0x10) * r / g_Game_display_width_a_4951c8 / otz) >> shift;
                h = (((u8 *)t)[3] * *(s16 *)(cam + 0x12) * r / g_Game_display_height_49512c / otz) >> shift;
                p->v[0].x = ((s16 *)&sxy)[0] - w;
                p->v[2].x = ((s16 *)&sxy)[0] - w;
                p->v[1].x = w + ((s16 *)&sxy)[0];
                p->v[3].x = w + ((s16 *)&sxy)[0];
                p->v[0].y = ((s16 *)&sxy)[1] - h;
                p->v[1].y = ((s16 *)&sxy)[1] - h;
                p->v[3].y = h + ((s16 *)&sxy)[1];
                p->v[2].y = h + ((s16 *)&sxy)[1];
                p->v[0].uv = t->field_04;
                p->v[1].uv = t->field_08;
                p->texture = t->field_0a;
                p->v[2].uv = t->field_0c;
                p->v[3].uv = t->field_0e;
            }
        }
    }
}

/* Sets the flags, the code and the texture of every quad (two for each part). */
/* FUNCTION 0x00425460 */
void Particle_ft4_prim_init_425460(u8 *obj)
{
    u8 *g = *(PTR32(u8) *)(*(PTR32(u8) *)(obj + 8) + 0x2c);
    u32 n = *(u16 *)(g + 0x18) * 2;
    QUAD_PRIM *p = *(PTR32(QUAD_PRIM) *)(obj + 0xc);
    TEXTURE_INFO *t = *(PTR32(TEXTURE_INFO) *)(g + 0x30);
    while (n--) {
        p->flags = 0x20003;
        p->field_16 = 1;
        p->field_1e = 1;
        p->field_26 = 1;
        p->field_2e = 1;
        p->flags |= 0x40000;
        p->u0 = t->field_04;
        p->u1 = t->field_08;
        p->texture = t->field_0a;
        p->u2 = t->field_0c;
        p->u3 = t->field_0e;
        p->code = 0x80;
        p++;
    }
}

/* The same, but the texture is one more pointer away, and the code stays as it is. */
/* FUNCTION 0x004254f0 */
void Particle_ft4_prim_list_init_4254f0(u8 *obj)
{
    u8 *g = *(PTR32(u8) *)(*(PTR32(u8) *)(obj + 8) + 0x2c);
    u32 n = *(u16 *)(g + 0x18) * 2;
    QUAD_PRIM *p = *(PTR32(QUAD_PRIM) *)(obj + 0xc);
    TEXTURE_INFO *t = **(PTR32(PTR32(TEXTURE_INFO)) *)(g + 0x30);
    while (n--) {
        p->flags = 0x20003;
        p->field_16 = 1;
        p->field_1e = 1;
        p->field_26 = 1;
        p->field_2e = 1;
        p->flags |= 0x40000;
        p->u0 = t->field_04;
        p->u1 = t->field_08;
        p->texture = t->field_0a;
        p->u2 = t->field_0c;
        p->u3 = t->field_0e;
        p++;
    }
}

/* Counts the timer down. When it reaches 0, bit 0 of byte 0xb in the object is set. */
/* FUNCTION 0x00425580 */
void Particle_no_geometry_move_425580(u8 *obj)
{
    PART_GROUP *g = *(PTR32(PART_GROUP) *)(obj + 0x2c);
    if (g->timer > 0) {
        if (--g->timer == 0)
            obj[0xb] |= 1;
    }
}

/* FUNCTION 0x004255a0 */
void Frog_pop_explosion_prim_init_4255a0(u8 *obj)
{
    G4_PRIM *p = *(PTR32(G4_PRIM) *)(obj + 0xc);
    s32 k = 2;
    do {
        u32 n;
        SetupABRChangeFT3_403250(p, 1);
        p += 2;
        Func_44ce50(p - 2, p);
        n = 8;
        while (n--) {
            p->flags = 0x10005;
            p->field_28 = 1;
            p->field_2a = 1;
            p->field_2c = 1;
            p->field_2e = 1;
            p->r0 = 0xff;
            p->g0 = 0x80;
            p->b0 = 0x80;
            p->code0 = 0x80;
            p->r1 = 0xff;
            p->g1 = 0x80;
            p->b1 = 0x80;
            p->code1 = 0x80;
            p->r2 = 0;
            p->g2 = 0;
            p->b2 = 0;
            p->code2 = 0x80;
            p->r3 = 0;
            p->g3 = 0;
            p->b3 = 0;
            p->code3 = 0x80;
            p->flags |= 0x40000;
            p++;
            if (n != 0)
                Func_44ce50(p - 1, p);
        }
    } while (--k);
}

/* Empty function. */
/* FUNCTION 0x00425670 */
void __cdecl Pickup_explosion_disp_425670(void)
{
}
/* FUNCTION 0x00425680 */
void Frog_pop_explosion_disp_425680(u8 *obj, u8 *cam)
{
    u8 *o = *(PTR32(u8) *)(obj + 8);
    u8 *g = *(PTR32(u8) *)(o + 0x2c);
    SVEC v;
    u32 col;
    s16 n;
    if (*(s16 *)(g + 0x1a) != 0) {
        s16 n2;
        s16 cnt;
        s32 w;
        s16 k;
        s32 c;
        s32 s;
        u32 *src;
        u32 *pc;
        u32 *pq;
        u8 *pr;
        u8 *pn;
        if (*(u16 *)(o + 0xa) & 0x80)
            g_MRWorldtrans_ptr_4ab620 = *(PTR32(u8) *)(o + 0xc);
        else
            g_MRWorldtrans_ptr_4ab620 = *(PTR32(u8) *)(o + 0xc) + 0x60;
        v.x = *(s32 *)(g_MRWorldtrans_ptr_4ab620 + 0x14) - *(s16 *)(cam + 0xa0);
        v.y = *(s32 *)(g_MRWorldtrans_ptr_4ab620 + 0x18) - *(s16 *)(cam + 0xa4);
        v.z = *(s32 *)(g_MRWorldtrans_ptr_4ab620 + 0x1c) - *(s16 *)(cam + 0xa8);
        ((u32 *)g_488720)[0] = *(u32 *)(cam + 0x8c);
        ((u32 *)g_488720)[1] = *(u32 *)(cam + 0x90);
        ((u32 *)g_488720)[2] = *(u32 *)(cam + 0x94);
        ((u32 *)g_488720)[3] = *(u32 *)(cam + 0x98);
        ((u32 *)g_488720)[4] = *(u32 *)(cam + 0x9c);
        Func_447660(&v, g_4ab700->t);
        g_488720->t[0] = g_4ab700->t[0];
        g_488720->t[1] = g_4ab700->t[1];
        g_488720->t[2] = g_4ab700->t[2];
        g_48871c->v0[0] = g_475778[0];
        g_48871c->v0[1] = g_475778[1];
        Func_448600();
        col = g_48871c->sxy2;
        /* Screen offset (OFX, OFY) at the projected center. */
        ((s32 *)g_488720)[0x18] = ((s16 *)&col)[0] << 16;
        ((s32 *)g_488720)[0x19] = ((s16 *)&col)[1] << 16;
        cnt = *(s16 *)(g + 0x1a);
        col = cnt * 8 + 0x3a000000;
        w = *(s32 *)(g + 0x30) * cnt;
        k = (0x28 - cnt) * 2;
        if (g_495124 & 1) {
            c = (Func_446f00(g_Game_timer_4950c4 << 7) * k) >> 12;
            s = (Func_446ee0(g_Game_timer_4950c4 << 7) * k) >> 12;
        } else {
            c = (Func_446f00(g_Game_timer_4950c4 << 7) * k) >> 14;
            s = (Func_446ee0(g_Game_timer_4950c4 << 7) * k) >> 14;
        }
        g_476028.m[0][0] = (s16)c;
        g_476028.m[0][1] = -(s16)s;
        g_476028.m[1][0] = (s16)s;
        g_476028.m[1][1] = (s16)c;
        ((u32 *)g_488720)[0] = ((u32 *)&g_476028)[0];
        ((u32 *)g_488720)[1] = ((u32 *)&g_476028)[1];
        ((u32 *)g_488720)[2] = ((u32 *)&g_476028)[2];
        ((u32 *)g_488720)[3] = ((u32 *)&g_476028)[3];
        ((u32 *)g_488720)[4] = ((u32 *)&g_476028)[4];
        ((u32 *)g_488720)[5] = ((u32 *)&g_476028)[5];
        ((u32 *)g_488720)[6] = ((u32 *)&g_476028)[6];
        ((u32 *)g_488720)[7] = ((u32 *)&g_476028)[7];
        pc = (u32 *)(*(PTR32(u8) *)(obj + 0xc + g_MRFrame_index_49aaa0 * 4) + 0x60);
        pq = pc + 3;
        pc += 2;
        *(u16 *)&n = 4;
        src = g_475fa8;
        do {
            ((u32 *)g_48871c)[0] = src[0];
            ((u32 *)g_48871c)[1] = src[1];
            ((u32 *)g_48871c)[2] = src[2];
            ((u32 *)g_48871c)[3] = src[3];
            ((u32 *)g_48871c)[4] = src[4];
            ((u32 *)g_48871c)[5] = src[5];
            src += 6;
            Func_448860();
            pc[0] = col;
            pc[4] = w;
            pc += 12;
            pc[0] = col;
            pc[4] = w;
            if (n == 2)
                pc -= 0x52;
            else
                pc += 12;
            pc[0] = col;
            pc[4] = w;
            pc += 12;
            pq[0] = ((u32 *)g_48871c)[0xc];
            pq += 12;
            pq[0] = ((u32 *)g_48871c)[0xd];
            if (n == 2)
                pq -= 0x50;
            else
                pq += 12;
            pq[0] = g_48871c->sxy2;
            pq += 12;
        } while (n--);
        pr = *(PTR32(u8) *)(obj + 0xc + g_MRFrame_index_49aaa0 * 4) + 0x1b0;
        g_48871c->v0[0] = g_476020[0];
        g_48871c->v0[1] = g_476020[1];
        Func_448600();
        *(u32 *)(pr + 0x1c) = g_48871c->sxy2;
        *(u32 *)(pr + 0x10) = col;
        *(u32 *)(pr + 0x20) = w;
        pr[0x23] = 0x80;
        pr[0x1b] = 0x80;
        pr[0x13] = 0x80;
        pr[0xb] = 0x80;
        pn = *(PTR32(u8) *)(obj + 0xc + g_MRFrame_index_49aaa0 * 4) + 0x60;
        *(u32 *)(pr + 0x14) = *(u32 *)(pn + 0xc);
        pn += 0x150;
        *(u32 *)(pr + 0x24) = *(u32 *)(pn - 0x134);
        n2 = 6;
        do {
            pr -= 0x30;
            *(u32 *)(pr + 0x14) = *(u32 *)(pn + 0xc);
            pn -= 0x30;
            *(u32 *)(pr + 0x24) = *(u32 *)(pn + 0x4c);
            pr[0x23] = 0x80;
            pr[0x1b] = 0x80;
            pr[0x13] = 0x80;
            pr[0xb] = 0x80;
        } while (n2--);
        Func_44ce30(g_49a85c + 2, (SPRITE_PRIM *)(pr - 0x60));
        Func_44ce30(g_49a85c + 2, (SPRITE_PRIM *)pr);
        Func_44ce30(g_49a85c + 2, (SPRITE_PRIM *)(pr + 0x30));
        Func_44ce30(g_49a85c + 2, (SPRITE_PRIM *)(pr + 0x60));
        Func_44ce30(g_49a85c + 2, (SPRITE_PRIM *)(pr + 0x90));
        Func_44ce30(g_49a85c + 2, (SPRITE_PRIM *)(pr + 0xc0));
        Func_44ce30(g_49a85c + 2, (SPRITE_PRIM *)(pr + 0xf0));
        Func_44ce30(g_49a85c + 2, (SPRITE_PRIM *)(pr + 0x120));
        pr += 0x150;
        Func_44ce30(g_49a85c + 2, (SPRITE_PRIM *)pr);
        ((s32 *)g_488720)[0x18] = *(u16 *)(cam + 0x3c) << 16;
        ((s32 *)g_488720)[0x19] = *(u16 *)(cam + 0x3e) << 16;
    }
    /* needs a readable rewrite: n is set through an unsigned view to keep it in memory */
}

/* Unused names: they keep the next functions identical. */
typedef char pad_425b90_0[1], pad_425b90_1[1], pad_425b90_2[1], pad_425b90_3[1], pad_425b90_4[1], pad_425b90_5[1], pad_425b90_6[1], pad_425b90_7[1], pad_425b90_8[1], pad_425b90_9[1], pad_425b90_10[1], pad_425b90_11[1], pad_425b90_12[1], pad_425b90_13[1];

/* FUNCTION 0x00425b90 */
void Hilite_exhaust_disp_425b90(u8 *obj, u8 *cam)
{
    PART_GROUP *g = *(PTR32(PART_GROUP) *)(*(PTR32(u8) *)(obj + 8) + 0x2c);
    u32 h;
    SVEC v;
    u8 *src = g->src;
    s32 otz;
    u32 w;
    u32 sxy;
    if (!(g->flags & 4)) {
        s32 b;
        u8 *col;
        u8 *t;
        s32 a;
        s32 gg;
        s32 r;
        u32 n;
        PARTICLE *q;
        u32 sc;
        SPRITE_PRIM *p;
        v.x = -(s16)*(s32 *)(cam + 0xa0);
        v.y = -(s16)*(s32 *)(cam + 0xa4);
        v.z = -(s16)*(s32 *)(cam + 0xa8);
        ((u32 *)g_488720)[0] = *(u32 *)(cam + 0x8c);
        ((u32 *)g_488720)[1] = *(u32 *)(cam + 0x90);
        ((u32 *)g_488720)[2] = *(u32 *)(cam + 0x94);
        ((u32 *)g_488720)[3] = *(u32 *)(cam + 0x98);
        ((u32 *)g_488720)[4] = *(u32 *)(cam + 0x9c);
        Func_447660(&v, g_4ab700->t);
        g_488720->t[0] = g_4ab700->t[0];
        g_488720->t[1] = g_4ab700->t[1];
        g_488720->t[2] = g_4ab700->t[2];
        q = g->parts;
        p = *(PTR32(SPRITE_PRIM) *)(obj + 0xc + g_MRFrame_index_49aaa0 * 4);
        col = *(PTR32(u8) *)(g->field_24 + 0xc);
        sc = *(u32 *)(g->field_24 + 8);
        w = col[2] * *(s16 *)(cam + 0x10) * sc >> 8;
        h = col[3] * *(s16 *)(cam + 0x12) * sc >> 8;
        t = *(PTR32(u8) *)(*(PTR32(u8) *)(src + 0x40) + 8);
        if (t != 0) {
            t = *(PTR32(u8) *)(t + 0x3c);
            r = t[0x10];
            gg = t[0x11];
            b = t[0x12];
        } else {
            r = 0x80;
            gg = 0x80;
            b = 0x80;
        }
        n = g->count;
        while (n--) {
            if (q->life != 0) {
                v.x = q->x >> 16;
                v.y = q->y >> 16;
                v.z = q->z >> 16;
                g_48871c->v0[0] = ((u32 *)&v)[0];
                g_48871c->v0[1] = ((u32 *)&v)[1];
                Func_448600();
                GTE_STSZ(&otz);
                otz >>= g_49aa66;
                otz += 0x10;
                if (otz > 0 && otz < g_49aa5c) {
                    s16 sw = ((s32)w / otz) >> 8;
                    if (sw < 0x60) {
                        s16 sh = ((s32)h / otz) >> 8;
                        s32 dz[4];
                        GTE_STSXY(&sxy);
                        p->v[0].x = ((s16 *)&sxy)[0] - sw;
                        p->v[2].x = ((s16 *)&sxy)[0] - sw;
                        p->v[1].x = sw + ((s16 *)&sxy)[0];
                        p->v[3].x = sw + ((s16 *)&sxy)[0];
                        p->v[0].y = ((s16 *)&sxy)[1] - sh;
                        p->v[1].y = ((s16 *)&sxy)[1] - sh;
                        p->v[3].y = sh + ((s16 *)&sxy)[1];
                        p->v[2].y = sh + ((s16 *)&sxy)[1];
                        GTE_STSZ4(dz);
                        p->v[0].z = (s16)dz[0];
                        p->v[1].z = (s16)dz[1];
                        p->v[2].z = (s16)dz[2];
                        p->v[3].z = (s16)dz[3];
                        a = (u32)q->life << 4;
                        if ((u32)a >= 0xff)
                            a = 0xff;
                        p->r = a < r ? a : r;
                        p->g = a < gg ? a : gg;
                        p->b = a < b ? a : b;
                        Func_44ce30(g_49a85c + otz, p);
                    }
                }
            }
            q++;
            p++;
        }
    }
}

/* Starts the next particle at the source's position, with a random speed. */
/* FUNCTION 0x00425ea0 */
void Hilite_exhaust_add_425ea0(u8 *obj)
{
    PART_GROUP *g = *(PTR32(PART_GROUP) *)(obj + 0x2c);
    u8 *src = g->src;
    PARTICLE *p = &g->parts[g->next++];
    SVEC v;
    VECTOR out;
    if (g->count == g->next)
        g->next = 0;
    p->life = g->life;
    p->field_24 = 0;
    v.x = (rand() & 0xf) - 8;
    v.y = (rand() & 0xf) - 8;
    v.z = -0x10;
    Func_447400((MATRIX *)(src + 0xc), &v, &out);
    p->vx = out.x << 16;
    p->vy = out.y << 16;
    p->vz = out.z << 16;
    p->x = ((MATRIX *)(src + 0xc))->t[0] << 16;
    p->y = ((MATRIX *)(src + 0xc))->t[1] << 16;
    p->z = ((MATRIX *)(src + 0xc))->t[2] << 16;
}

/* FUNCTION 0x00425f70 */
void Hilite_exhaust_move_425f70(u8 *obj)
{
    PART_GROUP *g = *(PTR32(PART_GROUP) *)(obj + 0x2c);
    PARTICLE *p;
    u32 n = g->count;
    p = g->parts;
    if (!(g->flags & 1) && (rand() & 1))
        Hilite_exhaust_add_425ea0(obj);
    g->flags |= 4;
    while (n--) {
        if (p->life != 0) {
            p->life--;
            g->flags &= ~4;
            p->x += p->vx;
            p->y += p->vy;
            p->vy += g->gravity;
            p->z += p->vz;
        }
        p++;
    }
    if (g->timer > 0) {
        if (--g->timer == 0)
            g->flags |= 2;
    } else if (g->timer == 0 && (g->flags & 4)) {
        obj[0xb] |= 1;
    }
}

/* Unused names: they keep the next functions identical. */
typedef char pad_426020_0[1], pad_426020_1[1], pad_426020_2[1], pad_426020_3[1], pad_426020_4[1], pad_426020_5[1], pad_426020_6[1], pad_426020_7[1], pad_426020_8[1], pad_426020_9[1], pad_426020_10[1], pad_426020_11[1], pad_426020_12[1], pad_426020_13[1], pad_426020_14[1];

/* FUNCTION 0x00426020 */
void FrogEffectSlippingDisp_426020(u8 *obj, u8 *cam)
{
    s32 otz;
    u32 sxy;
    SVEC v;
    if (!(*(u16 *)(*(PTR32(u8) *)(obj + 8) + 0xa) & 0x100)) {
        PART_GROUP *g = *(PTR32(PART_GROUP) *)(*(PTR32(u8) *)(obj + 8) + 0x2c);
        u32 n;
        PARTICLE *q;
        s32 sh;
        SPRITE_PRIM *p;
        s32 sw;
        v.x = -(s16)*(s32 *)(cam + 0xa0);
        v.y = -(s16)*(s32 *)(cam + 0xa4);
        v.z = -(s16)*(s32 *)(cam + 0xa8);
        ((u32 *)g_488720)[0] = *(u32 *)(cam + 0x8c);
        ((u32 *)g_488720)[1] = *(u32 *)(cam + 0x90);
        ((u32 *)g_488720)[2] = *(u32 *)(cam + 0x94);
        ((u32 *)g_488720)[3] = *(u32 *)(cam + 0x98);
        ((u32 *)g_488720)[4] = *(u32 *)(cam + 0x9c);
        Func_447660(&v, g_4ab700->t);
        g_488720->t[0] = g_4ab700->t[0];
        g_488720->t[1] = g_4ab700->t[1];
        g_488720->t[2] = g_4ab700->t[2];
        q = g->parts;
        p = *(PTR32(SPRITE_PRIM) *)(obj + 0xc + g_MRFrame_index_49aaa0 * 4);
        sw = ((u8 *)*(PTR32(TEXTURE_INFO) *)(g->field_24 + 0xc))[2] * *(s16 *)(cam + 0x10) * *(u32 *)(g->field_24 + 8) >> 8;
        sh = ((u8 *)*(PTR32(TEXTURE_INFO) *)(g->field_24 + 0xc))[3] * *(s16 *)(cam + 0x12) * *(u32 *)(g->field_24 + 8) >> 8;
        n = g->count;
        while (n--) {
            if (q->life != 0) {
                v.x = q->x >> 16;
                v.y = q->y >> 16;
                v.z = q->z >> 16;
                g_48871c->v0[0] = ((u32 *)&v)[0];
                g_48871c->v0[1] = ((u32 *)&v)[1];
                Func_448600();
                GTE_STSZ(&otz);
                otz >>= g_49aa66;
                otz -= 0x10;
                if (otz > 0 && otz < g_49aa5c) {
                    s16 w = (sw / otz) >> 8;
                    if (w < 0x60) {
                        s16 h = (sh / otz) >> 8;
                        u32 c;
                        GTE_STSXY(&sxy);
                        if (g_495124 & 1) {
                            c = q->life << 2;
                            if (c >= 0xff)
                                c = 0xff;
                            p->r = p->g = p->b = (u8)c;
                        } else {
                            c = q->life;
                            p->r = p->g = p->b = 0x80;
                            w = (w * c) >> 3;
                            h = (h * c) >> 3;
                        }
                        p->v[0].x = ((s16 *)&sxy)[0] - w;
                        p->v[2].x = ((s16 *)&sxy)[0] - w;
                        p->v[1].x = ((s16 *)&sxy)[0] + w;
                        p->v[3].x = ((s16 *)&sxy)[0] + w;
                        p->v[0].y = ((s16 *)&sxy)[1] - h;
                        p->v[1].y = ((s16 *)&sxy)[1] - h;
                        p->v[3].y = h + ((s16 *)&sxy)[1];
                        p->v[2].y = h + ((s16 *)&sxy)[1];
                        Func_44ce30(g_49a85c + otz, p);
                    }
                }
            }
            q++;
            p++;
        }
    }
}

/* FUNCTION 0x004262b0 */
void FrogEffectSlippingAdd_4262b0(u8 *obj)
{
    PART_GROUP *g = *(PTR32(PART_GROUP) *)(obj + 0x2c);
    SVEC v;
    VECTOR out;
    PARTICLE *p;
    MATRIX *m = *(PTR32(MATRIX) *)(obj + 0xc);
    u8 *src = g->src;
    if (*(s32 *)(src + 0x70) != 0 || *(s32 *)(src + 0x74) != 0 || *(s32 *)(src + 0x78) != 0) {
        p = &g->parts[g->next++];
        if (g->count == g->next)
            g->next = 0;
        p->life = g->life;
        v.x = (rand() & 7) - 4;
        v.y = -0xf;
        v.z = -4 - (rand() & 7);
        Func_447400(m, &v, &out);
        p->vx = out.x << 16;
        p->vy = out.y << 16;
        p->vz = out.z << 16;
        v.x = (rand() & 0x4f) - 0x28;
        v.y = 0x1f;
        v.z = 0;
        Func_447400(m, &v, &out);
        p->x = (m->t[0] + out.x) << 16;
        p->y = (m->t[1] + out.y) << 16;
        p->z = (m->t[2] + out.z) << 16;
    }
}

/* Starts a particle in half of the calls, then moves them all, with gravity. */
/* FUNCTION 0x004263d0 */
void FrogEffectSlippingMove_4263d0(u8 *obj)
{
    PART_GROUP *g = *(PTR32(PART_GROUP) *)(obj + 0x2c);
    PARTICLE *p;
    u32 n = g->count;
    p = g->parts;
    if (rand() & 1)
        FrogEffectSlippingAdd_4262b0(obj);
    while (n--) {
        if (p->life != 0) {
            p->life--;
            p->x += p->vx;
            p->y += p->vy;
            p->vy += g->gravity;
            p->z += p->vz;
        }
        p++;
    }
}

/* Starts the next particle at the object's position, with a random speed. */
/* FUNCTION 0x00426440 */
void FrogEffectBubbleAdd_426440(u8 *obj)
{
    PART_GROUP *g = *(PTR32(PART_GROUP) *)(obj + 0x2c);
    MATRIX *m = *(PTR32(MATRIX) *)(obj + 0xc);
    PARTICLE *p = &g->parts[g->next++];
    SVEC v;
    VECTOR out;
    if (g->next >= g->count)
        g->next = 0;
    p->life = g->life;
    v.x = (rand() & 0x16) - 8;
    v.y = -6;
    v.z = (rand() & 0x16) - 8;
    Func_447400(m, &v, &out);
    p->vx = out.x << 16;
    p->vy = out.y << 16;
    p->vz = out.z << 16;
    p->x = m->t[0] << 16;
    p->y = m->t[1] << 16;
    p->z = m->t[2] << 16;
}

/* Starts the next particle near the object's position, with a random y speed. */
/* FUNCTION 0x00426500 */
void FrogEffectFireAdd_426500(u8 *obj)
{
    PART_GROUP *g = *(PTR32(PART_GROUP) *)(obj + 0x2c);
    MATRIX *m = *(PTR32(MATRIX) *)(obj + 0xc);
    PARTICLE *p = &g->parts[g->next++];
    SVEC v;
    VECTOR out;
    if (g->count == g->next)
        g->next = 0;
    p->life = g->life;
    p->field_24 = (rand() & 0x20) + g->life;
    v.x = (rand() & 0x3f) - 0x20;
    v.y = -0x10;
    v.z = (rand() & 0x3f) - 0x20;
    Func_447400(m, &v, &out);
    p->vx = 0;
    p->vy = (rand() & 0xf) * -0x8000;
    p->vz = 0;
    p->x = (m->t[0] + out.x) << 16;
    p->y = (m->t[1] + out.y) << 16;
    p->z = (m->t[2] + out.z) << 16;
}

/* FUNCTION 0x004265e0 */
void FrogEffectBubbleMove_4265e0(u8 *obj)
{
    PART_GROUP *g = *(PTR32(PART_GROUP) *)(obj + 0x2c);
    PARTICLE *p = g->parts;
    u32 n = g->count;
    u8 *src = g->src;
    u32 i;
    if (!(g->flags & 1)) {
        if (g->timer % 10 == 0) {
            s32 c = n - 1;
            if (c <= 0)
                c = 0;
            g->count = c;
        }
        FrogEffectBubbleAdd_426440(obj);
    }
    g->flags |= 4;
    i = n;
    while (i--) {
        if (p->life != 0) {
            p->life--;
            g->flags &= ~4;
            p->x += p->vx;
            p->y += p->vy;
            p->z += p->vz;
        }
        p++;
    }
    if (g->timer > 0) {
        if (--g->timer == 0)
            g->flags |= 2;
    } else if (g->timer == 0 && (g->flags & 4)) {
        *(u16 *)(obj + 0xa) |= 0x100;
        if (*(s32 *)(src + 0x15c) != 0)
            *(s32 *)(src + 0x15c) = 0;
    }
}

/* Starts a particle in half of the calls, then moves them all, without gravity. */
/* FUNCTION 0x004266c0 */
void FrogEffectFireMove_4266c0(u8 *obj)
{
    PART_GROUP *g = *(PTR32(PART_GROUP) *)(obj + 0x2c);
    PARTICLE *p = g->parts;
    u32 n = g->count;
    if (rand() & 1)
        FrogEffectFireAdd_426500(obj);
    while (n--) {
        if (p->life != 0) {
            p->life--;
            p->x += p->vx;
            p->y += p->vy;
            p->z += p->vz;
        }
        p++;
    }
}

/* FUNCTION 0x00426730 */
void FrogEffectFireDisp_426730(u8 *obj, u8 *cam)
{
    PART_GROUP *g = *(PTR32(PART_GROUP) *)(*(PTR32(u8) *)(obj + 8) + 0x2c);
    s32 otz;
    u32 sxy;
    SVEC v;
    if (!(*(u16 *)(*(PTR32(u8) *)(obj + 8) + 0xa) & 0x100)) {
        PARTICLE *q;
        SPRITE_PRIM *p;
        u8 *col;
        u32 n;
        v.x = -(s16)*(s32 *)(cam + 0xa0);
        v.y = -(s16)*(s32 *)(cam + 0xa4);
        v.z = -(s16)*(s32 *)(cam + 0xa8);
        ((u32 *)g_488720)[0] = *(u32 *)(cam + 0x8c);
        ((u32 *)g_488720)[1] = *(u32 *)(cam + 0x90);
        ((u32 *)g_488720)[2] = *(u32 *)(cam + 0x94);
        ((u32 *)g_488720)[3] = *(u32 *)(cam + 0x98);
        ((u32 *)g_488720)[4] = *(u32 *)(cam + 0x9c);
        Func_447660(&v, g_4ab700->t);
        g_488720->t[0] = g_4ab700->t[0];
        g_488720->t[1] = g_4ab700->t[1];
        g_488720->t[2] = g_4ab700->t[2];
        q = g->parts;
        p = *(PTR32(SPRITE_PRIM) *)(obj + 0xc + g_MRFrame_index_49aaa0 * 4);
        col = *(PTR32(u8) *)(g->field_24 + 0xc);
        n = g->count;
        while (n--) {
            if (q->life != 0) {
                u32 h;
                u32 sc;
                u32 w;
                v.x = q->x >> 16;
                v.y = q->y >> 16;
                v.z = q->z >> 16;
                sc = *(u32 *)(g->field_24 + 8);
                w = (col[2] * (u32)q->field_24 * sc >> 4) * *(s16 *)(cam + 0x10) >> 8;
                h = (col[3] * (u32)q->field_24 * sc >> 4) * *(s16 *)(cam + 0x12) >> 8;
                g_48871c->v0[0] = ((u32 *)&v)[0];
                g_48871c->v0[1] = ((u32 *)&v)[1];
                Func_448600();
                GTE_STSZ(&otz);
                otz >>= g_49aa66;
                otz -= 0x10;
                if (otz > 0 && otz < g_49aa5c) {
                    s16 sw = ((s32)w / otz) >> 8;
                    if (sw < 0x60) {
                        s16 sh = ((s32)h / otz) >> 8;
                        GTE_STSXY(&sxy);
                        p->v[0].x = ((s16 *)&sxy)[0] - sw;
                        p->v[2].x = ((s16 *)&sxy)[0] - sw;
                        p->v[1].x = ((s16 *)&sxy)[0] + sw;
                        p->v[3].x = ((s16 *)&sxy)[0] + sw;
                        p->v[0].y = ((s16 *)&sxy)[1] - sh;
                        p->v[1].y = ((s16 *)&sxy)[1] - sh;
                        p->v[3].y = sh + ((s16 *)&sxy)[1];
                        p->v[2].y = sh + ((s16 *)&sxy)[1];
                        if ((u32)q->field_24 > 2)
                            q->field_24 -= 4;
                        else
                            q->field_24 = 0;
                        if (g_495124 & 1) {
                            p->r = 0xff;
                            p->g = (u32)q->field_24 >> 2 < 0xff ? (u32)q->field_24 >> 2 : 0xff;
                        } else {
                            p->r = 0xff;
                            p->g = 0xff;
                        }
                        p->b = 0;
                        Func_44ce30(g_49a85c + otz, p);
                    }
                }
            }
            q++;
            p++;
        }
    }
}

/* FUNCTION 0x004269f0 */
void Gold_frog_particle_move_4269f0(u8 *obj)
{
    PART_GROUP *g = *(PTR32(PART_GROUP) *)(obj + 0x2c);
    PARTICLE *p = g->parts;
    u32 n = g->count;
    if (!(g->flags & 1) && (rand() & 1)) {
        MATRIX *src = (MATRIX *)g->src;
        PARTICLE *q = &g->parts[g->next++];
        SVEC v;
        VECTOR out;
        if (g->count == g->next)
            g->next = 0;
        q->life = g->life;
        if ((rand() & 0x1f) * g->life <= 0x1000)
            q->field_24 = (rand() & 0x1f) * g->life;
        else
            q->field_24 = 0x1000;
        v.x = (rand() & 0x15) - 7;
        v.y = -5;
        v.z = (rand() & 0x15) - 7;
        Func_447400(src, &v, &out);
        q->vx = out.x << 16;
        q->vy = out.y << 16;
        q->vz = out.z << 16;
        q->x = src->t[0] << 16;
        q->y = src->t[1] << 16;
        q->z = src->t[2] << 16;
    }
    g->flags |= 4;
    while (n--) {
        if (p->life != 0) {
            p->life--;
            g->flags &= ~4;
            p->x += p->vx;
            p->y += p->vy;
            p->vy += g->gravity;
            p->z += p->vz;
        }
        p++;
    }
    if (g->timer > 0) {
        if (--g->timer == 0)
            g->flags |= 2;
    } else if (g->timer == 0 && (g->flags & 4)) {
        obj[0xb] |= 1;
    }
}

/* FUNCTION 0x00426b90 */
void Hilite_dust_disp_426b90(u8 *obj, u8 *cam)
{
    SVEC v;
    PART_GROUP *g = *(PTR32(PART_GROUP) *)(*(PTR32(u8) *)(obj + 8) + 0x2c);
    if (!(*(u16 *)(*(PTR32(u8) *)(obj + 8) + 0xa) & 0x100)) {
        PARTICLE *q;
        s32 sw;
        SPRITE_PRIM *p;
        u32 n;
        v.x = -(s16)*(s32 *)(cam + 0xa0);
        v.y = -(s16)*(s32 *)(cam + 0xa4);
        v.z = -(s16)*(s32 *)(cam + 0xa8);
        ((u32 *)g_488720)[0] = *(u32 *)(cam + 0x8c);
        ((u32 *)g_488720)[1] = *(u32 *)(cam + 0x90);
        ((u32 *)g_488720)[2] = *(u32 *)(cam + 0x94);
        ((u32 *)g_488720)[3] = *(u32 *)(cam + 0x98);
        ((u32 *)g_488720)[4] = *(u32 *)(cam + 0x9c);
        Func_447660(&v, g_4ab700->t);
        g_488720->t[0] = g_4ab700->t[0];
        g_488720->t[1] = g_4ab700->t[1];
        g_488720->t[2] = g_4ab700->t[2];
        q = g->parts;
        p = *(PTR32(SPRITE_PRIM) *)(obj + 0xc + g_MRFrame_index_49aaa0 * 4);
        n = g->count;
        while (n--) {
            TEXTURE_INFO *t;
            u32 c;
            s32 sh;
            VECTOR z;
            s32 otz;

            if (q->life != 0) {
                t = (*(PTR32(PTR32(TEXTURE_INFO)) *)(g->field_24 + 0xc))[q->field_24];
                if (t != 0) {
                    s16 w;

                    p->v[0].uv = t->field_04;
                    p->v[1].uv = t->field_08;
                    p->texture = t->field_0a;
                    p->v[2].uv = t->field_0c;
                    p->v[3].uv = t->field_0e;
                    sw = ((u8 *)t)[2] * *(s16 *)(cam + 0x10) * *(u32 *)(g->field_24 + 8) >> 8;
                    sh = ((u8 *)t)[3] * *(s16 *)(cam + 0x12) * *(u32 *)(g->field_24 + 8) >> 8;
                    q->field_24++;
                    v.x = q->x >> 16;
                    v.y = q->y >> 16;
                    v.z = q->z >> 16;
                    g_48871c->v0[0] = ((u32 *)&v)[0];
                    g_48871c->v0[1] = ((u32 *)&v)[1];
                    Func_448600();
                    GTE_STSZ(&otz);
                    otz >>= g_49aa66;
                    otz -= 0x10;
                    if (otz > 0 && otz < g_49aa5c) {
                        u32 sxy;

                        w = (sw / otz) >> 8;
                        if (w < 0x60) {
                            s16 h = (sh / otz) >> 8;
                            GTE_STSXY(&sxy);
                            p->v[0].x = ((s16 *)&sxy)[0] - w;
                            p->v[2].x = ((s16 *)&sxy)[0] - w;
                            p->v[1].x = w + ((s16 *)&sxy)[0];
                            p->v[3].x = w + ((s16 *)&sxy)[0];
                            p->v[0].y = ((s16 *)&sxy)[1] - h;
                            p->v[1].y = ((s16 *)&sxy)[1] - h;
                            p->v[3].y = h + ((s16 *)&sxy)[1];
                            p->v[2].y = h + ((s16 *)&sxy)[1];
                            /* The four screen depths follow the output vertices. */
                            GTE_STSZ4(&z);
                            p->v[0].z = (s16)z.x;
                            p->v[1].z = (s16)z.y;
                            p->v[2].z = (s16)z.z;
                            p->v[3].z = (s16)z.pad;
                            if (g_495124 & 1) {
                                t->field_0a |= 0x100;
                                c = q->life << 4;
                                if (c >= 0xff)
                                    c = 0xff;
                                p->r = p->g = p->b = (u8)c;
                            } else {
                                p->r = 0xff;
                                p->g = p->b = 0;
                            }
                            Func_44ce30(g_49a85c + otz, p);
                        }
                    }
                } else {
                    q->life = 0;
                }
            }
            q++;
            p++;
        }
    }
}

/* FUNCTION 0x00426ec0 */
void For_swarm_prim_init_426ec0(u8 *obj)
{
    u8 *g = *(PTR32(u8) *)(*(PTR32(u8) *)(obj + 8) + 0x2c);
    u32 n = *(u16 *)(g + 0x18) * 2;
    QUAD_PRIM *p = *(PTR32(QUAD_PRIM) *)(obj + 0xc);
    TEXTURE_INFO *t = *(PTR32(TEXTURE_INFO) *)(g + 0x30);
    while (n--) {
        p->flags = 0x20003;
        p->field_16 = 1;
        p->field_1e = 1;
        p->field_26 = 1;
        p->field_2e = 1;
        p->r = 0x80;
        p->g = 0x80;
        p->b = 0x80;
        p->code = 0x80;
        p->u0 = t->field_04;
        p->u1 = t->field_08;
        p->texture = t->field_0a;
        p->u2 = t->field_0c;
        p->u3 = t->field_0e;
        p++;
    }
}

/* Unused names: they keep the next functions identical. */
typedef char pad_426f50_0[1], pad_426f50_1[1];

/* FUNCTION 0x00426f50 */
void For_swarm_disp_426f50(u8 *obj, u8 *cam)
{
    s32 q[4];
    u8 *h;
    u8 *o;
    s16 *b;
    s32 r[4];
    s32 i;
    s32 p[4];
    MATRIX *mat;
    VECTOR out[3];
    MATRIX m;
    s32 otz;
    u8 *g;
    SVEC v;
    o = *(PTR32(u8) *)(obj + 8);
    g = *(PTR32(u8) *)(o + 0x2c);
    if (!(*(u16 *)(o + 0xa) & 0x40)) {
        s16 *a;
        SVEC *s;
        VECTOR *pv;
        s32 c1;
        s32 c0;
        u8 *prim;
        s32 c2;
        s32 x;
        s32 y;
        h = *(PTR32(u8) *)(g + 0x38);
        v.x = -(s16)*(s32 *)(cam + 0xa0);
        v.y = -(s16)*(s32 *)(cam + 0xa4);
        v.z = -(s16)*(s32 *)(cam + 0xa8);
        if (!(*(u16 *)(o + 0xa) & 0x80))
            a = *(PTR32(s16) *)(o + 0xc) + 0x30;
        else
            a = *(PTR32(s16) *)(o + 0xc);
        c2 = a[8];
        b = (s16 *)(*(PTR32(u8) *)(cam + 0x68) + 0x60);
        c1 = a[5];
        c0 = a[2];
        x = (b[6] * c2 + b[3] * c1 + c0 * b[0]) >> 12;
        y = (b[7] * c2 + b[4] * c1 + c0 * b[1]) >> 12;
        p[0] = -(y * b[1] + x * b[0]) >> 12;
        p[1] = -(b[3] * x + b[4] * y) >> 12;
        p[2] = -(b[6] * x + b[7] * y) >> 12;
        q[0] = b[2];
        q[1] = b[5];
        q[2] = b[8];
        Func_4472c0(p, q, r);
        WriteAxesAsMatrix_427b20((s16 *)&m, r, p, q);
        mat = (MATRIX *)(cam + 0x8c);
        Func_447c70(mat, &m, g_4ab700);
        for (pv = out, s = (SVEC *)(h + 0x44); pv < out + 3; pv++, s++) {
            v.x = s->x - *(s16 *)(cam + 0xa0);
            v.y = s->y - *(s16 *)(cam + 0xa4);
            v.z = s->z - *(s16 *)(cam + 0xa8);
            Func_447400(mat, &v, pv);
        }
        ((u32 *)g_488720)[0] = ((u32 *)g_4ab700)[0];
        ((u32 *)g_488720)[1] = ((u32 *)g_4ab700)[1];
        ((u32 *)g_488720)[2] = ((u32 *)g_4ab700)[2];
        ((u32 *)g_488720)[3] = ((u32 *)g_4ab700)[3];
        ((u32 *)g_488720)[4] = ((u32 *)g_4ab700)[4];
        g_4ab700->t[0] = *(s32 *)(h + 0x38) - *(s32 *)(cam + 0xa0);
        g_4ab700->t[1] = *(s32 *)(h + 0x3c) - *(s32 *)(cam + 0xa4);
        g_4ab700->t[2] = *(s32 *)(h + 0x40) - *(s32 *)(cam + 0xa8);
        g_488720->t[0] = g_4ab700->t[0];
        g_488720->t[1] = g_4ab700->t[1];
        g_488720->t[2] = g_4ab700->t[2];
        g_48871c->v0[0] = g_475778[0];
        g_48871c->v0[1] = g_475778[1];
        Func_448600();
        prim = *(PTR32(u8) *)(obj + 0xc + g_MRFrame_index_49aaa0 * 4);
        GTE_STSZ(&otz);
        otz >>= g_49aa66;
        otz = otz - 0x20 > 0 ? otz - 0x20 : 0;
        if (otz < g_49aa5c) {
            for (i = 0; i < *(u16 *)(g + 0x18); i++) {
                g_4ab700->t[0] = out[i].x;
                g_4ab700->t[1] = out[i].y;
                g_4ab700->t[2] = out[i].z;
                g_488720->t[0] = g_4ab700->t[0];
                g_488720->t[1] = g_4ab700->t[1];
                g_488720->t[2] = g_4ab700->t[2];
                ((u32 *)g_48871c)[0] = g_476160[0];
                ((u32 *)g_48871c)[1] = g_476160[1];
                ((u32 *)g_48871c)[2] = g_476160[2];
                ((u32 *)g_48871c)[3] = g_476160[3];
                ((u32 *)g_48871c)[4] = g_476160[4];
                ((u32 *)g_48871c)[5] = g_476160[5];
                Func_448860();
                Func_44ce30(g_49a85c + otz, (SPRITE_PRIM *)prim);
                *(u32 *)(prim + 0x10) = ((u32 *)g_48871c)[0xc];
                *(u32 *)(prim + 0x18) = ((u32 *)g_48871c)[0xd];
                *(u32 *)(prim + 0x20) = g_48871c->sxy2;
                g_48871c->v0[0] = g_476178[0];
                g_48871c->v0[1] = g_476178[1];
                Func_448600();
                *(u32 *)(prim + 0x28) = g_48871c->sxy2;
                prim += 0x30;
            }
        }
    }
}

/* Starts the next particle at an offset from the source's position, with a random z speed. */
/* FUNCTION 0x004273b0 */
void Hilite_fire_add_4273b0(u8 *obj)
{
    PART_GROUP *g = *(PTR32(PART_GROUP) *)(obj + 0x2c);
    u8 *src = g->src;
    PARTICLE *p = &g->parts[g->next++];
    SVEC v;
    VECTOR out;
    if (g->count == g->next)
        g->next = 0;
    p->life = g->life;
    p->field_24 = g->life;
    p->vx = 0;
    p->vy = 0;
    p->vz = ((rand() & 0xf) << 16) - 0x80000;
    v.x = 0;
    v.y = 0;
    v.z = -0x96;
    Func_447400((MATRIX *)(src + 0xc), &v, &out);
    p->x = (((MATRIX *)(src + 0xc))->t[0] + out.x) << 16;
    p->y = (((MATRIX *)(src + 0xc))->t[1] + out.y) << 16;
    p->z = (((MATRIX *)(src + 0xc))->t[2] + out.z) << 16;
}

/* FUNCTION 0x00427470 */
void Hilite_fire_move_427470(u8 *obj)
{
    PART_GROUP *g = *(PTR32(PART_GROUP) *)(obj + 0x2c);
    PARTICLE *p = g->parts;
    u32 n = g->count;
    Hilite_fire_add_4273b0(obj);
    while (n--) {
        if (p->life != 0) {
            u32 v;
            p->life--;
            p->x += p->vx;
            p->y += p->vy;
            p->z += p->vz;
            v = p->field_24;
            if (v < 0x1e) {
                if (v > 8)
                    p->field_24 = v - 8;
                else
                    p->field_24 = 0;
            } else {
                if (v > 2)
                    p->field_24 = v - 2;
                else
                    p->field_24 = 0;
            }
        }
        p++;
    }
}

/* FUNCTION 0x00427500 */
void Hilite_fire_disp_427500(u8 *obj, u8 *cam)
{
    u8 *col;
    SVEC v;
    u32 n;
    s32 dz[4];
    PART_GROUP *g = *(PTR32(PART_GROUP) *)(*(PTR32(u8) *)(obj + 8) + 0x2c);
    if (!(*(u16 *)(*(PTR32(u8) *)(obj + 8) + 0xa) & 0x100)) {
        PARTICLE *q;
        s32 otz;
        SPRITE_PRIM *p;
        v.x = -(s16)*(s32 *)(cam + 0xa0);
        v.y = -(s16)*(s32 *)(cam + 0xa4);
        v.z = -(s16)*(s32 *)(cam + 0xa8);
        ((u32 *)g_488720)[0] = *(u32 *)(cam + 0x8c);
        ((u32 *)g_488720)[1] = *(u32 *)(cam + 0x90);
        ((u32 *)g_488720)[2] = *(u32 *)(cam + 0x94);
        ((u32 *)g_488720)[3] = *(u32 *)(cam + 0x98);
        ((u32 *)g_488720)[4] = *(u32 *)(cam + 0x9c);
        Func_447660(&v, g_4ab700->t);
        g_488720->t[0] = g_4ab700->t[0];
        g_488720->t[1] = g_4ab700->t[1];
        g_488720->t[2] = g_4ab700->t[2];
        q = g->parts;
        p = *(PTR32(SPRITE_PRIM) *)(obj + 0xc + g_MRFrame_index_49aaa0 * 4);
        col = *(PTR32(u8) *)(g->field_24 + 0xc);
        n = g->count;
        while (n--) {
            s32 w;

            if (q->life != 0) {
                s32 h;
                v.x = q->x >> 16;
                v.y = q->y >> 16;
                v.z = q->z >> 16;
                w = (col[2] * (u32)q->field_24 * *(u32 *)(g->field_24 + 8) >> 4) * *(s16 *)(cam + 0x10) >> 8;
                h = (col[3] * (u32)q->field_24 * *(u32 *)(g->field_24 + 8) >> 4) * *(s16 *)(cam + 0x12) >> 8;
                g_48871c->v0[0] = ((u32 *)&v)[0];
                g_48871c->v0[1] = ((u32 *)&v)[1];
                Func_448600();
                GTE_STSZ(&otz);
                otz >>= g_49aa66;
                otz = otz - 0x10 > 1 ? otz - 0x10 : 1;
                if (otz < g_49aa5c) {
                    u32 sxy;
                    s16 sw = (w / otz) >> 8;
                    if (sw < 0x60) {
                        s16 sh = (h / otz) >> 8;
                        GTE_STSXY(&sxy);
                        p->v[0].x = ((s16 *)&sxy)[0] - sw;
                        p->v[2].x = ((s16 *)&sxy)[0] - sw;
                        p->v[1].x = sw + ((s16 *)&sxy)[0];
                        p->v[3].x = sw + ((s16 *)&sxy)[0];
                        p->v[0].y = ((s16 *)&sxy)[1] - sh;
                        p->v[1].y = ((s16 *)&sxy)[1] - sh;
                        p->v[3].y = sh + ((s16 *)&sxy)[1];
                        p->v[2].y = sh + ((s16 *)&sxy)[1];
                        GTE_STSZ4(dz);
                        p->v[0].z = (s16)dz[0];
                        p->v[1].z = (s16)dz[1];
                        p->v[2].z = (s16)dz[2];
                        p->v[3].z = (s16)dz[3];
                        if (g_495124 & 1) {
                            p->r = 0xff;
                            p->g = (u32)q->field_24 * 2 < 0xff ? (u32)q->field_24 * 2 : 0xff;
                            p->b = 0;
                        } else {
                            p->r = 0xff;
                            p->g = 0xff;
                            p->b = 0x80;
                        }
                        Func_44ce30(g_49a85c + otz, p);
                    }
                }
            }
            q++;
            p++;
        }
    }
}

/* FUNCTION 0x00427800 */
void Gold_frog_glow_prim_init_427800(u8 *obj)
{
    QUAD_PRIM *p = *(PTR32(QUAD_PRIM) *)(obj + 0xc);
    TEXTURE_INFO *t = &g_48f9b0;
    u32 n = 2;
    while (n--) {
        p->r = 0xff;
        p->g = 0xff;
        p->b = 0x10;
        p->code = 0x80;
        p->flags = 0x20003;
        p->field_16 = 1;
        p->field_1e = 1;
        p->field_26 = 1;
        p->field_2e = 1;
        p->flags |= 0x40000;
        p->u0 = t->field_04;
        p->u1 = t->field_08;
        p->texture = t->field_0a;
        p->u2 = t->field_0c;
        p->u3 = t->field_0e;
        p++;
    }
}

/* FUNCTION 0x00427890 */
void Gold_frog_glow_move_427890(u8 *obj)
{
    u8 *s = *(PTR32(u8) *)(*(PTR32(u8) *)(obj + 0x2c) + 0x20);
    *(s32 *)(s + 0x20) = (*(s32 *)(s + 0x20) + 0x100) & 0xfff;
}

/* FUNCTION 0x004278b0 */
void Gold_frog_glow_disp_4278b0(u8 *obj, u8 *cam)
{
    u8 *g = *(PTR32(u8) *)(*(PTR32(u8) *)(obj + 8) + 0x2c);
    s32 otz;
    u32 sxy;
    SVEC v;
    if (!(*(u16 *)(g + 2) & 4)) {
        SPRITE_PRIM *p;
        MATRIX *m;
        v.x = -(s16)*(s32 *)(cam + 0xa0);
        v.y = -(s16)*(s32 *)(cam + 0xa4);
        v.z = -(s16)*(s32 *)(cam + 0xa8);
        ((u32 *)g_488720)[0] = *(u32 *)(cam + 0x8c);
        ((u32 *)g_488720)[1] = *(u32 *)(cam + 0x90);
        ((u32 *)g_488720)[2] = *(u32 *)(cam + 0x94);
        ((u32 *)g_488720)[3] = *(u32 *)(cam + 0x98);
        ((u32 *)g_488720)[4] = *(u32 *)(cam + 0x9c);
        Func_447660(&v, g_4ab700->t);
        g_488720->t[0] = g_4ab700->t[0];
        g_488720->t[1] = g_4ab700->t[1];
        g_488720->t[2] = g_4ab700->t[2];
        p = *(PTR32(SPRITE_PRIM) *)(obj + 0xc + g_MRFrame_index_49aaa0 * 4);
        g = *(PTR32(u8) *)(g + 0x20);
        m = *(PTR32(MATRIX) *)(*(PTR32(u8) *)(obj + 8) + 0xc);
        if (!(*(u16 *)(*(PTR32(u8) *)(obj + 8) + 0xa) & 0x80))
            m = (MATRIX *)((u8 *)m + 0x60);
        v.x = (s16)m->t[0];
        v.y = (s16)m->t[1];
        v.z = (s16)m->t[2];
        g_48871c->v0[0] = ((u32 *)&v)[0];
        g_48871c->v0[1] = ((u32 *)&v)[1];
        Func_448600();
        GTE_STSZ(&otz);
        otz >>= g_49aa66;
        otz -= 0x30;
        if (otz > 0 && otz < g_49aa5c) {
            GTE_STSXY(&sxy);
            if (abs(((s16 *)&sxy)[1]) < 0x300) {
                s32 r = Func_446ee0(*(s32 *)(g + 0x20)) * 8 + 0x1c000;
                s16 w;
                s16 h;
                s16 z;
                if (g_part_list_count_494764 > 2) {
                    w = (((u8 *)&g_48f9b0)[2] * r / otz) >> 9;
                    h = (((u8 *)&g_48f9b0)[3] * r / otz) >> 9;
                } else {
                    w = (((u8 *)&g_48f9b0)[2] * r / otz) >> 8;
                    h = (((u8 *)&g_48f9b0)[3] * r / otz) >> 8;
                }
                p->v[0].x = ((s16 *)&sxy)[0] - w;
                p->v[2].x = ((s16 *)&sxy)[0] - w;
                p->v[1].x = ((s16 *)&sxy)[0] + w;
                p->v[3].x = ((s16 *)&sxy)[0] + w;
                p->v[0].y = ((s16 *)&sxy)[1] - h;
                p->v[1].y = ((s16 *)&sxy)[1] - h;
                p->v[3].y = h + ((s16 *)&sxy)[1];
                p->v[2].y = h + ((s16 *)&sxy)[1];
                z = (s16)otz;
                p->v[3].z = z;
                p->v[2].z = z;
                p->v[1].z = z;
                p->v[0].z = z;
                Func_44ce30(g_49a85c + otz, p);
            }
        }
    }
}

/* ---- Variables ---- */
#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u424fd0.h"
u32 g_475fa8[30] = {
#include "475fa8.h"
};
u32 g_476020[2] = {
#include "476020.h"
};
MATRIX g_476028 = {
#include "476028.h"
};
u32 g_476048[12] = {
#include "476048.h"
};
u32 g_476078[12] = {
#include "476078.h"
};
u32 g_4760a8[12] = {
#include "4760a8.h"
};
u32 g_model_entries_4760d8[22] = {
#include "4760d8.h"
};
u32 g_476130[12] = {
#include "476130.h"
};
u32 g_476160[6] = {
#include "476160.h"
};
u32 g_476178[2] = {
#include "476178.h"
};
u32 g_476180[305] = {
#include "476180.h"
};
#endif
