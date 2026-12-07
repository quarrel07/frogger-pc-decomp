/* FROGGER.EXE, functions 0x459660 to 0x45a7e0. */
#include <stddef.h>
#include "frogger.h"

#ifndef FROGGER_PORT   /* declared by the system headers */
void *memset(void *d, int c, unsigned int n);
#endif
char *strcpy(char *dst, const char *src);
#ifndef FROGGER_PORT   /* declared by the system headers */
size_t strlen(const char *s);
#endif

/* Primitive group: flags at 0x14, count at 0x24, packet lists at 0x28. */
typedef struct PRIMSET {
    u8 pad_00[0x14];
    u16 field_14;
    u8 pad_16[0x0e];
    s16 field_24;
    u16 pad_26;
    PTR32(u8) field_28[1];
} PRIMSET;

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

typedef struct LNODE {
    PTR32(struct LNODE) next;
    PTR32(struct LNODE) prev;
    s32 field_8;
    s32 field_c;
    s32 field_10;
} LNODE;

/* One wrapped text line: first character, character count, pixel width, color. */
typedef struct TEXTLINE {
    PTR32(u8) start;
    s16 count;
    u16 width;
    u8 color;
} TEXTLINE;

typedef struct GLYPH {
    u8 field_00;
    u8 field_01;
    u8 width;
    u8 field_03;
} GLYPH;

/* Font: texture, glyph table, glyph height. */
typedef struct FONT {
    PTR32(u8) tex;
    PTR32(GLYPH) glyphs;
    u8 height;
} FONT;

void *MRAllocMem_446c60(u32 size, const char *name);
void MRFreeMem_446e00(void *memory);
void Func_44ce30(u32 *a, void *b);
void MRSetDefaultFont_459660(void *v);
void MRSetFontColourTable_459670(void *v);
u8 *MRAllocateTextArea_459680(u32 flags, u8 *font, u8 *owner, s16 count, s16 a, s16 b, s16 c, s16 d);
void MRFreeTextArea_459990(u8 *obj);
void MRFreeTextAreaPhysically_4599b0(LNODE *n);
void MRBuildText_4599e0(u8 *obj, char **lines, s16 v);
void MRParseText_459ae0(u8 *p);
void MRAddNumText_45a010(s32 v, u32 width, char pad);
void MRBuildLineInfo_45a100(u8 *obj);
void MRBuildTextPrims_45a2a0(u8 *obj);
void MRRenderTextArea_45a560(u8 *obj);
void MRSetTextTranslucency_45a730(PRIMSET *p, u16 idx, s16 on);
void MRSetTextColour_45a7e0(PRIMSET *p, u16 idx, u32 color);

extern PTR32(APP) g_MRDisplay_ptr_488980;
extern PTR32(u8) g_488f74;
extern PTR32(u8) g_4992b4;
extern u8 g_4992c0[];
extern s32 g_4996c0;
extern PTR32(PTR32(char)) g_4996c4;
extern TEXTLINE g_4996d0[];
extern PTR32(u8) g_49a85c;
extern s32 g_MRFrame_index_49aaa0;

/* FUNCTION 0x00459660 */
void MRSetDefaultFont_459660(void *v)
{
    g_4996c0 = (s32)ADDR32(v);
}

/* FUNCTION 0x00459670 */
void MRSetFontColourTable_459670(void *v)
{
    g_488f74 = (u8 *)v;
}

/* Creates a text object of count characters (sprites, or polygons when
 * flags bit 0 is set) and links it into the owner's list. */
