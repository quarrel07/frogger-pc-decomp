/* FROGGER.EXE, functions 0x455250 to 0x456ba0. */
#include <stddef.h>
#include "frogger.h"

/* PSX-style vector. */
typedef struct VEC {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VEC;

typedef struct SVEC {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVEC;

typedef struct MAT33 {
    s16 m[3][3];
} MAT33;

#ifdef FROGGER_PORT   /* the definition's parameter types */
struct MATRIX_; struct VECTOR_;
void Func_447400(struct MATRIX_ *m, void *in, struct VECTOR_ *out);
#else
void Func_447400(MAT33 *m, SVEC *in, VEC *out);
#endif
#ifdef FROGGER_PORT   /* the definition's parameter types */
struct VECTOR_;
void Func_447000(struct VECTOR_ *in, struct VECTOR_ *out);
#else
void Func_447000(VEC *in, VEC *out);
#endif

typedef struct MATRIX_ {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX_;
typedef struct VECTOR_ {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR_;
extern PTR32(u8) g_488720;
void Func_447400(MATRIX_ *m, void *in, VECTOR_ *out);
void Func_447c70(void *a, MATRIX_ *b, MATRIX_ *out);
extern MATRIX_ g_4ab600;
void Func_447000(VECTOR_ *in, VECTOR_ *out);

extern PTR32(MATRIX_) g_499dc0;
extern MATRIX_ g_499dd0;
extern SVEC g_499df0;
void Func_447660(SVEC *in, s32 *out);
void Func_447860(MATRIX_ *in, MATRIX_ *out);
s32 MRCheckCollPrimWithWorldPoint_455250(u16 *hb, SVEC *pos, MATRIX_ *m, u8 *obj);

extern PTR32(MATRIX_) g_499df8;
int abs(int n);
s32 Func_446f60(s32 x);
void Func_447030(VECTOR_ *in, SVEC *out);

extern u8 g_4ab710[];

void Func_447480(MATRIX_ *m, SVEC *in, SVEC *out);

s32 MRCheckBoundingBoxWithWorldPoint_456520(s16 *box, s16 *pos, MATRIX_ *m, u8 *obj);
s32 MRCollisionCheck_456ba0(u8 *o, u32 f1, u32 f2, s32 arg);

/* Unused names: they keep the next functions identical. */
typedef char pad_455250_0[1], pad_455250_1[1], pad_455250_2[1], pad_455250_3[1];

/* FUNCTION 0x00455250 */
s32 MRCheckCollPrimWithWorldPoint_455250(u16 *hbox, SVEC *pos, MATRIX_ *m, u8 *obj)
{
    s32 b;
    u32 ky;
    MATRIX_ save;
    u32 kz;
    s32 dot;
    s32 v[4];
    u32 hx;
    s32 dd;
    s32 d[4];
    s32 c;
    s32 w[4];
    s32 r[4];
    s32 a;
    MATRIX_ *m2;
    u16 h;
    s32 *pd;
    s32 f;
    s32 axis;
    s32 *pv;
    s32 root;
    s32 hy;
    s32 t;
    u32 kx;
    s32 k;
    SVEC sv;

    if (hbox[1] & 0x100)
        return 0;
    if (!m) {
        if (!(hbox[1] & 1))
            m = *(PTR32(MATRIX_) *)(hbox + 2) + 3;
        else
            m = *(PTR32(MATRIX_) *)(hbox + 2);
    }
    if (hbox[0] == 4) {
        if (m != g_499dc0) {
            g_499dc0 = m;
            Func_447860(m, &g_499dd0);
        }
    } else if (m != g_499dc0 || *(PTR32(MATRIX_) *)(hbox + 0x10) != g_499df8) {
        g_499dc0 = m;
        m2 = *(PTR32(MATRIX_) *)(hbox + 0x10);
        g_499df8 = m2;
        if (m2) {
            Func_447c70(m, m2, &g_4ab600);
            Func_447860(&g_4ab600, &g_499dd0);
        } else {
            Func_447860(m, &g_499dd0);
        }
    }
    Func_447400(g_499dc0, hbox + 6, (VECTOR_ *)v);
    g_499df0.vx = pos->vx - (s16)g_499dc0->t[0] - (s16)v[0];
    g_499df0.vy = pos->vy - (s16)g_499dc0->t[1] - (s16)v[1];
    g_499df0.vz = pos->vz - (s16)g_499dc0->t[2] - (s16)v[2];
    *(u32 *)(g_488720 + 0x0) = *(u32 *)&g_499dd0.m[0][0];
    *(u32 *)(g_488720 + 0x4) = *(u32 *)&g_499dd0.m[0][2];
    *(u32 *)(g_488720 + 0x8) = *(u32 *)&g_499dd0.m[1][1];
    *(u32 *)(g_488720 + 0xc) = *(u32 *)&g_499dd0.m[2][0];
    *(u32 *)(g_488720 + 0x10) = *(u32 *)&g_499dd0.m[2][2];
    Func_447660(&g_499df0, v);

    switch (hbox[0]) {
    case 0:
        /* Box. */
        if (hbox[0xc] <= abs(v[0]) || hbox[0xd] <= abs(v[1]) || hbox[0xe] <= abs(v[2]))
            return 0;
        if (obj && (*(u32 *)(obj + 0x60) & 0x1000000)) {
            if (!(*(s16 *)(obj + 0x68) | *(s16 *)(obj + 0x66) | *(s16 *)(obj + 0x64)))
                break;
            Func_447660((SVEC *)(obj + 0x64), d);
            v[0] -= d[0];
            v[1] -= d[1];
            v[2] -= d[2];
            Func_447860(&g_499dd0, &save);
            a = hbox[0xc];
            w[0] = -a;
            hy = hbox[0xd];
            w[1] = -hy;
            c = hbox[0xe];
            w[2] = -c;
            if ((!(hbox[1] & 8) && d[0] < 0 && v[0] - w[0] >= 0 && -d[0] > v[0] - w[0]) ||
                (d[0] > 0 && v[0] - w[0] <= 0 && -d[0] < v[0] - w[0])) {
                f = ((w[0] - v[0]) << 12) / d[0];
                if (abs(((f * d[1]) >> 12) + v[1]) < hy &&
                    abs(((f * d[2]) >> 12) + v[2]) < c) {
                    b = 1;
                    axis = 0;
                    goto hit;
                }
            }
            if ((!(hbox[1] & 0x20) && d[1] < 0 && v[1] - w[1] >= 0 && -d[1] > v[1] - w[1]) ||
                (d[1] > 0 && v[1] - w[1] <= 0 && -d[1] < v[1] - w[1])) {
                f = ((w[1] - v[1]) << 12) / d[1];
                if (abs(((f * d[0]) >> 12) + v[0]) <= a &&
                    abs(((f * d[2]) >> 12) + v[2]) <= c) {
                    axis = 1;
                    b = 1;
                    goto hit;
                }
            }
            if ((!(hbox[1] & 0x80) && d[2] < 0 && v[2] - w[2] >= 0 && -d[2] > v[2] - w[2]) ||
                (d[2] > 0 && v[2] - w[2] <= 0 && -d[2] < v[2] - w[2])) {
                f = ((w[2] - v[2]) << 12) / d[2];
                if (abs(((f * d[0]) >> 12) + v[0]) < a &&
                    abs(((f * d[1]) >> 12) + v[1]) < hy) {
                    b = 1;
                    axis = 2;
                    goto hit;
                }
            }
            w[0] = a;
            w[1] = hy;
            w[2] = c;
            if ((!(hbox[1] & 4) && d[0] > 0 && w[0] - v[0] >= 0 && d[0] > w[0] - v[0]) ||
                (d[0] < 0 && w[0] - v[0] <= 0 && d[0] < w[0] - v[0])) {
                f = ((w[0] - v[0]) << 12) / d[0];
                if (abs(((f * d[1]) >> 12) + v[1]) < hy &&
                    abs(((f * d[2]) >> 12) + v[2]) < c) {
                    axis = 0;
                    b = 0;
                    goto hit;
                }
            }
            if ((!(hbox[1] & 0x10) && d[1] > 0 && w[1] - v[1] >= 0 && d[1] > w[1] - v[1]) ||
                (d[1] < 0 && w[1] - v[1] <= 0 && d[1] < w[1] - v[1])) {
                f = ((w[1] - v[1]) << 12) / d[1];
                if (abs(((f * d[0]) >> 12) + v[0]) < a &&
                    abs(((f * d[2]) >> 12) + v[2]) < c) {
                    axis = 1;
                    b = 0;
                    goto hit;
                }
            }
            if ((!(hbox[1] & 0x40) && d[2] > 0 && w[2] - v[2] >= 0 && d[2] > w[2] - v[2]) ||
                (d[2] < 0 && w[2] - v[2] <= 0 && d[2] < w[2] - v[2])) {
                f = ((w[2] - v[2]) << 12) / d[2];
                if (abs(((f * d[0]) >> 12) + v[0]) < a &&
                    abs(((f * d[1]) >> 12) + v[1]) < hy) {
                    axis = 2;
                    b = 0;
                    goto hit;
                }
            }
            break;
        hit:
            *(s16 *)(obj + 0x36) = axis * 2 + 8 - b;
            if (*(u32 *)(obj + 0x60) & 0x2000000) {
                sv.vx = ((f * d[0]) >> 12) + v[0];
                sv.vy = ((f * d[1]) >> 12) + v[1];
                sv.vz = ((f * d[2]) >> 12) + v[2];
                *(u32 *)(g_488720 + 0x0) = *(u32 *)&save.m[0][0];
                *(u32 *)(g_488720 + 0x4) = *(u32 *)&save.m[0][2];
                *(u32 *)(g_488720 + 0x8) = *(u32 *)&save.m[1][1];
                *(u32 *)(g_488720 + 0xc) = *(u32 *)&save.m[2][0];
                *(u32 *)(g_488720 + 0x10) = *(u32 *)&save.m[2][2];
                Func_447660(&sv, w);
                *(s16 *)(obj + 0x38) = pos->vx - g_499df0.vx + w[0];
                *(s16 *)(obj + 0x3a) = pos->vy - g_499df0.vy + w[1];
                *(s16 *)(obj + 0x3c) = pos->vz - g_499df0.vz + w[2];
            }
            if (*(u32 *)(obj + 0x60) & 0x4000000) {
                d[axis] = -d[axis];
                v[0] = 0;
                v[1] = 0;
                v[2] = 0;
                v[axis] = 0x1000 - b * 0x2000;
                *(u32 *)(g_488720 + 0x0) = *(u32 *)&save.m[0][0];
                *(u32 *)(g_488720 + 0x4) = *(u32 *)&save.m[0][2];
                *(u32 *)(g_488720 + 0x8) = *(u32 *)&save.m[1][1];
                *(u32 *)(g_488720 + 0xc) = *(u32 *)&save.m[2][0];
                *(u32 *)(g_488720 + 0x10) = *(u32 *)&save.m[2][2];
                sv.vx = d[0];
                sv.vy = d[1];
                sv.vz = d[2];
                Func_447660(&sv, (s32 *)(obj + 0x40));
                sv.vx = v[0];
                sv.vy = v[1];
                sv.vz = v[2];
                Func_447660(&sv, (s32 *)(obj + 0x50));
            }
        }
        return 1;
    case 1:
    case 2:
    case 3:
        /* Cylinder along axis hbox[0] - 1. */
        pv = &v[hbox[0] - 1];
        t = *pv;
        *pv = 0;
        h = hbox[hbox[0] + 0xb];
        if (v[2] * v[2] + v[1] * v[1] + v[0] * v[0] < *(s32 *)(hbox + 10) && abs(t) < (c = h)) {
            if (obj && (*(u32 *)(obj + 0x60) & 0x1000000)) {
                if (!(*(s16 *)(obj + 0x68) | *(s16 *)(obj + 0x64) | *(s16 *)(obj + 0x66)))
                    break;
                Func_447660((SVEC *)(obj + 0x64), d);
                Func_447660(&g_499df0, v);
                v[0] -= d[0];
                v[1] -= d[1];
                v[2] -= d[2];
                Func_447860(&g_499dd0, &save);
                pd = &d[hbox[0] - 1];
                dd = *pd;
                t = *pv;
                *pv = 0;
                if ((!(hbox[1] & 8) && dd < 0 && c + t >= 0 && -dd > c + t) ||
                    (dd > 0 && c + t <= 0 && -dd < c + t) ||
                    (!(hbox[1] & 4) && dd > 0 && c - t >= 0 && c - t < dd) ||
                    (dd < 0 && c - t <= 0 && dd < c - t)) {
                    if (t > 0)
                        f = ((c - t) << 12) / dd;
                    else
                        f = -(((t + c) << 12) / dd);
                    *pd = 0;
                    ky = (f * d[1]) >> 12;
                    a = ky + v[1];
                    kz = (f * d[2]) >> 12;
                    b = kz + v[2];
                    kx = (f * d[0]) >> 12;
                    dot = kx + v[0];
                    if (a * a + b * b + dot * dot < *(s32 *)(hbox + 10)) {
                        if (t > 0)
                            c = 0;
                        else
                            c = 1;
                        /* The original stores f here, not the side flag. */
                        *(s16 *)(obj + 0x36) = f + hbox[0] * 2;
                        if (*(u32 *)(obj + 0x60) & 0x2000000) {
                            sv.vx = v[0] + (s32)kx;
                            sv.vy = v[1] + (s32)ky;
                            sv.vz = v[2] + (s32)kz;
                            (&sv.vx)[hbox[0] - 1] = (1 - c * 2) * h;
                            Func_447400(&save, &sv, (VECTOR_ *)w);
                            *(s16 *)(obj + 0x38) = pos->vx - g_499df0.vx + w[0];
                            *(s16 *)(obj + 0x3a) = pos->vy - g_499df0.vy + w[1];
                            *(s16 *)(obj + 0x3c) = pos->vz - g_499df0.vz + w[2];
                        }
                        if (!(*(u32 *)(obj + 0x60) & 0x4000000))
                            break;
                        v[0] = 0;
                        v[1] = 0;
                        v[2] = 0;
                        v[hbox[0] - 1] = 0x1000 - c * 0x2000;
                        *pd = -dd;
                        goto normals;
                    }
                }
                if (hbox[1] & 0x10)
                    break;
                *(s16 *)(obj + 0x36) = 1;
                if (*(u32 *)(obj + 0x60) & 0x6000000) {
                    sv.vx = *(s16 *)(obj + 0x64) - g_499df0.vx;
                    sv.vy = *(s16 *)(obj + 0x66) - g_499df0.vy;
                    sv.vz = *(s16 *)(obj + 0x68) - g_499df0.vz;
                    *(u32 *)(g_488720 + 0x0) = *(u32 *)&g_499dd0.m[0][0];
                    *(u32 *)(g_488720 + 0x4) = *(u32 *)&g_499dd0.m[0][2];
                    *(u32 *)(g_488720 + 0x8) = *(u32 *)&g_499dd0.m[1][1];
                    *(u32 *)(g_488720 + 0xc) = *(u32 *)&g_499dd0.m[2][0];
                    *(u32 *)(g_488720 + 0x10) = *(u32 *)&g_499dd0.m[2][2];
                    Func_447660(&sv, d);
                    c = *pd;
                    *pd = 0;
                    a = d[1] * d[1] + d[2] * d[2] + d[0] * d[0];
                    if (a < *(s32 *)(hbox + 10))
                        break;
                    Func_447660((SVEC *)(obj + 0x64), w);
                    w[hbox[0] - 1] = 0;
                    b = w[0] * w[0] + w[1] * w[1] + w[2] * w[2];
                    Func_447000((VECTOR_ *)w, (VECTOR_ *)w);
                    dot = w[1] * d[1] + w[2] * d[2] + w[0] * d[0];
                    dot >>= 10;
                    t = (dot * dot) >> 4;
                    dot >>= 2;
                    t = Func_446f60(*(s32 *)(hbox + 10) - a + t);
                    Func_447660((SVEC *)(obj + 0x64), w);
                    b = Func_446f60(b);
                    *pd = c;
                    dot -= t;
                    sv.vx = w[0] * dot / b - d[0];
                    sv.vy = w[1] * dot / b - d[1];
                    sv.vz = w[2] * dot / b - d[2];
                    if (*(u32 *)(obj + 0x60) & 0x4000000) {
                        v[0] = sv.vx;
                        v[1] = sv.vy;
                        v[2] = sv.vz;
                        *pv = 0;
                        Func_447000((VECTOR_ *)v, (VECTOR_ *)v);
                        Func_447400(&g_499dd0, obj + 0x64, (VECTOR_ *)d);
                        k = (d[1] * v[1] + d[2] * v[2] + d[0] * v[0]) >> 11;
                        d[0] -= (k * v[0]) >> 12;
                        d[1] -= (k * v[1]) >> 12;
                        d[2] -= (k * v[2]) >> 12;
                    }
                    if (*(u32 *)(obj + 0x60) & 0x2000000) {
                        *(u32 *)(g_488720 + 0x0) = *(u32 *)&save.m[0][0];
                        *(u32 *)(g_488720 + 0x4) = *(u32 *)&save.m[0][2];
                        *(u32 *)(g_488720 + 0x8) = *(u32 *)&save.m[1][1];
                        *(u32 *)(g_488720 + 0xc) = *(u32 *)&save.m[2][0];
                        *(u32 *)(g_488720 + 0x10) = *(u32 *)&save.m[2][2];
                        Func_447660(&sv, r);
                        *(s16 *)(obj + 0x38) = pos->vx - g_499df0.vx + r[0];
                        *(s16 *)(obj + 0x3a) = pos->vy - g_499df0.vy + r[1];
                        *(s16 *)(obj + 0x3c) = pos->vz - g_499df0.vz + r[2];
                    }
                normals:
                    *(u32 *)(g_488720 + 0x0) = *(u32 *)&save.m[0][0];
                    *(u32 *)(g_488720 + 0x4) = *(u32 *)&save.m[0][2];
                    *(u32 *)(g_488720 + 0x8) = *(u32 *)&save.m[1][1];
                    *(u32 *)(g_488720 + 0xc) = *(u32 *)&save.m[2][0];
                    *(u32 *)(g_488720 + 0x10) = *(u32 *)&save.m[2][2];
                    sv.vx = d[0];
                    sv.vy = d[1];
                    sv.vz = d[2];
                    Func_447660(&sv, (s32 *)(obj + 0x40));
                    sv.vx = v[0];
                    sv.vy = v[1];
                    sv.vz = v[2];
                    Func_447660(&sv, (s32 *)(obj + 0x50));
                }
            }
            return 1;
        }
        return 0;
    case 4:
        /* Sphere. */
        if (v[2] * v[2] + v[1] * v[1] + v[0] * v[0] < *(s32 *)(hbox + 10)) {
            if (obj && (*(u32 *)(obj + 0x60) & 0x1000000)) {
                if (!(*(s16 *)(obj + 0x68) | *(s16 *)(obj + 0x64) | *(s16 *)(obj + 0x66)))
                    break;
                Func_447860(&g_499dd0, &save);
                *(s16 *)(obj + 0x36) = 0;
                if (*(u32 *)(obj + 0x60) & 0x6000000) {
                    hx = *(s16 *)(obj + 0x64);
                    d[0] = hx - g_499df0.vx;
                    hy = *(s16 *)(obj + 0x66);
                    d[1] = hy - g_499df0.vy;
                    c = *(s16 *)(obj + 0x68);
                    d[2] = c - g_499df0.vz;
                    a = d[1] * d[1] + d[2] * d[2] + d[0] * d[0];
                    if (*(s32 *)(hbox + 10) > a)
                        break;
                    w[0] = hx;
                    w[1] = hy;
                    w[2] = c;
                    Func_447000((VECTOR_ *)w, (VECTOR_ *)w);
                    dot = (w[1] * d[1] + w[2] * d[2] + w[0] * d[0]) >> 8;
                    root = (dot * dot) >> 8;
                    dot = (dot >> 4) - Func_446f60(*(s32 *)(hbox + 10) - a + root);
                    r[0] = ((w[0] * dot) >> 12) - *(s16 *)(obj + 0x64) + pos->vx;
                    r[1] = ((w[1] * dot) >> 12) - *(s16 *)(obj + 0x66) + pos->vy;
                    r[2] = ((w[2] * dot) >> 12) - *(s16 *)(obj + 0x68) + pos->vz;
                    if (*(u32 *)(obj + 0x60) & 0x2000000) {
                        *(s16 *)(obj + 0x38) = r[0];
                        *(s16 *)(obj + 0x3a) = r[1];
                        *(s16 *)(obj + 0x3c) = r[2];
                    }
                    if (*(u32 *)(obj + 0x60) & 0x4000000) {
                        v[0] = g_499df0.vx - pos->vx + r[0];
                        v[1] = g_499df0.vy - pos->vy + r[1];
                        v[2] = g_499df0.vz - pos->vz + r[2];
                        Func_447030((VECTOR_ *)v, &sv);
                        *(u32 *)(g_488720 + 0x0) = *(u32 *)&g_499dd0.m[0][0];
                        *(u32 *)(g_488720 + 0x4) = *(u32 *)&g_499dd0.m[0][2];
                        *(u32 *)(g_488720 + 0x8) = *(u32 *)&g_499dd0.m[1][1];
                        *(u32 *)(g_488720 + 0xc) = *(u32 *)&g_499dd0.m[2][0];
                        *(u32 *)(g_488720 + 0x10) = *(u32 *)&g_499dd0.m[2][2];
                        Func_447660(&sv, v);
                        Func_447660((SVEC *)(obj + 0x64), d);
                        k = (d[1] * v[1] + d[2] * v[2] + d[0] * v[0]) >> 11;
                        sv.vx = d[0] - ((k * v[0]) >> 12);
                        sv.vy = d[1] - ((k * v[1]) >> 12);
                        sv.vz = d[2] - ((k * v[2]) >> 12);
                        *(u32 *)(g_488720 + 0x0) = *(u32 *)&save.m[0][0];
                        *(u32 *)(g_488720 + 0x4) = *(u32 *)&save.m[0][2];
                        *(u32 *)(g_488720 + 0x8) = *(u32 *)&save.m[1][1];
                        *(u32 *)(g_488720 + 0xc) = *(u32 *)&save.m[2][0];
                        *(u32 *)(g_488720 + 0x10) = *(u32 *)&save.m[2][2];
                        Func_447660(&sv, (s32 *)(obj + 0x40));
                        sv.vx = v[0];
                        sv.vy = v[1];
                        sv.vz = v[2];
                        Func_447660(&sv, (s32 *)(obj + 0x50));
                    }
                }
            }
            return 1;
        }
        return 0;
    }
    *(u32 *)(obj + 0x60) |= 0x80000000;
    return 1;
    /* needs a readable rewrite: kx, ky, kz and hx hold signed values, but as u32 they set the register order */
}
/* FUNCTION 0x00456520 */
s32 MRCheckBoundingBoxWithWorldPoint_456520(s16 *box, s16 *pos, MATRIX_ *m, u8 *obj)
{
    SVEC sv;
    s32 d[4];
    MATRIX_ save;
    s32 f;
    s32 k;
    s32 side;
    s32 v[4];
    s32 axis;
    s16 *fp;

    if (!m)
        m = (MATRIX_ *)g_4ab710;
    if (g_499dc0 != m) {
        g_499dc0 = m;
        Func_447860(m, &g_499dd0);
    }
    g_499df0.vx = pos[0] - (s16)g_499dc0->t[0];
    g_499df0.vy = pos[1] - (s16)g_499dc0->t[1];
    g_499df0.vz = pos[2] - (s16)g_499dc0->t[2];
    *(u32 *)(g_488720 + 0x0) = *(u32 *)&g_499dd0.m[0][0];
    *(u32 *)(g_488720 + 0x4) = *(u32 *)&g_499dd0.m[0][2];
    *(u32 *)(g_488720 + 0x8) = *(u32 *)&g_499dd0.m[1][1];
    *(u32 *)(g_488720 + 0xc) = *(u32 *)&g_499dd0.m[2][0];
    *(u32 *)(g_488720 + 0x10) = *(u32 *)&g_499dd0.m[2][2];
    Func_447660(&g_499df0, v);
    if (box[0] < v[0] && box[0x10] > v[0] && box[1] < v[1] && box[9] > v[1] &&
        box[2] < v[2] && box[6] > v[2]) {
    if (obj && (*(u32 *)(obj + 0x60) & 0x1000000)) {
    if (!(*(s16 *)(obj + 0x68) | *(s16 *)(obj + 0x66) | *(s16 *)(obj + 0x64)))
        goto miss;
    Func_447660((SVEC *)(obj + 0x64), d);
    v[0] -= d[0];
    v[1] -= d[1];
    v[2] -= d[2];
    Func_447860(&g_499dd0, &save);

    /* Near faces. */
    if ((d[0] < 0 && v[0] - box[0] >= 0 && -d[0] > v[0] - box[0]) ||
        (d[0] > 0 && v[0] - box[0] <= 0 && -d[0] < v[0] - box[0])) {
        f = ((box[0] - v[0]) << 12) / d[0];
        k = ((f * d[1]) >> 12) + v[1];
        if (box[1] < k && box[9] > k) {
            k = ((f * d[2]) >> 12) + v[2];
            if (box[2] < k && box[6] > k) {
                axis = 0;
                side = 1;
                goto hit;
            }
        }
    }
    if ((d[1] < 0 && v[1] - box[1] >= 0 && -d[1] > v[1] - box[1]) ||
        (d[1] > 0 && v[1] - box[1] <= 0 && -d[1] < v[1] - box[1])) {
        f = ((box[1] - v[1]) << 12) / d[1];
        k = ((f * d[0]) >> 12) + v[0];
        if (box[0] < k && box[0x10] > k) {
            k = ((f * d[2]) >> 12) + v[2];
            if (box[2] < k && box[6] > k) {
                axis = 1;
                side = 1;
                goto hit;
            }
        }
    }
    if ((d[2] < 0 && v[2] - box[2] >= 0 && -d[2] > v[2] - box[2]) ||
        (d[2] > 0 && v[2] - box[2] <= 0 && -d[2] < v[2] - box[2])) {
        f = ((box[2] - v[2]) << 12) / d[2];
        k = ((f * d[1]) >> 12) + v[1];
        if (box[1] < k && box[9] > k) {
            k = ((f * d[0]) >> 12) + v[0];
            if (box[0] < k && box[0x10] > k) {
                axis = 2;
                side = 1;
                goto hit;
            }
        }
    }

    /* Far faces. */
    fp = box + 0x1c;
    if ((d[0] > 0 && fp[0] - v[0] >= 0 && d[0] > fp[0] - v[0]) ||
        (d[0] < 0 && fp[0] - v[0] <= 0 && d[0] < fp[0] - v[0])) {
        f = ((fp[0] - v[0]) << 12) / d[0];
        k = ((f * d[1]) >> 12) + v[1];
        if (box[0x15] < k && fp[1] > k) {
            k = ((f * d[2]) >> 12) + v[2];
            if (box[0x1a] < k && fp[2] > k) {
                axis = 0;
                side = 0;
                goto hit;
            }
        }
    }
    if ((d[1] > 0 && fp[1] - v[1] >= 0 && d[1] > fp[1] - v[1]) ||
        (d[1] < 0 && fp[1] - v[1] <= 0 && d[1] < fp[1] - v[1])) {
        f = ((fp[1] - v[1]) << 12) / d[1];
        k = ((f * d[0]) >> 12) + v[0];
        if (box[0xc] < k && fp[0] > k) {
            k = ((f * d[2]) >> 12) + v[2];
            if (box[0x1a] < k && fp[2] > k) {
                axis = 1;
                side = 0;
                goto hit;
            }
        }
    }
    if ((d[2] > 0 && fp[2] - v[2] >= 0 && d[2] > fp[2] - v[2]) ||
        (d[2] < 0 && fp[2] - v[2] <= 0 && d[2] < fp[2] - v[2])) {
        f = ((fp[2] - v[2]) << 12) / d[2];
        k = ((f * d[1]) >> 12) + v[1];
        if (box[0x15] < k && fp[1] > k) {
            k = ((f * d[0]) >> 12) + v[0];
            if (box[0xc] < k && fp[0] > k) {
                axis = 2;
                side = 0;
                goto hit;
            }
        }
    }
    goto miss;
hit:
    *(s16 *)(obj + 0x36) = axis * 2 + 8 - side;
    if (*(u32 *)(obj + 0x60) & 0x2000000) {
        *(s16 *)(obj + 0x38) = ((f * d[0]) >> 12) + v[0];
        *(s16 *)(obj + 0x3a) = ((f * d[1]) >> 12) + v[1];
        *(s16 *)(obj + 0x3c) = ((f * d[2]) >> 12) + v[2];
    }
    if (*(u32 *)(obj + 0x60) & 0x4000000) {
        d[axis] = -d[axis];
        v[0] = 0;
        v[1] = 0;
        v[2] = 0;
        v[axis] = 0x1000 - side * 0x2000;
        *(u32 *)(g_488720 + 0x0) = *(u32 *)&save.m[0][0];
        *(u32 *)(g_488720 + 0x4) = *(u32 *)&save.m[0][2];
        *(u32 *)(g_488720 + 0x8) = *(u32 *)&save.m[1][1];
        *(u32 *)(g_488720 + 0xc) = *(u32 *)&save.m[2][0];
        *(u32 *)(g_488720 + 0x10) = *(u32 *)&save.m[2][2];
        sv.vx = d[0];
        sv.vy = d[1];
        sv.vz = d[2];
        Func_447660(&sv, (s32 *)(obj + 0x40));
        sv.vx = v[0];
        sv.vy = v[1];
        sv.vz = v[2];
        Func_447660(&sv, (s32 *)(obj + 0x50));
    }
    }
    return 1;
miss:
    *(u32 *)(obj + 0x60) |= 0x80000000;
    return 1;
    }
    return 0;
}
/* FUNCTION 0x00456ba0 */
s32 MRCollisionCheck_456ba0(u8 *o, u32 f1, u32 f2, s32 arg)
{
    u8 *part1;
    MATRIX_ *mat20;
    u16 *hb;
    s16 n20;
    s16 cnt;
    u8 *vl = 0;
    MATRIX_ *mat1;
    u32 k;
    u8 *fr1;
    s16 *pts = 0;
    u8 *m2;
    s16 *bx;
    u8 *a2 = 0;
    MATRIX_ *mat2;
    SVEC pos;
    u8 *fr20;
    s16 m;
    u8 *part2;
    u8 *fr2;
    s16 n1;
    u8 *m1 = 0;
    u8 *a1;
    s16 n2;

    *(s32 *)(o + 0x60) = arg;
    if (!(f1 & 0x80)) {
        if (f1 & 1)
            pts = *(PTR32(s16) *)o;
        else if (f1 & 2)
            vl = *(PTR32(u8) *)o;
        else
            return 0;
    }
    a1 = 0;
    mat1 = 0;
    part1 = 0;
    fr1 = 0;
    n1 = 1;
    if (*(PTR32(u8) *)(o + 8)) {
        if (f1 & 4) {
            part1 = *(PTR32(u8) *)(o + 8);
            a1 = *(PTR32(u8) *)(*(PTR32(u8) *)(*(PTR32(u8) *)(part1 + 0x2c) + 4) + 4);
        } else if (f1 & 0x10) {
            mat1 = (MATRIX_ *)(*(PTR32(u8) *)(o + 8) + 0x60);
        } else if (f1 & 0x20) {
            mat1 = (MATRIX_ *)*(PTR32(u8) *)(o + 8);
        } else if (f1 & 8) {
            m1 = *(PTR32(u8) *)(o + 8);
            if (*(u16 *)(m1 + 8) & 4) {
                k = *(u16 *)(o + 0xc);
                part1 = (*(PTR32(PTR32(u8)) *)(*(PTR32(u8) *)(m1 + 0x20) + 4))[k];
                a1 = (*(PTR32(PTR32(u8)) *)(*(PTR32(u8) *)(m1 + 0x14) + 0x18))[*(u16 *)(*(PTR32(u8) *)(*(PTR32(u8) *)(m1 + 0x18) + 8) + 6 + k * 0x18)];
                if (*(u16 *)(m1 + 10) & 0x10)
                    mat1 = (*(PTR32(PTR32(MATRIX_)) *)(*(PTR32(u8) *)(m1 + 0x20) + 0x34))[k];
            } else if (*(u16 *)(m1 + 8) & 0x4000) {
                part1 = **(PTR32(PTR32(u8)) *)(m1 + 0x20);
                a1 = *(PTR32(u8) *)(m1 + 0x14);
            } else {
                part1 = *(PTR32(u8) *)(*(PTR32(u8) *)(m1 + 0x20) + 4);
                a1 = (*(PTR32(PTR32(u8)) *)(*(PTR32(u8) *)(m1 + 0x14) + 0x18))[*(u16 *)(*(PTR32(u8) *)(*(PTR32(u8) *)(m1 + 0x18) + 8) + 6)];
                if (*(u16 *)(m1 + 10) & 0x10)
                    mat1 = *(PTR32(MATRIX_) *)(*(PTR32(u8) *)(m1 + 0x20) + 0x1c);
            }
        }
        if (part1) {
            if (!mat1) {
                if (*(u16 *)(part1 + 10) & 0x80)
                    mat1 = *(PTR32(MATRIX_) *)(part1 + 0xc);
                else
                    mat1 = (MATRIX_ *)(*(PTR32(u8) *)(part1 + 0xc) + 0x60);
            }
            fr1 = a1 + 0x10;
            if (f1 & 0x80) {
                n1 = *(s16 *)(a1 + 0xc);
            } else {
                fr1 += *(u16 *)(o + 0xe) * 0x2c;
                if (m1 && (*(u16 *)(m1 + 10) & 0x10))
                    mat1 += *(u16 *)(o + 0xe);
            }
        }
    }

    mat2 = 0;
    part2 = 0;
    fr2 = 0;
    n2 = 1;
    m2 = 0;
    if (f2 & 0x400) {
        part2 = *(PTR32(u8) *)(o + 0x18);
        a2 = *(PTR32(u8) *)(*(PTR32(u8) *)(*(PTR32(u8) *)(part2 + 0x2c) + 4) + 4);
    } else if (f2 & 0x1000) {
        mat2 = (MATRIX_ *)(*(PTR32(u8) *)(o + 0x18) + 0x60);
    } else if (f2 & 0x2000) {
        mat2 = *(PTR32(MATRIX_) *)(o + 0x18);
    } else if (f2 & 0x800) {
        m2 = *(PTR32(u8) *)(o + 0x18);
        if (*(u16 *)(m2 + 8) & 4) {
            k = *(u16 *)(o + 0x1c);
            part2 = (*(PTR32(PTR32(u8)) *)(*(PTR32(u8) *)(m2 + 0x20) + 4))[k];
            a2 = (*(PTR32(PTR32(u8)) *)(*(PTR32(u8) *)(m2 + 0x14) + 0x18))[*(u16 *)(*(PTR32(u8) *)(*(PTR32(u8) *)(m2 + 0x18) + 8) + 6 + k * 0x18)];
            if (*(u16 *)(m2 + 10) & 0x10)
                mat2 = (*(PTR32(PTR32(MATRIX_)) *)(*(PTR32(u8) *)(m2 + 0x20) + 0x34))[k];
        } else if (*(u16 *)(m2 + 8) & 0x4000) {
            part2 = **(PTR32(PTR32(u8)) *)(m2 + 0x20);
            a2 = *(PTR32(u8) *)(m2 + 0x14);
        } else {
            part2 = *(PTR32(u8) *)(*(PTR32(u8) *)(m2 + 0x20) + 4);
            a2 = (*(PTR32(PTR32(u8)) *)(*(PTR32(u8) *)(m2 + 0x14) + 0x18))[*(u16 *)(*(PTR32(u8) *)(*(PTR32(u8) *)(m2 + 0x18) + 8) + 6)];
            if (*(u16 *)(m2 + 10) & 0x10)
                mat2 = *(PTR32(MATRIX_) *)(*(PTR32(u8) *)(m2 + 0x20) + 0x1c);
        }
    }
    if (part2) {
        if (!mat2) {
            if (*(u16 *)(part2 + 10) & 0x80)
                mat2 = *(PTR32(MATRIX_) *)(part2 + 0xc);
            else
                mat2 = (MATRIX_ *)(*(PTR32(u8) *)(part2 + 0xc) + 0x60);
        }
        fr2 = a2 + 0x10;
        if (f2 & 0x40000) {
            n2 = *(s16 *)(a2 + 0xc);
        } else {
            fr2 += *(u16 *)(o + 0x1e) * 0x2c;
            if (m2 && (*(u16 *)(m2 + 10) & 0x10))
                mat2 += *(u16 *)(o + 0x1e);
        }
    }

    fr20 = fr2;
    mat20 = mat2;
    n20 = n2;
    while (n1--) {
        if (!part1 || !(f1 & 2) || (vl = *(PTR32(u8) *)(fr1 + 0x14)) != 0) {
            if (fr1)
                cnt = *(s16 *)(fr1 + 10);
            else
                cnt = *(s16 *)(o + 4);
            while (cnt--) {
                if (f1 & 2) {
                    vl += 0xc;
                    pts = *(PTR32(s16) *)(vl - 8);
                }
                if (mat1) {
                    Func_447480(mat1, (SVEC *)pts, &pos);
                    pos.vx += (s16)mat1->t[0];
                    pos.vy += (s16)mat1->t[1];
                    pos.vz += (s16)mat1->t[2];
                } else {
                    *(u32 *)&pos = *(u32 *)pts;
                    pos.vz = pts[2];
                }
                if (f1 & 1)
                    pts += 4;
                m = *(s16 *)(o + 0x14);
                hb = 0;
                bx = 0;
                fr2 = fr20;
                mat2 = mat20;
                n2 = n20;
                if (f2 & 0x100)
                    hb = *(PTR32(u16) *)(o + 0x10);
                else if (f2 & 0x200)
                    bx = *(PTR32(s16) *)(o + 0x10);
                while (n2--) {
                    if (part2) {
                        if (f2 & 0x4000) {
                            hb = *(PTR32(u16) *)(fr2 + 0x1c);
                            if (!hb)
                                goto next;
                            m = -1;
                        } else if (f2 & 0x8000) {
                            bx = *(PTR32(s16) *)(*(PTR32(u8) *)(fr2 + 0xc) + 8);
                            if (!bx)
                                goto next;
                            m = 1;
                        }
                    } else {
                        if (f2 & 0x100)
                            hb = *(PTR32(u16) *)(o + 0x10);
                        else if (f2 & 0x200)
                            bx = *(PTR32(s16) *)(o + 0x10);
                    }
                    while (m--) {
                        if (hb) {
                            if (MRCheckCollPrimWithWorldPoint_455250(hb, &pos, mat2, o)) {
                                *(PTR32(u16) *)(o + 0x2c) = hb;
                                goto found;
                            }
                            if (hb[1] & 2)
                                goto next_vertex;
                            hb += 0x12;
                        } else if (bx) {
                            if (MRCheckBoundingBoxWithWorldPoint_456520(bx, (s16 *)&pos, mat2, o)) {
                                *(PTR32(s16) *)(o + 0x2c) = bx;
                                goto found;
                            }
                            bx += 0x20;
                        }
                    }
                next:
                    if (fr2)
                        fr2 += 0x2c;
                    if (m2 && (*(u16 *)(m2 + 10) & 0x10))
                        mat2++;
                }
            next_vertex:;
            }
        }
        if (fr1)
            fr1 += 0x2c;
        if (m1 && (*(u16 *)(m1 + 10) & 0x10))
            mat1++;
    }
    return 0;

found:
    if (f1 & 2)
        *(PTR32(u8) *)(o + 0x20) = vl - 0xc;
    else
        *(PTR32(s16) *)(o + 0x20) = pts - 4;
    *(s16 *)(o + 0x24) = *(s16 *)(o + 4) - cnt - 1;
    *(s16 *)(o + 0x30) = *(s16 *)(o + 0x14) - m - 1;
    return 1;
}

/* ---- Variables ---- */
#ifndef FROGGER_PORT
PTR32(MATRIX_) g_499dc0;
MATRIX_ g_499dd0;
SVEC g_499df0;
PTR32(MATRIX_) g_499df8;
#endif
