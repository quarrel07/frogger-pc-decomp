/* FROGGER.EXE, functions 0x40d150 to 0x40e490. */
#include <stddef.h>
#include "frogger.h"

typedef struct MODE_40D {
    FPTR32(void, __cdecl, init, (void));
    FPTR32(void, __cdecl, update, (void));
    FPTR32(void, __cdecl, exit, (void));
} MODE_40D;

typedef struct SOUND_API {
    u32 field_00[20];
    FPTR32(void, __cdecl, field_50, (s32 a));
} SOUND_API;

typedef struct TIMED_ITEM {
    u32 flags;
    PTR32(void) object;
    u32 frames_left;
} TIMED_ITEM;

typedef struct SPRITE_40D {
    u32 field_00[3];
    u16 field_0c;
    u16 field_0e;
    u8 field_10;
    u8 field_11;
    u8 field_12;
} SPRITE_40D;

typedef struct OPTIONS_40D {
    u32 field_00[13];
    u32 field_34;
} OPTIONS_40D;

typedef struct VEC_40D {
    s32 vx, vy, vz, pad;
} VEC_40D;

typedef struct VIEW_RECT_40D {
    s16 x, y, w, h;
} VIEW_RECT_40D;

typedef struct LIST_ITEM_40D {
    PTR32(struct LIST_ITEM_40D) next;
    u32 field_04;
    s16 field_08;
    u8 field_0a;
    u8 field_0b;
} LIST_ITEM_40D;

typedef struct TEXT_40E {
    u32 field_00[3];
    u16 field_0c;
    u16 field_0e;
    u32 field_10;
    u32 field_14;
    u32 field_18[31];
    s16 field_94;
    s16 field_96;
} TEXT_40E;

typedef struct GLYPH_40E {
    u16 flags;
    u8 width;
    u8 height;
} GLYPH_40E;

typedef struct TEXTS_40D {
    u32 field_00;
    PTR32(struct TEXT_40E) field_04[5];
    PTR32(PTR32(struct TEXT_40E)) field_18[5];
    PTR32(struct TEXT_40E) field_2c;
    PTR32(struct TEXT_40E) field_30[4];
    PTR32(struct TEXT_40E) field_40;
    PTR32(struct TEXT_40E) field_44[6];
} TEXTS_40D;

#define GLYPH_40D(n) ((g_484780 + 40)[g_495098 * 0x172 + g_48a99c + (n)])

typedef struct POS_40E {
    s16 x, y;
} POS_40E;

void Func_40d3d0(void);
void Func_40d400(void);
void Func_40e180(void);
void Func_44dc80(void *p);
void Func_40d4c0(void);
void UpdateTimedItems_40d340(void);
void Func_44d380(void);
void Func_4319e0(void);
void Func_450da0(void);
void Func_44c4d0(void);
void Func_458590(void);
void __stdcall Func_458440(void);
void Func_452c60(void);
void __stdcall Func_457d10(void);
void Func_44e9c0(void);
void Func_44ea50(void *p);
void Func_44e470(void *p);
void Func_457e90(void *p);
void DrawEffects_4025d0(void);
void Func_44d230(void);
s32 Func_457930(void *p);
s32 Func_41b2d0(void);
s32 Func_41c9a0(void);
void Release_446e00(void *memory);
void Func_445a90(void);
void *Func_44d990(s16 *a, s32 b, s32 c, s32 d);
void Func_44ec00(void *p, s32 b);
void Func_44d710(void *p, VIEW_RECT_40D *rect);
u8 *Func_4584a0(VEC_40D *pos, void *rot, s32 c);
void Func_4587d0(void *m, void *pos, void *c);
s32 Func_44dde0(void *p, u8 *frame);
u8 *Func_458830(s32 kind, u32 color, u8 *frame, s32 d);
void Func_44de00(u8 *light, void *p, s32 c);
void Func_40d6d0(void);
void Func_445c70(void);
void Func_42e790(void);
void Func_458560(void *p);
void Func_44d1b0(void);
TEXT_40E *Func_453f50(s16 x, s16 y, void *c, GLYPH_40E *g, void *e);
void Func_40e3f0(TEXT_40E *t);
TEXT_40E *Func_40e410(s16 x, s16 y, void *c, GLYPH_40E *g, void *e);
void Func_40df20(void);
void *Alloc_446c60(u32 size, char *name);
void Func_454080(void *p);
void Func_40e2e0(void);
void Func_454160(TEXT_40E *t, GLYPH_40E *g);

