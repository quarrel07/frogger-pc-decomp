/* FROGGER.EXE, functions 0x411950 to 0x411fb0. */
#include <stddef.h>
#include "frogger.h"

/* A sprite in the list rooted at g_sprite_list_497e50. */
typedef struct SPRITE {
    PTR32(struct SPRITE) next;
    PTR32(PTR32(struct SPRITE)) prev_link;
    PTR32(void) field_08;
    s32 x;
    s32 y;
    s32 field_14;
    s32 field_18;
    s16 field_1c;
    s16 field_1e;
    u16 field_20;
    s16 field_22;
    union {
        u32 field_24;
        u8 rgb[4];
    } color;
} SPRITE;

extern PTR32(PTR32(SPRITE)) g_497e44;
extern SPRITE g_sprite_list_497e50;

/* FUNCTION 0x00411950 */
void InitialiseScoreSprites_411950(void)
{
    g_497e44 = &g_sprite_list_497e50.next;
    g_sprite_list_497e50.next = 0;
}

void *MRAllocMem_446c60(u32 size, const char *name);
void *Func_40e410(s16 a, s16 b, void *c, void *d, void *e);

/* FUNCTION 0x00411970 */
SPRITE *CreateScoreSprite_411970(s16 x, s16 y, u8 *image, s32 d)
{
    SPRITE *sp = (SPRITE *)MRAllocMem_446c60(0x28, "SCSPRITE");

    sp->next = *g_497e44;
    if (sp->next != 0)
        (*g_497e44)->prev_link = &sp->next;
    *g_497e44 = sp;
    sp->prev_link = g_497e44;
    sp->field_08 = Func_40e410(0, -image[3] >> 1, PTR_OF(void *, d), image, &sp->field_1c);
    sp->x = x << 16;
    sp->y = y << 16;
    sp->field_14 = 0;
    sp->field_18 = -0x8000;
    sp->field_1c = x;
    sp->field_1e = y;
    sp->field_20 = 0x2d;
    sp->color.field_24 = 0x808080;
    return sp;
}
void MRFreeMem_446e00(void *memory);
void MRKill2DSprite_454080(void *p);

extern s32 g_MRFrame_index_49aaa0;

/* FUNCTION 0x00411a20 */
void UpdateScoreSprites_411a20(void)
{
    SPRITE *sp;
    PTR32(SPRITE) *prev;
    u8 *poly;

    for (sp = *g_497e44; sp != 0; sp = sp->next) {
        if (--sp->field_20 == 0) {
            MRKill2DSprite_454080(sp->field_08);
            prev = sp->prev_link;
            *prev = sp->next;
            if (sp->next != 0)
                sp->next->prev_link = sp->prev_link;
            MRFreeMem_446e00(sp);
            sp = (SPRITE *)prev;
        } else {
            sp->x += sp->field_14;
            sp->y += sp->field_18;
            sp->field_1c = (s16)(sp->x >> 16);
            sp->field_1e = (s16)(sp->y >> 16);
            if (0x2d - sp->field_20 < 4) {
                ((u8 *)sp->field_08)[0x10] = (u8)((0x2d - sp->field_20) * 0x20);
                ((u8 *)sp->field_08)[0x11] = (u8)((0x2d - sp->field_20) * 0x20);
                ((u8 *)sp->field_08)[0x12] = (u8)((0x2d - sp->field_20) * 0x20);
            } else {
                poly = sp->field_08;
                *(u32 *)(poly + g_MRFrame_index_49aaa0 * 0x30 + 0x30) &= 0xff;
                ((u8 *)sp->field_08)[0x10] = (u8)(sp->color.rgb[0] * sp->field_20 / 0x2d);
                ((u8 *)sp->field_08)[0x11] = (u8)(sp->color.rgb[1] * sp->field_20 / 0x2d);
                ((u8 *)sp->field_08)[0x12] = (u8)(sp->color.rgb[2] * sp->field_20 / 0x2d);
            }
        }
    }
}

