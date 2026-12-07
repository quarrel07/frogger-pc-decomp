/* FROGGER.EXE, functions 0x41d480 to 0x41da00. */
#include <stddef.h>
#include <string.h>
#include "frogger.h"

int abs(int);

/* A 0x2d4-byte player record (fields not used here). */
typedef struct PLAYER_REC {
    u8 field_00[0x2d4];
} PLAYER_REC;
extern PLAYER_REC g_players_498650[4];
void __fastcall FrogKill_408c50(PLAYER_REC *p, s32 mode, void *v);

/* FUNCTION 0x0041d480 */
void __fastcall ScriptCBVolMechanism_41d480(u8 *e)
{
    u8 *m = *(PTR32(u8) *)(e + 8);
    PLAYER_REC *p;
    s32 i;
    if (!(*(u16 *)(m + 6) & 2) && (*(u32 *)(e + 0xc) & 0x3c)
        && abs(*(s32 *)(*(PTR32(u8) *)(e + 0x10) + 0x18) - *(s32 *)(m + 0x30)) < 0x20) {
        for (i = 0, p = g_players_498650; p < g_players_498650 + 4; p++, i++) {
            if (*(u32 *)(e + 0xc) & (4 << i)) {
                FrogKill_408c50(p, 2, 0);
            }
        }
    }
}

void __fastcall ENTSTRCreateDynamicMOF_42a6b0(u8 *e);
void __fastcall LiveEntitySetCel_42bb40(u8 *e, s32 a);

/* FUNCTION 0x0041d4e0 */
void __fastcall ENTSTRVolCreateFallingPlatform_41d4e0(u8 *e)
{
    u8 *p;
    ENTSTRCreateDynamicMOF_42a6b0(e);
    p = *(PTR32(u8) *)(e + 0x4c);
    p[2] = 0;
    *(u16 *)p = 0;
    p[3] = 0;
    *(u16 *)(*(PTR32(u8) *)(e + 0x34) + 8) &= ~0x400;
    LiveEntitySetCel_42bb40(e, 0);
    *(u16 *)(*(PTR32(u8) *)(e + 8) + 6) &= ~8;
}

void __fastcall FROG_FALL_409970(u8 *o);
s32 MRSNDPlaySound_44c290(s32 id, s16 *pos, s32 a, s32 b);
void Func_438380(u16 a);

/* FUNCTION 0x0041d520 */
void __fastcall ENTSTRVolUpdateFallingPlatform_41d520(u8 *e)
{
    u8 *anim = *(PTR32(u8) *)(e + 0x34);
    u8 *m = *(PTR32(u8) *)(e + 8);
    PTR32(u8) *parts = *(PTR32(PTR32(u8)) *)(anim + 0x20);
    u8 *st = *(PTR32(u8) *)(e + 0x4c);
    u8 *part = *parts;
    u8 *sub = m + 0x18;
    u32 *flags = *(PTR32(u32) *)(part + 0x2c);
    PLAYER_REC *p;
    s32 n;
    switch (st[2]) {
    case 0:
        if (*(u32 *)(e + 0xc) & 0x3c0) {
            st[3]++;
            if (*(u16 *)(sub + 0x22) <= st[3]) {
                *(u16 *)st = *(u16 *)(sub + 0x20);
                st[2] = 1;
            }
        } else {
            *flags |= 0x40;
        }
        return;
    case 1:
        if ((*(u16 *)st)-- == 0) {
            st[2] = 2;
            MRSNDPlaySound_44c290(0xab, 0, 0, 0);
            *(u16 *)(*(PTR32(u8) *)(e + 0x34) + 8) |= 0x500;
            *(u16 *)(*(PTR32(u8) *)(e + 8) + 6) |= 8;
            p = g_players_498650;
            n = 4;
            while (n--) {
                if (*(PTR32(u8) *)(p->field_00 + 0xec) == *(PTR32(u8) *)(e + 8)) {
                    FROG_FALL_409970((u8 *)p);
                }
                p++;
            }
            Func_438380(*(u16 *)(m + 2));
        }
        return;
    }
}

u8 *__fastcall GetNextEntityWithUniqueId_42ae50(s16 id);
extern PTR32(u8) g_current_object_4991a0;

