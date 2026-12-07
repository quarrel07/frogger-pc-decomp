/* FROGGER.EXE, functions 0x41cc70 to 0x41d3f0. */
#include <stddef.h>
#include <string.h>
#include "frogger.h"

/* A path: header word, count, then one pointer per segment. A segment
 * starts with a word and then its length. */
typedef struct PATH {
    s32 field_00;
    s32 field_04;
    PTR32(s32) segments[1];
} PATH;

/* Something moving along a path (allocated as "PATH RUNNER"). */
typedef struct PATH_RUNNER {
    PTR32(struct PATH_RUNNER) next;
    PTR32(struct PATH_RUNNER) prev;
    s32 flags;
    s32 field_0c;
    PTR32(PTR32(s32)) segments;
    s32 field_14;
    PTR32(s32) field_18;
    s32 segment;
    s32 field_20;
    s32 distance;
    s32 field_28;
    s32 field_2c;
    s32 field_30[8];
    s32 field_50;
    PTR32(PATH) path;
} PATH_RUNNER;

extern PTR32(PATH_RUNNER) g_path_runner_list_497038;
extern PATH_RUNNER g_path_runner_head_497040;

/* FUNCTION 0x0041cc70 */
void InitialisePathRunners_41cc70(void)
{
    g_path_runner_list_497038 = &g_path_runner_head_497040;
    g_path_runner_list_497038->next = 0;
    g_path_runner_list_497038->prev = 0;
}
void *__cdecl MRAllocMem_446c60(u32 size, char *name);
void __fastcall EvaluatePathRunnerPosition_41cf60(PATH_RUNNER *r);
void __fastcall EvaluatePathRunnerTotalDistance_41d2b0(PATH_RUNNER *r);

/* FUNCTION 0x0041cc90 */
PATH_RUNNER *__fastcall CreatePathRunner_41cc90(PATH *path, s32 segment, s32 distance)
{
    PATH_RUNNER *r = (PATH_RUNNER *)(MRAllocMem_446c60(sizeof(PATH_RUNNER), "PATH RUNNER"));
    r->next = g_path_runner_list_497038->next;
    if (r->next != 0) {
        g_path_runner_list_497038->next->prev = r;
    }
    g_path_runner_list_497038->next = r;
    r->prev = g_path_runner_list_497038;
    r->flags = 1;
    r->field_0c = path->field_04;
    r->segments = path->segments;
    r->field_14 = *r->segments[segment];
    r->field_18 = r->segments[segment] + 1;
    r->segment = segment;
    r->distance = distance;
    r->field_2c = 0;
    r->path = path;
    r->field_28 = *r->field_18;
    EvaluatePathRunnerPosition_41cf60(r);
    EvaluatePathRunnerTotalDistance_41d2b0(r);
    return r;
}
void __fastcall UpdatePathRunner_41cd50(PATH_RUNNER *r);

/* FUNCTION 0x0041cd30 */
void UpdatePathRunners_41cd30(void)
{
    PATH_RUNNER *r;
    for (r = g_path_runner_list_497038->next; r != 0; r = r->next) {
        UpdatePathRunner_41cd50(r);
    }
}

/* Unused names: they keep the next functions identical. */
typedef char pad_41cd50_0[1];