/* FUNCTION 0x00411b50 */
void KillScoreSprites_411b50(void)
{
    SPRITE *sp = *g_497e44;
    PTR32(SPRITE) *prev;

    while (sp != 0) {
        if (sp->field_20 > 0) {
            MRKill2DSprite_454080(sp->field_08);
            prev = sp->prev_link;
            *prev = sp->next;
            if (sp->next != 0)
                sp->next->prev_link = sp->prev_link;
            MRFreeMem_446e00(sp);
            sp = (SPRITE *)prev;
        }
        sp = sp->next;
    }
}

extern u32 g_part_list_count_494764;

extern s32 g_49830c;

typedef struct SCORE_HOLDER {
    u8 field_00[0x130];
    PTR32(u8) field_130;
    s32 score;
    s32 last_score;
    u32 field_13c;
    s32 field_140;
    s32 next_bonus;
} SCORE_HOLDER;
extern u32 g_Game_flags_494774;

typedef struct SVEC {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} SVEC;
s32 MRSNDPlaySound_44c290(s32 id, s16 *pos, s32 a, s32 b);

extern u32 g_player_count_495180;
extern PTR32(u8) g_4ab700;
extern PTR32(u32) g_488720;
extern PTR32(u32) g_48871c;
void Func_447660(SVEC *in, void *out);
void Func_448600(void);

/* Pickup kinds: value, sprite image and effect flags. */
typedef struct PICKUP {
    s32 value;
    PTR32(u8) image;
    u32 flags;
} PICKUP;

typedef struct SXY {
    s16 x;
    s16 y;
} SXY;

extern PICKUP g_472b80[];
extern s32 g_Map_light_max_r2_497a10;
extern s32 g_Map_light_min_r2_a_497a60;
extern s32 g_4950c0;
extern PTR32(u8) g_495080[];
extern PTR32(u8) g_MRWorldtrans_ptr_4ab620;
extern u32 g_488540[2];
#ifdef FROGGER_PORT   /* () declares no parameters in C++ */
void AddFrogPoints_411fb0(SCORE_HOLDER *h, s32 add);
#else
void AddFrogPoints_411fb0();
#endif
void DisplayHUDHelp_4144e0(s32 player, s32 slot, s32 force, s32 value);