extern s32 g_46f87c;
extern PTR32(u8) g_4985bc;
extern PTR32(void) g_4984e0;
extern MODE_40D g_modes_46f710[];
extern s32 g_4984e4;
extern s32 g_498500;
extern s32 g_495130;
extern u8 g_48cdf0[0x100];
extern PTR32(SOUND_API) g_488984;
TIMED_ITEM g_timed_items_498540[10];
extern PTR32(SPRITE_40D) g_498510[9];
extern s32 g_4985e0;
extern s32 g_4985b8;
extern PTR32(OPTIONS_40D) g_app_488980;
extern PTR32(u8) g_4985e4;
extern VIEW_RECT_40D g_view_4951a0;
extern u8 g_475778[];
extern u8 g_475768[];
extern u8 g_478580[];
extern u32 g_part_list_count_494764;
extern PTR32(void) g_495080;
extern PTR32(PTR32(LIST_ITEM_40D)) g_499d40;
extern s32 g_49509c;
extern PTR32(GLYPH_40E) g_484780[];
extern s32 g_495098;
extern s32 g_48a99c;
extern s32 g_4951c8;
extern s32 g_49512c;
extern s32 g_475944;
extern PTR32(struct TEXT_40E) g_4983d4;
extern TEXTS_40D g_48a890;
extern PTR32(struct TEXT_40E) g_48a8f0;
extern PTR32(struct TEXT_40E) g_48a8f4;
extern PTR32(struct TEXT_40E) g_48a8f8;
extern PTR32(struct TEXT_40E) g_48a8fc;
extern PTR32(struct TEXT_40E) g_48a900[39]; /* guess: only element 0 is used; the size comes from the next variable */
extern PTR32(struct TEXT_40E) g_48aba0;
extern PTR32(struct TEXT_40E) g_48a888;
extern PTR32(struct TEXT_40E) g_48ac5c;
extern PTR32(struct TEXT_40E) g_48ac50;
extern PTR32(struct TEXT_40E) g_48a9ec;
extern GLYPH_40E g_48e4d0;
extern GLYPH_40E g_48e690;
extern PTR32(GLYPH_40E) g_474318[5];
extern PTR32(GLYPH_40E) g_474330[5];
extern s32 g_475940;
extern PTR32(struct TEXT_40E) g_4984f0[4];
extern PTR32(struct TEXT_40E) g_4985c0[4];
extern PTR32(struct TEXT_40E) g_4985d0[4];
extern PTR32(struct TEXT_40E) g_48ac54;
extern PTR32(struct TEXT_40E) g_48ac94;
extern PTR32(struct TEXT_40E) g_48ab30;
extern POS_40E g_4786e8[];
extern s32 g_4950cc;

s32 Func_40d150(void);
void Func_40d2f0(void);
void Func_40d320(void);
void Func_40d380(void *object);
void Func_40d3c0(void);
void Func_40d490(void);
void Func_40d640(void);
void Func_40d6a0(void);
void Func_40e350(TEXT_40E *t, GLYPH_40E *g, s32 x, s32 y);
void Func_40e3b0(TEXT_40E *t, GLYPH_40E *g, s32 x, s32 y);
void Func_40e490(void);

/* FUNCTION 0x0040d150 */
s32 Func_40d150(void)
{
    s32 next;

    Func_40d4c0();
    g_498500 = 0;
    do {
        Func_40d3d0();
        if (g_modes_46f710[g_4984e4].init != 0)
            g_modes_46f710[g_4984e4].init();
        while (g_498500 == 0) {
            Func_44d380();
            UpdateTimedItems_40d340();
            Func_4319e0();
            Func_450da0();
            Func_44c4d0();
            if (g_modes_46f710[g_4984e4].update != 0)
                g_modes_46f710[g_4984e4].update();
            Func_40d400();
            if (g_495130 == 0) {
                Func_458590();
                Func_458440();
                Func_452c60();
                Func_457d10();
                Func_44e9c0();
            }
            Func_44ea50(g_4984e0);
            Func_44ea50(g_4985bc);
            Func_44e470(g_4984e0);
            Func_44e470(g_4985bc);
            Func_457e90(g_4984e0);
            Func_457e90(g_4985bc);
            DrawEffects_4025d0();
            if (g_46f87c == 0)
                Func_44d230();
            Func_457930(0);
            if ((g_48cdf0[0x38] & 1) && (g_48cdf0[0x3e] & 2))
                g_498500 = -1;
            if (Func_41b2d0() != 0)
                Func_41c9a0();
        }
        if (g_modes_46f710[g_4984e4].exit != 0)
            g_modes_46f710[g_4984e4].exit();
        next = g_498500;
        g_498500 = 0;
        g_4984e4 = next;
    } while (g_4984e4 != -1);
    Func_40e180();
    Func_44dc80(g_4984e0);
    Func_44dc80(g_4985bc);
    return 1;
}

