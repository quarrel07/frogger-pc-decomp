/* FROGGER.EXE, functions 0x44d580 to 0x44ec00. */
#include <stddef.h>
#include "frogger.h"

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
} OPTIONS_44D;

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

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* Screen rectangle. */
typedef struct RECT_44D {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} RECT_44D;

/* Model part: 0x2c bytes, primitive count at 0x18. */
typedef struct MPART_44D {
    u32 field_00[6];
    u32 field_18;
    u32 field_1c[4];
} MPART_44D;

typedef struct MOF_44D {
    u32 field_00[3];
    u32 field_0c;
    MPART_44D parts[1];
} MOF_44D;

typedef struct MSEL_44D {
    u16 field_00[3];
    u16 field_06;
} MSEL_44D;

typedef struct MBANK_44D {
    u32 field_00[6];
    PTR32(PTR32(MOF_44D)) field_18;
} MBANK_44D;

typedef struct MENV_44D {
    u32 field_00[2];
    u16 field_08;
    u16 field_0a;
    u32 field_0c[2];
    PTR32(MBANK_44D) field_14;
    u32 field_18[2];
    PTR32(PTR32(MSEL_44D)) field_20;
} MENV_44D;

typedef struct MREF_44D {
    PTR32(MENV_44D) env;
    u32 field_04;
} MREF_44D;

typedef struct MFLAGS_44D {
    u32 field_00[5];
    PTR32(u8) field_14;
    u32 field_18[5];
    PTR32(PTR32(u8)) field_2c;
} MFLAGS_44D;

typedef struct MHOLD_44D {
    u32 field_00[8];
    PTR32(MFLAGS_44D) field_20;
} MHOLD_44D;

/* Object handed to a viewport: type at 0x08, use count at 0x18. */
typedef struct MOBJ_44D {
    u32 field_00[2];
    u16 type;
    u16 field_0a;
    u32 field_0c[3];
    s32 field_18;
    u32 field_1c[3];
    PTR32(MHOLD_44D) field_28;
    PTR32(void) field_2c;
} MOBJ_44D;

typedef struct MESI_44D {
    PTR32(struct MESI_44D) next;
    PTR32(PTR32(struct MESI_44D)) prev;
    PTR32(MOBJ_44D) owner;
    u16 field_0c;
    u16 field_0e;
    u32 field_10[2];
    PTR32(u32) prims;
    u16 count;
    u16 field_1e;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    u32 field_2c[1];
} MESI_44D;

typedef struct LINST_44D {
    PTR32(struct LINST_44D) next;
    PTR32(PTR32(struct LINST_44D)) prev;
    PTR32(MOBJ_44D) owner;
} LINST_44D;

typedef struct SPRIM_44D {
    u32 field_00;
    u16 field_04[22];
} SPRIM_44D;

typedef struct SINST_44D {
    PTR32(struct SINST_44D) next;
    PTR32(PTR32(struct SINST_44D)) prev;
    PTR32(MOBJ_44D) owner;
    u32 field_0c;
    SPRIM_44D prim[2];
    u32 field_70;
    u32 field_74;
    u32 field_78;
    u16 field_7c;
    u16 field_7e;
    u16 field_80;
} SINST_44D;

typedef struct PGOBJ_44D {
    u32 field_00[2];
    FPTR32(void, __cdecl, init, (void *inst));
    u32 field_0c;
    FPTR32(void, __cdecl, update, (void *inst, VIEWPORT *vp));
    u32 field_14;
    u16 field_18;
    u8 field_1a[0x1c];
    u16 field_36;
} PGOBJ_44D;

typedef struct PINST_44D {
    PTR32(struct PINST_44D) next;
    PTR32(PTR32(struct PINST_44D)) prev;
    PTR32(MOBJ_44D) owner;
    PTR32(u8) field_0c;
    PTR32(u8) field_10;
    u16 field_14;
    u16 field_16;
} PINST_44D;

struct PRIMG_44E;

/* Linked object with a shared owner record. */
typedef struct OWNER_44E {
    u32 field_00[6];
    s32 field_18;
    u32 field_1c[4];
    PTR32(s16) field_2c;
} OWNER_44E;

typedef struct OBJ_44E {
    PTR32(struct OBJ_44E) next;
    PTR32(PTR32(struct OBJ_44E)) prev;
    PTR32(OWNER_44E) owner;
    s16 field_0c;
    u16 field_0e;
    u32 field_10;
    s16 field_14;
    s16 field_16;
    PTR32(PTR32(void)) field_18;
    u32 field_1c[2];
    s32 field_24;
} OBJ_44E;

typedef struct TARGET_44E {
    u32 field_00[2];
    u16 field_08;
    u8 field_0a[0x14a];
    u8 rgb[3];
} TARGET_44E;

typedef struct OBJ_44E3 {
    PTR32(struct OBJ_44E3) next;
    PTR32(PTR32(struct OBJ_44E3)) prev;
    PTR32(OWNER_44E) owner;
    u32 field_0c[28];
    s16 field_7c;
    u16 field_7e;
    s16 field_80;
} OBJ_44E3;

typedef struct ENVI_44E {
    PTR32(struct ENVI_44E) next;
    PTR32(PTR32(struct ENVI_44E)) prev;
    PTR32(struct ENVO_44E) owner;
    u32 field_0c[1];
    s16 field_10;
    s16 timer;
    u32 field_14;
    s32 frame;
} ENVI_44E;

typedef struct ENVO_44E {
    u16 field_00[4];
    u16 field_08;
    u16 field_0a[3];
    s16 field_10;
} ENVO_44E;

typedef struct FXI_44E {
    PTR32(struct FXI_44E) next;
    PTR32(PTR32(struct FXI_44E)) prev;
    u8 field_08[0x96];
    s16 timer;
    s16 frame;
} FXI_44E;

