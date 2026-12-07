/* FROGGER.EXE, functions 0x45a870 to 0x45adf0. */
#include <stddef.h>
#include "frogger.h"

typedef struct DRIVER {
    PTR32(PTR32(u32)) field_00;
    u8 pad_04[0x14];
    FPTR32(void, __cdecl, field_18, (void));
    u8 pad_1c[0x08];
    FPTR32(void, __cdecl, field_24, (s32 a));
} DRIVER;

/* Pixel format masks: red, green, blue, then the bits to keep. */
typedef struct PIXFMT {
    u8 pad_00[0x08];
    u16 field_08;
    u16 field_0a;
    u16 field_0c;
    u16 field_0e;
} PIXFMT;

typedef struct APP {
    u8 pad_00[0x24];
    PIXFMT field_24;
    u32 field_34;
    u8 pad_38[0x10];
    u32 field_48;
} APP;

/* One entry of a texture group file ("2GRP"). */
typedef struct TGENTRY {
    u8 pad_00[0x08];
    s32 offset;
    u16 id;
    u16 field_0e;
    u16 flags;
    u16 pad_12;
    u8 w;
    u8 h;
    u8 u;
    u8 v;
} TGENTRY;

/* Texture block list node: links, owner id, slot list, texture records. */
typedef struct TBLOCK {
    PTR32(struct TBLOCK) next;
    PTR32(struct TBLOCK) prev;
    s32 id;
    PTR32(PTR32(u8)) slots;
    PTR32(u8) tex;
} TBLOCK;

typedef struct TGHEAD {
    s32 magic;
    s32 count;
    s32 offset;
} TGHEAD;

void *MRAllocMem_446c60(u32 size, const char *name);
void Func_45a870(void);
void Func_45a880(s32 a);
s32 MRProcessVLO_45a8c0(s32 id, TGHEAD *h);
void Func_45ab10(u16 *p, s32 b);
void Func_45ab40(u32 a, u16 *p, s32 b, u32 c);
void Func_45adf0(u8 *p, u8 *rgb, s32 r);

extern PTR32(APP) g_MRDisplay_ptr_488980;
extern PTR32(DRIVER) g_488984;
extern s32 g_488f90;
extern s32 g_499284;
extern s32 g_499288;
extern s32 g_49928c;
extern s32 g_499290;
extern s32 g_499294;
extern PTR32(TBLOCK) g_499298;
extern TBLOCK g_4992a0;
extern PTR32(PTR32(u8)) g_MRTexture_list_ptr_49a838;

/* FUNCTION 0x0045a870 */
void Func_45a870(void)
{
    g_488984->field_18();
}

/* FUNCTION 0x0045a880 */
void Func_45a880(s32 a)
{
    s32 i;

    if (g_MRDisplay_ptr_488980->field_48 & 0x60) {
        g_488984->field_24(a);
        for (i = 0; i < 14; i++)
            *g_488984->field_00[i] |= 1;
    }
}

/* Registers the textures of a texture group file under an owner id. */
/* FUNCTION 0x0045a8c0 */
s32 MRProcessVLO_45a8c0(s32 id, TGHEAD *h)
{
    PTR32(u8) *slot;
    TGENTRY *e;
    s32 cnt;
    u16 u;
    u16 v;
    s32 f4;
    TGENTRY *p;
    s32 k;
    s32 n;
    TBLOCK *b;
    u8 *tex;
    s32 f8;
    u8 *t;

    if (h->magic != 0x50524732)
        return 0;
    k = 0;
    n = h->count;
    e = (TGENTRY *)((u8 *)h + h->offset);
    while (n--) {
        if (!(e->flags & 0x10))
            k++;
        e++;
    }
    if (k) {
        if (!g_488f90) {
            g_499298 = &g_4992a0;
            g_499298->next = 0;
            g_499298->prev = 0;
            g_488f90 = 1;
            g_499294 = 0;
        }
        b = g_499298;
        while ((b = b->next) != 0) {
            if (b->id == id)
                return 0;
        }
        b = (TBLOCK *)MRAllocMem_446c60(k * 0x14 + 0x18, "MR_TBLOCK");
        b->next = g_499298->next;
        if (b->next)
            ((TBLOCK *)g_499298->next)->prev = b;
        g_499298->next = b;
        b->prev = g_499298;
        g_499294++;
        b->id = id;
        b->slots = (PTR32(u8) *)((u8 *)b + sizeof(TBLOCK));
        b->tex = (u8 *)b->slots + (k + 1) * 4;
        n = h->count;
        slot = b->slots;
        tex = b->tex;
        e = (TGENTRY *)((u8 *)h + h->offset);
        while (n--) {
            if (!(e->flags & 0x10)) {
                *slot++ = (u8 *)&g_MRTexture_list_ptr_49a838[e->id];
                g_MRTexture_list_ptr_49a838[e->id] = tex;
                tex += 0x10;
            }
            e++;
        }
        *slot = 0;
    }
    cnt = h->count;
    p = PTR_OF(TGENTRY *, (s32)ADDR32(h) + h->offset);
    while (cnt--) {
        f4 = (p->flags & 4) ? 1 : 0;
        f8 = (p->flags & 8) ? 1 : 0;
        u = p->u == 0 ? 0x100 : p->u;
        v = p->v == 0 ? 0x100 : p->v;
        t = g_MRTexture_list_ptr_49a838[p->id];
        *(u16 *)t = p->flags;
        t[2] = (u8)(u - f4);
        t[3] = (u8)(v - f8);
        t[4] = p->w;
        t[5] = p->h;
        t[8] = t[2] + p->w;
        t[9] = p->h;
        *(u16 *)(t + 0xa) = p->field_0e;
        t[0xc] = p->w;
        t[0xd] = t[3] + p->h;
        t[0xe] = t[2] + p->w;
        t[0xf] = t[3] + p->h;
        Func_45ab10((u16 *)p, (s32)ADDR32(h) + p->offset);
        p++;
    }
    return 1;
}