/* FUNCTION 0x0040d2f0 */
void Func_40d2f0(void)
{
    if (g_46f87c == 0) {
        g_46f87c = 1;
        if (g_488984->field_50 != 0)
            g_488984->field_50(0x77);
    }
}

/* FUNCTION 0x0040d320 */
void Func_40d320(void)
{
    if (g_488984->field_50 != 0)
        g_488984->field_50(0);
    g_46f87c = 0;
}

/* FUNCTION 0x0040d340 */
void UpdateTimedItems_40d340(void)
{
    int i = 10;
    TIMED_ITEM *item = g_timed_items_498540;

    while (i--) {
        if ((item->flags & 1) && --item->frames_left == 0) {
            Release_446e00(item->object);
            item->flags = 0;
        }
        item++;
    }
}

/* FUNCTION 0x0040d380 */
void Func_40d380(void *object)
{
    u32 i;
    TIMED_ITEM *item = g_timed_items_498540;

    for (i = 0; (item->flags & 1) && i < 10; item++)
        i++;
    item->flags = 1;
    item->object = object;
    item->frames_left = 3;
}

/* FUNCTION 0x0040d3c0 */
void Func_40d3c0(void)
{
    Func_445a90();
}

/* Unused names: they keep the next functions identical. */

/* FUNCTION 0x0040d3d0 */
void Func_40d3d0(void)
{
    PTR32(SPRITE_40D) *p = g_498510;
    s32 n = 9;

    while (n--)
        *p++ = 0;
    g_4985e0 = 0;
    g_4985b8 = 0x80;
}

/* FUNCTION 0x0040d400 */
void Func_40d400(void)
{
    PTR32(SPRITE_40D) *p = g_498510;
    SPRITE_40D *s;
    s32 v;

    for (s = *p; s != 0; s = *++p) {
        s->field_12 = s->field_11 = s->field_10 = *(u8 *)&g_4985b8;
        s->field_0c &= ~1;
    }
    if (!(g_app_488980->field_34 & 0x100000)) {
        if (g_4985e0 >= 0) {
            v = (*(u16 *)(g_4985bc + 10) & 7) << 5;
            s = g_498510[g_4985e0];
            if (s != 0) {
                s->field_10 = v;
                s->field_11 = v;
                s->field_12 = v;
            }
        }
    } else if (g_4985e0 >= 0 && g_498510[g_4985e0] != 0 && !(*(u16 *)(g_4985bc + 10) & 3)) {
        g_498510[g_4985e0]->field_0c |= 1;
    }
}

/* FUNCTION 0x0040d490 */
void Func_40d490(void)
{
    PTR32(SPRITE_40D) *p = g_498510;
    SPRITE_40D *s;

    for (s = *p; s != 0; s = *++p) {
        s->field_0c &= ~1;
        s->field_10 = 0x80;
        s->field_11 = 0x80;
        s->field_12 = 0x80;
    }
}