/* FUNCTION 0x0041cd50 */
void __fastcall UpdatePathRunner_41cd50(PATH_RUNNER *r)
{
    s32 over;
    r->flags &= 0xffc0ffff;
    if (!(r->flags & 1)) {
        return;
    }
    if (r->flags & 2) {
        r->distance -= r->field_2c;
        r->field_50 -= r->field_2c;
        if (r->distance >= 0) {
            goto done;
        }
        if (--r->segment >= 0) {
            goto load;
        }
        if (r->flags & 4) {
            r->flags |= 0x10;
            r->segment++;
            r->flags |= 0x100000;
            r->field_20 = 0;
            r->field_28 = 0;
            r->distance = 0;
            r->field_50 = 0;
            goto done;
        }
        if (r->flags & 8) {
            r->segment = r->field_0c - 1;
            r->flags |= 0x40000;
            goto load;
        }
        r->flags &= ~2;
        r->segment++;
        r->flags |= 0x10000;
        r->field_20 = 0;
        r->field_28 = 0;
        r->distance = -r->distance;
        r->field_50 = r->distance;
        goto done;
    }
    r->distance += r->field_2c;
    r->field_50 += r->field_2c;
    if (r->distance < r->field_28) {
        goto done;
    }
    if (++r->segment == r->field_0c) {
        if (r->flags & 4) {
            r->flags |= 0x10;
            r->segment--;
            r->flags |= 0x200000;
            over = r->field_28 - r->distance;
            r->distance = r->field_28;
            r->field_20 = 0x1000;
            r->field_50 += over;
            goto done;
        }
        if (r->flags & 8) {
            r->segment = 0;
            r->distance -= r->field_28;
            r->field_50 = r->distance;
            r->flags |= 0x80000;
            goto load;
        }
        r->flags |= 2;
        r->segment--;
        r->flags |= 0x20000;
        r->field_20 = 0x1000;
        r->field_50 += (r->field_28 - r->distance) * 2;
        r->distance = r->field_28 * 2 - r->distance;
        goto done;
    }
    r->distance -= r->field_28;
load:
    r->field_14 = *r->segments[r->segment];
    r->field_18 = r->segments[r->segment] + 1;
done:
    r->field_28 = *r->field_18;
    if (r->distance < 0) {
        r->distance += r->field_28;
    }
    if (r->field_50 < 0) {
        EvaluatePathRunnerTotalDistance_41d2b0(r);
    }
    EvaluatePathRunnerPosition_41cf60(r);
}
void __cdecl MRFreeMem_446e00(void *p);

/* FUNCTION 0x0041cf10 */
void __fastcall KillPathRunner_41cf10(PATH_RUNNER *r)
{
    r->prev->next = r->next;
    if (r->next != 0) {
        r->next->prev = r->prev;
    }
    MRFreeMem_446e00(r);
}

/* FUNCTION 0x0041cf30 */
void KillAllPathRunners_41cf30(void)
{
    while (g_path_runner_list_497038->next != 0) {
        KillPathRunner_41cf10(g_path_runner_list_497038->next);
    }
}

typedef struct VECTOR {
    s32 vx, vy, vz, pad;
} VECTOR;
void Func_4472c0(VECTOR *a, VECTOR *b, VECTOR *out);

/* Cubic spline segment data used for path positions. */
typedef struct PATH_SPLINE {
    s32 field_00[12];
    s32 knot[4];
    s32 field_40;
    s32 coef[4][3];
} PATH_SPLINE;

