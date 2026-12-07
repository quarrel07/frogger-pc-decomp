/* FROGGER.EXE, functions 0x4290e0 to 0x4295a0. */
#include <stddef.h>
#include "frogger.h"
#pragma intrinsic(abs)
extern u32 g_player_count_495180;

/* An entry of the table at 0x476ab0. */
typedef struct ANIM_ENTRY {
    PTR32(void) low;
    PTR32(void) high;
    u16 count;
    u16 field_a;
} ANIM_ENTRY;

extern ANIM_ENTRY g_476ab0[];

/* Animation state at +0x1cc of an object: current, queued and saved entries. */
typedef struct ANIM_STATE {
    u32 flags;
    s32 id;
    PTR32(void) data;
    u32 next_flags;
    s32 next_id;
    PTR32(void) next_data;
    u32 saved_flags;
    s32 saved_id;
    PTR32(void) saved_data;
} ANIM_STATE;

typedef s32 (__fastcall *ANIM_OP)(u8 *obj, ANIM_STATE *st, s32 *args);
#ifdef FROGGER_PORT   /* 4-byte addresses in the exe's data */
extern FP<s32 (u8 *obj, ANIM_STATE *st, s32 *args)> g_476c58[];
#else
extern ANIM_OP g_476c58[];
#endif
extern u8 g_players_498650[];

void __cdecl MRAnimEnvFlipbookSetAction_451510(void *a, s32 b);

void __cdecl MRAnimEnvSingleSetAction_453e00(void *a, s32 b);

extern s32 g_476c80[];
int __cdecl rand(void);
extern s32 g_Game_map_theme_g_495118;
extern s32 g_476aa8;

/* FUNCTION 0x004290e0 */
void __fastcall FrogInitialiseAnimation_4290e0(u8 *obj, s32 id, s32 flag)
{
    ANIM_ENTRY *e;
    void *d;
    if (flag == 0) {
        e = &g_476ab0[id];
        if (g_player_count_495180 > 1)
            d = e->high;
        else
            d = e->low;
        if (d != 0) {
            *(u32 *)(obj + 0x1cc) = e->count;
            *(s32 *)(obj + 0x1d0) = id;
            *(PTR32(void) *)(obj + 0x1d4) = d;
            *(s32 *)(obj + 0x1e4) = 0;
            *(s32 *)(obj + 0x1e8) = -1;
            *(s32 *)(obj + 0x1ec) = 0;
            *(s32 *)(obj + 0x1d8) = 0;
            *(s32 *)(obj + 0x1dc) = -1;
            *(s32 *)(obj + 0x1e0) = 0;
        }
    }
}

/* FUNCTION 0x00429160 */
void __fastcall FrogRequestAnimation_429160(u8 *obj, s32 id, s32 flag, s32 unused)
{
    if (flag == 0) {
        ANIM_ENTRY *e = &g_476ab0[id];
        ANIM_STATE *st = (ANIM_STATE *)(obj + 0x1cc);
        void *d;
        if (g_player_count_495180 > 1)
            d = e->high;
        else
            d = e->low;
        if (d != 0 && !(st->flags & 0x20)) {
            u16 c;
            if (st->flags & 0x10) {
                st->saved_flags = st->flags;
                st->saved_id = st->id;
                st->saved_data = st->data;
            }
            c = e->count;
            if (c & 2) {
                if (*(s32 *)(obj + 0x204) != 0) {
                    st->flags = c;
                    st->id = id;
                    st->data = d;
                } else {
                    st->next_flags = c;
                    st->next_id = id;
                    st->next_data = d;
                }
                *(s32 *)(obj + 0x204) = 0;
                return;
            }
            if (c & 4) {
                if (st->id == 0xe) {
                    st->next_flags = c;
                    st->next_id = id;
                    st->next_data = d;
                    *(s32 *)(obj + 0x204) = 0;
                    return;
                }
            } else if (c & 8) {
                st->flags = c;
                st->id = id;
                st->data = d;
                *(u32 *)(obj + 0x1d8) = 0;
                *(PTR32(void) *)(obj + 0x1e0) = 0;
                *(s32 *)(obj + 0x1dc) = -1;
                *(s32 *)(obj + 0x204) = 0;
            }
        }
    }
}