/* FUNCTION 0x00411ba0 */
SPRITE *AddFrogScore_411ba0(u8 *f, s32 type, u8 *at)
{
    SXY sxy;
    SVEC v;
    PICKUP *pk = &g_472b80[type];
    u8 *cam;

    if (pk->flags & 1) {
        AddFrogPoints_411fb0((SCORE_HOLDER *)f, pk->value);
    } else if (pk->flags & 2) {
        g_Map_light_max_r2_497a10 += pk->value << 16;
        g_Map_light_min_r2_a_497a60 += pk->value << 16;
    } else if (pk->flags & 4) {
        g_4950c0 += pk->value;
        if (g_4950c0 > 0xb9a)
            g_4950c0 = 0xb9a;
    } else if (pk->flags & 8) {
        AddFrogPoints_411fb0((SCORE_HOLDER *)f, pk->value);
        if (*(s32 *)(f + 0x134) < 0)
            *(s32 *)(f + 0x134) = 0;
    } else if (pk->flags & 0x10) {
        if (*(s32 *)(f + 0x140) < 10 && g_player_count_495180 == 1) {
            *(s32 *)(f + 0x140) += pk->value;
            *(u16 *)(*(PTR32(u8) *)(f + 0x130) + 0xb6) |= 0x20;
            *(s32 *)(f + 0x140) = *(s32 *)(f + 0x140) >= 10 ? 10 : *(s32 *)(f + 0x140);
            MRSNDPlaySound_44c290(0x1a, 0, 0, 0);
        }
    } else if (pk->flags & 0x20) {
        switch (pk->value) {
        case 1:
            *(s16 *)(f + 0x282) = 0x1c2;
            MRSNDPlaySound_44c290(0x1a, 0, 0, 0x100);
            DisplayHUDHelp_4144e0(*(s32 *)(f + 8), 0xe, 1, 0);
            break;
        case 2:
            *(s16 *)(f + 0x284) = 0xf0;
            MRSNDPlaySound_44c290(0x1a, 0, 0, 0x180);
            DisplayHUDHelp_4144e0(*(s32 *)(f + 8), 0x10, 1, 0);
            break;
        case 4:
            *(s16 *)(f + 0x280) = 300;
            MRSNDPlaySound_44c290(0x1a, 0, 0, 0x80);
            DisplayHUDHelp_4144e0(*(s32 *)(f + 8), 0xf, 1, 0);
            break;
        case 8:
            MRSNDPlaySound_44c290(0x1a, 0, 0, 0x80);
            DisplayHUDHelp_4144e0(*(s32 *)(f + 8), 0x12, 1, 0);
            break;
        case 0x10:
            g_Map_light_max_r2_497a10 += pk->value << 16;
            g_Map_light_min_r2_a_497a60 += pk->value << 16;
            DisplayHUDHelp_4144e0(*(s32 *)(f + 8), 0x11, 1, 0);
            break;
        }
        *(u32 *)(f + 0x27c) |= pk->value;
    }
    if (g_49830c == 1)
        return 0;
    if ((g_Game_flags_494774 & 0x200) && pk->image) {
        if (g_part_list_count_494764 > 1)
            cam = g_495080[*(s32 *)(f + 8)];
        else
            cam = g_495080[0];
        if (at)
            g_MRWorldtrans_ptr_4ab620 = at;
        else
            g_MRWorldtrans_ptr_4ab620 = *(PTR32(u8) *)(f + 0x88);
        v.x = *(s32 *)(g_MRWorldtrans_ptr_4ab620 + 0x14) - *(s16 *)(cam + 0xa0);
        v.y = *(s32 *)(g_MRWorldtrans_ptr_4ab620 + 0x18) - *(s16 *)(cam + 0xa4);
        v.z = *(s32 *)(g_MRWorldtrans_ptr_4ab620 + 0x1c) - *(s16 *)(cam + 0xa8);
        g_488720[0] = *(u32 *)(cam + 0x8c);
        g_488720[1] = *(u32 *)(cam + 0x90);
        g_488720[2] = *(u32 *)(cam + 0x94);
        g_488720[3] = *(u32 *)(cam + 0x98);
        g_488720[4] = *(u32 *)(cam + 0x9c);
        Func_447660(&v, g_4ab700 + 0x14);
        g_488720[5] = *(u32 *)(g_4ab700 + 0x14);
        g_488720[6] = *(u32 *)(g_4ab700 + 0x18);
        g_488720[7] = *(u32 *)(g_4ab700 + 0x1c);
        g_48871c[0] = g_488540[0];
        g_48871c[1] = g_488540[1];
        Func_448600();
        sxy = *(SXY *)&g_48871c[0xe];
        return CreateScoreSprite_411970(sxy.x, sxy.y, pk->image, (s32)ADDR32(cam));
    }
    return 0;
}

/* FUNCTION 0x00411fb0 */
void AddFrogPoints_411fb0(SCORE_HOLDER *h, s32 add)
{
    s32 v = h->score + add;

    h->last_score = h->score;
    h->score = v;
    if (v > 99999999)
        h->score = v - 99999999;
    if (h->field_130 != 0)
        h->field_130[6] |= 0x20;
    if (g_player_count_495180 == 1 && h->score >= h->next_bonus) {
        v = h->field_140 + 1;
        if (v >= 10)
            v = 10;
        h->field_140 = v;
        h->next_bonus += 10000;
        h->field_130[0xb6] |= 0x20;
    }
}
/* ---- Variables ---- */
#ifndef FROGGER_PORT
PTR32(PTR32(SPRITE)) g_497e44;
SPRITE g_sprite_list_497e50;
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u411950.h"
PICKUP g_472b80[24] = {
#include "472b80.h"
};
#endif