typedef struct CAMI_44E {
    PTR32(struct CAMI_44E) next;
    PTR32(PTR32(struct CAMI_44E)) prev;
    u8 field_08[0x42];
    s16 frame;
    u32 field_4c;
    s16 timer;
} CAMI_44E;

typedef void (*KILLFN_44E)(void *inst, VIEWPORT *vp);

typedef struct ITEM_44EA {
    PTR32(struct ITEM_44EA) next;
    u8 field_04[0x9a];
    s16 field_9e;
} ITEM_44EA;

#ifdef FROGGER_PORT   /* back to the type declared first, as before the functions were sorted */
#undef g_488720
#endif

typedef struct SHIFT_44EC {
    u8 field_00[0x54];
    s16 field_54;
    s16 field_56;
    s16 field_58;
} SHIFT_44EC;

#ifndef FROGGER_PORT   /* declared by the system headers */
void *memset(void *dst, int value, unsigned int size);
#endif

#ifndef FROGGER_PORT   /* declared by the system headers */
void *memset(void *dst, int value, unsigned int size);
#endif

void *MRAllocMem_446c60(u32 size, const char *name);
void Func_44cdf0(u32 *ot, s32 count);
void MRFreeMem_446e00(void *memory);
void MRKillViewport_44dc80(VIEWPORT *vp);
__declspec(dllimport) void __stdcall EnterCriticalSection(void *section);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void *section);
void MRClearViewportOT_44d470(VIEWPORT *vp);

#ifdef FROGGER_PORT   /* () declares no parameters in C++ */
void MRAnimRemoveEnvInstanceFromViewportPhysically_453d00(void *inst, s32 arg);
#else
void MRAnimRemoveEnvInstanceFromViewportPhysically_453d00();
#endif

#ifdef FROGGER_PORT   /* the definition's parameter types */
struct OBJ_44E;
void MRRemoveMeshInstanceFromViewportPhysically_44e2d0(struct OBJ_44E *o);
#else
void MRRemoveMeshInstanceFromViewportPhysically_44e2d0();
#endif

#ifdef FROGGER_PORT   /* () declares no parameters in C++ */
struct OBJ_44E;
struct TARGET_44E;
void MRRemoveLightInstanceFromViewportPhysically_44e210(struct OBJ_44E *o, struct TARGET_44E *target);
#else
void MRRemoveLightInstanceFromViewportPhysically_44e210();
#endif

#ifdef FROGGER_PORT   /* the definition's parameter types */
struct OBJ_44E3;
void MRRemove3DSpriteInstanceFromViewportPhysically_44e350(struct OBJ_44E3 *o);
#else
void MRRemove3DSpriteInstanceFromViewportPhysically_44e350();
#endif

#ifdef FROGGER_PORT   /* () declares no parameters in C++ */
void MRRemovePgenInstanceFromViewportPhysically_44e3c0(struct OBJ_44E *o);
#else
void MRRemovePgenInstanceFromViewportPhysically_44e3c0();
#endif

#ifdef FROGGER_PORT   /* the definition's parameter types */
void MRRemove2DSpriteFromViewportPhysically_44e410(OBJ_44E *o);
#else
void MRRemove2DSpriteFromViewportPhysically_44e410();
#endif

#ifdef FROGGER_PORT   /* () declares no parameters in C++ */
void MRRemoveTextAreaFromViewportPhysically_44e440(struct OBJ_44E *o);
#else
void MRRemoveTextAreaFromViewportPhysically_44e440();
#endif

u32 MRPresetPartPrims_44ee30(struct PRIMG_44E *part, u8 *p, s32 mode, s16 arg);
void MRKillLight_458870(OWNER_44E *owner);
void MRKillMesh_457c90(OWNER_44E *owner);
void MRKill3DSprite_454150(OWNER_44E *owner);
void MRKillPgen_44fcd0(OWNER_44E *owner);
void Func_447e30(s32 a, s32 b, u32 c);
void MRAnimDisplayMeshInstance_4517b0(MESI_44D *inst, VIEWPORT *vp);
void MRStaticDisplayMeshInstance_45c700(MESI_44D *inst, VIEWPORT *vp, u8 lod, u8 frame);
void MRDisplay3DSpriteInstance_4545e0(SINST_44D *inst, VIEWPORT *vp);
void MRDisplay2DSprite_4541e0(FXI_44E *inst, VIEWPORT *vp);
void MRRenderTextArea_45a560(CAMI_44E *inst);
void MRProcessEffect_45b870(VIEWPORT *vp);
void MRUpdateViewportLightMatrix_458940(VIEWPORT *vp);
void MRUpdateViewportColourMatrix_458880(VIEWPORT *vp);
void MRAnimKillEnv_452b70(ENVO_44E *env);
void Func_447860(MATRIX_44 *src, MATRIX_44 *dst);
void Func_447c70(MATRIX_44 *a, MATRIX_44 *b, MATRIX_44 *out);
void MRProcessSpriteAnim_454f50(ITEM_44EA *item);

extern PTR32(OPTIONS_44D) g_MRDisplay_ptr_488980;
extern PTR32(PTR32(VIEWPORT)) g_MRViewport_root_ptr_49a848;
extern s32 g_MRFrame_index_49aaa0;
extern PTR32(VIEWPORT) g_49aa68;
extern PTR32(u32) g_49a854;
extern s16 g_49aa64;
extern PTR32(VIEWPORT) g_49a850;
extern u8 g_49ab10[];
extern PTR32(u32) g_488720;
extern s16 g_49aa66;
extern s16 g_49aa5c;
extern s32 g_49aa60;
extern s32 g_49aa6c;
extern PTR32(u32) g_49a85c;
extern s16 g_49a84c;
extern s16 g_49a858;
extern s16 g_49a84e;
extern s16 g_49a844;
extern PTR32(u32) g_MRWorldtrans_ptr_4ab620;

