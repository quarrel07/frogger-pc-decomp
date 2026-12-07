/* FROGGER.EXE, functions 0x437120 to 0x437200. */
#include <stddef.h>
#include <string.h>
#include "frogger.h"

void MRProcessVLO_45a8c0(s32 a, void *b);

/* FUNCTION 0x00437120 */
s32 Func_437120(s32 a, void *b)
{
    MRProcessVLO_45a8c0(a, b);
    return 1;
}

void MRResolveMOF_44ec50(u16 *p);
void MRResolveMOFTextures_44ec70(u16 *p);
void MRPatchMOFTranslucency_44ec90(u16 *p, s32 b);

/* FUNCTION 0x00437140 */
s32 Func_437140(s32 a, u16 *p)
{
    MRResolveMOF_44ec50(p);
    MRResolveMOFTextures_44ec70(p);
    MRPatchMOFTranslucency_44ec90(p, 1);
    return 1;
}

extern s32 g_Map_mof_index_48d330;
extern PTR32(char) g_Map_mof_ptrs_48d030[];

/* FUNCTION 0x00437170 */
s32 Func_437170(s32 a, char *name)
{
    if (name[0] == 'D' && name[1] == 'U' && name[2] == 'M') {
        g_Map_mof_ptrs_48d030[g_Map_mof_index_48d330++] = NULL;
        return 1;
    }
    MRResolveMOF_44ec50((u16 *)name);
    MRResolveMOFTextures_44ec70((u16 *)name);
    MRPatchMOFTranslucency_44ec90((u16 *)name, 1);
    g_Map_mof_ptrs_48d030[g_Map_mof_index_48d330++] = name;
    return 1;
}

void Func_45a880(s32 a);

/* FUNCTION 0x004371e0 */
s32 Func_4371e0(s32 a, u8 *p)
{
    Func_45a880((s32)ADDR32((p + 0x18)));
    return 1;
}

/* FUNCTION 0x00437200 */
s32 MRGetAsyncStatus_437200(s32 anim)
{
    return 0;
}