/* FUNCTION 0x0040d4c0 */
void Func_40d4c0(void)
{
    VEC_40D pos;
    u8 *frame;
    u8 *light;

    g_4984e0 = Func_44d990(0, 0, 0xc, 1);
    Func_44ec00(g_4984e0, 0);
    Func_44d710(g_4984e0, &g_view_4951a0);
    g_4985bc = Func_44d990(0, 0, 0xc, 1);
    Func_44ec00(g_4985bc, 0);
    pos.vx = 0;
    pos.vy = 0;
    pos.vz = -0x860;
    g_4985e4 = Func_4584a0(&pos, g_475778, 0);
    Func_4587d0(g_4985e4 + 0xc, g_475768, g_478580);
    Func_44dde0(g_4984e0, g_4985e4);
    light = Func_458830(1, 0x606060, 0, 0x80);
    Func_44de00(light, g_4984e0, 0);
    pos.vy = -0x1000;
    pos.vz = -0x1000;
    pos.vx = 0x800;
    frame = Func_4584a0(&pos, g_475778, 0);
    Func_4587d0(frame + 0xc, g_475768, g_478580);
    light = Func_458830(2, 0xa0a0c0, frame, 0);
    *(u16 *)(light + 10) |= 0x200;
    Func_44de00(light, g_4984e0, 0);
    Func_40d6d0();
    g_part_list_count_494764 = 1;
    g_495080 = g_4984e0;
    Func_445c70();
    Func_42e790();
}

/* FUNCTION 0x0040d640 */
void Func_40d640(void)
{
    Func_40e180();
    Func_44dc80(g_4984e0);
    g_4984e0 = 0;
    Func_44dc80(g_4985bc);
    g_4985bc = 0;
    Func_458560(g_4985e4);
    g_4985e4 = 0;
    Func_44d1b0();
}

/* FUNCTION 0x0040d6a0 */
void Func_40d6a0(void)
{
    LIST_ITEM_40D *p;

    for (p = *g_499d40; p != 0; p = p->next) {
        if (p->field_08 == 3)
            p->field_0b |= 1;
    }
}

/* Unused names: they keep the next functions identical. */
typedef char pad_40d6d0_0[1], pad_40d6d0_1[1], pad_40d6d0_2[1], pad_40d6d0_3[1], pad_40d6d0_4[1], pad_40d6d0_5[1], pad_40d6d0_6[1], pad_40d6d0_7[1], pad_40d6d0_8[1];