/* FUNCTION 0x0044d580 */
void MRMoveViewport_44d580(VIEWPORT *vp, s16 x, s16 y)
{
    s16 y1;
    s32 max_x;
    s32 x0;
    s16 y0;
    s16 w;
    s16 h;
    s16 x1;
    s32 max_y;

    vp->field_0c = x;
    vp->field_0e = y;
    w = vp->field_10;
    h = vp->field_12;
    if (g_MRDisplay_ptr_488980->field_50 - 1 < x || g_MRDisplay_ptr_488980->field_52 - 1 < y || w + x < 0 || h + y < 0)
        vp->field_08 |= 4;
    else
        vp->field_08 &= ~4;
    max_x = g_MRDisplay_ptr_488980->field_50 - 1;
    x0 = MAX(MIN(max_x, x), 0);
    x1 = MAX(MIN(w + x - 1, max_x), 0);
    max_y = g_MRDisplay_ptr_488980->field_52 - 1;
    y0 = MAX(MIN(max_y, y), 0);
    y1 = MAX(MIN(h + y - 1, max_y), 0);
    vp->field_14[0] = g_MRDisplay_ptr_488980->field_4c + x0;
    vp->field_14[1] = g_MRDisplay_ptr_488980->field_4e + y0;
    vp->field_14[2] = x1 - x0 + 1;
    vp->field_14[3] = y1 - y0 + 1;
    vp->field_14[4] = g_MRDisplay_ptr_488980->field_54 + x0;
    vp->field_14[5] = g_MRDisplay_ptr_488980->field_56 + y0;
    vp->field_14[6] = x1 - x0 + 1;
    vp->field_14[7] = y1 - y0 + 1;
    ((s16 *)vp->field_24)[0] = g_MRDisplay_ptr_488980->field_4c + x;
    ((s16 *)vp->field_24)[1] = g_MRDisplay_ptr_488980->field_4e + y;
    ((s16 *)vp->field_24)[2] = g_MRDisplay_ptr_488980->field_54 + x;
    ((s16 *)vp->field_24)[3] = g_MRDisplay_ptr_488980->field_56 + y;
    vp->field_40[0].flags |= 2;
    vp->field_40[1].flags |= 2;
}

/* FUNCTION 0x0044d700 */
void MRMoveViewportAbs_44d700(void)
{
}

/* Set a viewport's screen rectangle (whole display when r is 0). */
/* FUNCTION 0x0044d710 */
void MRChangeViewport_44d710(VIEWPORT *vp, RECT_44D *r)
{
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    s16 x0;
    s16 x1;
    s16 y1;
    s32 max_x;
    s32 max_y;
    s16 sx;
    s16 sy;
    RECT_44D local;
    s16 y0;

    if (r != 0) {
        x = r->x;
        y = r->y;
        h = r->h;
        w = r->w;
    } else {
        r = &local;
        r->x = x = 0;
        r->y = y = 0;
        r->w = w = g_MRDisplay_ptr_488980->field_50;
        r->h = h = g_MRDisplay_ptr_488980->field_52;
    }
    vp->field_0c = x;
    vp->field_0e = y;
    vp->field_10 = w;
    *(float *)&vp->field_2c[2] = (float)w;
    vp->field_12 = h;
    *(float *)&vp->field_2c[3] = (float)h;
    if (g_MRDisplay_ptr_488980->field_50 - 1 < r->x || g_MRDisplay_ptr_488980->field_52 - 1 < y || w + x < 0 || h + y < 0)
        vp->field_08 |= 4;
    else
        vp->field_08 &= ~4;
    max_x = g_MRDisplay_ptr_488980->field_50 - 1;
    x0 = MAX(MIN(max_x, x), 0);
    x1 = MAX(MIN(w + x - 1, max_x), 0);
    max_y = g_MRDisplay_ptr_488980->field_52 - 1;
    y0 = MAX(MIN(max_y, y), 0);
    y1 = MAX(MIN(h + y - 1, max_y), 0);
    vp->field_14[0] = g_MRDisplay_ptr_488980->field_4c + x0;
    vp->field_14[1] = g_MRDisplay_ptr_488980->field_4e + y0;
    vp->field_14[2] = x1 - x0 + 1;
    vp->field_14[3] = y1 - y0 + 1;
    vp->field_14[4] = g_MRDisplay_ptr_488980->field_54 + x0;
    vp->field_14[5] = g_MRDisplay_ptr_488980->field_56 + y0;
    vp->field_14[6] = x1 - x0 + 1;
    vp->field_14[7] = y1 - y0 + 1;
    vp->field_3c = r->w >> 1;
    vp->field_3e = r->h >> 1;
    ((s16 *)vp->field_24)[0] = g_MRDisplay_ptr_488980->field_4c + x;
    ((s16 *)vp->field_24)[1] = g_MRDisplay_ptr_488980->field_4e + y;
    ((s16 *)vp->field_24)[2] = g_MRDisplay_ptr_488980->field_54 + x;
    ((s16 *)vp->field_24)[3] = g_MRDisplay_ptr_488980->field_56 + y;
    vp->field_40[0].flags |= 2;
    vp->field_40[1].flags |= 2;
    *(u32 *)&vp->field_6c.m[0][0] = 0x1000;
    *(u32 *)&vp->field_6c.m[0][2] = 0;
    *(u32 *)&vp->field_6c.m[1][1] = 0x1000;
    *(u32 *)&vp->field_6c.m[2][0] = 0;
    vp->field_6c.m[2][2] = 0x1000;
    sx = (w << 12) / 320;
    sy = (h << 12) / 240;
    vp->field_6c.m[0][0] = sx;
    vp->field_6c.m[1][1] = sy;
    if (sx == 0x1000 && sy == 0x1000)
        vp->field_08 |= 0x20;
    else
        vp->field_08 &= ~0x20;
}