/* FUNCTION 0x00459680 */
u8 *MRAllocateTextArea_459680(u32 flags, u8 *font, u8 *owner, s16 count, s16 a, s16 b, s16 c, s16 d)
{
    u8 *p;
    s32 sprite;
    u8 *s1;
    u8 *s2;
    u8 *q1;
    u8 *q2;
    s32 i;

    if (font == 0)
        font = PTR_OF(u8 *, g_4996c0);
    if (flags & 1) {
        p = (u8 *)MRAllocMem_446c60(count * 0x60 + 0x54, "FONTPOLY");
        *(PTR32(u8) *)(p + 0x28) = p + 0x54;
        *(PTR32(u8) *)(p + 0x2c) = p + count * 0x30 + 0x54;
        sprite = 0;
    } else {
        p = (u8 *)MRAllocMem_446c60(count * 0x30 + 0x54, "FONTSPRT");
        *(PTR32(u8) *)(p + 0x28) = p + 0x54;
        *(PTR32(u8) *)(p + 0x2c) = p + count * 0x18 + 0x54;
        sprite = 1;
    }
    if ((*(PTR32(u8) *)p = **(PTR32(PTR32(u8)) *)(owner + 0xe8)) != 0)
        *(PTR32(u8) *)(**(PTR32(PTR32(u8)) *)(owner + 0xe8) + 4) = p;
    **(PTR32(PTR32(u8)) *)(owner + 0xe8) = p;
    *(PTR32(PTR32(u8)) *)(p + 4) = *(PTR32(PTR32(u8)) *)(owner + 0xe8);
    *(PTR32(u8) *)(p + 8) = font;
    *(PTR32(u8) *)(p + 0xc) = owner;
    *(s32 *)(p + 0x10) = 1;
    *(s32 *)(p + 0x10) = 1;
    *(u16 *)(p + 0x14) = (u16)flags;
    *(u16 *)(p + 0x16) = 2;
    *(s16 *)(p + 0x18) = a;
    *(s16 *)(p + 0x1a) = b;
    *(s16 *)(p + 0x1c) = c;
    *(s16 *)(p + 0x1e) = d;
    *(s16 *)(p + 0x20) = 0;
    *(s16 *)(p + 0x22) = 0;
    *(s16 *)(p + 0x24) = count;
    *(s16 *)(p + 0x26) = 0;
    *(u16 *)(p + 0x48) = (u16)(font[9] << 8 | (*(u16 *)(*(PTR32(u8) *)font + 0xa) & 0xff));
    p[0x4c] = 0;
    p[0x4d] = 0;
    *(s16 *)(p + 0x4e) = 0;
    *(s16 *)(p + 0x50) = 0;
    *(s16 *)(p + 0x4a) = 0;
    q1 = *(PTR32(u8) *)(p + 0x28);
    s1 = q1;
    q2 = *(PTR32(u8) *)(p + 0x2c);
    s2 = q2;
    for (i = 0; i < count; i++) {
        if (sprite) {
            *(u32 *)(s1 + 4) = 0xa0010;
            *(u16 *)(s1 + 0x12) = 1;
            /* Signed byte stores here keep this 0x80 apart from the unsigned ones below. */
            *(s8 *)(s1 + 8) = -128;
            *(s8 *)(s1 + 9) = -128;
            *(s8 *)(s1 + 0xa) = -128;
            *(s8 *)(s1 + 0xb) = -128;
            *(u32 *)(s2 + 4) = 0xa0010;
            *(u16 *)(s2 + 0x12) = 1;
            *(s8 *)(s2 + 8) = -128;
            *(s8 *)(s2 + 9) = -128;
            *(s8 *)(s2 + 0xa) = -128;
            *(s8 *)(s2 + 0xb) = -128;
            if (*(u16 *)(font + 0xa) & 1) {
                *(u32 *)(s1 + 4) |= 0x40000;
                *(u32 *)(s2 + 4) |= 0x40000;
            }
            if (g_MRDisplay_ptr_488980->field_34 & 0x100000) {
                *(u32 *)(s1 + 4) |= 0x400;
                *(u32 *)(s2 + 4) |= 0x400;
            }
            s1 += 0x18;
            s2 += 0x18;
        } else {
            if (g_MRDisplay_ptr_488980->field_34 & 0x100000) {
                *(u32 *)(q1 + 4) = 0x20012;
                *(u16 *)(q1 + 0x16) = 1;
                *(u16 *)(q1 + 0x1e) = 1;
                *(u16 *)(q1 + 0x26) = 1;
                *(u16 *)(q1 + 0x2e) = 1;
                q1[0xc] = 0x80;
                q1[0xd] = 0x80;
                q1[0xe] = 0x80;
                q1[0xf] = 0x80;
                *(u32 *)(q1 + 8) = *(u16 *)(p + 0x48);
            } else {
                *(u32 *)(q1 + 4) = 0x20003;
                *(u16 *)(q1 + 0x16) = 1;
                *(u16 *)(q1 + 0x1e) = 1;
                *(u16 *)(q1 + 0x26) = 1;
                *(u16 *)(q1 + 0x2e) = 1;
                q1[0xc] = 0x80;
                q1[0xd] = 0x80;
                q1[0xe] = 0x80;
                q1[0xf] = 0x80;
                *(u32 *)(q1 + 8) = *(u16 *)(p + 0x48);
            }
            *(u32 *)(q2 + 4) = 0x20003;
            *(u16 *)(q2 + 0x16) = 1;
            *(u16 *)(q2 + 0x1e) = 1;
            *(u16 *)(q2 + 0x26) = 1;
            *(u16 *)(q2 + 0x2e) = 1;
            q2[0xc] = 0x80;
            q2[0xd] = 0x80;
            q2[0xe] = 0x80;
            q2[0xf] = 0x80;
            *(u32 *)(q2 + 8) = *(u16 *)(p + 0x48);
            if (*(u16 *)(font + 0xa) & 1) {
                *(u32 *)(q1 + 4) |= 0x40000;
                *(u32 *)(q2 + 4) |= 0x40000;
            }
            /* The original sets this on the sprite pointers here. */
            if (g_MRDisplay_ptr_488980->field_34 & 0x100000) {
                *(u32 *)(s1 + 4) |= 0x400;
                *(u32 *)(s2 + 4) |= 0x400;
            }
            q1 += 0x30;
            q2 += 0x30;
        }
    }
    if (sprite) {
        *(u32 *)(p + 0x34) = 0x20011;
        *(u32 *)(p + 0x38) = (*(u16 *)(p + 0x48) & 0xff) | (*(u32 *)(p + 0x38) & 0xff00);
        *(u32 *)(p + 0x40) = 0x20011;
        *(u32 *)(p + 0x44) = (*(u16 *)(p + 0x48) & 0xff) | (*(u32 *)(p + 0x44) & 0xff00);
    }
    return p;
    /* needs a readable rewrite: signed and unsigned 0x80 keep two constants apart, and the 1 at +0x10 is
     * stored twice (one store in the code) to keep it out of the register with the loop's 1 */
}

