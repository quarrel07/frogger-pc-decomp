/* FROGGER.EXE, functions 0x44cdf0 to 0x44d550. */
#include <stddef.h>
#include "frogger.h"

/* Doubly linked list entry. */
typedef struct DLINK {
    PTR32(struct DLINK) next;
    PTR32(struct DLINK) prev;
    u32 field_08;
    u16 field_0c;
    u16 field_0e;
    u32 field_10;
    s32 field_14;
    u32 field_18;
    u16 field_1c;
    u16 field_1e;
    PTR32(u32) field_20[2];
    u32 field_28;
    u32 field_2c[1];
} DLINK;

/* Color channel masks. */
typedef struct PIXFMT_44D {
    u32 field_00[2];
    u16 field_08;
    u16 field_0a;
    u16 field_0c;
    u16 field_0e;
} PIXFMT_44D;

typedef struct OPTIONS_44D {
    u32 field_00;
    PTR32(void) field_04;
    PTR32(void) field_08;
    u32 field_0c;
    PTR32(s16) field_10;
    u32 field_14[4];
    PIXFMT_44D field_24;
    u32 field_34[3];
    u32 field_40;
    u32 field_44;
    u32 field_48;
    s16 field_4c;
    s16 field_4e;
    s16 field_50;
    s16 field_52;
    s16 field_54;
    s16 field_56;
    s16 field_58;
    s16 field_5a;
    u32 field_5c;
    s32 field_60;
    u8 field_64[0x40c];         /* the size is inferred: up to the next variable, 0x49afb0 */
} OPTIONS_44D;

typedef struct RENDER_API {
    u32 field_00;
    FPTR32(s32, __cdecl, field_04, (void));
    FPTR32(void, __cdecl, field_08, (void));
    FPTR32(void, __cdecl, field_0c, (void));
    FPTR32(void, __cdecl, field_10, (s32 a));
    FPTR32(void, __cdecl, field_14, (void));
    u32 field_18[4];
    FPTR32(void, __cdecl, field_28, (u8 r, u8 g, u8 b));
    FPTR32(void, __cdecl, field_2c, (void));
    FPTR32(void, __cdecl, field_30, (void));
    FPTR32(void, __cdecl, field_34, (void *vp, u32 *ot));
} RENDER_API;

typedef struct MATRIX_44 {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX_44;

typedef struct FRAME_44 {
    u32 field_00[24];
    MATRIX_44 mat;
} FRAME_44;

typedef struct VPOS {
    u32 xy;
    u32 flags;
} VPOS;

/* Render viewport with two ordering tables. */
typedef struct VIEWPORT {
    PTR32(struct VIEWPORT) next;
    u32 field_04;
    u16 field_08;
    u16 field_0a;
    s16 field_0c;
    s16 field_0e;
    s16 field_10;
    s16 field_12;
    s16 field_14[8];
    u32 field_24[2];
    u32 field_2c[4];
    u16 field_3c;
    u16 field_3e;
    VPOS field_40[2];
    s32 field_50;
    u16 field_54;
    u16 field_56;
    u32 field_58;
    PTR32(u32) field_5c[2];
    PTR32(u32) field_64;
    PTR32(FRAME_44) field_68;
    MATRIX_44 field_6c;
    MATRIX_44 field_8c;
    u16 field_ac;
    u16 field_ae;
    u32 field_b0[14];
    PTR32(PTR32(void)) lists[7];
    u16 field_104;
    u16 field_106;
    u8 field_108[3];
    u8 field_10b;
    s32 field_10c;
    s32 field_110;
    u32 field_114[8];
    u32 field_134[5];
    u32 field_148[3];
    u8 field_154[3];
    u8 field_157;
    s32 field_158;
} VIEWPORT;

typedef struct VIEW_F {
    u32 field_00[11];
    float field_2c;
    float field_30;
} VIEW_F;

extern u32 g_48896c;
extern PTR32(DLINK) g_MROT_root_ptr_e_49afdc;
extern s16 g_MRNumber_of_OTs_b_49afe0;
extern s32 g_MRFrame_number_l_49aa98;
extern s32 g_49aa9c;
extern s32 g_49aaa4;
extern s32 g_49ab2c;
extern s32 g_49ab30;
extern PTR32(OPTIONS_44D) g_MRDisplay_ptr_488980;
extern PTR32(RENDER_API) g_488984;
extern OPTIONS_44D g_49ab40;     /* g_MRDisplay_ptr_488980 points at it */
extern s32 g_MRFrame_index_49aaa0;
extern s32 g_499284;
extern s32 g_499288;
extern s32 g_49928c;
extern s32 g_499290;
extern PTR32(PTR32(VIEWPORT)) g_MRViewport_root_ptr_49a848;
extern s32 g_49aaa8;
extern u8 g_49aa80[];
extern s32 g_49aa70;
extern s32 g_49ab28;
extern u8 g_49ab10[];
extern PTR32(VIEWPORT) g_49aa68;
extern PTR32(u32) g_49a854;

void *MRAllocMem_446c60(u32 size, const char *name);
void MRFreeMem_446e00(void *memory);
__declspec(dllimport) void *__stdcall SetActiveWindow(s32 window);
__declspec(dllimport) void *__stdcall SetFocus(s32 window);
__declspec(dllimport) s32 __stdcall GetDC(s32 window);
__declspec(dllimport) s32 __stdcall ShowCursor(s32 show);
s32 Func_446f20(s32 a);
s32 MREnableDisplayClear_44d4b0(void);
void MRSetDisplayClearColour_44d4f0(u8 r, u8 g, u8 b);
void MRClearDisplay_44d400(void);
void MRShowDisplay_44d3f0(void);
void MRHideDisplay_44d3e0(void);
void MRKillViewport_44dc80(VIEWPORT *vp);
__declspec(dllimport) s32 __stdcall ReleaseDC(void *window, void *dc);
__declspec(dllimport) void __stdcall EnterCriticalSection(void *section);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void *section);
#ifdef FROGGER_PORT   /* () declares no parameters in C++ */
struct VIEW_F;
void Func_44d550(struct VIEW_F *v, s16 *xy);
#else
void Func_44d550();
#endif