/* Create a viewport with two ordering tables of 1 << shift entries. */
/* FUNCTION 0x0044d990 */
VIEWPORT *MRCreateViewport_44d990(RECT_44D *r, s32 mode, u16 shift, u16 prio)
{
    PTR32(VIEWPORT) *link = g_MRViewport_root_ptr_49a848;
    RECT_44D local;
    VIEWPORT *vp;

    if (r == 0) {
        local.x = 0;
        local.y = 0;
        local.w = g_MRDisplay_ptr_488980->field_50;
        local.h = g_MRDisplay_ptr_488980->field_52;
        r = &local;
    }
    vp = (VIEWPORT *)MRAllocMem_446c60(0x1fc, "VIEWPORT");
    while (*link != 0) {
        if ((*link)->field_ae < prio)
            break;
        link = (PTR32(VIEWPORT) *)*link;
    }
    vp->next = *link;
    vp->field_04 = ADDR32(link);
    *link = vp;
    g_MRDisplay_ptr_488980->field_40++;
    g_49aa64++;
    vp->lists[0] = (PTR32(void) *)&vp->field_b0[0];
    *vp->lists[0] = 0;
    vp->lists[1] = (PTR32(void) *)&vp->field_b0[2];
    *vp->lists[1] = 0;
    vp->lists[2] = (PTR32(void) *)&vp->field_b0[4];
    *vp->lists[2] = 0;
    vp->lists[5] = (PTR32(void) *)&vp->field_b0[10];
    *vp->lists[5] = 0;
    vp->lists[4] = (PTR32(void) *)&vp->field_b0[8];
    *vp->lists[4] = 0;
    vp->lists[3] = (PTR32(void) *)&vp->field_b0[6];
    *vp->lists[3] = 0;
    vp->lists[6] = (PTR32(void) *)&vp->field_b0[12];
    *vp->lists[6] = 0;
    vp->field_0a = 0;
    vp->field_10 = r->w;
    vp->field_12 = r->h;
    *(float *)&vp->field_2c[2] = (float)r->w;
    *(float *)&vp->field_2c[3] = (float)r->h;
    *(u16 *)&vp->field_58 = 0x4000;
    vp->field_50 = 1 << shift;
    vp->field_54 = shift;
    vp->field_56 = 14 - shift;
    vp->field_5c[0] = MRAllocMem_446c60(vp->field_50 * 4, "VPORTOT0");
    vp->field_5c[1] = MRAllocMem_446c60(vp->field_50 * 4, "VPORTOT1");
    vp->field_64 = vp->field_5c[g_MRFrame_index_49aaa0];
    Func_44cdf0(vp->field_5c[0], vp->field_50);
    Func_44cdf0(vp->field_5c[1], vp->field_50);
    vp->field_3c = r->w >> 1;
    vp->field_3e = r->h >> 1;
    vp->field_68 = 0;
    vp->field_ac = 1000;
    vp->field_108[0] = 0;
    vp->field_108[1] = 0;
    vp->field_108[2] = 0;
    vp->field_10c = 0;
    vp->field_110 = 100;
    vp->field_154[0] = 0;
    vp->field_154[1] = 0;
    vp->field_154[2] = 0;
    vp->field_134[0] = 0;
    vp->field_134[1] = 0;
    vp->field_134[2] = 0;
    vp->field_134[3] = 0;
    *(u16 *)&vp->field_134[4] = 0;
    if (mode == 0) {
        vp->field_08 = 0;
        MRMoveViewport_44d580(vp, r->x, r->y);
    } else {
        vp->field_08 = 8;
        ((void (*)(VIEWPORT *, RECT_44D *, s32))MRMoveViewportAbs_44d700)(vp, r, mode);
    }
    vp->field_ae = prio;
    *((u16 *)&vp->field_104 + 1) = 0;
    memset((u8 *)vp + 0x158, 0, 0xa4);
    *(u32 *)((u8 *)vp + 0x158) = 0;
    if (g_49aa68 == 0) {
        g_49aa68 = vp;
        g_49a854 = vp->field_64;
        g_49a850 = vp;
    }
    *(u32 *)&vp->field_6c.m[0][0] = 0x1000;
    *(u32 *)&vp->field_6c.m[0][2] = 0;
    *(u32 *)&vp->field_6c.m[1][1] = 0x1000;
    *(u32 *)&vp->field_6c.m[2][0] = 0;
    vp->field_6c.m[2][2] = 0x1000;
    vp->field_6c.m[0][0] = (s16)((vp->field_10 << 12) / 320);
    vp->field_6c.m[1][1] = (s16)((vp->field_12 << 12) / 240);
    if (vp->field_6c.m[0][0] == 0x1000 && vp->field_6c.m[1][1] == 0x1000)
        vp->field_08 |= 0x20;
    else
        vp->field_08 &= ~0x20;
    return vp;
}