/* FUNCTION 0x0040d6d0 */
void Func_40d6d0(void)
{
    PTR32(TEXT_40E) *row;
    GLYPH_40E *g;
    s32 i;
    s32 y;

    g_4983d4 = Func_453f50(0, 0, g_4985bc, &g_48e4d0, 0);
    g_4983d4->field_0c |= 1;
    y = (g_49512c >> 1) - 0x46;
    for (i = 0; i < 5; i++) {
        if (g_49509c == 1) {
            g_48a890.field_04[i] = Func_453f50((g_4951c8 >> 1) - 0x69, y, g_4985bc, g_474330[i], 0);
            g_48a890.field_04[i]->field_0c |= 1;
            y += 0x28;
        } else {
            g_48a890.field_04[i] = Func_453f50((g_4951c8 >> 1) - 0x69, y, g_4985bc, g_474318[i], 0);
            y += 0x14;
            g_48a890.field_04[i]->field_0c |= 1;
        }
    }
    y = (g_49512c >> 1) - 0x46;
    for (i = 0; i < 5; i++) {
        g_48a890.field_18[i] = (PTR32(TEXT_40E) *)Alloc_446c60(0xc, "CHKPOINT PTR");
        row = g_48a890.field_18[i];
        *row = Func_453f50((g_4951c8 >> 1) - 0x54, y, g_4985bc, &g_48e690, 0);
        (*row)->field_0c |= 1;
        Func_40e3f0(*row);
        row++;
        *row = Func_453f50((g_4951c8 >> 1) - 0x44, y, g_4985bc, &g_48e690, 0);
        (*row)->field_0c |= 1;
        Func_40e3f0(*row);
        row++;
        g = GLYPH_40D(0x11d);
        *row = Func_453f50((g_4951c8 >> 1) - 0x34, y, g_4985bc, g, 0);
        (*row)->field_0c |= 1;
        Func_40e3f0(*row);
        y += 0x14;
    }
    g_48a890.field_2c = Func_453f50((g_4951c8 >> 1) - 0x10, (g_49512c >> 1) - 0x3c, g_4985bc, GLYPH_40D(-10), 0);
    g_48a890.field_2c->field_0c |= 1;
    Func_40e3f0(g_48a890.field_2c);
    g_48a890.field_30[0] = Func_453f50((g_4951c8 >> 1) + 10, (g_49512c >> 1) - 0x28, g_4985bc, &g_48e690, 0);
    g_48a890.field_30[0]->field_0c |= 1;
    Func_40e3f0(g_48a890.field_30[0]);
    g_48a890.field_30[1] = Func_453f50((g_4951c8 >> 1) + 0x1a, (g_49512c >> 1) - 0x28, g_4985bc, &g_48e690, 0);
    g_48a890.field_30[1]->field_0c |= 1;
    Func_40e3f0(g_48a890.field_30[1]);
    g_48a890.field_30[2] = Func_453f50((g_4951c8 >> 1) + 0x2a, (g_49512c >> 1) - 0x28, g_4985bc, &g_48e690, 0);
    g_48a890.field_30[2]->field_0c |= 1;
    Func_40e3f0(g_48a890.field_30[2]);
    g = GLYPH_40D(0x11d);
    g_48a890.field_30[3] = Func_453f50((g_4951c8 >> 1) + 0x3a, (g_49512c >> 1) - 0x28, g_4985bc, g, 0);
    g_48a890.field_30[3]->field_0c |= 1;
    Func_40e3f0(g_48a890.field_30[3]);
    g_48a890.field_40 = Func_453f50((g_4951c8 >> 1) - 0x1a, (g_49512c >> 1) - 0xf, g_4985bc, GLYPH_40D(-15), 0);
    g_48a890.field_40->field_0c |= 1;
    Func_40e3f0(g_48a890.field_40);
    g_48a890.field_44[0] = Func_453f50((g_4951c8 >> 1) - 10, (g_49512c >> 1) + 5, g_4985bc, &g_48e690, 0);
    g_48a890.field_44[0]->field_0c |= 1;
    Func_40e3f0(g_48a890.field_44[0]);
    g_48a890.field_44[1] = Func_453f50((g_4951c8 >> 1) + 6, (g_49512c >> 1) + 5, g_4985bc, &g_48e690, 0);
    g_48a890.field_44[1]->field_0c |= 1;
    Func_40e3f0(g_48a890.field_44[1]);
    g_48a890.field_44[2] = Func_453f50((g_4951c8 >> 1) + 0x16, (g_49512c >> 1) + 5, g_4985bc, &g_48e690, 0);
    g_48a890.field_44[2]->field_0c |= 1;
    Func_40e3f0(g_48a890.field_44[2]);
    g_48a890.field_44[3] = Func_453f50((g_4951c8 >> 1) + 0x26, (g_49512c >> 1) + 5, g_4985bc, &g_48e690, 0);
    g_48a890.field_44[3]->field_0c |= 1;
    Func_40e3f0(g_48a890.field_44[3]);
    g_48a890.field_44[4] = Func_453f50((g_4951c8 >> 1) + 0x36, (g_49512c >> 1) + 5, g_4985bc, &g_48e690, 0);
    g_48a890.field_44[4]->field_0c |= 1;
    Func_40e3f0(g_48a890.field_44[4]);
    g_48a890.field_44[5] = Func_453f50((g_4951c8 >> 1) + 0x46, (g_49512c >> 1) + 5, g_4985bc, &g_48e690, 0);
    g_48a890.field_44[5]->field_0c |= 1;
    Func_40e3f0(g_48a890.field_44[5]);
    g = GLYPH_40D(-30);
    g_48a8f4 = Func_40e410(g_4951c8 >> 1, g_49512c - 0x32, g_4985bc, g, 0);
    g_48a8f4->field_0c |= 1;
    g = GLYPH_40D(-30);
    g_48a8f8 = Func_40e410(g_4951c8 >> 1, g_49512c - 0x20, g_4985bc, g, 0);
    g_48a8f8->field_0c |= 1;
    g_48a8f0 = Func_453f50(g_4951c8 >> 1, g_49512c - 0x46, g_4985bc, g, 0);
    g_48a8f0->field_0c |= 1;
    Func_40e3f0(g_48a8f0);
    g_48a900[0] = Func_453f50((g_4951c8 >> 1) - 0x69, (g_49512c >> 1) + 0x1e, g_4985bc, g, 0);
    g_48a900[0]->field_0c |= 1;
    g_48a8fc = Func_40e410(g_4951c8 >> 1, g_49512c - 0x1e, g_4985bc, g, 0);
    g_48a8fc->field_0c |= 1;
    g = GLYPH_40D(60);
    g_48aba0 = Func_40e410(g_4951c8 >> 1, g_49512c - g_475940 + 0x50, g_4985bc, g, 0);
    g_48aba0->field_0c |= 1;
    g = GLYPH_40D(70);
    g_48a888 = Func_40e410(g_4951c8 >> 1, (g_475944 + 5) * 0x10 - g_475940 + g_49512c, g_4985bc, g, 0);
    g_48a888->field_0c |= 1;
    g = GLYPH_40D(65);
    g_48ac5c = Func_40e410(g_4951c8 >> 1, g_475944 * 0x20 - g_475940 + g_49512c + 0x50, g_4985bc, g, 0);
    g_48ac5c->field_0c |= 1;
    g = GLYPH_40D(95);
    g_48ac50 = Func_40e410(g_4951c8 >> 1, g_475944 * 0x30 - g_475940 + g_49512c + 0x50, g_4985bc, g, 0);
    g_48ac50->field_0c |= 1;
    g = GLYPH_40D(85);
    g_48a9ec = Func_40e410(g_4951c8 >> 1, (g_49512c >> 1) - (GLYPH_40D(85)->height >> 1), g_4985bc, g, 0);
    g_48a9ec->field_0c |= 1;
    Func_40df20();
}