/* FUNCTION 0x00459990 */
void MRFreeTextArea_459990(u8 *obj)
{
    *(u16 *)(obj + 0x50) = 2;
    *(s32 *)(obj + 0x10) = 0;
    *(s16 *)(obj + 0x4a) = (s16)g_MRFrame_index_49aaa0;
}

/* FUNCTION 0x004599b0 */
void MRFreeTextAreaPhysically_4599b0(LNODE *n)
{
    n->field_10 = 0;
    n->prev->next = n->next;
    if (n->next)
        n->next->prev = n->prev;
    MRFreeMem_446e00(n);
}

/* FUNCTION 0x004599e0 */
void MRBuildText_4599e0(u8 *obj, char **lines, s16 v)
{
    g_4996c4 = lines;
    g_4992b4 = g_4992c0;
    obj[0x4c] = 1;
    obj[0x4d] = 1;
    *(s16 *)(obj + 0x52) = v;
    while (*g_4996c4) {
        MRParseText_459ae0((u8 *)*g_4996c4);
        g_4996c4++;
    }
    *g_4992b4 = 0;
    g_4992b4 = g_4992c0;
    *(s16 *)(obj + 0x26) = 0;
    while (*g_4992b4) {
        if (*g_4992b4 > 0x20 && *g_4992b4 < 0xe0)
            (*(s16 *)(obj + 0x26))++;
        g_4992b4++;
    }
    MRBuildLineInfo_45a100(obj);
    obj[g_MRFrame_index_49aaa0 + 0x4c] = 0;
    MRBuildTextPrims_45a2a0(obj);
    *(s16 *)(obj + 0x20) = *(s16 *)(*(PTR32(u8) *)(obj + 0x28 + g_MRFrame_index_49aaa0 * 4) + 0xc) - *(s16 *)(obj + 0x18);
    *(s16 *)(obj + 0x22) = *(s16 *)(*(PTR32(u8) *)(obj + 0x28 + g_MRFrame_index_49aaa0 * 4) + 0xe) - *(s16 *)(obj + 0x1a);
}