/* FUNCTION 0x0044dc80 */
void MRKillViewport_44dc80(VIEWPORT *vp)
{
    PTR32(void) *list;

    EnterCriticalSection(g_49ab10);
    MRClearViewportOT_44d470(vp);
    MRFreeMem_446e00(vp->field_5c[0]);
    MRFreeMem_446e00(vp->field_5c[1]);
    list = vp->lists[6];
    while (*list != 0)
        MRAnimRemoveEnvInstanceFromViewportPhysically_453d00(*list, ADDR32(vp));
    list = vp->lists[1];
    while (*list != 0)
        MRRemoveMeshInstanceFromViewportPhysically_44e2d0(PORT_CAST(struct OBJ_44E *)(*list) VC_ARG(vp));
    list = vp->lists[2];
    while (*list != 0)
        MRRemoveLightInstanceFromViewportPhysically_44e210(PORT_CAST(struct OBJ_44E *)(*list), PORT_CAST(struct TARGET_44E *)vp);
    list = vp->lists[4];
    while (*list != 0)
        MRRemove3DSpriteInstanceFromViewportPhysically_44e350(PORT_CAST(struct OBJ_44E3 *)(*list) VC_ARG(vp));
    list = vp->lists[3];
    while (*list != 0)
        MRRemovePgenInstanceFromViewportPhysically_44e3c0(PORT_CAST(struct OBJ_44E *)(*list) VC_ARG(vp));
    list = vp->lists[5];
    while (*list != 0)
        MRRemove2DSpriteFromViewportPhysically_44e410(PORT_CAST(OBJ_44E *)(*list) VC_ARG(vp));
    list = vp->lists[0];
    while (*list != 0)
        MRRemoveTextAreaFromViewportPhysically_44e440(PORT_CAST(struct OBJ_44E *)(*list) VC_ARG(vp));
    if (g_49aa68 == vp) {
        g_49aa68 = 0;
        g_49a854 = 0;
    }
    *PTR_OF(PTR32(VIEWPORT) *, vp->field_04) = vp->next;
    if (vp->next != 0)
        vp->next->field_04 = vp->field_04;
    MRFreeMem_446e00(vp);
    g_MRDisplay_ptr_488980->field_40--;
    g_49aa64--;
    LeaveCriticalSection(g_49ab10);
}

/* FUNCTION 0x0044dde0 */
s32 MRSetViewportCamera_44dde0(VIEWPORT *vp, FRAME_44 *frame)
{
    vp->field_68 = frame;
    return 1;
}

/* FUNCTION 0x0044de00 */
void *MRAddObjectToViewport_44de00(MOBJ_44D *obj, VIEWPORT *vp, s16 arg)
{
    switch (obj->type) {
    case 0:
    case 1: {
        MESI_44D *inst;
        MENV_44D *env;
        u8 *flags;
        MPART_44D *parts;
        MOF_44D *mof;
        u16 i;
        u8 *prims;
        MPART_44D *part;
        u16 count;
        u16 j;
        u32 size;
        MREF_44D *ref;
        PTR32(MESI_44D) *list;
        u32 n;
        MESI_44D *head;
        PTR32(u8) *table;
        u16 sel;
        MSEL_44D *entry;
        PTR32(void) *root;

        root = obj->field_2c;
        ref = (MREF_44D *)root[1];
        flags = 0;
        if (obj->type == 0) {
            mof = PTR_OF(MOF_44D *, ref->field_04);
            count = (u16)mof->field_0c;
        } else {
            env = ref->env;
            if (env->field_08 & 4) {
                entry = ((PTR32(MSEL_44D) *)env->field_20[0])[ref->field_04];
                mof = env->field_14->field_18[entry->field_06];
                table = obj->field_28->field_20->field_2c;
                if (table != 0)
                    flags = table[ref->field_04];
            } else {
                sel = env->field_20[0]->field_06;
                mof = env->field_14->field_18[sel];
                flags = obj->field_28->field_20->field_14;
            }
            count = (u16)mof->field_0c;
            if (flags != 0) {
                for (i = 0; i < mof->field_0c; i++) {
                    if (flags[i] & 8)
                        count--;
                }
            }
        }
        n = count * 4 + 0x2c;
        inst = (MESI_44D *)MRAllocMem_446c60(n, "MR_MESI");
        j = 0;
        inst->field_20 = 0;
        inst->prims = inst->field_2c;
        size = 0;
        part = parts = mof->parts;
        inst->field_28 = 0;
        for (i = 0; i < mof->field_0c; i++, part++) {
            if (flags == 0 || !(flags[i] & 8)) {
                inst->prims[j++] = size;
                size += part->field_18 * 2;
            }
        }
        prims = (u8 *)MRAllocMem_446c60(size, "MR_PRIMS");
        j = 0;
        part = parts;
        for (i = 0; i < mof->field_0c; i++, part++) {
            if (flags == 0 || !(flags[i] & 8)) {
                inst->prims[j] += ADDR32(prims);
                MRPresetPartPrims_44ee30((struct PRIMG_44E *)part, PTR_OF(u8 *, inst->prims[j]), 1, arg);
                j++;
            }
        }
        inst->count = count;
        list = (PTR32(MESI_44D) *)vp->lists[1];
        head = *list;
        if ((inst->next = head) != 0)
            (*list)->prev = &inst->next;
        *list = inst;
        inst->prev = list;
        inst->owner = obj;
        inst->field_0c = 0;
        inst->field_24 = 0;
        inst->field_20 = 0;
        inst->field_0e = 0;
        inst->field_1e = 0;
        obj->field_18++;
        return inst;
    }
    case 2: {
        u8 *data;
        PTR32(LINST_44D) *list;
        LINST_44D *inst;

        inst = (LINST_44D *)MRAllocMem_446c60(0xc, "LIGHINST");
        list = (PTR32(LINST_44D) *)vp->lists[2];
        if ((inst->next = *list) != 0)
            (*list)->prev = &inst->next;
        *list = inst;
        inst->prev = list;
        inst->owner = obj;
        data = obj->field_2c;
        switch (*(u16 *)data) {
        case 1:
            vp->field_154[0] += data[4];
            vp->field_154[1] += data[5];
            vp->field_154[2] += data[6];
            break;
        case 2:
            vp->field_08 |= 0xc0;
            break;
        case 4:
            vp->field_08 |= 0x80;
            vp->field_106++;
            break;
        }
        obj->field_18++;
        return inst;
    }
    case 3: {
        SINST_44D *inst;
        PTR32(SINST_44D) *list;

        inst = (SINST_44D *)MRAllocMem_446c60(0x84, "3DSPRINS");
        inst->prim[0].field_00 = 0x20003;
        inst->prim[0].field_04[7] = 1;
        inst->prim[0].field_04[11] = 1;
        inst->prim[0].field_04[15] = 1;
        inst->prim[0].field_04[19] = 1;
        inst->prim[1].field_00 = 0x20003;
        inst->prim[1].field_04[7] = 1;
        inst->prim[1].field_04[11] = 1;
        inst->prim[1].field_04[15] = 1;
        inst->prim[1].field_04[19] = 1;
        inst->field_74 = 0;
        inst->field_78 = 0;
        inst->field_7e = 0;
        list = (PTR32(SINST_44D) *)vp->lists[4];
        if ((inst->next = *list) != 0)
            (*list)->prev = &inst->next;
        *list = inst;
        inst->prev = list;
        inst->owner = obj;
        inst->field_7c = 0;
        inst->field_80 = 0;
        obj->field_18++;
        return inst;
    }
    case 4: {
        PTR32(PINST_44D) *list;
        u16 b;
        u16 a;
        PINST_44D *inst;
        PGOBJ_44D *pg;

        pg = obj->field_2c;
        a = pg->field_36;
        b = pg->field_18;
        inst = (PINST_44D *)MRAllocMem_446c60(a * b * 2 + 0x18, "PGENINST");
        inst->field_0c = (u8 *)(inst + 1);
        inst->field_10 = (u8 *)(inst + 1) + b * a;
        list = (PTR32(PINST_44D) *)vp->lists[3];
        if ((inst->next = *list) != 0)
            (*list)->prev = &inst->next;
        *list = inst;
        inst->prev = list;
        inst->owner = obj;
        inst->field_14 = 0;
        inst->field_16 = 0;
        ((PGOBJ_44D *)inst->owner->field_2c)->init(inst);
        obj->field_18++;
        return inst;
    }
    }
}

