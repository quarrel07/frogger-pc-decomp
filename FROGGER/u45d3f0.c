/* FROGGER.EXE, functions 0x45d3f0 to 0x45d430. */
#include <stddef.h>
#include "frogger.h"

typedef struct DDOBJ {
    s32 (__stdcall **vtbl)(KR_ARGS);
} DDOBJ;

s32 __stdcall Func_45d430(u8 *desc, void *ctx);
void MRPrintf_45b840(const char *fmt, ...);

/* Table of 16-byte format IDs: entries 1..32 are the known ones, 0, 33 and 34 are
 * remembered separately. */
extern u8 g_46e800[35][16];
extern PTR32(u8) g_499200[];
extern PTR32(u8) g_488fb0;
extern PTR32(u8) g_488fb4;
extern PTR32(u8) g_488fb8;
#ifndef FROGGER_PORT   /* declared by the system headers */
int memcmp(const void *a, const void *b, unsigned int n);
#endif

void Func_45d3f0(u8 *p);

/* Unused names: they keep the next functions identical. */
typedef char pad_45d3f0_0[1], pad_45d3f0_1[1], pad_45d3f0_2[1], pad_45d3f0_3[1], pad_45d3f0_4[1], pad_45d3f0_5[1], pad_45d3f0_6[1], pad_45d3f0_7[1], pad_45d3f0_8[1], pad_45d3f0_9[1], pad_45d3f0_10[1], pad_45d3f0_11[1], pad_45d3f0_12[1], pad_45d3f0_13[1], pad_45d3f0_14[1], pad_45d3f0_15[1], pad_45d3f0_16[1], pad_45d3f0_17[1], pad_45d3f0_18[1], pad_45d3f0_19[1], pad_45d3f0_20[1], pad_45d3f0_21[1], pad_45d3f0_22[1], pad_45d3f0_23[1];

/* FUNCTION 0x0045d3f0 */
void Func_45d3f0(u8 *p)
{
    *(u16 *)(p + 2) |= 0x200;
    MRPrintf_45b840("MRInitialiseForceFeedbackDevice(): Enumerating effects:\n");
    if ((*(PTR32(DDOBJ) *)(p + 0x98))->vtbl[0x13](*(PTR32(DDOBJ) *)(p + 0x98), Func_45d430, p, 0) != 0)
        MRPrintf_45b840("IDirectInputDevice2::EnumEffects() failed\n");
}

/* Enumeration callback: records which known format IDs the driver offers. */
/* FUNCTION 0x0045d430 */
s32 __stdcall Func_45d430(u8 *desc, void *ctx)
{
    u8 *ids[32] = {
        g_46e800[1], g_46e800[2], g_46e800[3], g_46e800[4], g_46e800[5],
        g_46e800[6], g_46e800[7], g_46e800[8], g_46e800[9], g_46e800[10],
        g_46e800[11], g_46e800[12], g_46e800[13], g_46e800[14], g_46e800[15],
        g_46e800[16], g_46e800[17], g_46e800[18], g_46e800[19], g_46e800[20],
        g_46e800[21], g_46e800[22], g_46e800[23], g_46e800[24], g_46e800[25],
        g_46e800[26], g_46e800[27], g_46e800[28], g_46e800[29], g_46e800[30],
        g_46e800[31], g_46e800[32]
    };
    u8 **p;
    s32 i;

    i = 0;
    for (p = ids; p < ids + 32; p++, i++) {
        if (memcmp(*p, desc + 4, 16) == 0) {
            MRPrintf_45b840(">%s\n", desc + 0x20);
            g_499200[i] = ids[i];
            return 1;
        }
    }
    if (memcmp(g_46e800[34], desc + 4, 16) == 0) {
        g_488fb0 = g_46e800[34];
    } else if (memcmp(g_46e800[0], desc + 4, 16) == 0) {
        g_488fb4 = g_46e800[0];
    } else if (memcmp(g_46e800[33], desc + 4, 16) == 0) {
        g_488fb8 = g_46e800[33];
    } else {
        return 1;
    }
    MRPrintf_45b840(">%s\n", desc + 0x20);
    return 1;
}

/* ---- Variables ---- */
#ifndef FROGGER_PORT
PTR32(u8) g_499200[32];
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u45d3f0.h"
PTR32(u8) g_488fb0 = {
#include "488fb0.h"
};
PTR32(u8) g_488fb4 = {
#include "488fb4.h"
};
PTR32(u8) g_488fb8 = {
#include "488fb8.h"
};
#endif