/* FUNCTION 0x00459ae0 */
void MRParseText_459ae0(u8 *p)
{
    s32 state = 0;
    u8 c;
    u8 prev;

    while (*p) {
        switch (state) {
        case 0:
            switch (*p) {
            case '%':
                state = 1;
                break;
            default:
                *g_4992b4++ = *p;
                break;
            }
            break;
        case 1:
            c = *p;
            switch (c) {
            case '0':
                state = 2;
                break;
            case '<':
                prev = 0;
                for (; c && (prev != '%' || *p != '>'); p++) {
                    prev = *p;
                    c = p[1];
                }
                break;
            case 'B':
                g_4996c4++;
                MRAddNumText_45a010(*(s8 *)g_4996c4[0], (u32)g_4996c4[1], ' ');
                g_4996c4++;
                state = 0;
                break;
            case 'C':
                g_4996c4++;
                *g_4992b4++ = *(s32 *)*g_4996c4 | 0xf0;
                state = 0;
                break;
            case 'H':
                g_4996c4++;
                MRAddNumText_45a010(*(s16 *)g_4996c4[0], (u32)g_4996c4[1], ' ');
                g_4996c4++;
                state = 0;
                break;
            case 'W':
                g_4996c4++;
                MRAddNumText_45a010(*(s32 *)g_4996c4[0], (u32)g_4996c4[1], ' ');
                g_4996c4++;
                state = 0;
                break;
            case 'b':
                g_4996c4++;
                MRAddNumText_45a010(*(u8 *)g_4996c4[0], (u32)g_4996c4[1], ' ');
                g_4996c4++;
                state = 0;
                break;
            case 'c':
                g_4996c4++;
                *g_4992b4++ = (s32)*g_4996c4 | 0xf0;
                state = 0;
                break;
            case 'h':
                g_4996c4++;
                MRAddNumText_45a010(*(u16 *)g_4996c4[0], (u32)g_4996c4[1], ' ');
                g_4996c4++;
                state = 0;
                break;
            case 'j':
                state = 3;
                break;
            case 'l':
                state = 4;
                break;
            case 's':
                g_4996c4++;
                strcpy((char *)g_4992b4, *(PTR32(char) *)*g_4996c4);
                g_4992b4 += strlen(*(PTR32(char) *)*g_4996c4);
                state = 0;
                break;
            case 'w':
                g_4996c4++;
                MRAddNumText_45a010(*(u32 *)g_4996c4[0], (u32)g_4996c4[1], ' ');
                g_4996c4++;
                state = 0;
                break;
            default:
                *g_4992b4++ = c;
                state = 0;
                break;
            }
            break;
        case 2:
            switch (*p) {
            case 'B':
                g_4996c4++;
                MRAddNumText_45a010(*(s8 *)g_4996c4[0], (u32)g_4996c4[1], '0');
                g_4996c4++;
                state = 0;
                break;
            case 'H':
                g_4996c4++;
                MRAddNumText_45a010(*(s16 *)g_4996c4[0], (u32)g_4996c4[1], '0');
                g_4996c4++;
                state = 0;
                break;
            case 'W':
                g_4996c4++;
                MRAddNumText_45a010(*(s32 *)g_4996c4[0], (u32)g_4996c4[1], '0');
                g_4996c4++;
                state = 0;
                break;
            case 'b':
                g_4996c4++;
                MRAddNumText_45a010(*(u8 *)g_4996c4[0], (u32)g_4996c4[1], '0');
                g_4996c4++;
                state = 0;
                break;
            case 'h':
                g_4996c4++;
                MRAddNumText_45a010(*(u16 *)g_4996c4[0], (u32)g_4996c4[1], '0');
                g_4996c4++;
                state = 0;
                break;
            case 'w':
                g_4996c4++;
                MRAddNumText_45a010(*(u32 *)g_4996c4[0], (u32)g_4996c4[1], '0');
                g_4996c4++;
                state = 0;
                break;
            default:
                state = 0;
                break;
            }
            break;
        case 3:
            switch (*p) {
            case 'c':
                *g_4992b4++ = 0xe2;
                break;
            case 'l':
                *g_4992b4++ = 0xe0;
                break;
            case 'r':
                *g_4992b4++ = 0xe1;
                break;
            }
            state = 0;
            break;
        case 4:
            switch (*p) {
            case 'B':
                g_4996c4++;
                MRAddNumText_45a010(*(s8 *)g_4996c4[0], (u32)g_4996c4[1], 'l');
                g_4996c4++;
                state = 0;
                break;
            case 'H':
                g_4996c4++;
                MRAddNumText_45a010(*(s16 *)g_4996c4[0], (u32)g_4996c4[1], 'l');
                g_4996c4++;
                state = 0;
                break;
            case 'W':
                g_4996c4++;
                MRAddNumText_45a010(*(s32 *)g_4996c4[0], (u32)g_4996c4[1], 'l');
                g_4996c4++;
                state = 0;
                break;
            case 'b':
                g_4996c4++;
                MRAddNumText_45a010(*(u8 *)g_4996c4[0], (u32)g_4996c4[1], 'l');
                g_4996c4++;
                state = 0;
                break;
            case 'h':
                g_4996c4++;
                MRAddNumText_45a010(*(u16 *)g_4996c4[0], (u32)g_4996c4[1], 'l');
                g_4996c4++;
                state = 0;
                break;
            case 'w':
                g_4996c4++;
                MRAddNumText_45a010(*(u32 *)g_4996c4[0], (u32)g_4996c4[1], 'l');
                g_4996c4++;
                state = 0;
                break;
            default:
                state = 0;
                break;
            }
            break;
        default:
            state = 0;
            break;
        }
        p++;
    }
}

