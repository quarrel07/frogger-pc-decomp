/* FROGGER.EXE, functions 0x40e590 to 0x40e860. */
#include <stddef.h>
#include "frogger.h"

s32 MRLoadResource_459120(s32 a);
void MRUnloadResource_459480(s32 a);

typedef struct SOUND_SET {
    s32 field_00;
    s32 field_04;
    s32 field_08;
} SOUND_SET;

extern SOUND_SET g_46f890[];
extern s32 g_Game_map_theme_g_495118;
void MRProcessResource_4593a0(s32 a);
void MRSNDOpenVab_44c010(s32 a, s32 b);

/* FUNCTION 0x0040e590 */
void InitialiseVab_40e590(void)
{
    MRLoadResource_459120(g_46f890[g_Game_map_theme_g_495118].field_00);
    MRProcessResource_4593a0(g_46f890[g_Game_map_theme_g_495118].field_00);
    MRLoadResource_459120(g_46f890[g_Game_map_theme_g_495118].field_04);
    MRProcessResource_4593a0(g_46f890[g_Game_map_theme_g_495118].field_04);
    MRSNDOpenVab_44c010(g_Game_map_theme_g_495118, 1);
    MRUnloadResource_459480(g_46f890[g_Game_map_theme_g_495118].field_04);
}

typedef struct SOUND_OWNER {
    u32 field_00[4];
    s32 field_10;
    u32 field_14[16];
    PTR32(s16) field_54;
} SOUND_OWNER;

/* Unused name: it keeps the next functions identical. */
typedef char pad_pl_40e590_0_0[1];
extern s32 g_Game_over_no_new_sound_48545c;

typedef struct PLAYER {
    u32 flags;
    s32 state;
    u8 field_08[0x80];
    PTR32(u8) field_88;
    u8 field_8c[0xa4];
    PTR32(void) field_130;
    u8 field_134[0x1a0];
} PLAYER;

extern PLAYER g_players_498650[4];

typedef struct SVEC {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} SVEC;

typedef struct POSED {
    u8 field_00[0x14];
    s32 x;
    s32 y;
    s32 z;
} POSED;

void Func_447480(void *m, SVEC *in, SVEC *out);
s32 Func_446f60(u32 v);
s32 MRSNDPlaySound_44c290(s32 id, s16 *pos, s32 a, s32 b);

extern u32 g_player_count_495180;

/* Unused names: they keep the next functions identical. */
typedef char pad_40e620_0[1], pad_40e620_1[1];

/* FUNCTION 0x0040e620 */
void __fastcall PlaySoundDistance_40e620(SOUND_OWNER *owner, u32 id, s32 range)
{
    u16 i = 0;
    s32 best = 9999999;
    PLAYER *pp;
    SVEC v;
    POSED *pl;
    s16 dy, dx, dz;
    u32 d2;

    if ((g_player_count_495180 > 1 || (g_players_498650[0].state != 4 && g_players_498650[0].state != 0x108)) && g_Game_over_no_new_sound_48545c == 0) {
        do {
            pp = &g_players_498650[i++];
            if (pp->flags & 1) {
                v.x = 0;
                v.y = 0;
                v.z = 0;
                Func_447480(PTR_OF(void *, owner->field_10), &v, &v);
                v.x += (s16)(PTR_OF(POSED *, owner->field_10))->x;
                v.y += (s16)(PTR_OF(POSED *, owner->field_10))->y;
                v.z += (s16)(PTR_OF(POSED *, owner->field_10))->z;
                pl = (POSED *)pp->field_88;
                dx = (s16)((s16)pl->x - v.x);
                dy = (s16)((s16)pl->y - v.y);
                dz = (s16)((s16)pl->z - v.z);
                d2 = dy * dy + dz * dz + dx * dx;
                if (Func_446f60(d2) <= best)
                    best = Func_446f60(d2);
            }
        } while (i < 4);
        Func_446f60(best);
        if (Func_446f60(best) < range)
            MRSNDPlaySound_44c290(id, 0, 0, 0);
    }
}
s16 *MRSNDCreateMovingSound_44c7a0(void *a, void *b, s16 c, PTR32(s16) *slot);

/* FUNCTION 0x0040e770 */
void __fastcall PlayMovingSound_40e770(SOUND_OWNER *owner, s16 b, s32 c, s32 d)
{
    PTR32(s16) *slot;
    s16 *p;

    if ((g_player_count_495180 > 1 || (g_players_498650[0].state != 4 && g_players_498650[0].state != 0x108)) &&
        g_Game_over_no_new_sound_48545c == 0 && *(slot = &owner->field_54) == 0) {
        p = *slot = MRSNDCreateMovingSound_44c7a0(PTR_OF(void *, owner->field_10 + 0x14), PTR_OF(void *, owner->field_10 + 0x14), b, slot);
        if (p != 0) {
            if (c != -1)
                p[0x1d] = (s16)c;
            if (d != -1)
                (*slot)[0x1c] = (s16)d;
        }
    }
}
void MRSNDKillMovingSound_44c860(s16 *p);

/* FUNCTION 0x0040e7e0 */
void __fastcall KillMovingSound_40e7e0(SOUND_OWNER *owner)
{
    if (owner->field_54 != 0)
        MRSNDKillMovingSound_44c860(owner->field_54);
}
extern u8 g_4853d8;
void MRSNDSetVolumeLevel_44cd40(s32 a, s32 b);

/* FUNCTION 0x0040e800 */
void DampenMusicVolumeTemporarily_40e800(void)
{
    if (g_4853d8 > 1)
        MRSNDSetVolumeLevel_44cd40(3, (g_4853d8 >> 1) * 0x7f / 8);
}

/* FUNCTION 0x0040e830 */
void __fastcall SetTemporaryMusicVolume_40e830(u8 v)
{
    MRSNDSetVolumeLevel_44cd40(3, v * 0x7f / 8);
}

/* FUNCTION 0x0040e850 */
void PlayLoadingSfxLoop_40e850(void)
{
}

/* FUNCTION 0x0040e860 */
void StopLoadingSfxLoop_40e860(void)
{
}
/* ---- Variables ---- */
#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u40e590.h"
SOUND_SET g_46f890[12] = {
#include "46f890.h"
};
u8 g_46f920[24] = {
#include "46f920.h"
};
u8 g_46f938[5608] = {
#include "46f938.h"
};
u32 g_table_470f20[120] = {
#include "470f20.h"
};
u32 g_471100[4] = {
#include "471100.h"
};
u32 g_Map_library_471110[536] = {
#include "471110.h"
};
s32 g_471970 = {
#include "471970.h"
};
u32 g_471974[1] = {
#include "471974.h"
};
s32 g_471978 = {
#include "471978.h"
};
u32 g_47197c[1] = {
#include "47197c.h"
};
s32 g_471980 = {
#include "471980.h"
};
s32 g_471984 = {
#include "471984.h"
};
s32 g_471988 = {
#include "471988.h"
};
s32 g_47198c = {
#include "47198c.h"
};
s32 g_471990 = {
#include "471990.h"
};
s32 g_471994 = {
#include "471994.h"
};
u32 g_471998[100] = {
#include "471998.h"
};
#endif
