/* FROGGER.EXE, functions 0x465cd0 to 0x465e40. */
#include <stddef.h>
#include "frogger.h"

/* Bit reader: reads backward through a buffer, bytes bit-reversed by table. */
extern PTR32(u8) g_4991f4;
extern u32 g_4991f8;
extern u32 g_4991fc;
u32 MRPPGetBits_465e40(u32 n);
extern u8 g_499800[];

s32 MRPPDecrunchBuffer_465cd0(u8 *src, u8 *dst, s32 size);

/* Unused names: they keep the next functions identical. */
typedef char pad_465cd0_0[1], pad_465cd0_1[1], pad_465cd0_2[1], pad_465cd0_3[1], pad_465cd0_4[1], pad_465cd0_5[1], pad_465cd0_6[1], pad_465cd0_7[1], pad_465cd0_8[1], pad_465cd0_9[1], pad_465cd0_10[1], pad_465cd0_11[1], pad_465cd0_12[1], pad_465cd0_13[1], pad_465cd0_14[1], pad_465cd0_15[1], pad_465cd0_16[1], pad_465cd0_17[1], pad_465cd0_18[1];

/* Unpacks a PowerPacker (PP20) buffer of size bytes into dst, working backwards
 * from the end; returns 0 when the header is not PP20. */
/* FUNCTION 0x00465cd0 */
s32 MRPPDecrunchBuffer_465cd0(u8 *src, u8 *dst, s32 size)
{
    u8 *out;
    u8 *q;
    s32 n;
    u32 b;
    u32 off;
    u8 eff[4];

    if (src[0] != 'P' || src[1] != 'P' || src[2] != '2' || src[3] != '0')
        return 0;
    g_4991f4 = src + size - 4;
    out = dst + (g_4991f4[1] << 8 | g_4991f4[2] | g_4991f4[0] << 16);
    g_4991f8 = g_4991fc = 0;
    eff[0] = src[4];
    eff[1] = src[5];
    eff[2] = src[6];
    eff[3] = src[7];
    MRPPGetBits_465e40(g_4991f4[3]);
    do {
        if (!MRPPGetBits_465e40(1)) {
            n = 0;
            do {
                b = MRPPGetBits_465e40(2);
                n += b;
            } while (b == 3);
            if (n >= 0) {
                n++;
                do {
                    *--out = (u8)MRPPGetBits_465e40(8);
                } while (--n);
            }
            if (out <= dst)
                return 1;
        }
        b = MRPPGetBits_465e40(2);
        off = eff[b];
        n = b + 1;
        if (n == 4) {
            if (!MRPPGetBits_465e40(1))
                off = MRPPGetBits_465e40(7);
            else
                off = MRPPGetBits_465e40(off);
            do {
                b = MRPPGetBits_465e40(3);
                n += b;
            } while (b == 7);
        } else {
            off = MRPPGetBits_465e40(off);
        }
        if (n >= 0) {
            n++;
            do {
                q = out - 1;
                *q = out[(s32)off];
                out = q;
            } while (--n);
        }
    } while (out > dst);
    return 1;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_465e40_0[1], pad_465e40_1[1], pad_465e40_2[1], pad_465e40_3[1], pad_465e40_4[1], pad_465e40_5[1];

/* FUNCTION 0x00465e40 */
u32 MRPPGetBits_465e40(u32 n)
{
    u32 v;

    v = 0;
    while (n != 0) {
        if (n < g_4991fc) {
            g_4991fc -= n;
            v <<= n;
            v |= g_4991f8 >> (32 - n);
            g_4991f8 <<= n;
            n = 0;
        } else {
            v = g_4991f8 >> (32 - g_4991fc);
            n -= g_4991fc;
            g_4991fc = 32;
            g_4991f8 = g_499800[*--g_4991f4];
            g_4991f8 = (g_4991f8 << 8) | g_499800[*--g_4991f4];
            g_4991f8 = (g_4991f8 << 8) | g_499800[*--g_4991f4];
            g_4991f8 = (g_4991f8 << 8) | g_499800[*--g_4991f4];
        }
    }
    return v;
}

/* ---- Variables ---- */
#ifndef FROGGER_PORT
PTR32(u8) g_4991f4;
u32 g_4991f8;
u32 g_4991fc;
#endif