/* FUNCTION 0x0044cdf0 */
void Func_44cdf0(u32 *ot, s32 count)
{
    u32 *last;

    ot += count;
    ot--;
    for (; count != 0; count--) {
        last = ot;
        ot--;
        *last = ADDR32(ot) | 1;
    }
    *last = ADDR32(&g_48896c) | 1;
}

/* FUNCTION 0x0044ce30 */
void Func_44ce30(u32 *tag, u32 *prim)
{
    u32 v = *tag;

    *prim = v & ~1;
    *tag = (v & 1) | ADDR32(prim);
}

/* FUNCTION 0x0044ce50 */
void Func_44ce50(u32 *dst, void *value)
{
    *dst = ADDR32(value);
}

/* FUNCTION 0x0044ce60 */
void Func_44ce60(u32 *tag, u32 value, u32 *prim)
{
    u32 low = *tag & 1;

    *prim = ((*prim ^ *tag) & 1) ^ *tag;
    low |= value;
    *tag = low;
}

/* FUNCTION 0x0044ce90 */
DLINK *MRCreateOT_44ce90(u16 shift, u16 b, void *c)
{
    s32 n = 1 << shift;
    DLINK *e = (DLINK *)MRAllocMem_446c60(n * 8 + 0x2c, "MR_OT");
    DLINK *p;

    p = g_MROT_root_ptr_e_49afdc->prev;
    e->prev = p;
    if (p != 0)
        g_MROT_root_ptr_e_49afdc->prev->next = e;
    g_MROT_root_ptr_e_49afdc->prev = e;
    e->next = g_MROT_root_ptr_e_49afdc;
    g_MRNumber_of_OTs_b_49afe0++;
    e->field_0c = shift;
    e->field_0e = b;
    e->field_14 = (s32)ADDR32(c);
    e->field_08 = 0;
    e->field_28 = 0;
    e->field_18 = 0;
    e->field_1c = 0;
    e->field_20[0] = e->field_2c;
    e->field_20[1] = e->field_2c + n;
    Func_44cdf0(e->field_20[0], (u16)(1 << e->field_0c));
    Func_44cdf0(e->field_20[1], (u16)(1 << e->field_0c));
    return e;
}

/* FUNCTION 0x0044cf60 */
void MRKillOT_44cf60(DLINK *e)
{
    e->next->prev = e->prev;
    if (e->prev != 0)
        e->prev->next = e->next;
    MRFreeMem_446e00(e);
    g_MRNumber_of_OTs_b_49afe0--;
}

/* FUNCTION 0x0044cf90 */
void MRClearOTs_44cf90(s32 buffer)
{
    DLINK *e;

    for (e = g_MROT_root_ptr_e_49afdc->prev; e != 0; e = e->prev) {
        e->field_08 &= ~1;
        Func_44cdf0(e->field_20[buffer], (u16)(1 << e->field_0c));
    }
}

