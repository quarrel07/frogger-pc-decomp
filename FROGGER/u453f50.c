/* FROGGER.EXE, functions 0x453f50 to 0x455230. */
#include <stddef.h>
#include <string.h>
#include "frogger.h"

/* A texture; flag 0x8000 selects the alternate sprite mode. */
typedef struct TEXTURE {
    u16 flags;
    u16 field_02;
} TEXTURE;

typedef struct SPRITE_VERT {
    s16 field_00;
    s16 field_02;
    u32 field_04;
} SPRITE_VERT;

typedef struct SPRITE_PRIM {
    u32 tag;
    u32 field_04[3];
    SPRITE_VERT v[4];
} SPRITE_PRIM;

/* A 2D sprite (0xa4 bytes), linked into its owner's list. */
typedef struct SPRITE {
    PTR32(struct SPRITE) next;
    PTR32(struct SPRITE) prev;
    PTR32(TEXTURE) field_08;
    u16 flags;
    u16 field_0e;
    u8 rgba[4];
    u32 field_14;
    PTR32(TEXTURE) field_18;
    u16 field_1c;
    u16 field_1e;
    u16 field_20;
    u16 field_22;
    u32 field_24[2];
    SPRITE_PRIM prims[2];
    u32 field_8c;
    PTR32(void) field_90;
    s16 field_94;
    s16 field_96;
    u16 field_98[5];
} SPRITE;

typedef struct SPRITE_OWNER {
    u32 field_00[0x3f];
    PTR32(SPRITE) field_fc;
} SPRITE_OWNER;

typedef struct SPRITE3 {
    s32 field_0;
    s32 field_4;
    s32 image;
    u16 flags;
    s16 field_e;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    s32 scale;
    PTR32(s32) script;
    s16 pc;
    s16 timer;
    s16 reload;
    s16 field_22;
    s16 field_24;
    s16 field_26;
    PTR32(void) node;
    PTR32(void) field_2c;
    s32 field_30;
    s16 field_34;
} SPRITE3;

