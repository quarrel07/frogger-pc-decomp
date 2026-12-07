/* FROGGER.EXE, functions 0x43cd10 to 0x43cdf0. */
#include <stddef.h>
#include "frogger.h"
s32 MRSNDPlaySound_44c290(s32 id, s16 *pos, s32 a, s32 b);

s32 MRSNDPlaySound_44c290(s32 id, s16 *pos, s32 a, s32 b);

/* FUNCTION 0x0043cd10 */
void ScriptCBSkyFrogHelicopter_43cd10(void)
{
    MRSNDPlaySound_44c290(0x8d, 0, 0, 0);
}

/* FUNCTION 0x0043cd30 */
void ScriptCBSkyHomingBird_43cd30(void)
{
    MRSNDPlaySound_44c290(0x8b, 0, 0, 0);
}

/* FUNCTION 0x0043cd50 */
void ScriptCBSkyBird1Call_43cd50(void)
{
    MRSNDPlaySound_44c290(0x80, 0, 0, 0);
}

/* FUNCTION 0x0043cd70 */
void ScriptCBSkyBird2Call_43cd70(void)
{
    MRSNDPlaySound_44c290(0x84, 0, 0, 0);
}

/* FUNCTION 0x0043cd90 */
void ScriptCBSkyBird3Call_43cd90(void)
{
    MRSNDPlaySound_44c290(0x86, 0, 0, 0);
}

/* FUNCTION 0x0043cdb0 */
void ScriptCBSkyBird4Call_43cdb0(void)
{
    MRSNDPlaySound_44c290(0x93, 0, 0, 0);
}

typedef struct SUB_43CDD0 {
    u8 pad_00[0x38];
    s32 field_38;
    s32 field_3c;
    s32 field_40;
    s32 field_44;
} SUB_43CDD0;

typedef struct OBJ_43CDD0 {
    u8 pad_00[0x50];
    PTR32(SUB_43CDD0) field_50;
} OBJ_43CDD0;

extern s32 g_47c5bc;

/* FUNCTION 0x0043cdd0 */
void __fastcall ScriptCBSkyHeliumBalloon_43cdd0(OBJ_43CDD0 *o)
{
    o->field_50->field_38 = g_47c5bc;
    o->field_50->field_40 = 0;
    o->field_50->field_44 = 0;
}

/* FUNCTION 0x0043cdf0 */
void ScriptCBSkyBalloon_43cdf0(void)
{
    MRSNDPlaySound_44c290(0x95, 0, 0, 0);
}
/* ---- Variables ---- */
#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u43cd10.h"
u32 g_47e6f0[4] = {
#include "47e6f0.h"
};
u32 g_47e700[8] = {
#include "47e700.h"
};
u32 g_47e720[30] = {
#include "47e720.h"
};
u32 g_47e798[8] = {
#include "47e798.h"
};
u32 g_47e7b8[20] = {
#include "47e7b8.h"
};
u32 g_47e808[10] = {
#include "47e808.h"
};
u32 g_47e830[18] = {
#include "47e830.h"
};
u32 g_47e878[22] = {
#include "47e878.h"
};
u32 g_47e8d0[16] = {
#include "47e8d0.h"
};
u32 g_47e910[24] = {
#include "47e910.h"
};
u32 g_47e970[8] = {
#include "47e970.h"
};
u32 g_47e990[24] = {
#include "47e990.h"
};
u32 g_47e9f0[8] = {
#include "47e9f0.h"
};
u32 g_47ea10[24] = {
#include "47ea10.h"
};
u32 g_47ea70[8] = {
#include "47ea70.h"
};
u32 g_47ea90[24] = {
#include "47ea90.h"
};
u32 g_47eaf0[8] = {
#include "47eaf0.h"
};
u32 g_47eb10[8] = {
#include "47eb10.h"
};
u32 g_47eb30[8] = {
#include "47eb30.h"
};
u32 g_47eb50[8] = {
#include "47eb50.h"
};
u32 g_47eb70[12] = {
#include "47eb70.h"
};
u32 g_47eba0[15] = {
#include "47eba0.h"
};
u32 g_47ebdc[1] = {
#include "47ebdc.h"
};
u32 g_47ebe0[30] = {
#include "47ebe0.h"
};
u32 g_47ec58[14] = {
#include "47ec58.h"
};
u32 g_47ec90[144] = {
#include "47ec90.h"
};
u32 g_47eed0[144] = {
#include "47eed0.h"
};
u32 g_47f110[144] = {
#include "47f110.h"
};
u32 g_47f350[4] = {
#include "47f350.h"
};
u32 g_47f360[4] = {
#include "47f360.h"
};
u32 g_47f370[4] = {
#include "47f370.h"
};
u32 g_47f380[8] = {
#include "47f380.h"
};
u32 g_47f3a0[22] = {
#include "47f3a0.h"
};
u32 g_47f3f8[14] = {
#include "47f3f8.h"
};
u32 g_47f430[8] = {
#include "47f430.h"
};
u32 g_47f450[14] = {
#include "47f450.h"
};
u32 g_47f488[8] = {
#include "47f488.h"
};
u32 g_47f4a8[15] = {
#include "47f4a8.h"
};
#endif
