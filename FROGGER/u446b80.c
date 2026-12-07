/* FROGGER.EXE, functions 0x446b80 to 0x446ed0. */
#include <stddef.h>
#include "frogger.h"

/* Heap block header; free blocks are also linked into size-class lists. */
typedef struct BLOCK {
    PTR32(struct BLOCK) prev;
    PTR32(struct BLOCK) next;
    PTR32(struct BLOCK) fprev;
    PTR32(struct BLOCK) fnext;
    s32 size;
    PTR32(char) label;
} BLOCK;

extern BLOCK g_48a5d8[11];
#ifdef FROGGER_PORT   /* the port's pointer class can't be assigned in a volatile struct */
extern BLOCK g_48a6e0;
#else
extern volatile BLOCK g_48a6e0;
#endif
extern u32 g_48a6f8;
extern PTR32(BLOCK) g_48a5d0;
extern PTR32(void) g_48a5d4;

__declspec(dllimport) void *__stdcall GlobalAlloc(u32 flags, u32 size);
__declspec(dllimport) void *__stdcall GlobalLock(void *mem);

/* Sets up the heap: one free block covering the whole allocation. */
/* FUNCTION 0x00446b80 */
s32 MRInitMem_446b80(s32 n)
{
    u32 size = (n + 3) & ~3;
    BLOCK *b;

    g_48a5d4 = GlobalAlloc(0x40, size);
    if (g_48a5d4 == NULL)
        return 0;
    g_48a5d0 = GlobalLock(g_48a5d4);
    if (g_48a5d0 == NULL)
        return 0;
    b = g_48a5d8;
    do {
        b->fnext = b;
        b->fprev = b;
        b->size = 0x7fffffff;
        b++;
    } while (b < (BLOCK *)&g_48a6e0);
    g_48a6e0.fnext = g_48a5d0;
    g_48a6e0.fprev = g_48a5d0;
    g_48a6e0.size = 0x7fffffff;
    g_48a5d0->fprev = (BLOCK *)&g_48a6e0;
    g_48a5d0->fnext = (BLOCK *)&g_48a6e0;
    g_48a5d0->prev = NULL;
    g_48a5d0->next = NULL;
    g_48a5d0->size = size - 0x18;
    g_48a5d0->label = NULL;
    g_48a6f8 = size;
    return 1;
}

__declspec(dllimport) s32 __stdcall GlobalUnlock(void *mem);
__declspec(dllimport) void *__stdcall GlobalFree(void *mem);

/* FUNCTION 0x00446c40 */
void Func_446c40(void)
{
    if (g_48a5d4 != NULL) {
        GlobalUnlock(g_48a5d4);
        GlobalFree(g_48a5d4);
    }
}

void MRMemOrderBlock_446d80(BLOCK *b);
void MRShowAllocFail_446ea0(s32 size, char *label);

/* Unused names: they keep the next functions identical. */
typedef char pad_446c60_0[1];

/* Allocates n bytes from the heap; the label names the owner. */
/* FUNCTION 0x00446c60 */
void *MRAllocMem_446c60(s32 n, char *label)
{
    u32 size = (n + 7) & ~3;
    s32 k;
    u32 d;
    u8 *mem;
    BLOCK *hi;
    BLOCK *lo;
    BLOCK *nb;

    if (size <= 0x10)
        size = 0x10;
    k = 0;
    while (!(size & (1 << (32 - k))))
        k++;
    k = 27 - k;
    if (k > 10)
        k = 10;
    for (;;) {
        do {
            k++;
            if (k >= 12) {
                MRShowAllocFail_446ea0(size, label);
                return NULL;
            }
            hi = g_48a5d8[k].fnext;
        } while (&g_48a5d8[k] == hi);
        lo = g_48a5d8[k].fprev;
        while ((u32)hi->size < size) {
            if ((u32)lo->size < size) {
                hi = lo->fnext;
                break;
            }
            hi = hi->fnext;
            lo = lo->fprev;
        }
        if (hi->size != 0x7fffffff) {
            d = hi->size - size;
            if (d >= 0x68) {
                nb = (BLOCK *)((u8 *)hi + size + 0x18);
                nb->prev = hi;
                nb->next = hi->next;
                nb->size = d - 0x18;
                MRMemOrderBlock_446d80(nb);
                if (hi->next != NULL)
                    hi->next->prev = nb;
                hi->next = nb;
                hi->size = size;
            }
            hi->fprev->fnext = hi->fnext;
            hi->fnext->fprev = hi->fprev;
            mem = (u8 *)(hi + 1);
            *(u32 *)(mem + hi->size - 4) = 0xdeadface;
            hi->size = -hi->size;
            hi->label = label;
            return mem;
        }
    }
}

/* Links a free block into its size-class list, sorted by size. */
/* FUNCTION 0x00446d80 */
void MRMemOrderBlock_446d80(BLOCK *b)
{
    s32 size = b->size;
    s32 n = 0;
    u32 k;
    BLOCK *hi;
    BLOCK *lo;

    while (!(size & (1 << (32 - n))))
        n++;
    k = 28 - n;
    if (k > 11)
        k = 11;
    hi = g_48a5d8[k].fnext;
    lo = g_48a5d8[k].fprev;
    for (;;) {
        if (size <= hi->size) {
            lo = hi->fprev;
            break;
        }
        if (lo->size <= size) {
            hi = lo->fnext;
            break;
        }
        hi = hi->fnext;
        lo = lo->fprev;
    }
    lo->fnext = b;
    b->fprev = lo;
    hi->fprev = b;
    b->fnext = hi;
}

/* Frees a block, merging it with free neighbors. */
/* FUNCTION 0x00446e00 */
void MRFreeMem_446e00(void *mem)
{
    BLOCK *b = (BLOCK *)((u8 *)mem - 0x18);
    BLOCK *p;
    BLOCK *n;

    b->size = -b->size;
    p = b->prev;
    n = b->next;
    if (p != NULL && p->size > 0) {
        p->next = n;
        if (n != NULL)
            n->prev = p;
        p->size += b->size + 0x18;
        p->fprev->fnext = p->fnext;
        p->fnext->fprev = p->fprev;
        b = p;
    }
    if (n != NULL && n->size > 0) {
        b->next = n->next;
        if (n->next != NULL)
            n->next->prev = b;
        b->size += n->size + 0x18;
        n->fprev->fnext = n->fnext;
        n->fnext->fprev = n->fprev;
    }
    MRMemOrderBlock_446d80(b);
}

void MRPrintf_45b840(const char *fmt, ...);


/* FUNCTION 0x00446ea0 */
void MRShowAllocFail_446ea0(s32 size, char *label)
{
    MRPrintf_45b840("MRAllocMem(%ld, '%s') failed\n\n", size, label);
}

/* FUNCTION 0x00446ec0 */
s32 MRCheckMem_446ec0(void)
{
    return 0;
}

/* FUNCTION 0x00446ed0 */
void MRShowMem_446ed0(void)
{
}
