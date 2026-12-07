/* FROGGER.EXE, functions 0x457be0 to 0x4581b0. */
#include <stddef.h>
#include "frogger.h"

void *MRCreateObject_4581e0(u16 type, void *a, u16 b, s16 *c);

void MRCreateMeshAnimatedPolys_457ca0(u32 *obj, u8 *model);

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

extern PTR32(PTR32(NODE)) g_MRObject_root_ptr_499d40;

void MRUpdateMeshAnimatedPolys_457d60(u32 *obj);

typedef struct ANIMSTATE {
    u16 flags;
    u16 frame;
    u16 timer;
    u16 field_6;
} ANIMSTATE;
typedef struct ANIM {
    u32 flags;
    PTR32(s32) src;
    u16 field_8;
    u16 count;
    PTR32(ANIMSTATE) states;
    u16 period;
    u16 tick;
} ANIM;

extern s32 g_MRFrame_index_49aaa0;

extern PTR32(PTR32(u8)) g_MRTexture_list_ptr_49a838;

void *MRCreateMesh_457be0(u8 *model, void *a, u16 b, u16 flags);
void MRKillMesh_457c90(void *obj);
void __stdcall MRUpdateMeshesAnimatedPolys_457d10(void);
void MRUpdateViewportMeshInstancesAnimatedPolys_457e90(u8 *obj);
void MRMeshAnimatedPolySetCel_458190(u8 *obj, s32 i, s32 v);
void MRMeshAnimatedPolysSetCels_4581b0(u8 *obj, s16 v);

/* Unused names: they keep the next functions identical. */
typedef char pad_457be0_0[1], pad_457be0_1[1], pad_457be0_2[1], pad_457be0_3[1], pad_457be0_4[1], pad_457be0_5[1], pad_457be0_6[1];

/* FUNCTION 0x00457be0 */
void *MRCreateMesh_457be0(u8 *model, void *a, u16 b, u16 flags)
{
    u8 *n;
    u32 *obj;
    s32 *p2;
    s16 *p3;
    u16 i;

    if (flags & 1)
        n = (u8 *)(MRCreateObject_4581e0(1, a, b, (s16 *)model));
    else
        n = (u8 *)(MRCreateObject_4581e0(0, a, b, (s16 *)model));

    *(s32 *)(n + 0x1c) = 0;
    *(s32 *)(n + 0x20) = 0;
    *(u16 *)(n + 10) |= 7;
    obj = *(PTR32(u32) *)(n + 0x2c);
    obj[0] = flags;
    *(u16 *)(obj + 2) = 0x7fff;
    if (*(u32 *)(model + 8) & 0x10)
        MRCreateMeshAnimatedPolys_457ca0(obj, model);
    if (flags & 1) {
        p2 = PTR_OF(s32 *, obj[1]);
        p2[0] = 0;
        p2[1] = 0;
        return n;
    }
    p3 = PTR_OF(s16 *, obj[1]);
    *(PTR32(u8) *)(p3 + 2) = model;
    p3[0] = 0;
    p3[1] = 0;
    for (i = 0; i < 4; i++)
        *(s32 *)(p3 + i * 2 + 4) = 0x7fffffff;
    return n;
}

/* FUNCTION 0x00457c90 */
void MRKillMesh_457c90(void *obj)
{
    MRKillObject_458390(PORT_CAST(struct NODE *)obj);
}

/* FUNCTION 0x00457ca0 */
void MRCreateMeshAnimatedPolys_457ca0(u32 *obj, u8 *model)
{
    s16 *p = PTR_OF(s16 *, obj[3]);
    u32 i;
    u8 *part = model + 0x10;
    s32 n;

    for (i = 0; i < *(u32 *)(model + 0xc); i++) {
        if (*(u16 *)part & 1) {
            n = **(PTR32(s32) *)(part + 0x24);
            while (n--) {
                p[0] = 0;
                p[1] = 0;
                p[2] = 0;
                p += 4;
            }
        }
        part += 0x2c;
    }
    *(u16 *)(obj + 4) = 1;
    obj[0] |= 0x20;
    *(u16 *)((u8 *)obj + 0x12) = 0;
}

