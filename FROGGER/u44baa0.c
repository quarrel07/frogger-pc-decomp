/* FROGGER.EXE, functions 0x44baa0 to 0x44bd20. */
#include <stddef.h>
#include "frogger.h"

/* Short vector, 8 bytes. */
typedef struct SVEC_44B {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVEC_44B;

typedef struct VEC4_44B {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VEC4_44B;

void Func_447000(VEC4_44B *v, s32 *out);

void MRCalculateSplineBezierMatrix_44baa0(SVEC_44B *p, s32 *c);

/* Unused names: they keep the next functions identical. */
typedef char pad_44baa0_0[1], pad_44baa0_1[1], pad_44baa0_2[1], pad_44baa0_3[1], pad_44baa0_4[1], pad_44baa0_5[1], pad_44baa0_6[1], pad_44baa0_7[1], pad_44baa0_8[1], pad_44baa0_9[1], pad_44baa0_10[1], pad_44baa0_11[1], pad_44baa0_12[1], pad_44baa0_13[1], pad_44baa0_14[1], pad_44baa0_15[1], pad_44baa0_16[1], pad_44baa0_17[1], pad_44baa0_18[1], pad_44baa0_19[1], pad_44baa0_20[1], pad_44baa0_21[1], pad_44baa0_22[1], pad_44baa0_23[1], pad_44baa0_24[1], pad_44baa0_25[1];

/* FUNCTION 0x0044baa0 */
void MRCalculateSplineBezierMatrix_44baa0(SVEC_44B *p, s32 *c)
{
    SVEC_44B v0;
    SVEC_44B v1;
    SVEC_44B v2;
    SVEC_44B v3;

    v0.vx = p[0].vx >> 3;
    v0.vy = p[0].vy >> 3;
    v0.vz = p[0].vz >> 3;
    v1.vx = (p[1].vx >> 3) * 3;
    v1.vy = (p[1].vy >> 3) * 3;
    v1.vz = (p[1].vz >> 3) * 3;
    v2.vx = (p[2].vx >> 3) * 3;
    v2.vy = (p[2].vy >> 3) * 3;
    v2.vz = (p[2].vz >> 3) * 3;
    v3.vx = p[3].vx >> 3;
    v3.vy = p[3].vy >> 3;
    v3.vz = p[3].vz >> 3;

    c[0] = v3.vx - v2.vx - v0.vx + v1.vx;
    c[1] = v3.vy - v2.vy - v0.vy + v1.vy;
    c[2] = v3.vz - v2.vz - v0.vz + v1.vz;
    c[9] = v0.vx;
    c[10] = v0.vy;
    c[11] = v0.vz;
    v0.vx *= 3;
    v0.vy *= 3;
    v0.vz *= 3;
    c[3] = v0.vx - v1.vx * 2 + v2.vx;
    c[4] = v0.vy - v1.vy * 2 + v2.vy;
    c[5] = v0.vz - v1.vz * 2 + v2.vz;
    c[6] = v1.vx - v0.vx;
    c[7] = v1.vy - v0.vy;
    c[8] = v1.vz - v0.vz;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_44bc70_0[1], pad_44bc70_1[1], pad_44bc70_2[1], pad_44bc70_3[1], pad_44bc70_4[1], pad_44bc70_5[1], pad_44bc70_6[1], pad_44bc70_7[1], pad_44bc70_8[1], pad_44bc70_9[1];

/* FUNCTION 0x0044bc70 */
void MRCalculateSplinePoint_44bc70(s32 *c, s32 t, s16 *out)
{
    int unused_44bc70_0, unused_44bc70_1, unused_44bc70_2, unused_44bc70_3, unused_44bc70_4, unused_44bc70_5, unused_44bc70_6, unused_44bc70_7, unused_44bc70_8, unused_44bc70_9, unused_44bc70_10, unused_44bc70_11, unused_44bc70_12;
    s32 t2 = t * t >> 3;
    s32 t3 = t * t2 >> 11;

    out[0] = (c[0] * t3 >> 16) + (c[3] * t2 >> 16) + (c[6] * t >> 8) + c[9] * 8;
    out[1] = (c[1] * t3 >> 16) + (c[4] * t2 >> 16) + (c[7] * t >> 8) + c[10] * 8;
    out[2] = (c[2] * t3 >> 16) + (c[5] * t2 >> 16) + (c[8] * t >> 8) + c[11] * 8;
    /* needs a readable rewrite: the 13 unused locals set the register order */
}

/* FUNCTION 0x0044bd20 */
void MRCalculateSplineTangentNormalised_44bd20(s32 *c, s32 t, s32 *out)
{
    VEC4_44B v;
    s32 t2 = t * t * 3 >> 3;

    v.vx = ((c[3] * t >> 7) + (c[0] * t2 >> 16) + c[6] * 8) >> 4;
    v.vy = ((c[4] * t >> 7) + (c[1] * t2 >> 16) + c[7] * 8) >> 4;
    v.vz = ((c[5] * t >> 7) + (c[2] * t2 >> 16) + c[8] * 8) >> 4;
    Func_447000(&v, out);
}
