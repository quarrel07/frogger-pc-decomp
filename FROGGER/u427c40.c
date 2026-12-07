/* FROGGER.EXE, functions 0x427c40 to 0x427c80. */
#include <stddef.h>
#include "frogger.h"
#pragma intrinsic(abs)

s32 __cdecl Func_446ee0(s32 angle);
extern s8 g_496f40[32];

/* FUNCTION 0x00427c40 */
void WaterInitialiseSinOffsetsTable_427c40(void)
{
    s32 i;
    s32 prev;
    s32 sum;    /* nothing reads it, but the exe adds it up too */
    s8 *p;
    p = g_496f40;
    sum = 0;
    prev = 0;
    i = 0;
    do {
        s32 v;
        s32 d;
        i++;
        p++;
        v = Func_446ee0((i & 0x1f) << 7) >> 9;
        d = v - prev;
        prev = v;
        sum += d;
        p[-1] = (s8)d;
    } while (i < 0x20);
}


extern s16 g_476644;

/* FUNCTION 0x00427c80 */
void __fastcall WaterWibbleVertices_427c80(PTR32(s16) *list, s32 n)
{
    s32 t = (s16)(g_476644 >> 1);
    for (; n != 0; n--) {
        s32 i = t & 0x1f;
        s16 dx;
        s16 dz;
        t++;
        dx = g_496f40[i];
        i += 8;
        dz = g_496f40[i & 0x1f];
        (*list)[0] += dx;
        (*list)[2] += dz;
        list++;
    }
    g_476644++;
}
/* ---- Variables ---- */
#ifndef FROGGER_PORT
s32 g_496f3c;
s8 g_496f40[32];
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u427c40.h"
s16 g_476644 = {
#include "476644.h"
};
#endif