/* FUNCTION 0x00429260 */
void UpdateFrogAnimationScripts_429260(void)
{
    u8 *pl = g_players_498650;
    s32 n = g_player_count_495180;
    while (n--) {
        u8 *a = *(PTR32(u8) *)(*(PTR32(u8) *)(pl + 0xac) + 0x20);
        s32 cur;
        s32 end;
        ANIM_STATE *st;
        if (g_player_count_495180 == 1) {
            cur = *(s16 *)(a + 0x10);
            end = *(s16 *)(a + 0xa);
            *(s16 *)(a + 0xc) = -1;
        } else {
            cur = *(s16 *)(a + 0xc);
            end = *(s16 *)(a + 6);
        }
        st = (ANIM_STATE *)(pl + 0x1cc);
        while (st != 0) {
            s32 r;
            ANIM_ENTRY *e;
            void *d;
            do {
                s32 *cmd = (s32 *)st->data;
                r = g_476c58[cmd[0]](pl, st, cmd + 1);
            } while (r == 0);
            if (st->next_id != -1 && end - 1 <= cur) {
                e = &g_476ab0[st->next_id];
                if (g_player_count_495180 > 1)
                    d = e->high;
                else
                    d = e->low;
                if (d != 0) {
                    st->flags = st->next_flags;
                    st->id = st->next_id;
                    st->data = d;
                    st->next_flags = 0;
                    st->next_id = -1;
                    st->next_data = 0;
                    continue;
                }
            }
            if (r == 2 && st->saved_id != -1) {
                e = &g_476ab0[st->saved_id];
                if (g_player_count_495180 > 1)
                    d = e->high;
                else
                    d = e->low;
                if (d != 0) {
                    st->flags = st->saved_flags;
                    st->id = st->saved_id;
                    st->data = d;
                    st->saved_flags = 0;
                    st->saved_id = -1;
                    st->saved_data = 0;
                    continue;
                }
            }
            (*(s32 *)((u8 *)st + 0x34))++;
            break;
        }
        pl += 0x2d4;
    }
}

/* FUNCTION 0x004293b0 */
s32 __fastcall FROGSCR_PLAY_ANIM_command_4293b0(u8 *obj, u8 *b, s32 *d)
{
    if (d[1] != 0) {
        if (*(s32 *)(b + 0x38) != 0) {
            if (--*(s32 *)(b + 0x38) != 0) {
                *(PTR32(s32) *)(b + 8) = d - 1;
                return 1;
            }
        } else {
            *(s32 *)(b + 0x38) = d[1];
            *(PTR32(s32) *)(b + 8) = d - 1;
            return 1;
        }
    }
    if (g_player_count_495180 <= 1)
        MRAnimEnvSingleSetAction_453e00(*(PTR32(void) *)(obj + 0xac), d[2]);
    else
        MRAnimEnvFlipbookSetAction_451510(*(PTR32(void) *)(obj + 0xac), d[2]);
    switch (d[0]) {
    case 0:
        *(u16 *)(*(PTR32(u8) *)(obj + 0xac) + 8) |= 0x1d00;
        break;
    case 1:
        *(u16 *)(*(PTR32(u8) *)(obj + 0xac) + 8) |= 0x1c00;
        *(u16 *)(*(PTR32(u8) *)(obj + 0xac) + 8) &= ~0x100;
        break;
    }
    *(s32 *)(b + 0x38) = 0;
    *(PTR32(s32) *)(b + 8) = d + 3;
    return 0;
}

/* FUNCTION 0x00429460 */
s32 __fastcall FROGSCR_SETLOOP_command_429460(u8 *obj, u8 *b, s32 *d)
{
    s32 *p;
    *(PTR32(s32) *)(b + 0x24) = d;
    *(PTR32(s32) *)(b + 8) = d;
    p = d;
    while (*p != 2)
        p += g_476c80[*p];
    *(PTR32(s32) *)(b + 0x28) = p;
    return 0;
}

/* FUNCTION 0x00429490 */
s32 __fastcall FROGSCR_ENDLOOP_command_429490(u8 *obj, u8 *b, s32 *d)
{
    *(s32 *)(b + 8) = *(s32 *)(b + 0x24);
    return 1;
}

/* FUNCTION 0x004294a0 */
s32 __fastcall FROGSCR_END_command_4294a0(u8 *obj, u8 *b, s32 *d)
{
    return 2;
}

/* FUNCTION 0x004294b0 */
s32 __fastcall FROGSCR_HOLD_command_4294b0(u8 *obj, u8 *b, s32 *d)
{
    u8 *q = *(PTR32(u8) *)(obj + 0xac);
    u8 *p;
    if (*(u16 *)(q + 8) & 0x100) {
        if (g_player_count_495180 == 1) {
            p = *(PTR32(u8) *)(q + 0x20);
            if (*(s16 *)(p + 0xa) - 1 <= *(s16 *)(p + 0x10)) {
                *(s16 *)(p + 0xc) = -1;
                return 1;
            }
        } else {
            p = *(PTR32(u8) *)(q + 0x20);
            if (*(s16 *)(p + 6) - 1 <= *(s16 *)(p + 0xc))
                *(s16 *)(p + 8) = -1;
        }
    }
    return 1;
}

/* FUNCTION 0x00429500 */
s32 __fastcall FROGSCR_SET_TIMER_command_429500(u8 *obj, u8 *b, s32 *d)
{
    *(s32 *)(b + 0x34) = d[0];
    *(PTR32(s32) *)(b + 8) = d + 1;
    return 0;
}