/* FUNCTION 0x0045a010 */
void MRAddNumText_45a010(s32 v, u32 width, char pad)
{
    char buf[16];
    s32 neg;
    s32 i;
    char *s;

    if (width >= 12)
        width = 12;
    if (v < 0) {
        v = -v;
        neg = 1;
    } else {
        neg = 0;
    }
    memset(buf, (u8)(pad == '0' ? '0' : ' '), 12);
    buf[width] = 0;
    i = width - 1;
    do {
        buf[i] = (char)(v % 10) + '0';
        i--;
        if (i < 0)
            break;
        v /= 10;
    } while (v > 0);
    s = buf;
    if (neg) {
        if (i < 0) {
            buf[0] = '-';
        } else {
            buf[i] = '-';
            if (pad == 'l')
                s = &buf[i];
        }
    } else if (pad == 'l') {
        s = &buf[i + 1];
    }
    strcpy((char *)g_4992b4, s);
    g_4992b4 += strlen(s);
}

/* Splits the text buffer into lines that fit the box width. */
/* FUNCTION 0x0045a100 */
void MRBuildLineInfo_45a100(u8 *obj)
{
    u8 col;
    u8 *start;
    u8 cur;
    s32 brk;
    u8 hi;
    u8 *s;
    u8 *sp;
    TEXTLINE *line;
    u16 w;
    s16 spn;
    u16 spw;
    u8 c;
    s16 n;

    line = g_4996d0;
    sp = 0;
    brk = 0;
    col = 0;
    s = g_4992c0;
    cur = 0;
    start = g_4992c0;
    w = 0;
    n = 0;
    spw = 0;
    spn = 0;

    while (*s) {
        c = *s;
        if (c == 10) {
            brk = 1;
        } else if (c >= 0xe0) {
            hi = c & 0xf0;
            switch (hi) {
            case 0xe0:
                cur = c & 0xf;
                break;
            case 0xf0:
                if (n == 0)
                    start = s;
                n++;
                break;
            }
            if (n == 0 || hi == 0xf0)
                col = cur;
            else
                brk = 1;
        } else {
            w += (*(PTR32(GLYPH) *)(*(PTR32(u8) *)(obj + 8) + 4))[c - 0x20].width;
            if (*(s16 *)(obj + 0x1c) < w) {
                w = spw;
                s = sp;
                n = spn;
                while (*++s == ' ')
                    ;
                brk = 1;
                s--;
            } else {
                if (n == 0)
                    start = s;
                n++;
                if (c != ' ' && s[1] == ' ') {
                    spw = w;
                    sp = s;
                    spn = n;
                }
            }
        }
        if (brk) {
            line->start = start;
            line->count = n;
            line->width = w;
            line->color = col;
            line++;
            n = 0;
            col = cur;
            sp = 0;
            w = 0;
            spn = 0;
            brk = 0;
            spw = 0;
        }
        s++;
    }
    if (n) {
        line->start = start;
        line->count = n;
        line->width = w;
        line->color = col;
        line++;
    }
    line->start = 0;
}