/* FUNCTION 0x0041d600 */
void __fastcall Func_41d600(s16 id, s32 owner)
{
    u8 *e = GetNextEntityWithUniqueId_42ae50(id);
    u8 *ent;
    u8 *o;
    if (e != 0) {
        ent = *(PTR32(u8) *)(e + 8);
        *(u16 *)(e + 6) |= 8;
        for (o = *(PTR32(u8) *)(g_current_object_4991a0 + 0x28c); o != 0; o = *(PTR32(u8) *)(o + 0x28c)) {
            if (*(s32 *)(o + 8) == owner) {
                FROG_FALL_409970(g_current_object_4991a0);
            }
        }
        MRSNDPlaySound_44c290(0xab, 0, 0, 0);
        *(u16 *)(*(PTR32(u8) *)(ent + 0x34) + 8) |= 0x500;
    }
}

extern s32 g_474e18[];
extern PTR32(void) g_Map_mof_ptrs_48d030[];
u8 *MRAnimEnvFlipbookCreateWhole_4514d0(void *data, u16 n, void *p);
void MRAnimEnvFlipbookSetAction_451510(u8 *env, s16 n);
void GameAddAnimEnvToViewportsStoreInstances_431080(void *a, void *out);

/* FUNCTION 0x0041d660 */
void __fastcall ENTSTRVolCreateColourTrigger_41d660(u8 *e)
{
    s32 *state = *(PTR32(s32) *)(e + 0x4c);
    u8 *m = *(PTR32(u8) *)(e + 8) + 0x18;
    void *model;
    *(PTR32(u8) *)(e + 0x10) = m;
    model = g_Map_mof_ptrs_48d030[g_474e18[*(u16 *)(m + 0x22)]];
    *(PTR32(u8) *)(e + 0x34) = MRAnimEnvFlipbookCreateWhole_4514d0(model, 0x80, m);
    MRAnimEnvFlipbookSetAction_451510(*(PTR32(u8) *)(e + 0x34), 1);
    *(u16 *)(*(PTR32(u8) *)(e + 0x34) + 8) |= 0x100;
    GameAddAnimEnvToViewportsStoreInstances_431080(*(PTR32(u8) *)(e + 0x34), e + 0x3c);
    *(u32 *)(e + 0xc) |= 0x1002;
    **(PTR32(u32) *)(**(PTR32(PTR32(u8)) *)(*(PTR32(u8) *)(e + 0x34) + 0x20) + 0x2c) |= 0x40;
    state[0] = 0;
    state[1] = 1;
    state[2] = 3;
}

u8 *__fastcall GetNextLiveEntityWithUniqueId_42ae30(s16 id);

/* FUNCTION 0x0041d6f0 */
void __fastcall ENTSTRVolUpdateColourTrigger_41d6f0(u8 *e)
{
    u8 *m = *(PTR32(u8) *)(e + 8) + 0x18;
    s32 *state = *(PTR32(s32) *)(e + 0x4c);
    s16 *ids;
    u8 *t;
    u8 *ent;
    u8 *r;
    s32 i;
    if (state[0] != 0) {
        state[0]--;
    }
    if (state[1] & 1) {
        ids = (s16 *)(m + 0x24);
        for (i = 0; i < 10; i++) {
            if (*ids != -1) {
                t = GetNextLiveEntityWithUniqueId_42ae30(*ids);
                if (t != 0) {
                    ent = *(PTR32(u8) *)(t + 8);
                    if (*(s32 *)(ent + 0x24) == 1) {
                        *(u16 *)(ent + 6) |= 4;
                        r = *(PTR32(u8) *)(*(PTR32(u8) *)(t + 8) + 0xc);
                        if (r != 0) {
                            *(u32 *)(r + 8) &= ~1;
                        }
                    } else {
                        *(u16 *)(ent + 6) &= ~4;
                        r = *(PTR32(u8) *)(*(PTR32(u8) *)(t + 8) + 0xc);
                        if (r != 0) {
                            *(u32 *)(r + 8) |= 1;
                        }
                    }
                }
            }
            ids++;
        }
        state[1] &= ~1;
    }
    if (state[0] == 0 && (state[1] & 2)) {
        switch (state[2]) {
        case 0:
            MRAnimEnvFlipbookSetAction_451510(*(PTR32(u8) *)(e + 0x34), 1);
            state[2] = 1;
            state[0] = 6;
            MRSNDPlaySound_44c290(0xad, 0, 0, 0);
            break;
        case 2:
            MRAnimEnvFlipbookSetAction_451510(*(PTR32(u8) *)(e + 0x34), 1);
            state[2] = 3;
            state[0] = 6;
            MRSNDPlaySound_44c290(0xad, 0, 0, 0);
            break;
        }
    }
    state[1] |= 2;
}