/* FUNCTION 0x0044cfd0 */
void MRKillAllOTs_44cfd0(void)
{
    while (g_MROT_root_ptr_e_49afdc->prev != 0)
        MRKillOT_44cf60(g_MROT_root_ptr_e_49afdc->prev);
}

/* FUNCTION 0x0044d000 */
void MRInitialiseCallbacks_44d000(void)
{
    g_MRFrame_number_l_49aa98 = 0;
    g_49aa9c = -1;
    g_49aaa4 = -1;
    g_49ab2c = -1;
    g_49ab30 = -1;
}

/* FUNCTION 0x0044d030 */
void MRSetGatsoImage_44d030(void *a)
{
}

/* FUNCTION 0x0044d040 */
s32 MRCreateDisplay_44d040(void)
{
    PIXFMT_44D *pf;

    SetActiveWindow(ADDR32(g_49ab40.field_04));
    SetFocus(ADDR32(g_49ab40.field_04));
    g_49ab40.field_08 = PTR_OF(void *, GetDC(ADDR32(g_49ab40.field_04)));
    g_MRDisplay_ptr_488980->field_4c = 0;
    g_MRDisplay_ptr_488980->field_4e = 0;
    g_MRDisplay_ptr_488980->field_50 = g_MRDisplay_ptr_488980->field_10[0];
    g_MRDisplay_ptr_488980->field_52 = g_MRDisplay_ptr_488980->field_10[1];
    g_MRDisplay_ptr_488980->field_54 = 0;
    g_MRDisplay_ptr_488980->field_56 = 0;
    g_MRDisplay_ptr_488980->field_58 = g_MRDisplay_ptr_488980->field_10[0];
    g_MRDisplay_ptr_488980->field_5a = g_MRDisplay_ptr_488980->field_10[1];
    if (g_488984->field_04() == 0)
        return 0;
    g_49ab40.field_48 |= 1;
    MREnableDisplayClear_44d4b0();
    MRSetDisplayClearColour_44d4f0(0, 0, 0);
    g_MRFrame_index_49aaa0 = 0;
    MRClearDisplay_44d400();
    MRShowDisplay_44d3f0();
    pf = &g_MRDisplay_ptr_488980->field_24;
    g_499284 = 24 - Func_446f20(pf->field_0e);
    g_499290 = 24 - Func_446f20(pf->field_08);
    g_49928c = 24 - Func_446f20(pf->field_0a);
    g_499288 = 24 - Func_446f20(pf->field_0c);
    ShowCursor(0);
    return 1;
}

/* FUNCTION 0x0044d1b0 */
void MRKillDisplay_44d1b0(void)
{
    PTR32(VIEWPORT) *list = g_MRViewport_root_ptr_49a848;

    g_MRDisplay_ptr_488980->field_48 &= ~1;
    if (g_488984 != 0)
        g_488984->field_10(0);
    MRHideDisplay_44d3e0();
    if (g_488984 != 0)
        g_488984->field_08();
    if (list != 0) {
        while (*list != 0)
            MRKillViewport_44dc80(*list);
    }
    if (g_49ab40.field_04 != 0)
        ReleaseDC(g_MRDisplay_ptr_488980->field_04, g_MRDisplay_ptr_488980->field_08);
    g_49ab40.field_08 = 0;
}

/* FUNCTION 0x0044d230 */
void MRSwapDisplay_44d230(void)
{
    PTR32(VIEWPORT) *list = g_MRViewport_root_ptr_49a848;
    VIEWPORT *vp;

    if (g_MRDisplay_ptr_488980->field_48 & 2) {
        g_49aaa8 = 1;
        EnterCriticalSection(g_49aa80);
        g_49aa70 = g_MRFrame_index_49aaa0;
        g_MRFrame_index_49aaa0 ^= 1;
        g_49ab28 = g_MRFrame_index_49aaa0;
        LeaveCriticalSection(g_49aa80);
        EnterCriticalSection(g_49ab10);
        g_488984->field_14();
        g_488984->field_10(0);
        g_488984->field_0c();
        g_488984->field_2c();
        for (vp = *list; vp != 0; vp = vp->next) {
            if (!(vp->field_08 & 4)) {
                if (vp->field_40[g_49aa70].flags & 2) {
                    vp->field_40[g_49aa70].xy = vp->field_24[g_49aa70];
                    Func_44d550(PORT_CAST(struct VIEW_F *)vp, PORT_CAST(s16 *)&vp->field_40[g_49aa70]);
                    vp->field_40[g_49aa70].flags &= ~2;
                } else if (g_MRDisplay_ptr_488980->field_40 > 1) {
                    Func_44d550(PORT_CAST(struct VIEW_F *)vp, PORT_CAST(s16 *)&vp->field_40[g_49aa70]);
                }
                g_488984->field_34(vp, vp->field_5c[g_49aa70] + vp->field_50 - 1);
            }
        }
        g_488984->field_30();
        LeaveCriticalSection(g_49ab10);
        g_49aaa8 = 0;
        g_MRFrame_number_l_49aa98++;
    }
}