/* FUNCTION 0x0045a2a0 */
void MRBuildTextPrims_45a2a0(u8 *obj)
{
    u8 *s;
    u8 *quad = 0;
    TEXTLINE *line;
    s16 n;
    u8 *spr = 0;
    FONT *font = *(PTR32(FONT) *)(obj + 8);
    u16 h = font->height;
    GLYPH *glyphs = font->glyphs;
    s16 y;
    u8 c;
    GLYPH *g;
    u8 du = font->tex[4];
    s16 x;
    u8 dv = font->tex[5];
    s16 col = *(s16 *)(obj + 0x52);

    if (!(*(u16 *)(obj + 0x14) & 1))
        spr = *(PTR32(u8) *)(obj + 0x28 + g_MRFrame_index_49aaa0 * 4);
    else
        quad = *(PTR32(u8) *)(obj + 0x28 + g_MRFrame_index_49aaa0 * 4);
    line = g_4996d0;
    *(s16 *)(obj + 0x26) = 0;
    y = *(s16 *)(obj + 0x1a);
    while (line->start) {
        s = line->start;
        n = line->count;
        if (line->color == 1)
            x = *(s16 *)(obj + 0x1c) - line->width;
        else if (line->color == 2)
            x = (*(s16 *)(obj + 0x1c) - line->width) / 2;
        else
            x = 0;
        x += *(s16 *)(obj + 0x18);
        for (; n != 0; n--) {
            c = *s;
            g = &glyphs[c - 0x20];
            if ((c & 0xf0) == 0xf0) {
                col = c & 0xf;
            } else if (c >= 0x20) {
                if (c != ' ') {
                    if (!(*(u16 *)(obj + 0x14) & 1)) {
                        *(s16 *)(spr + 0x0c) = x;
                        *(s16 *)(spr + 0x0e) = y;
                        *(u16 *)(spr + 0x14) = g->width;
                        *(u16 *)(spr + 0x16) = h;
                        spr[0x10] = g->field_00 + du;
                        spr[0x11] = g->field_01 + dv;
                        spr[0x08] = g_488f74[col * 4];
                        spr[0x09] = g_488f74[col * 4 + 1];
                        spr[0x0a] = g_488f74[col * 4 + 2];
                        spr += 0x18;
                    } else {
                        *(s16 *)(quad + 0x10) = x;
                        *(s16 *)(quad + 0x12) = y;
                        *(s16 *)(quad + 0x18) = g->width + x;
                        *(s16 *)(quad + 0x1a) = y;
                        *(s16 *)(quad + 0x20) = x;
                        *(s16 *)(quad + 0x22) = h + y;
                        *(s16 *)(quad + 0x28) = g->width + x;
                        *(s16 *)(quad + 0x2a) = h + y;
                        quad[0x14] = g->field_00 + du;
                        quad[0x15] = g->field_01 + dv;
                        quad[0x1c] = g->width + g->field_00 + du;
                        quad[0x1d] = g->field_01 + dv;
                        quad[0x24] = g->field_00 + du;
                        quad[0x25] = g->field_01 + dv + h;
                        quad[0x2c] = g->width + g->field_00 + du;
                        quad[0x2d] = g->field_01 + dv + h;
                        quad[0x0c] = g_488f74[col * 4];
                        quad[0x0d] = g_488f74[col * 4 + 1];
                        quad[0x0e] = g_488f74[col * 4 + 2];
                        quad += 0x30;
                    }
                    (*(s16 *)(obj + 0x26))++;
                }
                x += g->width;
            }
            s++;
        }
        y += *(s16 *)(obj + 0x4e) + h;
        line++;
    }
}