/* FUNCTION 0x0045ab10 */
void Func_45ab10(u16 *p, s32 b)
{
    u32 f;

    f = 0;
    if (p[8] & 0x20)
        f = 2;
    Func_45ab40(p[7], p, b, f);
}

/* Converts a 32-bit image into a 16-bit texture page area; flag 2 keys black. */
/* FUNCTION 0x0045ab40 */
void Func_45ab40(u32 a, u16 *p, s32 b, u32 c)
{
    s32 x0;
    s32 y0;
    u32 *surf;
    u8 *src;
    u16 *row;
    s32 h;
    PIXFMT *fmt;
    u16 *d;
    u8 *s;
    s32 x;
    u16 v;
    u16 t;

    x0 = p[0] & 0xff;
    y0 = p[1] & 0xff;
    surf = g_488984->field_00[a & 0xff];
    *surf |= c | 1;
    src = PTR_OF(u8 *, b);
    row = (u16 *)((u8 *)surf + 8) + (y0 * 0x100 + x0);
    h = (s16)p[3];
    fmt = &g_MRDisplay_ptr_488980->field_24;
    if (c & 2) {
        for (; h != 0; h--) {
            s = src;
            d = row;
            for (x = (s16)p[2]; x != 0; x--) {
                v = s[3];
                if (g_499290 > 0)
                    v <<= g_499290;
                else
                    v >>= -g_499290;
                v &= fmt->field_08;
                t = s[2];
                if (g_49928c > 0)
                    t <<= g_49928c;
                else
                    t >>= -g_49928c;
                v |= fmt->field_0a & t;
                t = s[1];
                if (g_499288 > 0)
                    t <<= g_499288;
                else
                    t >>= -g_499288;
                v |= fmt->field_0c & t;
                t = v ? 0xff : 0;
                if (g_499284 > 0)
                    t <<= g_499284;
                else
                    t >>= -g_499284;
                t &= fmt->field_0e;
                *d++ = t | v;
                s += 4;
            }
            row += 0x100;
            src += (s16)p[2] * 4;
        }
    } else {
        for (; h != 0; h--) {
            s = src;
            d = row;
            for (x = (s16)p[2]; x != 0; x--) {
                v = s[3];
                if (g_499290 > 0)
                    v <<= g_499290;
                else
                    v >>= -g_499290;
                v &= fmt->field_08;
                t = s[2];
                if (g_49928c > 0)
                    t <<= g_49928c;
                else
                    t >>= -g_49928c;
                v |= fmt->field_0a & t;
                t = s[1];
                if (g_499288 > 0)
                    t <<= g_499288;
                else
                    t >>= -g_499288;
                v |= fmt->field_0c & t;
                t = 0xff;
                if (g_499284 > 0)
                    t <<= g_499284;
                else
                    t >>= -g_499284;
                t &= fmt->field_0e;
                *d++ = t | v;
                s += 4;
            }
            row += 0x100;
            src += (s16)p[2] * 4;
        }
    }
}

/* FUNCTION 0x0045adf0 */
void Func_45adf0(u8 *p, u8 *rgb, s32 r)
{
    s32 h;
    s32 skip;
    s32 x;
    s32 w;
    u32 cr;
    u32 *surf;
    u32 cg;
    u32 cb;
    PIXFMT *fmt;
    u16 m;
    u16 *d;

    surf = g_488984->field_00[*(u16 *)(p + 10) & 0xff];
    *surf |= 1;
    w = p[2] + r * 2;
    d = (u16 *)((u8 *)surf + 8) + (p[5] * 0x100 + p[4] - r * 0x101);
    skip = 0x100 - w;
    fmt = &g_MRDisplay_ptr_488980->field_24;
    for (h = p[3] + r * 2; h != 0; h--) {
        for (x = w; x != 0; x--) {
            m = fmt->field_08;
            cr = (u32)(m & *d) * rgb[0] >> 7;
            cr = cr > m ? m : cr & m;
            m = fmt->field_0a;
            cg = (u32)(m & *d) * rgb[1] >> 7;
            cg = cg > m ? m : cg & m;
            m = fmt->field_0c;
            cb = (u32)(m & *d) * rgb[2] >> 7;
            cb = cb > m ? m : cb & m;
            *d = (fmt->field_0e & *d) | cb | cg | cr;
            d++;
        }
        d += skip;
    }
}

/* ---- Variables ---- */
#ifndef FROGGER_PORT
s32 g_499284;
s32 g_499288;
s32 g_49928c;
s32 g_499290;
s32 g_499294;
PTR32(TBLOCK) g_499298;
TBLOCK g_4992a0;
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u45a870.h"
s32 g_488f90 = {
#include "488f90.h"
};
#endif
