/* FROGGER.EXE, functions 0x4581e0 to 0x458480. */
#include <stddef.h>
#include "frogger.h"
void *MRAllocMem_446c60(u32 size, const char *name);

void *MRCreateObject_4581e0(u16 type, void *a, u16 b, s16 *c);

#ifdef FROGGER_PORT   /* the definition's parameter types */
struct NODE;
void MRKillObject_458390(struct NODE *n);
#else
void MRKillObject_458390(void *obj);
#endif
extern u8 g_4ab710[];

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


/* Mesh header that follows the object node (used by MRCreateObject_4581e0). */
typedef struct MESH {
    s32 field_0;
    PTR32(u8) field_4;
    s16 field_8;
    s16 count;
    PTR32(u8) field_c;
    s32 field_10;
} MESH;

extern s16 g_499d44;

extern s16 g_499d44;
s32 MRCalculateMOFAnimatedPolys_44fb50(void *set);

/* FUNCTION 0x004581e0 */
void *MRCreateObject_4581e0(u16 type, void *a, u16 b, s16 *c)
{
    NODE *n = 0;
    s32 size = 0;
    s32 k;
    MESH *m;
    u32 cnt;

    if (b & 0x80) {
        if (a == 0)
            a = g_4ab710;
    } else {
        (*(s16 *)((u8 *)a + 10))++;
    }
    switch (type) {     /* the cases are in the order of their texts in the exe */
    case 2:
        n = (NODE *)MRAllocMem_446c60(0x40, "MROBJ_LI");
        break;
    case 0:
        k = MRCalculateMOFAnimatedPolys_44fb50(c);
        n = (NODE *)MRAllocMem_446c60(k * 8 + 0x5c, "MR OBJECT STATIC MESH");
        m = (MESH *)(n + 1);
        m->field_4 = (u8 *)(m + 1);
        m->count = k;
        m->field_c = m->field_4 + 0x18;
        break;
    case 1:
        k = MRCalculateMOFAnimatedPolys_44fb50(c);
        n = (NODE *)MRAllocMem_446c60(k * 8 + 0x4c, "MR OBJECT ANIM MESH");
        m = (MESH *)(n + 1);
        m->field_4 = (u8 *)(m + 1);
        m->count = k;
        m->field_c = m->field_4 + 8;
        break;
    case 3:
        n = (NODE *)MRAllocMem_446c60(0x68, "MROBJ_SP");
        break;
    case 4:
        if (!(c[1] & 0x10)) {
            cnt = (u16)c[0xe];
            switch ((u16)c[0]) {
            case 0:
                size = cnt * 0x28;
                break;
            case 1:
                size = cnt * 0x38;
                break;
            case 2:
                size = cnt * 0x28;
                break;
            }
        } else {
            size = 0;
        }
        n = (NODE *)MRAllocMem_446c60(size + 0x70, "MROBJ_PGN");
        break;
    }
    n->field_2c = n + 1;
    n->next = *g_MRObject_root_ptr_499d40;
    if (n->next)
        (*g_MRObject_root_ptr_499d40)->prev = n;
    *g_MRObject_root_ptr_499d40 = n;
    n->prev = (NODE *)g_MRObject_root_ptr_499d40;
    g_499d44++;
    n->type = type;
    n->flags = b;
    n->field_18 = 0;
    n->field_c = a;
    n->field_10 = 0;
    *(s16 *)&n->field_14 = 0;
    n->field_28 = 0;
    n->update = 0;
    n->field_20 = 0;
    n->kill = 0;
    return n;
}

void MRFreeMem_446e00(void *memory);
void MRKillFrame_458560(NODE *n);

/* FUNCTION 0x00458390 */
void MRKillObject_458390(NODE *n)
{
    n->prev->next = n->next;
    if (n->next)
        n->next->prev = n->prev;
    g_499d44--;
    if (n->kill)
        n->kill(n);
    if (!(n->flags & 0x80)) {
        *(s16 *)(n->field_c + 10) -= 1;
        if ((n->flags & 0x200) && *(s16 *)(n->field_c + 10) == 0)
            MRKillFrame_458560((NODE *)n->field_c);
    }
    switch ((u16)n->type) {
    case 0:
        MRFreeMem_446e00(n);
        return;
    case 1:
        MRFreeMem_446e00(n);
        return;
    case 2:
        MRFreeMem_446e00(n);
        return;
    case 3:
        MRFreeMem_446e00(n);
        return;
    case 4:
        MRFreeMem_446e00(n);
        return;
    }
}
void MRProcessSpriteAnim_454f50(u8 *obj);


/* FUNCTION 0x00458440 */
void __stdcall MRUpdateObjects_458440(void)
{
    NODE *n;

    for (n = *g_MRObject_root_ptr_499d40; n; n = n->next) {
        if (n->type == 3)
            MRProcessSpriteAnim_454f50(n->field_2c);
        if (n->update)
            n->update(n);
    }
}

/* Unused names: they keep the next functions identical. */
typedef char pad_458480_0[1], pad_458480_1[1], pad_458480_2[1], pad_458480_3[1], pad_458480_4[1], pad_458480_5[1], pad_458480_6[1], pad_458480_7[1], pad_458480_8[1];
/* FUNCTION 0x00458480 */
void MRDetachFrameFromObject_458480(NODE *n)
{
    u8 *c = n->field_c;

    *(s16 *)(c + 10) -= 1;
    n->field_c = 0;
    n->flags |= 0x80;
}
/* ---- Variables ---- */
#ifndef FROGGER_PORT
u8 g_499cc0[128];
PTR32(PTR32(NODE)) g_MRObject_root_ptr_499d40;
s16 g_499d44;
#endif