typedef struct SVEC {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVEC;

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

void *MRAllocMem_446c60(u32 size, const char *name);
void *MRCreateObject_4581e0(u16 type, void *a, u16 b, s16 *c);

#ifdef FROGGER_PORT   /* the definition's parameter types */
struct NODE;
void MRKillObject_458390(struct NODE *n);
#else
void MRKillObject_458390(void *obj);
#endif

s32 Func_446f00(s32 angle);
s32 Func_446ee0(s32 angle);
void Func_44ce30(u32 *ot, void *prim);
void Func_447400(MATRIX_ *m, void *in, VECTOR_ *out);
u32 MRCalculateCustomInstanceLights_4589c0(u8 *obj, u32 mode, u8 *col, u8 *amb);
void Func_447c70(void *a, MATRIX_ *b, MATRIX_ *out);
void Func_448600(void);
void Func_448860(void);
void Func_44ba10(void);
void Func_44ba40(void);
void Func_448dd0(void);
void Func_449960(void);

extern s32 g_MRFrame_index_49aaa0;
extern PTR32(u8) g_MRDisplay_ptr_488980;
extern u16 g_49aa5c;
extern u8 g_4ab710[];
extern MATRIX_ g_4ab650;
extern PTR32(u8) g_488720;
extern PTR32(MATRIX_) g_MRWorldtrans_ptr_4ab620;
extern PTR32(MATRIX_) g_4ab700;
extern PTR32(u8) g_48871c;
extern u32 g_488c68[];
extern u32 g_488c70[];
extern s32 g_49aa60;
extern u8 g_49aa66;
extern u16 g_49a858;

SPRITE *MRCreate2DSprite_453f50(s16 x, s16 y, SPRITE_OWNER *owner, TEXTURE *tex, void *data);
void MRKill2DSprite_454080(u8 *obj);
void *MRCreate3DSprite_4540a0(void *a, u16 b, u16 *image);
void MRKill3DSprite_454150(void *obj);
void MRChangeSprite_454160(SPRITE3 *sp, u16 *image);
void MRDisplay2DSprite_4541e0(u8 *sp, u8 *view);
void MRDisplay3DSpriteInstance_4545e0(u8 *obj, u8 *view);
void MRProcessSpriteAnim_454f50(u8 *obj);

/* FUNCTION 0x00453f50 */
SPRITE *MRCreate2DSprite_453f50(s16 x, s16 y, SPRITE_OWNER *owner, TEXTURE *tex, void *data)
{
    u32 flags;
    SPRITE *spr;
    SPRITE *list;

    if ((tex->flags & 0x8000) || !tex)
        flags = 0x30;
    else
        flags = 0x20;
    spr = (SPRITE *)MRAllocMem_446c60(0xa4, "MR2DSPR");
    spr->prims[0].tag = 0x20003;
    spr->prims[0].v[0].field_02 = 1;
    spr->prims[0].v[1].field_02 = 1;
    spr->prims[0].v[2].field_02 = 1;
    spr->prims[0].v[3].field_02 = 1;
    spr->prims[1].tag = 0x20003;
    spr->prims[1].v[0].field_02 = 1;
    spr->prims[1].v[1].field_02 = 1;
    spr->prims[1].v[2].field_02 = 1;
    spr->prims[1].v[3].field_02 = 1;
    spr->flags = flags;
    spr->field_0e = 0;
    spr->field_14 = 0x10000;
    if (flags & 0x10) {
        spr->field_18 = 0;
        spr->field_08 = tex;
    } else {
        spr->field_18 = tex;
        spr->field_08 = 0;
    }
    spr->field_1c = 0;
    spr->field_1e = 1;
    spr->field_20 = 1;
    spr->rgba[0] = 0x80;
    spr->rgba[1] = 0x80;
    spr->rgba[2] = 0x80;
    spr->rgba[3] = 0x80;
    spr->prims[1].v[3].field_04 = 0;
    spr->field_8c = 0;
    spr->field_90 = data;
    spr->field_94 = x;
    spr->field_96 = y;
    spr->field_98[0] = 0;
    spr->field_98[1] = 0;
    spr->field_98[2] = 0;
    spr->field_98[3] = 0;
    spr->field_98[4] = 0;
    list = owner->field_fc;
    if ((spr->next = list->next) != 0)
        list->next->prev = spr;
    list->next = spr;
    spr->prev = list;
    return spr;
}

/* FUNCTION 0x00454080 */
void MRKill2DSprite_454080(u8 *obj)
{
    *(u16 *)(obj + 0x9e) = 2;
    *(s16 *)(obj + 0xa0) = (s16)g_MRFrame_index_49aaa0;
}

/* FUNCTION 0x004540a0 */
void *MRCreate3DSprite_4540a0(void *a, u16 b, u16 *image)
{
    s32 mode;
    u8 *n;
    SPRITE3 *sp;

    if ((*image & 0x8000) || image == 0)
        mode = 0x10;
    else
        mode = 0;
    n = (u8 *)MRCreateObject_4581e0(3, a, b, 0);
    if (n) {
        sp = *(PTR32(SPRITE3) *)(n + 0x2c);
        sp->flags = mode;
        sp->field_e = 0;
        sp->scale = 0x40000;
        if (mode & 0x10) {
            sp->script = 0;
            sp->image = (s32)ADDR32(image);
        } else {
            sp->script = (s32 *)image;
            sp->image = 0;
        }
        sp->pc = 0;
        sp->timer = 1;
        sp->reload = 1;
        sp->r = 0x80;
        sp->g = 0x80;
        sp->b = 0x80;
        sp->a = 0x80;
        sp->node = n;
        *(u16 *)(n + 10) |= 7;
        sp->field_2c = *(PTR32(void) *)(n + 0xc);
        sp->field_30 = 0;
        sp->field_34 = 0;
        return n;
    }
    return 0;
}

/* FUNCTION 0x00454150 */
void MRKill3DSprite_454150(void *obj)
{
    MRKillObject_458390(PORT_CAST(struct NODE *)obj);
}

/* FUNCTION 0x00454160 */
void MRChangeSprite_454160(SPRITE3 *sp, u16 *image)
{
    SPRITE3 *s = sp;

    if (!(*image & 0x8000) && image) {
        s->flags &= ~0x210;
        s->pc = 0;
        s->script = (s32 *)image;
        s->timer = 1;
        s->reload = 1;
        s->field_22 = 0;
        s->field_24 = 0;
    } else {
        s->flags |= 0x10;
        s->flags &= ~0x200;
        s->image = (s32)ADDR32(image);
        s->pc = 0;
        s->script = 0;
        s->timer = 1;
        s->reload = 1;
        s->field_22 = 0;
        s->field_24 = 0;
    }
}

/* Builds this frame's textured quad for a 2D sprite: image coordinates,
 * flips, scale, rotation and position, then adds it to the order table. */

/* FUNCTION 0x004541e0 */
void MRDisplay2DSprite_4541e0(u8 *sp, u8 *view)
{
    u32 v;
    s32 sx1;
    s16 y3;
    s16 x3;
    s32 cx0;
    s32 sy0;
    s16 y1;
    s16 *pos;
    u8 *poly = sp + 0x28 + g_MRFrame_index_49aaa0 * 0x30;
    s16 x0;
    s16 y0;
    s16 c;
    s16 x2;
    s32 cy0;
    s16 s;
    u16 z;
    s16 y2;
    s32 sy1;
    s16 px;
    s16 x1;
    s32 sx0;
    s32 scale;
    PTR32(u8) *slot;
    s16 py;
    s32 cx1;
    s32 cy1;
    u16 flags;

    if (*(PTR32(u8) *)(sp + 8) == 0)
        return;
    slot = (PTR32(u8) *)(sp + 0x88 + g_MRFrame_index_49aaa0 * 4);
    if (*slot != *(PTR32(u8) *)(sp + 8)) {
        *slot = *(PTR32(u8) *)(sp + 8);
        if (**(PTR32(u16) *)(sp + 8) & 1)
            *(u32 *)(poly + 4) |= 0x40000;
        else
            *(u32 *)(poly + 4) &= ~0x40000;
        *(u16 *)(poly + 0x14) = *(u16 *)(*(PTR32(u8) *)(sp + 8) + 4);
        *(u16 *)(poly + 0x1c) = *(u16 *)(*(PTR32(u8) *)(sp + 8) + 8);
        *(u16 *)(poly + 0x24) = *(u16 *)(*(PTR32(u8) *)(sp + 8) + 0xc);
        *(u16 *)(poly + 0x2c) = *(u16 *)(*(PTR32(u8) *)(sp + 8) + 0xe);
        *(u32 *)(poly + 8) = *(u16 *)(*(PTR32(u8) *)(sp + 8) + 0xa);
        if (*(u32 *)(g_MRDisplay_ptr_488980 + 0x34) & 0x100000)
            *(u32 *)(poly + 4) |= 0x400;
        if (*(u16 *)(sp + 0xc) & 0x4000) {
            poly[0x14] = (*(PTR32(u8) *)(sp + 8))[8] - 1;
            poly[0x1c] = (*(PTR32(u8) *)(sp + 8))[4] - 1;
            poly[0x24] = (*(PTR32(u8) *)(sp + 8))[0xe] - 1;
            poly[0x2c] = (*(PTR32(u8) *)(sp + 8))[0xc] - 1;
            if (!(*(u32 *)(g_MRDisplay_ptr_488980 + 0x34) & 0x200000))
                *(u32 *)(poly + 4) &= ~0x400;
        }
        if (*(u16 *)(sp + 0xc) & 0x8000) {
            poly[0x15] = (*(PTR32(u8) *)(sp + 8))[0xd] - 1;
            poly[0x25] = (*(PTR32(u8) *)(sp + 8))[5] - 1;
            poly[0x1d] = (*(PTR32(u8) *)(sp + 8))[0xf] - 1;
            poly[0x2d] = (*(PTR32(u8) *)(sp + 8))[9] - 1;
            if (!(*(u32 *)(g_MRDisplay_ptr_488980 + 0x34) & 0x400000))
                *(u32 *)(poly + 4) &= ~0x400;
        }
    }
    flags = *(u16 *)(sp + 0xc);
    if (flags & 1)
        return;
    x0 = -*(s16 *)(sp + 0x98);
    y0 = -*(s16 *)(sp + 0x9a);
    x1 = (*(PTR32(u8) *)(sp + 8))[2] + x0;
    y2 = (*(PTR32(u8) *)(sp + 8))[3] + y0;
    scale = *(s32 *)(sp + 0x14);
    if (scale != 0x10000) {
        x0 = (x0 * scale) >> 16;
        x1 = (x1 * scale) >> 16;
        y0 = (y0 * scale) >> 16;
        y2 = (y2 * scale) >> 16;
    }
    if (flags & 0x400) {
        x0 *= 2;
        x1 *= 2;
    }
    if (*(s16 *)(sp + 0x9c)) {
        *(u32 *)(poly + 4) &= ~0x400;
        c = Func_446f00(*(s16 *)(sp + 0x9c));
        s = Func_446ee0(*(s16 *)(sp + 0x9c));
        cx0 = c * x0;
        cx1 = c * x1;
        cy0 = c * y0;
        cy1 = c * y2;
        sx0 = s * x0;
        sx1 = s * x1;
        sy0 = s * y0;
        sy1 = s * y2;
        x0 = (cx0 - sy0) >> 12;
        y0 = (sx0 + cy0) >> 12;
        x1 = (cx1 - sy0) >> 12;
        y1 = (sx1 + cy0) >> 12;
        x2 = (cx0 - sy1) >> 12;
        y2 = (sx0 + cy1) >> 12;
        x3 = (cx1 - sy1) >> 12;
        y3 = (sx1 + cy1) >> 12;
    } else {
        x2 = x0;
        x3 = x1;
        y1 = y0;
        y3 = y2;
    }
    pos = *(PTR32(s16) *)(sp + 0x90);
    px = *(s16 *)(sp + 0x94);
    if (pos) {
        px += pos[0];
        py = pos[1] + *(s16 *)(sp + 0x96);
    } else {
        py = *(s16 *)(sp + 0x96);
    }
    *(s16 *)(poly + 0x10) = x0 + px;
    *(s16 *)(poly + 0x18) = x1 + px;
    *(s16 *)(poly + 0x20) = x2 + px;
    *(s16 *)(poly + 0x28) = x3 + px;
    *(s16 *)(poly + 0x12) = y0 + py;
    *(s16 *)(poly + 0x1a) = y1 + py;
    *(s16 *)(poly + 0x22) = y2 + py;
    *(s16 *)(poly + 0x2a) = y3 + py;
    *(u32 *)(poly + 0xc) = *(u32 *)(sp + 0x10);
    if (*(u16 *)(sp + 0xc) & 4) {
        z = 1;
    } else if (*(u16 *)(sp + 0xc) & 8) {
        z = g_49aa5c - 1;
    } else {
        z = *(s16 *)(sp + 0xe) > 1 ? *(s16 *)(sp + 0xe) : 1;
    }
    v = *(u32 *)(poly + 4) & 0xffffff00;
    *(u32 *)(poly + 4) = v;
    *(u32 *)(poly + 4) |= (*(u32 *)(poly + 4) & 0x400) ? 0x12 : 3;
    Func_44ce30(*(PTR32(u32) *)(view + 0x5c + g_MRFrame_index_49aaa0 * 4) + z, poly);
}

/* Builds this frame's 3D sprite quad: image coordinates, a camera-facing
 * (or flat) square around the position, lighting, then adds it to the
 * order table at its depth. */

/* FUNCTION 0x004545e0 */
void MRDisplay3DSpriteInstance_4545e0(u8 *obj, u8 *view)
{
    u32 r = 0;
    PTR32(u8) *slot;
    SVEC v[4];
    SVEC pos;
    u32 *rot;
    u8 *spr;
    VECTOR_ out;
    u32 *src;
    u16 hh;
    u8 *poly;
    u8 *part;
    u16 hw;
    s32 z;
    s32 sxy;    /* the screen position, or the facing test of a square */
    u16 w;
    u16 h;

    part = *(PTR32(u8) *)(obj + 8);
    spr = *(PTR32(u8) *)(part + 0x2c);
    poly = obj + 0xc + g_MRFrame_index_49aaa0 * 0x30;
    if (*(PTR32(u8) *)(spr + 8) == 0)
        goto done;
    slot = (PTR32(u8) *)(obj + 0x74 + g_MRFrame_index_49aaa0 * 4);
    if (*slot != *(PTR32(u8) *)(spr + 8)) {
        *slot = *(PTR32(u8) *)(spr + 8);
        if (**(PTR32(u16) *)(spr + 8) & 1)
            *(u32 *)(poly + 4) |= 0x40000;
        else
            *(u32 *)(poly + 4) &= ~0x40000;
        *(u16 *)(poly + 0x14) = *(u16 *)(*(PTR32(u8) *)(spr + 8) + 4);
        *(u16 *)(poly + 0x1c) = *(u16 *)(*(PTR32(u8) *)(spr + 8) + 8);
        *(u16 *)(poly + 0x24) = *(u16 *)(*(PTR32(u8) *)(spr + 8) + 0xc);
        *(u16 *)(poly + 0x2c) = *(u16 *)(*(PTR32(u8) *)(spr + 8) + 0xe);
        *(u32 *)(poly + 8) = *(u16 *)(*(PTR32(u8) *)(spr + 8) + 0xa);
    }
    if (*(u16 *)(spr + 0xc) & 1)
        goto done;
    w = ((*(PTR32(u8) *)(spr + 8))[2] * *(s32 *)(spr + 0x14)) >> 16;
    h = ((*(PTR32(u8) *)(spr + 8))[3] * *(s32 *)(spr + 0x14)) >> 16;
    hw = w >> 1;
    hh = h >> 1;
    if (!(*(u16 *)(spr + 0xc) & 0x800)) {
        if (*(u16 *)(spr + 0xc) & 0x2000) {
            v[0].vz = v[2].vz = *(s16 *)(spr + 0x34) - hw;
            v[1].vz = v[3].vz = *(s16 *)(spr + 0x34) + hw;
            v[0].vy = v[1].vy = *(s16 *)(spr + 0x32) - hh;
            v[2].vy = v[3].vy = *(s16 *)(spr + 0x32) + hh;
            v[0].vx = v[1].vx = v[2].vx = v[3].vx = *(s16 *)(spr + 0x30);
        } else if (*(u16 *)(spr + 0xc) & 0x1000) {
            v[0].vx = v[2].vx = *(s16 *)(spr + 0x30) - hw;
            v[1].vx = v[3].vx = *(s16 *)(spr + 0x30) + hw;
            v[0].vz = v[1].vz = hh + *(s16 *)(spr + 0x34);
            v[2].vz = v[3].vz = *(s16 *)(spr + 0x34) - hh;
            v[0].vy = v[1].vy = v[2].vy = v[3].vy = *(s16 *)(spr + 0x32);
        } else {
            v[0].vx = v[2].vx = *(s16 *)(spr + 0x30) - hw;
            v[1].vx = v[3].vx = *(s16 *)(spr + 0x30) + hw;
            v[0].vy = v[1].vy = *(s16 *)(spr + 0x32) - hh;
            v[2].vy = v[3].vy = *(s16 *)(spr + 0x32) + hh;
            v[0].vz = v[1].vz = v[2].vz = v[3].vz = *(s16 *)(spr + 0x34);
        }
    }
    if (*(u16 *)(spr + 0xc) & 0x40) {
        rot = (u32 *)g_4ab710;
        if (*(u16 *)(part + 0xa) & 0x80)
            g_MRWorldtrans_ptr_4ab620 = *(PTR32(MATRIX_) *)(part + 0xc);
        else
            g_MRWorldtrans_ptr_4ab620 = *(PTR32(MATRIX_) *)(part + 0xc) + 3;
    } else {
        rot = (u32 *)g_4ab700;
        if (*(u16 *)(part + 0xa) & 0x80) {
            if (g_MRWorldtrans_ptr_4ab620 != *(PTR32(MATRIX_) *)(part + 0xc)) {
                g_MRWorldtrans_ptr_4ab620 = *(PTR32(MATRIX_) *)(part + 0xc);
                Func_447c70(view + 0x8c, g_MRWorldtrans_ptr_4ab620, g_4ab700);
            }
        } else if (g_MRWorldtrans_ptr_4ab620 != *(PTR32(MATRIX_) *)(part + 0xc) + 3) {
            Func_447c70(view + 0x8c, g_MRWorldtrans_ptr_4ab620 = *(PTR32(MATRIX_) *)(part + 0xc) + 3, g_4ab700);
        }
    }
    Func_447400(g_MRWorldtrans_ptr_4ab620, part + 0x10, &out);
    pos.vx = (s16)g_MRWorldtrans_ptr_4ab620->t[0] - *(s16 *)(view + 0xa0) + (s16)out.vx;
    pos.vy = (s16)g_MRWorldtrans_ptr_4ab620->t[1] - *(s16 *)(view + 0xa4) + (s16)out.vy;
    pos.vz = (s16)g_MRWorldtrans_ptr_4ab620->t[2] - *(s16 *)(view + 0xa8) + (s16)out.vz;
    Func_447400((MATRIX_ *)(view + 0x8c), &pos, (VECTOR_ *)g_4ab700->t);
    if (!(*(u16 *)(obj + 0x7e) & 3) && (*(u16 *)(part + 0xa) & 1)
        && (*(u16 *)(part + 0xa) & 2)
        && (*(s16 *)(view + 0x106) == 0 || !(*(u16 *)(part + 0xa) & 4))) {
        if (!(*(u16 *)(spr + 0xc) & 0x40)) {
            Func_447c70(view + 0x114, g_MRWorldtrans_ptr_4ab620, &g_4ab650);
            *(u32 *)(g_488720 + 0x20) = ((u32 *)&g_4ab650)[0];
            *(u32 *)(g_488720 + 0x24) = ((u32 *)&g_4ab650)[1];
            *(u32 *)(g_488720 + 0x28) = ((u32 *)&g_4ab650)[2];
            *(u32 *)(g_488720 + 0x2c) = ((u32 *)&g_4ab650)[3];
            *(u32 *)(g_488720 + 0x30) = ((u32 *)&g_4ab650)[4];
        } else {
            *(u32 *)(g_488720 + 0x20) = *(u32 *)(view + 0x114);
            *(u32 *)(g_488720 + 0x24) = *(u32 *)(view + 0x118);
            *(u32 *)(g_488720 + 0x28) = *(u32 *)(view + 0x11c);
            *(u32 *)(g_488720 + 0x2c) = *(u32 *)(view + 0x120);
            *(u32 *)(g_488720 + 0x30) = *(u32 *)(view + 0x124);
        }
        r = 0;
    } else {
        u32 light = MRCalculateCustomInstanceLights_4589c0(part, *(u16 *)(obj + 0x7e), obj + 0x6c, obj + 0x70);
        r = light;
        if (!(*(u16 *)(spr + 0xc) & 0x40))
            Func_447c70(&g_4ab650, g_MRWorldtrans_ptr_4ab620, &g_4ab650);
        *(u32 *)(g_488720 + 0x20) = ((u32 *)&g_4ab650)[0];
        *(u32 *)(g_488720 + 0x24) = ((u32 *)&g_4ab650)[1];
        *(u32 *)(g_488720 + 0x28) = ((u32 *)&g_4ab650)[2];
        *(u32 *)(g_488720 + 0x2c) = ((u32 *)&g_4ab650)[3];
        *(u32 *)(g_488720 + 0x30) = ((u32 *)&g_4ab650)[4];
    }
    *(u32 *)(g_488720 + 0x0) = rot[0];
    *(u32 *)(g_488720 + 0x4) = rot[1];
    *(u32 *)(g_488720 + 0x8) = rot[2];
    *(u32 *)(g_488720 + 0xc) = rot[3];
    *(u32 *)(g_488720 + 0x10) = rot[4];
    *(u32 *)(g_488720 + 0x14) = ((u32 *)g_4ab700)[5];
    *(u32 *)(g_488720 + 0x18) = ((u32 *)g_4ab700)[6];
    *(u32 *)(g_488720 + 0x1c) = ((u32 *)g_4ab700)[7];
    src = g_488c68;
    if (*(u16 *)(spr + 0xc) & 0x800) {
        *(u32 *)(g_48871c + 0) = *(u32 *)(spr + 0x30);
        *(u32 *)(g_48871c + 4) = *(u32 *)(spr + 0x34);
        Func_448600();
        *(u32 *)&sxy = *(u32 *)(g_48871c + 0x38);
        *(u32 *)&z = *(s32 *)(g_48871c + 0x4c);
        *(s16 *)(poly + 0x10) = *(s16 *)(poly + 0x20) = *(s16 *)&sxy - hw;
        *(s16 *)(poly + 0x18) = *(s16 *)(poly + 0x28) = *(s16 *)&sxy + hw;
        *(s16 *)(poly + 0x12) = *(s16 *)(poly + 0x1a) = ((s16 *)&sxy)[1] - hh;
        *(s16 *)(poly + 0x22) = *(s16 *)(poly + 0x2a) = ((s16 *)&sxy)[1] + hh;
        *(s16 *)(poly + 0x16) = *(s16 *)(poly + 0x1e) = *(s16 *)(poly + 0x26)
            = *(s16 *)(poly + 0x2e) = (s16)z;
    } else {
        s32 sz[4];

        *(u32 *)(g_48871c + 0x0) = ((u32 *)v)[0];
        *(u32 *)(g_48871c + 0x4) = ((u32 *)v)[1];
        *(u32 *)(g_48871c + 0x8) = ((u32 *)v)[2];
        *(u32 *)(g_48871c + 0xc) = ((u32 *)v)[3];
        *(u32 *)(g_48871c + 0x10) = ((u32 *)v)[4];
        *(u32 *)(g_48871c + 0x14) = ((u32 *)v)[5];
        Func_448860();
        Func_44ba40();
        *(u32 *)&sxy = *(u32 *)(g_48871c + 0x60);
        *(u32 *)(poly + 0x10) = *(u32 *)(g_48871c + 0x30);
        if (*(s32 *)&sxy <= 0) {
            if (*(u16 *)(spr + 0xc) & 0x80)
                goto done;
            src = g_488c70;
            *(u32 *)(poly + 0x20) = *(u32 *)(g_48871c + 0x34);
            *(u32 *)(poly + 0x18) = *(u32 *)(g_48871c + 0x38);
        } else {
            *(u32 *)(poly + 0x18) = *(u32 *)(g_48871c + 0x34);
            *(u32 *)(poly + 0x20) = *(u32 *)(g_48871c + 0x38);
        }
        *(u32 *)(g_48871c + 0) = ((u32 *)v)[6];
        *(u32 *)(g_48871c + 4) = ((u32 *)v)[7];
        Func_448600();
        Func_44ba10();
        *(u32 *)&z = *(s32 *)(g_48871c + 0x1c);
        *(u32 *)&sz[0] = *(u32 *)(g_48871c + 0x40);
        *(u32 *)&sz[1] = *(u32 *)(g_48871c + 0x44);
        *(u32 *)&sz[2] = *(u32 *)(g_48871c + 0x48);
        *(u32 *)&sz[3] = *(u32 *)(g_48871c + 0x4c);
        *(s16 *)(poly + 0x16) = (s16)sz[0];
        if (src == g_488c70) {
            *(s16 *)(poly + 0x1e) = (s16)sz[2];
            *(s16 *)(poly + 0x26) = (s16)sz[1];
            *(u16 *)(poly + 0x1c) = *(u16 *)(*(PTR32(u8) *)(spr + 8) + 0xc);
            *(u16 *)(poly + 0x24) = *(u16 *)(*(PTR32(u8) *)(spr + 8) + 8);
        } else {
            *(s16 *)(poly + 0x1e) = (s16)sz[1];
            *(s16 *)(poly + 0x26) = (s16)sz[2];
            *(u16 *)(poly + 0x1c) = *(u16 *)(*(PTR32(u8) *)(spr + 8) + 8);
            *(u16 *)(poly + 0x24) = *(u16 *)(*(PTR32(u8) *)(spr + 8) + 0xc);
        }
        *(s16 *)(poly + 0x2e) = (s16)sz[3];
    }
    if (*(u16 *)(spr + 0xc) & 4) {
        z = 4;
    } else if (*(u16 *)(spr + 0xc) & 8) {
        z = g_49aa5c - 1;
    } else {
        z = (z >> g_49aa66) > 4 ? (z >> g_49aa66) : 4;
        z += *(s16 *)(spr + 0xe);
    }
    if (z > 2 && z < g_49aa5c) {
        if (!(*(u16 *)(spr + 0xc) & 0x800))
            *(u32 *)(poly + 0x28) = *(u32 *)(g_48871c + 0x38);
        if ((*(s16 *)(poly + 0x12) >= 0 || *(s16 *)(poly + 0x1a) >= 0
                || *(s16 *)(poly + 0x22) >= 0 || *(s16 *)(poly + 0x2a) >= 0)
            && (*(s16 *)(poly + 0x12) < g_49a858 || *(s16 *)(poly + 0x1a) < g_49a858
                || *(s16 *)(poly + 0x22) < g_49a858 || *(s16 *)(poly + 0x2a) < g_49a858)) {
            if (g_49aa60 && (*(u16 *)(*(PTR32(u8) *)(obj + 8) + 0xa) & 0x20)) {
                *(u32 *)(g_48871c + 0x18) = *(u32 *)(spr + 0x10);
                *(u32 *)(g_48871c + 0) = src[0];
                *(u32 *)(g_48871c + 4) = src[1];
                Func_448dd0();
                Func_44ce30(*(PTR32(u32) *)(view + 0x5c + g_MRFrame_index_49aaa0 * 4) + z, poly);
                *(u32 *)(poly + 0xc) = *(u32 *)(g_48871c + 0x58);
            } else if (*(u16 *)(*(PTR32(u8) *)(obj + 8) + 0xa) & 7) {
                *(u32 *)(g_48871c + 0x18) = *(u32 *)(spr + 0x10);
                *(u32 *)(g_48871c + 0) = src[0];
                *(u32 *)(g_48871c + 4) = src[1];
                Func_449960();
                Func_44ce30(*(PTR32(u32) *)(view + 0x5c + g_MRFrame_index_49aaa0 * 4) + z, poly);
                *(u32 *)(poly + 0xc) = *(u32 *)(g_48871c + 0x58);
            } else {
                *(u32 *)(poly + 0xc) = *(u32 *)(spr + 0x10);
                Func_44ce30(*(PTR32(u32) *)(view + 0x5c + g_MRFrame_index_49aaa0 * 4) + z, poly);
            }
        }
    }
done:
    if (r & 1)
        *(u32 *)(g_488720 + 0x40) = *(u32 *)(view + 0x134);
    *(u32 *)(g_488720 + 0x44) = *(u32 *)(view + 0x138);
    *(u32 *)(g_488720 + 0x48) = *(u32 *)(view + 0x13c);
    *(u32 *)(g_488720 + 0x4c) = *(u32 *)(view + 0x140);
    *(u32 *)(g_488720 + 0x50) = *(u32 *)(view + 0x144);
    if (r & 2)
        *(u32 *)(g_488720 + 0x34) = view[0x154] << 4;
    *(u32 *)(g_488720 + 0x38) = view[0x155] << 4;
    *(u32 *)(g_488720 + 0x3c) = view[0x156] << 4;
}

/* Script command handlers. */
typedef s32 (*ScriptCmd)(u8 *obj);
#ifdef FROGGER_PORT   /* 4-byte code addresses in the exe's table */
extern FP<s32 (u8 *obj)> g_488c78[];
#else
extern ScriptCmd g_488c78[];
#endif

/* FUNCTION 0x00454f50 */
void MRProcessSpriteAnim_454f50(u8 *obj)
{
    s32 more;

    if (*(u16 *)(obj + 0xc) & 0x10)
        return;
    if (--*(s16 *)(obj + 0x1e) != 0)
        return;
    do {
        more = g_488c78[(*(PTR32(s32) *)(obj + 0x18))[*(s16 *)(obj + 0x1c)]](obj);
        *(s16 *)(obj + 0x1e) = *(s16 *)(obj + 0x20);
    } while (more);
}

/* FUNCTION 0x00454f90 */
s32 MRSprtCodeNOP_454f90(SPRITE3 *sp)
{
    sp->pc++;
    return 0;
}

/* FUNCTION 0x00454fa0 */
s32 MRSprtCodeSETIMAGE_454fa0(SPRITE3 *sp)
{
    sp->image = sp->script[sp->pc + 1];
    sp->pc += 2;
    return 0;
}

/* FUNCTION 0x00454fd0 */
s32 MRSprtCodeSETBLANK_454fd0(SPRITE3 *sp)
{
    sp->image = 0;
    sp->pc++;
    return 0;
}

/* FUNCTION 0x00454ff0 */
s32 MRSprtCodeSETSPEED_454ff0(SPRITE3 *sp)
{
    sp->reload = sp->script[sp->pc + 1];
    sp->pc += 2;
    return 1;
}

/* FUNCTION 0x00455020 */
s32 MRSprtCodeSETSCALE_455020(SPRITE3 *sp)
{
    sp->scale = sp->script[sp->pc + 1];
    sp->pc += 2;
    return 1;
}

/* FUNCTION 0x00455050 */
s32 MRSprtCodeSETCOLOUR_455050(SPRITE3 *sp)
{
    s32 *p = &sp->script[sp->pc];

    sp->r = (u32)p[1] >> 16;
    sp->g = (u32)p[1] >> 8;
    sp->b = p[1];
    sp->pc += 2;
    return 1;
}

/* FUNCTION 0x00455090 */
s32 MRSprtCodeSETOTOFFSET_455090(SPRITE3 *sp)
{
    sp->field_e = sp->script[sp->pc + 1];
    sp->pc += 2;
    return 1;
}

/* FUNCTION 0x004550c0 */
s32 MRSprtCodeSETMASTERPOS_4550c0(SPRITE3 *sp)
{
    s32 *p = &sp->script[sp->pc];

    *(s16 *)((u8 *)sp + 0x94) = p[1];
    *(s16 *)((u8 *)sp + 0x96) = p[2];
    sp->pc += 3;
    return 1;
}

/* FUNCTION 0x00455100 */
s32 MRSprtCodeSETFLAGS_455100(SPRITE3 *sp)
{
    sp->flags |= sp->script[sp->pc + 1];
    sp->pc += 2;
    return 1;
}

/* FUNCTION 0x00455130 */
s32 MRSprtCodeCLRFLAGS_455130(SPRITE3 *sp)
{
    sp->flags &= ~sp->script[sp->pc + 1];
    sp->pc += 2;
    return 1;
}

/* FUNCTION 0x00455160 */
s32 MRSprtCodeENTERCRITICAL_455160(SPRITE3 *sp)
{
    sp->flags |= 0x200;
    sp->pc++;
    return 1;
}

/* FUNCTION 0x00455180 */
s32 MRSprtCodeEXITCRITICAL_455180(SPRITE3 *sp)
{
    sp->flags &= ~0x200;
    sp->pc++;
    return 1;
}

/* FUNCTION 0x004551a0 */
s32 MRSprtCodeSETCOUNT_4551a0(SPRITE3 *sp)
{
    s16 pos;

    sp->field_24 = sp->script[sp->pc + 1] - 1;
    pos = sp->pc + 2;
    sp->pc = pos;
    sp->field_22 = pos;
    return 1;
}

/* FUNCTION 0x004551d0 */
s32 MRSprtCodeLOOPBACK_4551d0(SPRITE3 *sp)
{
    if (sp->field_24 < 0) {
        sp->pc = sp->field_22;
        return 1;
    }
    if (sp->field_24 != 0) {
        sp->field_24--;
        sp->pc = sp->field_22;
        return 1;
    }
    sp->pc++;
    return 1;
}

/* FUNCTION 0x00455210 */
s32 MRSprtCodeRESTART_455210(SPRITE3 *sp)
{
    sp->pc = 0;
    return 1;
}

/* FUNCTION 0x00455220 */
s32 MRSprtCodeHALT_455220(SPRITE3 *sp)
{
    sp->reload = 0x7fff;
    return 0;
}

/* FUNCTION 0x00455230 */
s32 MRSprtCodeKILL_455230(SPRITE3 *sp)
{
    if (sp->flags & 0x20) {
        MRKill2DSprite_454080((u8 *)sp);
        return 0;
    }
    *(u16 *)((u8 *)sp->node + 0xa) |= 0x100;
    return 0;
}

/* ---- Variables ---- */
#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u453f50.h"
u32 g_488c68[2] = {
#include "488c68.h"
};
u32 g_488c70[2] = {
#include "488c70.h"
};
ScriptCmd g_488c78[17] = {
#include "488c78.h"
};
#endif