/* FUNCTION 0x0044e210 */
void MRRemoveLightInstanceFromViewportPhysically_44e210(OBJ_44E *o, TARGET_44E *target)
{
    s16 *data = o->owner->field_2c;

    *o->prev = o->next;
    if (o->next != 0)
        o->next->prev = o->prev;
    switch ((u16)data[0]) {
    case 1:
        target->rgb[0] -= ((u8 *)data)[4];
        target->rgb[1] -= ((u8 *)data)[5];
        target->rgb[2] -= ((u8 *)data)[6];
        break;
    case 2:
        target->field_08 |= 0xc0;
        break;
    case 4:
        target->field_08 |= 0x80;
        break;
    }
    o->owner->field_18--;
    if (o->owner->field_18 == 0)
        MRKillLight_458870(o->owner);
    MRFreeMem_446e00(o);
}

/* FUNCTION 0x0044e2b0 */
void MRRemoveMeshInstanceFromViewport_44e2b0(OBJ_44E *o)
{
    o->owner->field_18--;
    o->field_0c = 2;
    o->field_24 = g_MRFrame_index_49aaa0;
}

/* FUNCTION 0x0044e2d0 */
void MRRemoveMeshInstanceFromViewportPhysically_44e2d0(OBJ_44E *o VC_ARG(s32 arg))
{
    MRFreeMem_446e00(*o->field_18);
    *o->prev = o->next;
    if (o->next != 0)
        o->next->prev = o->prev;
    if (o->field_0c == 0) {
        o->owner->field_18--;
        if (o->owner->field_18 == 0)
            MRKillMesh_457c90(o->owner);
    }
    MRFreeMem_446e00(o);
}

/* FUNCTION 0x0044e330 */
void MRRemove3DSpriteInstanceFromViewport_44e330(OBJ_44E3 *o)
{
    o->owner->field_18--;
    o->field_7c = 2;
    o->field_80 = (s16)g_MRFrame_index_49aaa0;
}

/* FUNCTION 0x0044e350 */
void MRRemove3DSpriteInstanceFromViewportPhysically_44e350(OBJ_44E3 *o)
{
    *o->prev = o->next;
    if (o->next != 0)
        o->next->prev = o->prev;
    if (o->field_7c == 0) {
        o->owner->field_18--;
        if (o->owner->field_18 == 0)
            MRKill3DSprite_454150(o->owner);
    }
    MRFreeMem_446e00(o);
}

/* FUNCTION 0x0044e3a0 */
void MRRemovePgenInstanceFromViewport_44e3a0(OBJ_44E *o)
{
    o->owner->field_18--;
    o->field_14 = 2;
    o->field_16 = (s16)g_MRFrame_index_49aaa0;
}

/* FUNCTION 0x0044e3c0 */
void MRRemovePgenInstanceFromViewportPhysically_44e3c0(OBJ_44E *o)
{
    *o->prev = o->next;
    if (o->next != 0)
        o->next->prev = o->prev;
    if (o->field_14 == 0) {
        o->owner->field_18--;
        if (o->owner->field_18 == 0)
            MRKillPgen_44fcd0(o->owner);
    }
    MRFreeMem_446e00(o);
}

/* FUNCTION 0x0044e410 */
void MRRemove2DSpriteFromViewportPhysically_44e410(OBJ_44E *o)
{
    *o->prev = o->next;
    if (o->next != 0)
        o->next->prev = o->prev;
    MRFreeMem_446e00(o);
}

/* FUNCTION 0x0044e440 */
void MRRemoveTextAreaFromViewportPhysically_44e440(OBJ_44E *o)
{
    *o->prev = o->next;
    if (o->next != 0)
        o->next->prev = o->prev;
    MRFreeMem_446e00(o);
}

#ifdef FROGGER_PORT   /* C++ allows one type per name: the same storage under the type used from here */
extern PTR32(s32) g_488720_2 __asm__("_g_488720");
#define g_488720 g_488720_2
#else
extern PTR32(s32) g_488720;
#endif