/* FUNCTION 0x00457d10 */
void __stdcall MRUpdateMeshesAnimatedPolys_457d10(void)
{
    NODE *n;
    u32 f;

    for (n = *g_MRObject_root_ptr_499d40; n; n = n->next) {
        if (!(n->flags & 0x100) && (n->type == 0 || n->type == 1)) {
            f = *(u32 *)n->field_2c;
            if ((f & 0x20) && !(f & 0x40))
                MRUpdateMeshAnimatedPolys_457d60(n->field_2c);
        }
    }
}

/* FUNCTION 0x00457d60 */
void MRUpdateMeshAnimatedPolys_457d60(u32 *obj)
{
    ANIM *a = (ANIM *)obj;
    u8 *m;
    u8 *model;
    u8 *fr;
    u8 *part;
    ANIMSTATE *st;
    s32 k;
    s32 *q;
    s32 n;
    s32 left;   /* nothing reads it, but the exe counts it down too */

    if (++a->tick < a->period)
        return;
    a->tick = 0;
    if (a->flags & 1) {
        m = PTR_OF(u8 *, a->src[0]);
        if (*(u16 *)(m + 8) & 4)
            model = (*(PTR32(PTR32(u8)) *)(*(PTR32(u8) *)(m + 0x14) + 0x18))[*(u16 *)((**(PTR32(PTR32(PTR32(u8))) *)(m + 0x20))[a->src[1]] + 6)];
        else
            model = (*(PTR32(PTR32(u8)) *)(*(PTR32(u8) *)(m + 0x14) + 0x18))[*(u16 *)(**(PTR32(PTR32(u8)) *)(m + 0x20) + 6)];
    } else {
        model = PTR_OF(u8 *, a->src[1]);
    }
    left = a->count;
    n = *(s32 *)(model + 0xc);
    part = model + 0x10;
    st = a->states;
    while (n--) {
        if (*(u16 *)part & 1) {
            q = *(PTR32(s32) *)(part + 0x24);
            k = *q++;
            while (k--) {
                if (!(st->flags & 1)) {
                    u32 frames = *PTR_OF(u32 *, q[3]);
                    fr = PTR_OF(u8 *, q[3]) + st->frame * 4;
                    if (++st->timer >= *(u16 *)(fr + 6)) {
                        st->timer = 0;
                        if (++st->frame >= frames)
                            st->frame = 0;
                    }
                }
                st++;
                q += 4;
                left--;
            }
        }
        part += 0x2c;
    }
}

/* Refreshes texture coordinates of animated polygons in each mesh
 * instance of the object's list. */