/* Copies the text primitives from the other frame's buffer when needed, moves them
 * by the box offset and adds them to the draw list. */
/* FUNCTION 0x0045a560 */
void MRRenderTextArea_45a560(u8 *obj)
{
    u32 *list;
    u8 *src;
    u8 *dst;
    s32 n;
    s16 dx;
    s16 dy;

    list = (u32 *)(g_49a85c + *(u16 *)(obj + 0x16) * 4);
    if (obj[g_MRFrame_index_49aaa0 + 0x4c] && *(PTR32(u8) *)(obj + 0x28)) {
        obj[g_MRFrame_index_49aaa0 + 0x4c] = 0;
        n = *(s16 *)(obj + 0x26);
        if (!(*(u16 *)(obj + 0x14) & 1)) {
            src = *(PTR32(u8) *)(obj + 0x28 + (g_MRFrame_index_49aaa0 ^ 1) * 4);
            dst = *(PTR32(u8) *)(obj + 0x28 + g_MRFrame_index_49aaa0 * 4);
            for (; n != 0; n--) {
                *(u32 *)(dst + 0x08) = *(u32 *)(src + 0x08);
                *(u32 *)(dst + 0x0c) = *(u32 *)(src + 0x0c);
                *(u32 *)(dst + 0x10) = *(u32 *)(src + 0x10);
                *(u32 *)(dst + 0x14) = *(u32 *)(src + 0x14);
                src += 0x18;
                dst += 0x18;
            }
        } else {
            src = *(PTR32(u8) *)(obj + 0x28 + (g_MRFrame_index_49aaa0 ^ 1) * 4);
            dst = *(PTR32(u8) *)(obj + 0x28 + g_MRFrame_index_49aaa0 * 4);
            for (; n != 0; n--) {
                *(u32 *)(dst + 0x0c) = *(u32 *)(src + 0x0c);
                *(u32 *)(dst + 0x10) = *(u32 *)(src + 0x10);
                *(u32 *)(dst + 0x14) = *(u32 *)(src + 0x14);
                *(u32 *)(dst + 0x18) = *(u32 *)(src + 0x18);
                *(u32 *)(dst + 0x1c) = *(u32 *)(src + 0x1c);
                *(u32 *)(dst + 0x20) = *(u32 *)(src + 0x20);
                *(u32 *)(dst + 0x24) = *(u32 *)(src + 0x24);
                *(u32 *)(dst + 0x28) = *(u32 *)(src + 0x28);
                *(u32 *)(dst + 0x2c) = *(u32 *)(src + 0x2c);
                *(u32 *)(dst + 0x08) = *(u32 *)(src + 0x08);
                src += 0x30;
                dst += 0x30;
            }
        }
    }
    if (*(s32 *)(obj + 0x10)) {
        n = *(s16 *)(obj + 0x26);
        dst = *(PTR32(u8) *)(obj + 0x28 + g_MRFrame_index_49aaa0 * 4);
        dx = *(s16 *)(obj + 0x18) - *(s16 *)(dst + 0x0c) + *(s16 *)(obj + 0x20);
        dy = *(s16 *)(obj + 0x1a) - *(s16 *)(dst + 0x0e) + *(s16 *)(obj + 0x22);
        if (*(u16 *)(obj + 0x14) & 1) {
            for (; n != 0; n--) {
                if (dx) {
                    *(s16 *)(dst + 0x10) += dx;
                    *(s16 *)(dst + 0x18) += dx;
                    *(s16 *)(dst + 0x20) += dx;
                    *(s16 *)(dst + 0x28) += dx;
                }
                if (dy) {
                    *(s16 *)(dst + 0x12) += dy;
                    *(s16 *)(dst + 0x1a) += dy;
                    *(s16 *)(dst + 0x22) += dy;
                    *(s16 *)(dst + 0x2a) += dy;
                }
                Func_44ce30(list, dst);
                dst += 0x30;
            }
        } else {
            for (; n != 0; n--) {
                if (dx)
                    *(s16 *)(dst + 0x0c) += dx;
                if (dy)
                    *(s16 *)(dst + 0x0e) += dy;
                Func_44ce30(list, dst);
                dst += 0x18;
            }
            Func_44ce30(list, obj + g_MRFrame_index_49aaa0 * 0xc + 0x30);
        }
    }
}