/* FUNCTION 0x0044e470 */
void MRRenderViewport_44e470(VIEWPORT *vp)
{
    SINST_44D *s;
    void *prev;
    PINST_44D *p;
    FXI_44E *f;
    LINST_44D *l;
    ENVI_44E *e;
    MESI_44D *m;
    CAMI_44E *c;
    u8 *data;
    u16 flags;
    u16 *lod;

    for (l = *(PTR32(LINST_44D) *)vp->lists[2]; l != 0; l = l->next) {
        if (l->owner->field_0a & 0x100) {
            prev = l->prev;
            MRRemoveLightInstanceFromViewportPhysically_44e210((OBJ_44E *)l, PORT_CAST(TARGET_44E *)vp);
            l = (LINST_44D *)prev;
        } else {
            data = l->owner->field_2c;
            if (*(u16 *)(data + 2) & 0x200)
                vp->field_08 |= 0x40;
            if (*(u16 *)(data + 2) & 0x100)
                vp->field_08 |= 0x80;
        }
    }
    if (vp->field_08 & 0x40) {
        MRUpdateViewportLightMatrix_458940(vp);
        vp->field_08 &= ~0x40;
    }
    if (vp->field_08 & 0x80) {
        MRUpdateViewportColourMatrix_458880(vp);
        vp->field_08 &= ~0x80;
    }
    g_488720[0x60 / 4] = vp->field_3c << 16;
    g_488720[0x64 / 4] = vp->field_3e << 16;
    g_488720[0x68 / 4] = vp->field_ac;
    g_488720[0x54 / 4] = vp->field_108[0] << 4;
    g_488720[0x58 / 4] = vp->field_108[1] << 4;
    g_488720[0x5c / 4] = vp->field_108[2] << 4;
    Func_447e30(vp->field_10c, vp->field_110, vp->field_ac);
    g_488720[0x40 / 4] = vp->field_134[0];
    g_488720[0x44 / 4] = vp->field_134[1];
    g_488720[0x48 / 4] = vp->field_134[2];
    g_488720[0x4c / 4] = vp->field_134[3];
    g_488720[0x50 / 4] = vp->field_134[4];
    g_488720[0x34 / 4] = vp->field_154[0] << 4;
    g_488720[0x38 / 4] = vp->field_154[1] << 4;
    g_488720[0x3c / 4] = vp->field_154[2] << 4;
    g_49a850 = vp;
    g_49aa66 = vp->field_56;
    g_49aa5c = (s16)vp->field_50;
    g_49aa60 = vp->field_10c;
    g_49aa6c = vp->field_110;
    g_49a85c = vp->field_64;
    g_49a84c = vp->field_10;
    g_49a858 = vp->field_12;
    g_49a84e = vp->field_0c;
    g_49a844 = vp->field_0e;
    g_MRWorldtrans_ptr_4ab620 = 0;

    for (e = *(PTR32(ENVI_44E) *)vp->lists[6]; e != 0; e = e->next) {
        if (e->timer != 0) {
            if ((e->timer -= (s16)(e->frame ^ g_MRFrame_index_49aaa0)) == 0) {
                *e->prev = e->next;
                if (e->next != 0)
                    e->next->prev = e->prev;
                prev = e->prev;
                MRFreeMem_446e00(e);
                e = (ENVI_44E *)prev;
            }
        } else if (e->owner->field_08 & 0x2000) {
            e->owner->field_10--;
            e->timer = 2;
            e->frame = g_MRFrame_index_49aaa0;
            if (e->owner->field_10 == 0)
                MRAnimKillEnv_452b70(e->owner);
        }
    }

    for (m = *(PTR32(MESI_44D) *)vp->lists[1]; m != 0; m = m->next) {
        m->field_0e &= ~1;
        if (m->field_0c != 0) {
            if ((m->field_0c -= (s16)(m->field_24 ^ g_MRFrame_index_49aaa0)) == 0) {
                MRFreeMem_446e00(PTR_OF(void *, m->prims[0]));
                *m->prev = m->next;
                if (m->next != 0)
                    m->next->prev = m->prev;
                prev = m->prev;
                MRFreeMem_446e00(m);
                m = (MESI_44D *)prev;
            }
        } else {
            flags = m->owner->field_0a;
            if (flags & 0x100) {
                ((KILLFN_44E)MRRemoveMeshInstanceFromViewport_44e2b0)(m, vp);
                if (m->owner->field_18 == 0)
                    MRKillMesh_457c90((OWNER_44E *)m->owner);
            } else if (!(flags & 0x40)) {
                data = m->owner->field_2c;
                if (*(u32 *)data & 1) {
                    MRAnimDisplayMeshInstance_4517b0(m, vp);
                } else {
                    lod = ((PTR32(u16) *)data)[1];
                    MRStaticDisplayMeshInstance_45c700(m, vp, (u8)lod[0], (u8)lod[1]);
                }
            }
        }
    }

    for (s = *(PTR32(SINST_44D) *)vp->lists[4]; s != 0; s = s->next) {
        if (s->field_7c != 0) {
            if ((s->field_7c -= (s16)(s->field_80 ^ g_MRFrame_index_49aaa0)) == 0) {
                *s->prev = s->next;
                if (s->next != 0)
                    s->next->prev = s->prev;
                prev = s->prev;
                MRFreeMem_446e00(s);
                s = (SINST_44D *)prev;
            }
        } else {
            flags = s->owner->field_0a;
            if (flags & 0x100) {
                ((KILLFN_44E)MRRemove3DSpriteInstanceFromViewport_44e330)(s, vp);
                if (s->owner->field_18 == 0)
                    MRKill3DSprite_454150((OWNER_44E *)s->owner);
            } else if (!(flags & 0x40)) {
                MRDisplay3DSpriteInstance_4545e0(s, vp);
            }
        }
    }

    for (f = *(PTR32(FXI_44E) *)vp->lists[5]; f != 0; f = f->next) {
        if (f->timer != 0) {
            if ((f->timer -= (s16)(f->frame ^ g_MRFrame_index_49aaa0)) == 0) {
                *f->prev = f->next;
                if (f->next != 0)
                    f->next->prev = f->prev;
                prev = f->prev;
                MRFreeMem_446e00(f);
                f = (FXI_44E *)prev;
            }
        } else {
            MRDisplay2DSprite_4541e0(f, vp);
        }
    }

    for (c = *(PTR32(CAMI_44E) *)vp->lists[0]; c != 0; c = c->next) {
        if (c->timer != 0) {
            if ((c->timer -= (s16)(c->frame ^ g_MRFrame_index_49aaa0)) == 0) {
                *c->prev = c->next;
                if (c->next != 0)
                    c->next->prev = c->prev;
                prev = c->prev;
                MRFreeMem_446e00(c);
                c = (CAMI_44E *)prev;
            }
        } else {
            MRRenderTextArea_45a560(c);
        }
    }

    if (vp->field_158 != 0)
        MRProcessEffect_45b870(vp);

    for (p = *(PTR32(PINST_44D) *)vp->lists[3]; p != 0; p = p->next) {
        if (p->field_14 != 0) {
            if ((p->field_14 -= (s16)(p->field_16 ^ g_MRFrame_index_49aaa0)) == 0) {
                *p->prev = p->next;
                if (p->next != 0)
                    p->next->prev = p->prev;
                prev = p->prev;
                MRFreeMem_446e00(p);
                p = (PINST_44D *)prev;
            }
        } else if (p->owner->field_0a & 0x100) {
            ((KILLFN_44E)MRRemovePgenInstanceFromViewport_44e3a0)(p, vp);
            if (p->owner->field_18 == 0)
                MRKillPgen_44fcd0((OWNER_44E *)p->owner);
        } else {
            ((PGOBJ_44D *)p->owner->field_2c)->update(p, vp);
        }
    }
    vp->field_0a++;
}