/* FUNCTION 0x00457e90 */
void MRUpdateViewportMeshInstancesAnimatedPolys_457e90(u8 *obj)
{
    s32 left;   /* nothing reads it, but the exe counts it down too */
    u8 *part;
    u8 *o;
    s32 *p;
    u8 *d;
    u32 *mf;
    u16 *idx;
    u8 *dst;
    u8 *ent;
    u8 *src;
    s32 k;
    u8 *tex;
    u32 i;
    s32 off;
    s32 *q;
    u8 *n;

    for (n = **(PTR32(PTR32(u8)) *)(obj + 0xec); n; n = *(PTR32(u8) *)n) {
        if (*(s16 *)(n + 0xc) != 0)
            continue;
        o = *(PTR32(u8) *)(n + 8);
        if (*(u16 *)(o + 0xa) & 0x140)
            continue;
        mf = *(PTR32(u32) *)(o + 0x2c);
        if (!(mf[0] & 0x20))
            continue;
        if (!(*(u16 *)(n + 0xe) | 1))
            continue;
        if (mf[0] & 1) {
            p = PTR_OF(s32 *, mf[1]);
            d = PTR_OF(u8 *, p[0]);
            if (*(u16 *)(d + 8) & 4)
                part = (*(PTR32(PTR32(u8)) *)(*(PTR32(u8) *)(d + 0x14) + 0x18))[*(u16 *)((**(PTR32(PTR32(PTR32(u8))) *)(d + 0x20))[p[1]] + 6)];
            else
                part = (*(PTR32(PTR32(u8)) *)(*(PTR32(u8) *)(d + 0x14) + 0x18))[*(u16 *)(**(PTR32(PTR32(u8)) *)(d + 0x20) + 6)];
        } else {
            p = PTR_OF(s32 *, mf[1]);
            part = PTR_OF(u8 *, p[1]);
        }
        left = *(u16 *)((u8 *)mf + 0xa);
        idx = PTR_OF(u16 *, mf[3]);
        ent = part + 0x10;
        i = 0;
        if (*(u32 *)(part + 0xc) == 0)
            continue;
        off = 0;
        do {
            if (*(u16 *)ent & 1) {
                q = *(PTR32(s32) *)(ent + 0x24);
                k = *q;
                q++;
                while (k--) {
                    tex = g_MRTexture_list_ptr_49a838[*PTR_OF(u16 *, (q[3] + idx[1] * 4 + 4))];
                    dst = PTR_OF(u8 *, (*(s32 *)(ent + 0x18) * g_MRFrame_index_49aaa0 + *(s32 *)(*(PTR32(u8) *)(n + 0x18) + off) + q[2]));
                    src = PTR_OF(u8 *, q[1]);
                    switch (q[0]) {
                    case 2:
                        *(u32 *)(dst + 8) = *(u16 *)(tex + 0xa);
                        dst[0x14] = src[0x8] + tex[4];
                        dst[0x15] = src[0x9] + tex[5];
                        dst[0x1c] = src[0xc] + tex[4];
                        dst[0x1d] = src[0xd] + tex[5];
                        dst[0x24] = src[0x10] + tex[4];
                        dst[0x25] = src[0x11] + tex[5];
                        break;
                    case 3:
                        *(u32 *)(dst + 8) = *(u16 *)(tex + 0xa);
                        dst[0x14] = src[0xc] + tex[4];
                        dst[0x15] = src[0xd] + tex[5];
                        dst[0x1c] = src[0x10] + tex[4];
                        dst[0x1d] = src[0x11] + tex[5];
                        dst[0x24] = src[0x16] + tex[4];
                        dst[0x25] = src[0x17] + tex[5];
                        dst[0x2c] = src[0x14] + tex[4];
                        dst[0x2d] = src[0x15] + tex[5];
                        break;
                    case 6:
                        *(u32 *)(dst + 8) = *(u16 *)(tex + 0xa);
                        dst[0x14] = src[0xc] + tex[4];
                        dst[0x15] = src[0xd] + tex[5];
                        dst[0x20] = src[0x10] + tex[4];
                        dst[0x21] = src[0x11] + tex[5];
                        dst[0x2c] = src[0x14] + tex[4];
                        dst[0x2d] = src[0x15] + tex[5];
                        break;
                    case 7:
                        *(u32 *)(dst + 8) = *(u16 *)(tex + 0xa);
                        dst[0x14] = src[0x10] + tex[4];
                        dst[0x15] = src[0x11] + tex[5];
                        dst[0x20] = src[0x14] + tex[4];
                        dst[0x21] = src[0x15] + tex[5];
                        dst[0x2c] = src[0x1a] + tex[4];
                        dst[0x2d] = src[0x1b] + tex[5];
                        dst[0x38] = src[0x18] + tex[4];
                        dst[0x39] = src[0x19] + tex[5];
                        break;
                    }
                    idx += 4;
                    q += 4;
                    left--;
                }
            }
            ent += 0x2c;
            off += 4;
            i++;
        } while (i < *(u32 *)(part + 0xc));
    }
}

/* FUNCTION 0x00458190 */
void MRMeshAnimatedPolySetCel_458190(u8 *obj, s32 i, s32 v)
{
    *(s16 *)(*(PTR32(u8) *)(obj + 0xc) + i * 8 + 2) = v;
}

/* FUNCTION 0x004581b0 */
void MRMeshAnimatedPolysSetCels_4581b0(u8 *obj, s16 v)
{
    u32 n = *(u16 *)(obj + 0xa);
    u8 *p = *(PTR32(u8) *)(obj + 0xc);

    while (n--) {
        *(s16 *)(p + 2) = v;
        p += 8;
    }
}