/* A path: header word, count, then one pointer per segment. A segment
 * starts with a word and then its length. */
typedef struct PATH {
    s32 field_00;
    s32 field_04;
    PTR32(s32) segments[1];
} PATH;

/* Something moving along a path (allocated as "PATH RUNNER"). */
typedef struct PATH_RUNNER {
    PTR32(struct PATH_RUNNER) next;
    PTR32(struct PATH_RUNNER) prev;
    s32 flags;
    s32 field_0c;
    PTR32(PTR32(s32)) segments;
    s32 field_14;
    PTR32(s32) field_18;
    s32 segment;
    s32 field_20;
    s32 distance;
    s32 field_28;
    s32 field_2c;
    s32 field_30[8];
    s32 field_50;
    PTR32(PATH) path;
} PATH_RUNNER;

void MRMeshAnimatedPolysSetCels_4581b0(void *mesh, s32 b);
void Func_4383d0(u16 id, u32 distance, u8 segment, u8 on);

/* FUNCTION 0x0041d7e0 */
void __fastcall VolColourTriggerEntityCallback_41d7e0(u8 *other, u8 *e, s32 unused)
{
    u8 *m = *(PTR32(u8) *)(e + 8);
    s32 *st = *(PTR32(s32) *)(e + 0x4c);
    u8 *sub = m + 0x18;
    u8 *t = 0;
    s16 *ids;
    u16 *fl;
    s32 *rf;
    PATH_RUNNER *r;
    s32 i;
    u8 on;
    st[1] &= ~2;
    if (st[0] != 0) {
        return;
    }
    switch (st[2]) {
    case 0:
    case 2:
        (*(PTR32(s32) *)(other + 0x88))[6] = *(s32 *)(other + 0x2c) - 0x20;
        return;
    case 1:
        MRAnimEnvFlipbookSetAction_451510(*(PTR32(u8) *)(e + 0x34), 0);
        *(u16 *)(*(PTR32(u8) *)(e + 0x34) + 8) |= 0x400;
        st[2] = 2;
        st[0] = 4;
        MRMeshAnimatedPolysSetCels_4581b0(PTR_OF(void *, *(s32 *)(**(PTR32(PTR32(u8)) *)(*(PTR32(u8) *)(e + 0x34) + 0x20) + 0x2c)), 0);
        break;
    case 3:
        MRAnimEnvFlipbookSetAction_451510(*(PTR32(u8) *)(e + 0x34), 0);
        *(u16 *)(*(PTR32(u8) *)(e + 0x34) + 8) |= 0x400;
        st[2] = 0;
        st[0] = 4;
        MRMeshAnimatedPolysSetCels_4581b0(PTR_OF(void *, *(s32 *)(**(PTR32(PTR32(u8)) *)(*(PTR32(u8) *)(e + 0x34) + 0x20) + 0x2c)), 1);
        break;
    }
    switch (*(u16 *)(sub + 0x20)) {
    case 0:
        ids = (s16 *)(sub + 0x24);
        for (i = 0; i < 10; i++) {
            if (*ids != -1) {
                t = GetNextLiveEntityWithUniqueId_42ae30(*ids);
                fl = (u16 *)(*(PTR32(u8) *)(t + 8) + 6);
                if (*fl & 4) {
                    *fl &= ~4;
                    r = *(PTR32(PATH_RUNNER) *)(*(PTR32(u8) *)(t + 8) + 0xc);
                    if (r != 0) {
                        r->flags |= 1;
                    }
                } else {
                    *fl |= 4;
                    r = *(PTR32(PATH_RUNNER) *)(*(PTR32(u8) *)(t + 8) + 0xc);
                    if (r != 0) {
                        r->flags &= ~1;
                    }
                }
            }
            ids++;
        }
        break;
    case 1:
        ids = (s16 *)(sub + 0x24);
        for (i = 0; i < 10; i++) {
            if (*ids != -1) {
                t = GetNextLiveEntityWithUniqueId_42ae30(*ids);
                rf = &(*(PTR32(PATH_RUNNER) *)(*(PTR32(u8) *)(t + 8) + 0xc))->flags;
                if (*rf & 2) {
                    *rf &= ~2;
                } else {
                    *rf |= 2;
                }
            }
            ids++;
        }
        break;
    case 2:
        ids = (s16 *)(sub + 0x24);
        for (i = 0; i < 10; i++) {
            if (*ids != -1) {
                t = GetNextLiveEntityWithUniqueId_42ae30(*ids);
                fl = (u16 *)(*(PTR32(u8) *)(t + 8) + 6);
                if (*fl & 4) {
                    *fl &= ~4;
                    r = *(PTR32(PATH_RUNNER) *)(*(PTR32(u8) *)(t + 8) + 0xc);
                    if (r != 0) {
                        r->flags |= 1;
                    }
                } else {
                    *fl |= 4;
                    r = *(PTR32(PATH_RUNNER) *)(*(PTR32(u8) *)(t + 8) + 0xc);
                    if (r != 0) {
                        r->flags &= ~1;
                    }
                }
            }
            ids++;
        }
        break;
    }
    if (t != 0) {
        r = *(PTR32(PATH_RUNNER) *)(*(PTR32(u8) *)(t + 8) + 0xc);
        if (r != 0) {
            if (r->flags & 2) {
                on = 1;
            } else {
                on = 0;
            }
            Func_4383d0(*(u16 *)(m + 2), r->distance, r->segment, on);
        }
    }
}


