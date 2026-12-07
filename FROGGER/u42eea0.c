/* FROGGER.EXE, functions 0x42eea0 to 0x42ef60. */
#include <stddef.h>
#include "frogger.h"

/* Screen hot area: bounds plus optional sub-rectangles. */
typedef struct HOTSPOT {
    u16 field_00;
    u16 count;
    u16 x0;
    u16 y0;
    u16 x1;
    u16 y1;
    PTR32(s16) rects;
} HOTSPOT;

/* Hot area table: entry count at 0x04. */
typedef struct HOTSPOT_SET {
    u32 field_00;
    s32 count;
} HOTSPOT_SET;

extern PTR32(HOTSPOT_SET) g_496ffc;
extern PTR32(PTR32(HOTSPOT)) g_496fd0;

s16 *CheckCoordsInZoneRegion_42eea0(s32 x, s32 y, s16 *rect);

/* FUNCTION 0x0042eea0 */
s16 *CheckCoordsInZoneRegion_42eea0(s32 x, s32 y, s16 *rect)
{
    if (x < rect[0] || x > rect[2] || y < rect[1] || y > rect[3])
        rect = 0;
    return rect;
}

/* FUNCTION 0x0042eed0 */
s16 *CheckCoordsInZone_42eed0(s32 x, s32 y, HOTSPOT *h)
{
    s16 *r;
    u32 n;
    if (x >= h->x0 && x <= h->x1 && y >= h->y0 && y <= h->y1) {
        r = h->rects;
        n = h->count;
        if (n == 0)
            return (s16 *)&h->x0;
        while (n--) {
            if (x >= r[0] && x <= r[2] && y >= r[1] && y <= r[3])
                return r;
            r += 4;
        }
    }
    return 0;
}

/* FUNCTION 0x0042ef60 */
s32 CheckCoordsInZones_42ef60(s32 x, s32 y, u32 id, PTR32(HOTSPOT) *out_h, PTR32(s16) *out_r)
{
    HOTSPOT *h;
    PTR32(HOTSPOT) *list = g_496fd0;
    s32 n = g_496ffc->count;
    u32 k;
    s16 *r;
    while (n--) {
        h = *list;
        if (h->field_00 == id && x >= h->x0 && x <= h->x1 && y >= h->y0 && y <= h->y1) {
            r = h->rects;
            k = h->count;
            if (k == 0) {
                r = (s16 *)&h->x0;
                goto found;
            }
            while (k--) {
                if (x >= r[0] && x <= r[2] && y >= r[1] && y <= r[3])
                    goto found;
                r += 4;
            }
        }
        list++;
    }
    *out_h = 0;
    *out_r = 0;
    return 0;
found:
    *out_h = h;
    *out_r = r;
    return 1;
}