/* FUNCTION 0x0044d380 */
void MRClearAllViewportOTs_44d380(void)
{
    VIEWPORT *vp;
    u32 *ot;

    if (g_MRViewport_root_ptr_49a848 != 0) {
        for (vp = *g_MRViewport_root_ptr_49a848; vp != 0; vp = vp->next) {
            Func_44cdf0(vp->field_5c[g_MRFrame_index_49aaa0], vp->field_50);
            ot = vp->field_5c[g_MRFrame_index_49aaa0];
            vp->field_64 = ot;
            if (g_49aa68 == vp)
                g_49a854 = ot;
        }
        MRClearOTs_44cf90(g_MRFrame_index_49aaa0);
    }
}

/* FUNCTION 0x0044d3e0 */
void MRHideDisplay_44d3e0(void)
{
    g_MRDisplay_ptr_488980->field_48 &= ~2;
}

/* FUNCTION 0x0044d3f0 */
void MRShowDisplay_44d3f0(void)
{
    g_MRDisplay_ptr_488980->field_48 |= 2;
}

/* FUNCTION 0x0044d400 */
void MRClearDisplay_44d400(void)
{
    VIEWPORT *vp = (VIEWPORT *)g_MRViewport_root_ptr_49a848;

    EnterCriticalSection(g_49ab10);
    g_488984->field_10(0);
    for (vp = vp->next; vp != 0; vp = vp->next) {
        Func_44cdf0(vp->field_5c[0], vp->field_50);
        Func_44cdf0(vp->field_5c[1], vp->field_50);
    }
    g_488984->field_0c();
    LeaveCriticalSection(g_49ab10);
}

/* FUNCTION 0x0044d470 */
void MRClearViewportOT_44d470(VIEWPORT *vp)
{
    g_488984->field_10(0);
    Func_44cdf0(vp->field_5c[0], vp->field_50);
    Func_44cdf0(vp->field_5c[1], vp->field_50);
}

/* FUNCTION 0x0044d4b0 */
s32 MREnableDisplayClear_44d4b0(void)
{
    s32 *flag = &g_MRDisplay_ptr_488980->field_60;
    s32 was_set = *flag == 1;

    *flag = 1;
    return was_set;
}

/* FUNCTION 0x0044d4d0 */
s32 MRDisableDisplayClear_44d4d0(void)
{
    s32 *flag = &g_MRDisplay_ptr_488980->field_60;
    s32 was_set = *flag == 1;

    *flag = 0;
    return was_set;
}

/* FUNCTION 0x0044d4f0 */
void MRSetDisplayClearColour_44d4f0(u8 r, u8 g, u8 b)
{
    g_MRDisplay_ptr_488980->field_5c = (g << 8) | (b << 16) | r;
    g_488984->field_28(r, g, b);
}

/* FUNCTION 0x0044d540 */
void MRInitialiseGatso_44d540(void)
{
}

/* FUNCTION 0x0044d550 */
void Func_44d550(VIEW_F *v, s16 *xy)
{
    v->field_2c = (float)xy[0];
    v->field_30 = (float)xy[1];
}
/* ---- Variables ---- */
#ifndef FROGGER_PORT
s32 g_49aa70;
u8 g_49aa80[24];
s32 g_MRFrame_number_l_49aa98;
s32 g_49aa9c;
s32 g_MRFrame_index_49aaa0;
s32 g_49aaa4;
s32 g_49aaa8;
u8 g_49aab0[96];
u8 g_49ab10[24];
s32 g_49ab28;
s32 g_49ab2c;
s32 g_49ab30;
OPTIONS_44D g_49ab40;
u8 g_49afb0[44];
PTR32(DLINK) g_MROT_root_ptr_e_49afdc;
s16 g_MRNumber_of_OTs_b_49afe0;
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u44cdf0.h"
u32 g_48896c = {
#include "48896c.h"
};
#endif
