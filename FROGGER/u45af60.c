/* FROGGER.EXE, functions 0x45af60 to 0x45b040. */
#include <stddef.h>
#include "frogger.h"

typedef struct MATRIX {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

s32 Func_446f60(u32 v);


/* Unused names: they keep the next functions identical. */
typedef char pad_45af60_0[1];
/* FUNCTION 0x0045af60 */
void MRGenerateYXMatrixFromZColumn_45af60(MATRIX *m)
{
    s16 y;
    s32 x;
    s32 z;
    s32 len;

    z = m->m[2][2];
    y = m->m[1][2];
    x = m->m[0][2];
    len = Func_446f60(z * z + x * x);
    if (len != 0) {
        m->m[0][0] = (s16)((z << 18) / len >> 6);
        m->m[0][1] = (s16)(-((y * x << 6) / len) >> 6);
        m->m[1][0] = 0;
        m->m[1][1] = (s16)len;
        m->m[2][0] = (s16)(-((x << 18) / len) >> 6);
        m->m[2][1] = (s16)(-((z * y << 6) / len) >> 6);
        return;
    }
    if (y > 0) {
        m->m[0][1] = -0x1000;
        m->m[2][0] = 0x1000;
        m->m[0][0] = 0;
        m->m[1][0] = 0;
        m->m[1][1] = 0;
        m->m[2][1] = 0;
        return;
    }
    m->m[0][1] = 0x1000;
    m->m[2][0] = -0x1000;
    m->m[0][0] = 0;
    m->m[1][0] = 0;
    m->m[1][1] = 0;
    m->m[2][1] = 0;
}

typedef struct VECTOR {
    s32 vx, vy, vz, pad;
} VECTOR;


void Func_4472c0(VECTOR *a, VECTOR *b, VECTOR *out);
void Func_447000(VECTOR *in, VECTOR *out);

/* FUNCTION 0x0045b040 */
void MRGenerateMatrixFromZAxisAndZYPlane_45b040(MATRIX *m, VECTOR *z, VECTOR *y)
{
    VECTOR x;
    VECTOR y2;

    Func_4472c0(y, z, &x);
    m->m[0][2] = (s16)z->vx;
    m->m[1][2] = (s16)z->vy;
    m->m[2][2] = (s16)z->vz;
    Func_447000(&x, &x);
    Func_4472c0(z, &x, &y2);
    m->m[0][0] = (s16)x.vx;
    m->m[1][0] = (s16)x.vy;
    m->m[2][0] = (s16)x.vz;
    m->m[0][1] = (s16)y2.vx;
    m->m[1][1] = (s16)y2.vy;
    m->m[2][1] = (s16)y2.vz;
}