/* FUNCTION 0x0044e9c0 */
void MRUpdateViewportRenderMatrices_44e9c0(void)
{
    VIEWPORT *vp;
    MATRIX_44 m;

    for (vp = *g_MRViewport_root_ptr_49a848; vp != 0; vp = vp->next) {
        if (vp->field_68 != 0) {
            if (vp->field_08 & 0x20) {
                Func_447860(&vp->field_68->mat, &vp->field_8c);
            } else {
                Func_447860(&vp->field_68->mat, &m);
                Func_447c70(&vp->field_6c, &m, &vp->field_8c);
            }
            vp->field_8c.t[0] = vp->field_68->mat.t[0];
            vp->field_8c.t[1] = vp->field_68->mat.t[1];
            vp->field_8c.t[2] = vp->field_68->mat.t[2];
        }
    }
}

/* FUNCTION 0x0044ea50 */
void MRUpdateViewport2DSpriteAnims_44ea50(u8 *obj)
{
    ITEM_44EA *item;

    for (item = **(PTR32(PTR32(ITEM_44EA)) *)(obj + 0xfc); item != 0; item = item->next) {
        if (item->field_9e == 0)
            MRProcessSpriteAnim_454f50(item);
    }
}

/* FUNCTION 0x0044ea80 */
void MRSetActiveViewport_44ea80(VIEWPORT *vp)
{
    g_488720[0x60 / 4] = vp->field_3c << 16;
    g_488720[0x64 / 4] = vp->field_3e << 16;
    g_488720[0x68 / 4] = vp->field_ac;
    g_488720[0x54 / 4] = vp->field_108[0] << 4;
    g_488720[0x58 / 4] = vp->field_108[1] << 4;
    g_488720[0x5c / 4] = vp->field_108[2] << 4;
    Func_447e30(vp->field_10c, vp->field_110, vp->field_ac);
    g_488720[0x40 / 4] = vp->field_134[0];
    g_488720[0x44 / 4] = vp->field_134[1];
    g_488720[0x48 / 4] = vp->field_134[2];
    g_488720[0x4c / 4] = vp->field_134[3];
    g_488720[0x50 / 4] = vp->field_134[4];
    g_488720[0x34 / 4] = vp->field_154[0] << 4;
    g_488720[0x38 / 4] = vp->field_154[1] << 4;
    g_488720[0x3c / 4] = vp->field_154[2] << 4;
    g_49a850 = vp;
    g_49aa66 = vp->field_56;
    g_49aa5c = (s16)vp->field_50;
    g_49aa60 = vp->field_10c;
    g_49aa6c = vp->field_110;
    g_49a85c = vp->field_64;
    g_49a84c = vp->field_10;
    g_49a858 = vp->field_12;
    g_49a84e = vp->field_0c;
    g_49a844 = vp->field_0e;
}

/* FUNCTION 0x0044ec00 */
void MRSetViewportViewDistance_44ec00(SHIFT_44EC *s, s16 shift)
{
    s->field_58 = 1 << (15 - shift);
    s->field_56 = 15 - s->field_54 - shift;
}

/* ---- Variables ---- */
#ifndef FROGGER_PORT
s16 g_49a844;
PTR32(PTR32(VIEWPORT)) g_MRViewport_root_ptr_49a848;
s16 g_49a84c;
s16 g_49a84e;
PTR32(VIEWPORT) g_49a850;
PTR32(u32) g_49a854;
s16 g_49a858;
PTR32(u32) g_49a85c;
u8 g_49a860[508];
s16 g_49aa5c;
s32 g_49aa60;
s16 g_49aa64;
s16 g_49aa66;
PTR32(VIEWPORT) g_49aa68;
s32 g_49aa6c;
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u44d580.h"
u32 g_488978[2] = {
#include "488978.h"
};
PTR32(OPTIONS_44D) g_MRDisplay_ptr_488980 = {
#include "488980.h"
};
PTR32(u8) g_488984 = {
#include "488984.h"
};
s32 g_488988 = {
#include "488988.h"
};
#endif