/* FUNCTION 0x0040df20 */
void Func_40df20(void)
{
    GLYPH_40E *g0;
    GLYPH_40E *g2;
    GLYPH_40E *g4;
    GLYPH_40E *g5;
    s32 i;
    GLYPH_40E *g1;
    GLYPH_40E *g3;

    for (i = 0; i < 4; i++) {
        g0 = (g_484780 + 40)[g_495098 * 0x172 + g_48a99c + 5];
        g_4984f0[i] = Func_40e410(g_4786e8[i + g_part_list_count_494764 * 4].x - 0x1e, g_4786e8[i + g_part_list_count_494764 * 4].y - 0x14, g_4985bc, g0, 0);
        g_4984f0[i]->field_0c |= 1;
        g1 = (g_484780 + 40)[g_495098 * 0x172 + g_48a99c + 10];
        g_4985c0[i] = Func_40e410(g_4786e8[i + g_part_list_count_494764 * 4].x - 0x1e, g_4786e8[i + g_part_list_count_494764 * 4].y, g_4985bc, g1, 0);
        g_4985c0[i]->field_0c |= 1;
        g2 = (g_484780 + 40)[g_495098 * 0x172 + g_48a99c];
        g_4985d0[i] = Func_40e410(g_4786e8[i + g_part_list_count_494764 * 4].x - 0x1e, g_4786e8[i + g_part_list_count_494764 * 4].y + 0x14, g_4985bc, g2, 0);
        g_4985d0[i]->field_0c |= 1;
    }
    g3 = (g_484780 + 40)[g_495098 * 0x172 + g_48a99c];
    g_48ac54 = Func_40e410(g_4951c8 >> 1, (g_49512c >> 1) - g_475944 * 0x18, g_4985bc, g3, 0);
    g_48ac54->field_0c |= 1;
    g4 = (g_484780 + 40)[g_495098 * 0x172 + g_48a99c];
    g_48ac94 = Func_40e410(g_4951c8 >> 1, (g_49512c >> 1) - g_475944 * 8, g_4985bc, g4, 0);
    g_48ac94->field_0c |= 1;
    g5 = (g_484780 + 40)[g_495098 * 0x172 + g_48a99c];
    g_48ab30 = Func_40e410(g_4951c8 >> 1, (g_49512c >> 1) + g_475944 * 8, g_4985bc, g5, 0);
    g_48ab30->field_0c |= 1;
}

/* FUNCTION 0x0040e180 */
void Func_40e180(void)
{
    s32 i;
    PTR32(struct TEXT_40E) *q;

    Func_454080(g_4983d4);
    for (i = 0; i < 5; i++)
        Func_454080(g_48a890.field_04[i]);
    for (i = 0; i < 5; i++) {
        q = g_48a890.field_18[i];
        Func_454080(*q++);
        Func_454080(*q++);
        Func_454080(*q);
        Release_446e00(g_48a890.field_18[i]);
    }
    Func_454080(g_48a890.field_2c);
    Func_454080(g_48a890.field_40);
    for (i = 0; i < 4; i++)
        Func_454080(g_48a890.field_30[i]);
    for (i = 0; i < 6; i++)
        Func_454080(g_48a890.field_44[i]);
    Func_454080(g_48a900[0]);
    Func_454080(g_48a8f8);
    Func_454080(g_48a8f4);
    Func_454080(g_48a8fc);
    Func_454080(g_48a8f0);
    Func_454080(g_48aba0);
    Func_454080(g_48a888);
    Func_454080(g_48ac5c);
    Func_454080(g_48ac50);
    Func_454080(g_48a9ec);
    Func_40e2e0();
}