/* FUNCTION 0x00429520 */
s32 __fastcall FROGSCR_WAIT_UNTIL_TIMER_command_429520(u8 *obj, u8 *b, s32 *d)
{
    if (*(s32 *)(b + 0x34) >= d[0]) {
        *(PTR32(s32) *)(b + 8) = d + 1;
        return 0;
    }
    return 1;
}

/* FUNCTION 0x00429550 */
s32 __fastcall FROGSCR_WAIT_ANIM_FINISHED_command_429550(u8 *obj, u8 *b, s32 *d)
{
    u8 *p;
    if (g_player_count_495180 == 1) {
        p = *(PTR32(u8) *)(*(PTR32(u8) *)(obj + 0xac) + 0x20);
        if (*(s16 *)(p + 0xa) - 1 <= *(s16 *)(p + 0x10)) {
            *(PTR32(s32) *)(b + 8) = d;
            return 0;
        }
    } else {
        p = *(PTR32(u8) *)(*(PTR32(u8) *)(obj + 0xac) + 0x20);
        if (*(s16 *)(p + 6) - 1 <= *(s16 *)(p + 0xc)) {
            *(PTR32(s32) *)(b + 8) = d;
            return 0;
        }
    }
    return 1;
}

/* FUNCTION 0x004295a0 */
s32 __fastcall FROGSCR_PLAY_SCRIPT_IF_command_4295a0(u8 *obj, u8 *b, s32 *d)
{
    if (d[0] == 0 && d[1] <= *(s32 *)(obj + 0xc0)) {
        s32 id = d[(rand() & 3) + 3];
        if ((g_Game_map_theme_g_495118 == 4 || g_Game_map_theme_g_495118 == 10) && g_476aa8++ == 4) {
            FrogRequestAnimation_429160(obj, 0x1b, 0, 0);
            g_476aa8 = 0;
        } else {
            FrogRequestAnimation_429160(obj, id, 0, 0);
        }
        *(s32 *)(obj + 0xc0) = 0;
    }
    *(PTR32(s32) *)(b + 8) = d + 7;
    return 0;
}

/* ---- Variables ---- */
#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u4290e0.h"
s32 g_476aa8 = {
#include "476aa8.h"
};
ANIM_ENTRY g_476ab0[35] = {
#include "476ab0.h"
};
ANIM_OP g_476c58[10] = {
#include "476c58.h"
};
s32 g_476c80[10] = {
#include "476c80.h"
};
u32 g_476ca8[6] = {
#include "476ca8.h"
};
u32 g_476cc0[6] = {
#include "476cc0.h"
};
u32 g_476cd8[6] = {
#include "476cd8.h"
};
u32 g_476cf0[6] = {
#include "476cf0.h"
};
u32 g_476d08[6] = {
#include "476d08.h"
};
u32 g_476d20[6] = {
#include "476d20.h"
};
u32 g_476d38[6] = {
#include "476d38.h"
};
u32 g_476d50[6] = {
#include "476d50.h"
};
u32 g_476d68[6] = {
#include "476d68.h"
};
u32 g_476d80[6] = {
#include "476d80.h"
};
u32 g_476d98[12] = {
#include "476d98.h"
};
u32 g_476dc8[6] = {
#include "476dc8.h"
};
u32 g_476de0[6] = {
#include "476de0.h"
};
u32 g_476df8[6] = {
#include "476df8.h"
};
u32 g_476e10[6] = {
#include "476e10.h"
};
u32 g_476e28[6] = {
#include "476e28.h"
};
u32 g_476e40[6] = {
#include "476e40.h"
};
u32 g_476e58[6] = {
#include "476e58.h"
};
u32 g_476e70[6] = {
#include "476e70.h"
};
u32 g_476e88[16] = {
#include "476e88.h"
};
u32 g_476ec8[16] = {
#include "476ec8.h"
};
u32 g_476f08[6] = {
#include "476f08.h"
};
u32 g_476f20[6] = {
#include "476f20.h"
};
u32 g_476f38[6] = {
#include "476f38.h"
};
u32 g_476f50[6] = {
#include "476f50.h"
};
u32 g_476f68[6] = {
#include "476f68.h"
};
u32 g_476f80[6] = {
#include "476f80.h"
};
u32 g_476f98[6] = {
#include "476f98.h"
};
u32 g_476fb0[6] = {
#include "476fb0.h"
};
u32 g_476fc8[6] = {
#include "476fc8.h"
};
u32 g_476fe0[6] = {
#include "476fe0.h"
};
u32 g_476ff8[6] = {
#include "476ff8.h"
};
u32 g_477010[6] = {
#include "477010.h"
};
u32 g_477028[6] = {
#include "477028.h"
};
u32 g_477040[6] = {
#include "477040.h"
};
u32 g_477058[6] = {
#include "477058.h"
};
u32 g_477070[6] = {
#include "477070.h"
};
u32 g_477088[6] = {
#include "477088.h"
};
#endif