/* A rotation matrix with a translation (the GTE layout). */
typedef struct MATRIX {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

/* Arc and line path segments: start point, end (or center) point, axis. */
typedef struct PATH_ARC {
    s32 field_00;
    s16 start[4];
    s16 end[4];
    s16 axis[4];
    s32 radius;
    s32 height;
} PATH_ARC;

extern PTR32(MATRIX) g_488720;
void __cdecl MRCalculateSplinePoint_44bc70(s32 *spline, s32 t, s16 *out);
void __cdecl MRCalculateSplineTangentNormalised_44bd20(s32 *spline, s32 t, s32 *out);
void __cdecl Func_447000(VECTOR *in, VECTOR *out);
void __cdecl Func_447660(s16 *rot, VECTOR *out);
s32 __cdecl Func_446f00(s32 angle);
s32 __cdecl Func_446ee0(s32 angle);
s32 __fastcall GetSplineParamFromLength_41d2e0(PATH_SPLINE *s, s32 t);

/* FUNCTION 0x0041cf60 */
void __fastcall EvaluatePathRunnerPosition_41cf60(PATH_RUNNER *r)
{
    s16 rot[3];
    s32 sn;
    VECTOR d;
    MATRIX m;
    VECTOR axis;
    VECTOR c;
    PATH_ARC *p;
    s32 *q;
    s32 len;
    s32 dist;
    u32 angle;
    s32 h;
    s32 cs;
    switch (r->field_14) {
    case 0:
        q = r->field_18;
        r->field_20 = GetSplineParamFromLength_41d2e0((PATH_SPLINE *)q, r->distance) * 2;
        q++;
        MRCalculateSplinePoint_44bc70(q, r->field_20 >> 1, rot);
        r->field_30[0] = rot[0];
        r->field_30[1] = rot[1];
        r->field_30[2] = rot[2];
        MRCalculateSplineTangentNormalised_44bd20(q, r->field_20 >> 1, &r->field_30[4]);
        break;
    case 1:
        p = (PATH_ARC *)r->field_18;
        d.vx = p->start[0] - p->end[0];
        d.vy = p->start[1] - p->end[1];
        d.vz = p->start[2] - p->end[2];
        Func_447000(&d, &d);
        axis.vx = p->axis[0];
        axis.vy = p->axis[1];
        axis.vz = p->axis[2];
        Func_4472c0(&d, &axis, &c);
        m.m[0][0] = d.vx;
        m.m[1][0] = d.vy;
        m.m[2][0] = d.vz;
        m.m[0][1] = -axis.vx;
        m.m[1][1] = -axis.vy;
        m.m[2][1] = -axis.vz;
        m.m[0][2] = -c.vx;
        m.m[1][2] = -c.vy;
        m.m[2][2] = -c.vz;
        r->field_20 = (r->distance << 12) / r->field_28;
        len = p->radius * 0x6487;
        dist = (r->distance << 18) - ((r->distance << 12) / len) * len;
        angle = dist / (p->radius * 0x192);
        h = -((p->height * r->distance) / r->field_28);
        sn = Func_446f00(angle);
        cs = Func_446ee0(angle);
        rot[0] = (p->radius * sn) >> 12;
        rot[1] = h;
        rot[2] = (p->radius * cs) >> 12;
        *(u32 *)&g_488720->m[0][0] = *(u32 *)&m.m[0][0];
        *(u32 *)&g_488720->m[0][2] = *(u32 *)&m.m[0][2];
        *(u32 *)&g_488720->m[1][1] = *(u32 *)&m.m[1][1];
        *(u32 *)&g_488720->m[2][0] = *(u32 *)&m.m[2][0];
        *(u32 *)&g_488720->m[2][2] = *(u32 *)&m.m[2][2];
        Func_447660(rot, &d);
        r->field_30[0] = p->end[0] + d.vx;
        r->field_30[1] = p->end[1] + d.vy;
        r->field_30[2] = p->end[2] + d.vz;
        rot[0] = -cs;
        rot[1] = 0;
        rot[2] = sn;
        Func_447660(rot, (VECTOR *)&r->field_30[4]);
        break;
    case 2:
        p = (PATH_ARC *)r->field_18;
        d.vx = p->end[0] - p->start[0];
        d.vy = p->end[1] - p->start[1];
        d.vz = p->end[2] - p->start[2];
        r->field_30[0] = d.vx * r->distance / r->field_28 + p->start[0];
        r->field_30[1] = d.vy * r->distance / r->field_28 + p->start[1];
        r->field_30[2] = d.vz * r->distance / r->field_28 + p->start[2];
        Func_447000(&d, (VECTOR *)&r->field_30[4]);
        r->field_20 = (r->distance << 12) / r->field_28;
        break;
    }
    if (r->flags & 2) {
        r->field_30[4] = -r->field_30[4];
        r->field_30[5] = -r->field_30[5];
        r->field_30[6] = -r->field_30[6];
    }
}

/* FUNCTION 0x0041d2b0 */
void __fastcall EvaluatePathRunnerTotalDistance_41d2b0(PATH_RUNNER *r)
{
    PTR32(s32) *seg = r->segments;
    s32 total = 0;
    s32 n = r->segment;
    while (n--) {
        total += (*seg++)[1];
    }
    total += r->distance;
    r->field_50 = total;
}
extern s32 g_474df8[4];

/* FUNCTION 0x0041d2e0 */
s32 __fastcall GetSplineParamFromLength_41d2e0(PATH_SPLINE *s, s32 t)
{
    s32 i;
    s32 d;
    t <<= 5;
    for (i = 3; i != 0; i--) {
        d = t - (s->knot[i] >> 3);
        if (d >= 0) {
            break;
        }
    }
    if (i == 0) {
        d = t;
    }
    return ((((((s->coef[i][0] >> 11) * d >> 13) + (s->coef[i][1] >> 11)) * d >> 13)
             + (s->coef[i][2] >> 11)) * d >> 18) + g_474df8[i];
}

/* Path placement data inside a path object. */
typedef struct PATH_INFO {
    u16 field_00;
    u16 segment;
    u16 distance;
    u16 runner_flags;
    u16 field_08;
} PATH_INFO;

/* An object placed on a path (fields used here only). */
typedef struct PATH_OBJECT {
    u8 field_00[6];
    u16 flags;
    s32 field_08;
    PTR32(PATH_RUNNER) runner;
    u8 field_10[8];
    PATH_INFO info;
} PATH_OBJECT;

/* A 0x20-byte object type entry. */
typedef struct OBJ_TYPE {
    s32 kind;
    s32 field_04[2];
    u32 flags;
    s32 field_10[4];
} OBJ_TYPE;
/* A 0x14-byte entry per object kind. */
typedef struct OBJ_KIND {
    u32 flags;
    s32 field_04[4];
} OBJ_KIND;
extern PTR32(OBJ_TYPE) g_4984d8[];
extern u8 g_476180[];
extern u32 g_Game_reset_flags_495128;
extern PTR32(u8) g_49702c;
extern PTR32(PTR32(PATH_OBJECT)) g_496fdc;
void __fastcall ResetPathRunner_41d3f0(PATH_OBJECT *o);

/* FUNCTION 0x0041d350 */
void ResetPathRunners_41d350(void)
{
    PTR32(PATH_OBJECT) *p = g_496fdc;
    u32 n = *(u16 *)(g_49702c + 8);
    OBJ_TYPE *t;
    u16 id;
    while (n--) {
        id = *(u16 *)((*p)->field_00 + 4);
        t = &g_4984d8[(id & 0x9fff) >> 15][id & 0x7fff];
        if (((OBJ_KIND *)(g_476180 + 0xc))[t->kind].flags & 1) {
            if (g_Game_reset_flags_495128 & 2) {
                if (t->flags & 8) {
                    ResetPathRunner_41d3f0(*p);
                }
            } else if (!(g_Game_reset_flags_495128 & 8) || (t->flags & 0x10)) {
                ResetPathRunner_41d3f0(*p);
            }
        }
        p++;
    }
}

/* FUNCTION 0x0041d3f0 */
void __fastcall ResetPathRunner_41d3f0(PATH_OBJECT *o)
{
    PATH_INFO *info = &o->info;
    PATH_RUNNER *r = o->runner;
    r->segment = info->segment;
    r->distance = info->distance;
    r->field_2c = info->field_08;
    r->field_14 = *r->segments[r->segment];
    r->field_18 = r->segments[r->segment] + 1;
    r->flags = info->runner_flags | 1;
    r->field_28 = *r->field_18;
    if (o->flags & 4) {
        o->runner->flags &= ~1;
    } else {
        o->runner->flags |= 1;
    }
    EvaluatePathRunnerPosition_41cf60(r);
    EvaluatePathRunnerTotalDistance_41d2b0(r);
}
/* ---- Variables ---- */
#ifndef FROGGER_PORT
PTR32(PATH_RUNNER) g_path_runner_list_497038;
PATH_RUNNER g_path_runner_head_497040;
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u41cc70.h"
s32 g_474df8[4] = {
#include "474df8.h"
};
u32 g_474e08[1] = {
#include "474e08.h"
};
#endif