/* FUNCTION 0x0045a730 */
void MRSetTextTranslucency_45a730(PRIMSET *p, u16 idx, s16 on)
{
    u16 i;
    u8 *q;

    if (!(p->field_14 & 1)) {
        q = p->field_28[idx];
        for (i = 0; i < p->field_24; i++) {
            if (on)
                *(u32 *)(q + 4) |= 0x40000;
            else
                *(u32 *)(q + 4) &= ~0x40000;
            q += 0x18;
        }
    } else {
        q = p->field_28[idx];
        for (i = 0; i < p->field_24; i++) {
            if (on)
                *(u32 *)(q + 4) |= 0x40000;
            else
                *(u32 *)(q + 4) &= ~0x40000;
            q += 0x30;
        }
    }
}

/* FUNCTION 0x0045a7e0 */
void MRSetTextColour_45a7e0(PRIMSET *p, u16 idx, u32 color)
{
    u16 i;
    u8 *q;

    if (!(p->field_14 & 1)) {
        q = p->field_28[idx];
        color &= 0xffffff;
        for (i = 0; i < p->field_24; i++) {
            *(u32 *)(q + 8) = color;
            q += 0x18;
        }
    } else {
        q = p->field_28[idx];
        color &= 0xffffff;
        for (i = 0; i < p->field_24; i++) {
            *(u32 *)(q + 0xc) = color;
            q += 0x30;
        }
    }
}

/* ---- Variables ---- */
#ifndef FROGGER_PORT
PTR32(u8) g_4992b4;
u8 g_4992c0[1024];
s32 g_4996c0;
PTR32(PTR32(char)) g_4996c4;
TEXTLINE g_4996d0[25];
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u459660.h"
u32 g_488f38[15] = {
#include "488f38.h"
};
PTR32(u8) g_488f74 = {
#include "488f74.h"
};
#endif