/* FUNCTION 0x0040e2e0 */
void Func_40e2e0(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        Func_454080(g_4984f0[i]);
        Func_454080(g_4985c0[i]);
        Func_454080(g_4985d0[i]);
    }
    Func_454080(g_48ac54);
    Func_454080(g_48ac94);
    Func_454080(g_48ab30);
}

/* FUNCTION 0x0040e350 */
void Func_40e350(TEXT_40E *t, GLYPH_40E *g, s32 x, s32 y)
{
    Func_454160(t, g);
    if ((g->flags & 0x8000) || g == 0) {
        if (g_49509c == 1)
            t->field_94 = x - g->width;
        else
            t->field_94 = x - (u8)(g->width >> 1);
    }
    t->field_0c &= ~1;
    t->field_96 = y;
}

/* FUNCTION 0x0040e3b0 */
void Func_40e3b0(TEXT_40E *t, GLYPH_40E *g, s32 x, s32 y)
{
    Func_454160(t, g);
    t->field_94 = x;
    t->field_0c &= ~1;
    t->field_96 = y;
}

/* FUNCTION 0x0040e3f0 */
void Func_40e3f0(TEXT_40E *t)
{
    if (g_49509c == 1)
        t->field_14 = 0x20000;
}

/* FUNCTION 0x0040e410 */
TEXT_40E *Func_40e410(s16 x, s16 y, void *c, GLYPH_40E *g, void *e)
{
    TEXT_40E *t;

    if ((g->flags & 0x8000) || g == 0) {
        if (g_49509c == 1)
            x -= g->width;
        else
            x -= g->width >> 1;
    }
    t = Func_453f50(x, y, c, g, e);
    if (g_49509c == 1)
        t->field_14 = 0x20000;
    return t;
}

/* FUNCTION 0x0040e490 */
void Func_40e490(void)
{
    if (g_4951c8 != g_view_4951a0.w)
        g_4950cc = 1;
    if (g_48cdf0[0x41] & 1) {
        if (g_view_4951a0.w >= 0x40) {
            g_view_4951a0.w -= 4;
            g_view_4951a0.h = (s16)(g_49512c * g_view_4951a0.w / g_4951c8);
            g_view_4951a0.x = (s16)((g_4951c8 - g_view_4951a0.w) >> 1);
            g_view_4951a0.y = (s16)((g_49512c - g_view_4951a0.h) >> 1);
            Func_44d710(g_4984e0, &g_view_4951a0);
            return;
        }
    } else if ((g_48cdf0[0x42] & 1) && g_view_4951a0.w <= g_4951c8) {
        g_view_4951a0.w += 4;
        if (g_view_4951a0.w > g_4951c8)
            g_view_4951a0.w = (s16)g_4951c8;
        g_view_4951a0.h = (s16)(g_49512c * g_view_4951a0.w / g_4951c8);
        g_view_4951a0.x = (s16)((g_4951c8 - g_view_4951a0.w) >> 1);
        g_view_4951a0.y = (s16)((g_49512c - g_view_4951a0.h) >> 1);
        Func_44d710(g_4984e0, &g_view_4951a0);
    }
}

/* ---- Variables ---- */
#ifndef FROGGER_PORT
PTR32(u8) g_4984d8[2];
PTR32(void) g_4984e0;
s32 g_4984e4;
PTR32(struct TEXT_40E) g_4984f0[4];
s32 g_498500;
PTR32(SPRITE_40D) g_498510[9];
s32 g_4985b8;
PTR32(u8) g_4985bc;
PTR32(struct TEXT_40E) g_4985c0[4];
PTR32(struct TEXT_40E) g_4985d0[4];
s32 g_4985e0;
PTR32(u8) g_4985e4;
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u40d150.h"
MODE_40D g_modes_46f710[30] = {
#include "46f710.h"
};
u32 g_46f878[1] = {
#include "46f878.h"
};
s32 g_46f87c = {
#include "46f87c.h"
};
#endif
