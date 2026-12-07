/* FROGGER.EXE, functions 0x45b0d0 to 0x45b6d0. */
#include <stddef.h>
#include "frogger.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct MATRIX {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct QUAT {
    s16 c, x, y, z;
} QUAT;

typedef struct SVECTOR {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct QUATB {
    s8 c, x, y, z;
} QUATB;

extern PTR32(s16) g_499280;
extern s16 g_488fa8[];

s32 Func_446f60(u32 v);
s32 Func_446ee0(s32 angle);
s32 Func_446f00(s32 angle);
void MRQuaternionBToMatrix_45b5d0(QUATB *q, MATRIX *m);
void MRNormaliseQuaternion_45b1d0(SVECTOR *in, SVECTOR *out, u16 tol);
void MRInterpolateQuaternions_45b270(s16 *a, s16 *b, s16 *out, u16 t);
void MRMatrixToQuaternionB_45b6d0(MATRIX *m, s8 *q);

/* Quaternion to matrix. */
/* FUNCTION 0x0045b0d0 */
void MRQuaternionToMatrix_45b0d0(QUAT *q, MATRIX *m)
{
    s32 xs;
    s32 ys;
    s32 zs;
    s32 xx;
    s32 wx;
    s32 wy;
    s32 wz;
    s32 xy;
    s32 xz;
    s32 yy;
    s32 yz;
    s32 zz;

    xs = q->x << 1;
    ys = q->y << 1;
    zs = q->z << 1;
    wx = q->c * xs;
    wy = q->c * ys;
    wz = q->c * zs;
    xx = q->x * xs;
    xy = q->x * ys;
    xz = q->x * zs;
    yy = q->y * ys;
    yz = q->y * zs;
    zz = q->z * zs;
    m->m[0][0] = 0x1000 - (s16)((yy + zz) >> 12);
    m->m[0][1] = (s16)((xy + wz) >> 12);
    m->m[0][2] = (s16)((xz - wy) >> 12);
    m->m[1][0] = (s16)((xy - wz) >> 12);
    m->m[1][1] = 0x1000 - (s16)((zz + xx) >> 12);
    m->m[1][2] = (s16)((yz + wx) >> 12);
    m->m[2][0] = (s16)((xz + wy) >> 12);
    m->m[2][1] = (s16)((yz - wx) >> 12);
    m->m[2][2] = 0x1000 - (s16)((yy + xx) >> 12);
}

/* FUNCTION 0x0045b1d0 */
void MRNormaliseQuaternion_45b1d0(SVECTOR *in, SVECTOR *out, u16 tol)
{
    s32 len;

    len = Func_446f60(in->vy * in->vy + in->vz * in->vz + in->pad * in->pad + in->vx * in->vx);
    len = MIN(MAX(0x1000 - tol, len), tol + 0x1000);
    len = 0x1000000 / len;
    out->vx = (s16)(in->vx * len >> 12);
    out->vy = (s16)(in->vy * len >> 12);
    out->vz = (s16)(in->vz * len >> 12);
    out->pad = (s16)(in->pad * len >> 12);
}

#ifndef FROGGER_PORT   /* the game never calls it */
extern s16 g_488fa0[];

/* Matrix to quaternion, as 0x45b6d0 but with 16-bit results. */
/* v3.0e (very likely): its table (0x488fa0) is still there, and nothing uses it (config/dropped.tsv). */
/* DROPPED, from the press build of July 21, 1997: 0x00441af0 */
void MatrixToQuaternion(MATRIX *m, s16 *q)
{
    s32 tr;
    s32 s;
    s16 i;
    s16 j;
    s16 k;

    tr = m->m[0][0] + m->m[1][1] + m->m[2][2];
    if (tr > 0) {
        s = Func_446f60((tr + 0x1000) << 12);
        q[0] = (s16)(s >> 1);
        q[1] = (s16)(((m->m[1][2] - m->m[2][1]) << 11) / s);
        q[2] = (s16)(((m->m[2][0] - m->m[0][2]) << 11) / s);
        q[3] = (s16)(((m->m[0][1] - m->m[1][0]) << 11) / s);
        return;
    }
    i = 0;
    if (m->m[1][1] > m->m[0][0])
        i = 1;
    if (m->m[i][i] < m->m[2][2])
        i = 2;
    j = g_488fa0[i];
    k = g_488fa0[j];
    s = Func_446f60((m->m[i][i] - m->m[j][j] - m->m[k][k] + 0x1000) << 12);
    q[i + 1] = (s16)(s >> 1);
    q[0] = (s16)(((m->m[j][k] - m->m[k][j]) << 11) / s);
    q[j + 1] = (s16)(((m->m[i][j] + m->m[j][i]) << 11) / s);
    q[k + 1] = (s16)(((m->m[i][k] + m->m[k][i]) << 11) / s);
}
#endif

/* Unused names: they keep the next functions identical. */
typedef char pad_45b270_0[1], pad_45b270_1[1], pad_45b270_2[1];

/* Spherical interpolation between two quaternions. */

/* FUNCTION 0x0045b270 */
void MRInterpolateQuaternions_45b270(s16 *a, s16 *b, s16 *out, u16 t)
{
    s32 neg;
    s16 c;
    s32 cc;
    s32 th;
    s32 sn;
    s16 sth;

    if (t == 0) {
        out[0] = a[0];
        out[1] = a[1];
        out[2] = a[2];
        out[3] = a[3];
        return;
    }
    c = (s16)((b[0] * a[0] + b[2] * a[2] + b[1] * a[1] + b[3] * a[3]) >> 12);
    neg = 0;
    if (c < 0) {
        neg = 1;
        c = -c;
    }
    if (0x1000 - c > 1) {
        cc = c < 0x1000 ? c : 0x1000;
        cc = cc > -0x1000 ? cc : -0x1000;
        th = g_499280[cc + 0x1000];
        sth = (s16)Func_446ee0(th);
        th = (s32)(t * th) >> 12;
        sn = Func_446ee0(th) << 12;
        t = (u16)(sn / sth);
        c = (s16)Func_446f00(th) - (s16)((s16)t * cc >> 12);
    } else {
        c = 0x1000 - t;
    }
    if (neg == 1)
        t = -t;
    out[0] = (s16)((b[0] * (s16)t + a[0] * c) >> 12);
    out[1] = (s16)((b[1] * (s16)t + a[1] * c) >> 12);
    out[2] = (s16)((b[2] * (s16)t + a[2] * c) >> 12);
    out[3] = (s16)((b[3] * (s16)t + a[3] * c) >> 12);
}

/* Unused names: they keep the next functions identical. */
typedef char pad_45b410_0[1], pad_45b410_1[1];

/* Interpolates between two byte quaternions and builds the rotation matrix. */
/* FUNCTION 0x0045b410 */
void MRInterpolateQuaternionsBToMatrix_45b410(QUATB *a, QUATB *b, MATRIX *m, u16 t)
{
    s16 c;
    s32 neg;
    s32 cc;
    u32 th;
    s32 sn;
    s16 sth;
    QUAT q;

    if (t == 0) {
        MRQuaternionBToMatrix_45b5d0(a, m);
        return;
    }
    c = b->c * a->c + b->y * a->y + b->z * a->z + b->x * a->x;
    neg = 0;
    if (c < 0) {
        neg = 1;
        c = -c;
    }
    if (0x1000 - c > 1) {
        c = c < 0x1000 ? c : 0x1000;
        c = c > -0x1000 ? c : -0x1000;
        cc = c;
        th = g_499280[cc + 0x1000];
        sth = (s16)Func_446ee0(th);
        th = (s32)(t * th) >> 12;
        sn = Func_446ee0(th) << 12;
        t = (u16)(sn / sth);
        c = (s16)Func_446f00(th) - (s16)((s16)t * cc >> 12);
    } else {
        c = 0x1000 - t;
    }
    if (neg == 1)
        t = -t;
    q.c = (s16)((b->c * (s16)t + a->c * c) >> 6);
    q.x = (s16)((b->x * (s16)t + a->x * c) >> 6);
    q.y = (s16)((b->y * (s16)t + a->y * c) >> 6);
    q.z = (s16)((b->z * (s16)t + a->z * c) >> 6);
    if (t != 0)
        MRNormaliseQuaternion_45b1d0((SVECTOR *)&q, (SVECTOR *)&q, 0x20);
    MRQuaternionToMatrix_45b0d0(&q, m);
}

/* Unused names: they keep the next functions identical. */
typedef char pad_45b5d0_0[1], pad_45b5d0_1[1], pad_45b5d0_2[1], pad_45b5d0_3[1], pad_45b5d0_4[1], pad_45b5d0_5[1], pad_45b5d0_6[1], pad_45b5d0_7[1];

/* Byte quaternion to matrix. */
/* FUNCTION 0x0045b5d0 */
void MRQuaternionBToMatrix_45b5d0(QUATB *q, MATRIX *m)
{
    s32 xs;
    s32 ys;
    s32 zs;
    s32 xx;
    s32 wx;
    s32 wy;
    s32 wz;
    s32 xy;
    s32 xz;
    s32 yy;
    s32 yz;
    s32 zz;

    xs = q->x << 1;
    ys = q->y << 1;
    zs = q->z << 1;
    wx = q->c * xs;
    wy = q->c * ys;
    wz = q->c * zs;
    xx = q->x * xs;
    xy = q->x * ys;
    xz = q->x * zs;
    yy = q->y * ys;
    yz = q->y * zs;
    zz = q->z * zs;
    m->m[0][0] = 0x1000 - (yy + zz);
    m->m[0][1] = xy + wz;
    m->m[0][2] = xz - wy;
    m->m[1][0] = xy - wz;
    m->m[1][1] = 0x1000 - (zz + xx);
    m->m[1][2] = yz + wx;
    m->m[2][0] = xz + wy;
    m->m[2][1] = yz - wx;
    m->m[2][2] = 0x1000 - (yy + xx);
}

/* FUNCTION 0x0045b6d0 */
void MRMatrixToQuaternionB_45b6d0(MATRIX *m, s8 *q)
{
    s32 tr;
    s32 s;
    s16 i;
    s16 j;
    s16 k;

    tr = m->m[0][0] + m->m[1][1] + m->m[2][2];
    if (tr > 0) {
        s = Func_446f60((tr + 0x1000) << 12);
        q[0] = (s8)(s >> 7);
        q[1] = (s8)(((m->m[1][2] - m->m[2][1]) << 5) / s);
        q[2] = (s8)(((m->m[2][0] - m->m[0][2]) << 5) / s);
        q[3] = (s8)(((m->m[0][1] - m->m[1][0]) << 5) / s);
        return;
    }
    i = 0;
    if (m->m[1][1] > m->m[0][0])
        i = 1;
    if (m->m[i][i] < m->m[2][2])
        i = 2;
    j = g_488fa8[i];
    k = g_488fa8[j];
    s = Func_446f60((m->m[i][i] - m->m[j][j] - m->m[k][k] + 0x1000) << 12);
    q[i + 1] = (s8)(s >> 7);
    q[0] = (s8)(((m->m[j][k] - m->m[k][j]) << 5) / s);
    q[j + 1] = (s8)(((m->m[i][j] + m->m[j][i]) << 5) / s);
    q[k + 1] = (s8)(((m->m[i][k] + m->m[k][i]) << 5) / s);
}

/* ---- Variables ---- */
#ifndef FROGGER_PORT
PTR32(s16) g_499280;
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u45b0d0.h"
s16 g_488fa0[4] = {
#include "488fa0.h"
};
s16 g_488fa8[4] = {
#include "488fa8.h"
};
#endif
