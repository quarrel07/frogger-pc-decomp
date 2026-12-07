/* FROGGER.EXE, functions 0x427b20 to 0x427bc0. */
#include <stddef.h>
#include "frogger.h"
#pragma intrinsic(abs)
void WriteAxesAsMatrix_427b20(s16 *m, s32 *a, s32 *b, s32 *c);

/* FUNCTION 0x00427b20 */
void WriteAxesAsMatrix_427b20(s16 *m, s32 *a, s32 *b, s32 *c)
{
    m[0] = (s16)a[0];
    m[3] = (s16)a[1];
    m[6] = (s16)a[2];
    m[1] = (s16)b[0];
    m[4] = (s16)b[1];
    m[7] = (s16)b[2];
    m[2] = (s16)c[0];
    m[5] = (s16)c[1];
    m[8] = (s16)c[2];
}

int __cdecl abs(int);

/* FUNCTION 0x00427b70 */
s32 GetWorldYQuadrantFromMatrix_427b70(s16 *p)
{
    if (abs(p[2]) < abs(p[8]))
        return p[8] > 0 ? 0 : 2;
    if (p[2] > 0)
        return 1;
    return 3;
}
void __cdecl Func_4472c0(s32 *a, s32 *b, s32 *out);

void __cdecl Func_447000(s32 *in, s32 *out);
extern s32 g_Game_y_axis_pos_478580[4];

/* FUNCTION 0x00427bc0 */
void ProjectMatrixOntoWorldXZ_427bc0(s16 *p, s16 *m)
{
    s32 v[4];
    s32 w[4];
    v[0] = p[2];
    v[2] = p[8];
    v[1] = 0;
    Func_447000(v, v);
    Func_4472c0(g_Game_y_axis_pos_478580, v, w);
    Func_447000(w, w);
    WriteAxesAsMatrix_427b20(m, w, g_Game_y_axis_pos_478580, v);
}