/* FUNCTION 0x0041da00 */
void __fastcall Func_41da00(s16 id, s32 unused, s32 distance, u8 segment, u8 on)
{
    u8 *e = GetNextEntityWithUniqueId_42ae50(id);
    u8 *m;
    s16 *ids;
    u8 *t;
    PATH_RUNNER *r;
    s32 i;
    if (e == 0) {
        return;
    }
    m = e + 0x18;
    if (*(u16 *)(m + 0x20) == 2 || *(u16 *)(m + 0x20) == 0) {
        ids = (s16 *)(m + 0x24);
        for (i = 0; i < 10; i++) {
            if (*ids != -1) {
                t = GetNextLiveEntityWithUniqueId_42ae30(*ids);
                r = *(PTR32(PATH_RUNNER) *)(*(PTR32(u8) *)(t + 8) + 0xc);
                r->distance = distance;
                r->segment = segment;
                r->field_14 = *r->segments[r->segment];
                r->field_18 = r->segments[r->segment] + 1;
                r->field_28 = *r->field_18;
                if (on) {
                    (*(PTR32(PATH_RUNNER) *)(*(PTR32(u8) *)(t + 8) + 0xc))->flags |= 2;
                } else {
                    (*(PTR32(PATH_RUNNER) *)(*(PTR32(u8) *)(t + 8) + 0xc))->flags &= ~2;
                }
            }
            ids++;
        }
    } else if (*(u16 *)(m + 0x20) == 1) {
        ids = (s16 *)(m + 0x24);
        for (i = 0; i < 10; i++) {
            if (*ids != -1) {
                t = GetNextLiveEntityWithUniqueId_42ae30(*ids);
                r = *(PTR32(PATH_RUNNER) *)(*(PTR32(u8) *)(t + 8) + 0xc);
                r->distance = distance;
                r->segment = segment;
                r->field_14 = *r->segments[r->segment];
                r->field_18 = r->segments[r->segment] + 1;
                r->field_28 = *r->field_18;
                if (on) {
                    (*(PTR32(PATH_RUNNER) *)(*(PTR32(u8) *)(t + 8) + 0xc))->flags |= 2;
                } else {
                    (*(PTR32(PATH_RUNNER) *)(*(PTR32(u8) *)(t + 8) + 0xc))->flags &= ~2;
                }
            }
            ids++;
        }
    }
}
/* ---- Variables ---- */
#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u41d480.h"
s32 g_474e18[10] = {
#include "474e18.h"
};
u32 g_474e40[58] = {
#include "474e40.h"
};
u32 g_474f28[12] = {
#include "474f28.h"
};
u32 g_474f58[12] = {
#include "474f58.h"
};
u32 g_474f88[16] = {
#include "474f88.h"
};
u32 g_474fc8[10] = {
#include "474fc8.h"
};
u32 g_474ff0[54] = {
#include "474ff0.h"
};
s32 g_music_track_4750c8 = {
#include "4750c8.h"
};
u32 g_4750cc[1] = {
#include "4750cc.h"
};
u32 g_4750d0[3] = {
#include "4750d0.h"
};
#endif
