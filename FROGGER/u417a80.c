/* FROGGER.EXE, functions 0x417a80 to 0x41a040. */

#include <stddef.h>
#include <stdlib.h>
#include "frogger.h"

typedef struct VEC { s32 x, y, z, pad; } VEC;

typedef struct SLOT_OBJ {
    u32 field_00[13];
    u32 field_34;
    u32 field_38;
    u32 field_3c;
    u32 field_40;
} SLOT_OBJ;

/* 0xd0-byte slot; field_00 non-NULL means in use. */
typedef struct SLOT {
    PTR32(SLOT_OBJ) field_00;
    u16 field_04;
    u16 field_06;
    u32 field_08[48];
    PTR32(void) field_c8;
    u32 field_cc;
} SLOT;

typedef struct SLOT_HDR {
    u32 field_00;
    u32 field_04[5];
} SLOT_HDR;

typedef struct SVEC4 { s16 x, y, z, pad; } SVEC4;

typedef struct GRID_VERT {
    u32 xy;
    u16 uv;
    s16 z;
} GRID_VERT;

typedef struct GRID_POLY {
    u32 field_00[4];
    GRID_VERT v[4];
} GRID_POLY;

typedef struct POLY_PAIR { PTR32(GRID_POLY) p[2]; } POLY_PAIR;

typedef struct TEXTURE {
    u16 field_00;
    u16 field_02;
    u8 u0;
    u8 v0;
    u16 field_06;
    u16 field_08;
    u16 tpage;
    u16 field_0c;
    u16 field_0e;
} TEXTURE;

/* Map cell: polygon counts per type, source lists, per-player groups. */
typedef struct CELL_48 {
    u8 counts[8];
    u32 field_08;
    PTR32(u8) lists[8];
    u32 field_2c[2];
    PTR32(SLOT) slots[4];
    PTR32(u8) field_44;
} CELL_48;

/* One polygon type inside a SLOT, linked into a per-player list. */
typedef struct POLY_SET {
    PTR32(struct POLY_SET) next;
    PTR32(void) list;
    u32 count;
    PTR32(u8) src;
    PTR32(u8) prims0;
    PTR32(u8) prims1;
} POLY_SET;

#define W32(p, o) (*(u32 *)((p) + (o)))
#define W16(p, o) (*(u16 *)((p) + (o)))
#define SET(k) (((POLY_SET *)slot->field_08)[k])

#define LINK_SET(set, head) \
    (set)->next = PTR_OF(POLY_SET *, (head)->field_00); \
    if ((set)->next) \
        PTR_OF(POLY_SET *, (head)->field_00)->list = (set); \
    (head)->field_00 = ADDR32(set); \
    (set)->list = (head)

typedef struct SVEC { s16 x, y, z; } SVEC;

/* 3x3 fixed-point rotation (0x1000 = 1.0) plus translation. */
typedef struct MATRIX {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct GRID_OWNER {
    u32 field_00[20];
    s32 field_50;
    u32 field_54[4];
    PTR32(u8) field_64;
    u32 field_68[9];
    u32 matrix[5];
    s32 field_a0;
    s32 field_a4;
    s32 field_a8;
} GRID_OWNER;

/* 0x2d4-byte player record. Only the field used here is named. */
typedef struct PLAYER { u32 field_00[0x22]; u32 matrix; u32 field_8c[0x92]; } PLAYER;

/* Describes where one polygon kind keeps its fields in the output buffer. */
typedef struct POLY_DESC {
    s32 src_stride;
    s32 dst_stride;
    s32 vert_stride;
    u32 flags;
    s32 xy_offset;
    s16 x, y, z;
    s16 pad;
    s32 z_stride;
    s32 z_offset;
} POLY_DESC;

typedef struct POLY_NODE {
    PTR32(void) next;
    u32 field_04;
    s32 count;
    PTR32(u16) src;
    PTR32(u8) dst[2];
} POLY_NODE;

/* Take link k of the slot out of its list. The locals set the registers; several other forms match
 * too, so the original's is not known. */
#define UNLINK(k) { \
        LINK *links = (LINK *)slot->field_08; \
        LINK *l = &links[k]; \
        PTR32(u32) next; \
        PTR32(u32) prev; \
        if (l->active) { \
            next = l->next; \
            prev = l->prev; \
            *prev = (u32)next; \
            if (l->next) \
                l->next[1] = (u32)l->prev; \
        } \
    }

typedef struct LINK {
    PTR32(u32) next;
    PTR32(u32) prev;
    u32 active;
    u32 field_0c[3];
} LINK;

#define COPY_SVEC4(a, b) \
    (((u32 *)(a))[0] = ((u32 *)(b))[0], ((u32 *)(a))[1] = ((u32 *)(b))[1])

/* Geometry transform registers. */
typedef struct GTE_REGS {
    SVEC4 v0;
    SVEC4 v1;
    SVEC4 v2;
    u32 field_18[6];
    u32 sxy0;
    u32 sxy1;
    u32 sxy2;
    u32 field_3c;
    VEC sz;
} GTE_REGS;

typedef struct ROT3 { s16 m[3][3]; } ROT3;

#define COPY_ROT3(a, b) \
    (((u32 *)(a))[0] = ((u32 *)(b))[0], ((u32 *)(a))[1] = ((u32 *)(b))[1], \
     ((u32 *)(a))[2] = ((u32 *)(b))[2], ((u32 *)(a))[3] = ((u32 *)(b))[3], \
     (a)->m[2][2] = (b)->m[2][2])

typedef struct FRAME {
    u32 field_00[3];
    MATRIX matrix;
    u32 field_2c[13];
    ROT3 field_60;
} FRAME;

typedef struct ITEM_28 {
    u8 type;
    u8 field_01[3];
    u8 kind;
    u8 field_05[3];
    u32 field_08;
    u32 field_0c[2];
    SVEC field_14;
    s16 field_1a;
    u32 field_1c;
    PTR32(FRAME) frame;
    s32 field_24;
} ITEM_28;

typedef struct LIST_HDR { u32 field_00; u32 count; } LIST_HDR;
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define CLAMP(v, lo, hi) MIN(MAX(v, lo), hi)

typedef struct UV_POLY {
    u32 field_00[3];
    u8 u0, v0;
    u16 field_0e;
    u8 u1, v1;
    u16 tpage;
    u8 u2, v2;
    u8 u3, v3;
} UV_POLY;

typedef struct UV_ENTRY {
    PTR32(UV_POLY) poly;
    u8 u0, v0, u1, v1, u2, v2, u3, v3;
} UV_ENTRY;

/* Texture animation: scrolls the UVs of a list of polygons and/or
 * steps through a list of texture frames. */
typedef struct UV_ANIM {
    s16 step;
    s16 scroll_len;
    union { s16 offset; struct { u8 u, v; } uv; } scroll;
    s16 scroll_pos;
    u16 frame_count;
    u16 frame;
    PTR32(u16) frames;
    u16 delay;
    u16 delay_pos;
    u16 flags;
    u16 poly_count;
    PTR32(TEXTURE) texture;
    PTR32(UV_ENTRY) polys;
} UV_ANIM;

extern u32 g_Game_map_theme_g_495118;
extern PTR32(SLOT) g_4975d0[];
extern u32 g_part_list_count_494764;
extern u32 g_Game_map_494768;
extern PTR32(SLOT_HDR) g_497a00[4];
extern PTR32(u16) g_4975c0;
extern PTR32(SVEC4) g_497a20;
extern PTR32(GRID_POLY) g_497a70[];
extern PTR32(TEXTURE) g_478858[];
extern VEC g_497a30;
extern VEC g_497a50;
extern VEC g_4975e0;
extern PTR32(u16) g_497a40;
extern u32 g_474b90[4];    /* the colors of levels 42 to 45 */
extern u16 g_47b020[];
extern s32 g_Map_light_max_r2_497a10;
extern PTR32(CELL_48) g_497024;
extern s16 g_4975f0[];
extern PTR32(MATRIX) g_488720;
extern s32 g_Map_light_min_r2_a_497a60;
extern PTR32(MATRIX) g_4ab700;
extern PTR32(u8) g_495080[];
extern PLAYER g_players_498650[4];
extern s16 g_MRTemp_svec_h_4ab678[3];
extern u32 g_Map_library_471110[];
extern PTR32(GTE_REGS) g_48871c;
extern s32 g_MRFrame_index_49aaa0;
extern PTR32(SVEC4) g_Map_vertices_496ff8;
extern u16 g_49aa5c;
extern u8 g_49aa66;
extern PTR32(u8) g_49a85c;
extern PTR32(LIST_HDR) g_Map_light_header_496fc8;
extern PTR32(ITEM_28) g_Map_lights_497018;
extern u8 g_Null_vector_475768[];
extern u8 g_475778[];
extern u32 g_Game_timer_4950c4;
extern PTR32(UV_ANIM) g_496fe0;
extern PTR32(LIST_HDR) g_497008;
extern u32 g_495124;
extern u32 g_474ba0[4];    /* the colors of levels 42 to 45 */
extern PTR32(void) g_474bb0[];

void *MRAllocMem_446c60(u32 size, char *name);
s32 MRLoadResource_459120(s32 id);
void MRProcessResource_4593a0(s32 id);
void Func_45a870(void);
u16 *MRGetResourceAddr_459500(s32 id);
void Func_44ce50(GRID_POLY *poly, GRID_POLY *next);
void MapCreateWibbleWater_41efb0(void);
void WaterInitialiseSinOffsetsTable_427c40(void);
void MapCreateWireframeLines_419ee0(void);
void Func_41a040(void);
void MRFreeMem_446e00(void *memory);
void MapCleanUpWibbleWater_41f470(void);
void MRUnloadResource_459480(s32 value);
s32 __fastcall ExpandMapGroup_417f70(s16 value, s32 index, s32 budget);
void __fastcall CreateLiveEntity_42a350(u8 *entity);
void Func_447660(SVEC *in, s32 *out);
void __fastcall MapRenderQuads_418e90(PTR32(POLY_NODE) *list, POLY_DESC *desc);
void __fastcall RenderSkyLand_4199f0(s32 index);
void __fastcall MapRenderTris_419400(PTR32(POLY_NODE) *list, POLY_DESC *desc);
void Func_448860(void);
void Func_448600(void);
void Func_44ce30(u8 *list, GRID_POLY *poly);
void Func_44ba40(void);
void Func_44ba10(void);
void Func_44b9e0(void);
void Func_447000(VEC *in, VEC *out);
FRAME *MRCreateFrame_4584a0(void *a, void *b, FRAME *parent);
void MRGenerateYXMatrixFromZColumn_45af60(MATRIX *matrix);
void *MRCreateLight_458830(u32 kind, u32 a, FRAME *frame, u32 flags);
void GameAddObjectToViewports_430fb0(void *handle);
void MRKillFrame_458560(void *item);
void Func_45adf0(void *target, void *data, s32 count);

/* FUNCTION 0x00417a80 */
void InitialiseMapDisplay_417a80(void)
{
    u32 i;
    u32 n;
    u32 y;
    s32 k;
    u16 *map;
    GRID_POLY *poly;
    u32 x;
    SVEC4 *v;
    TEXTURE *tex;
    SLOT *slot;
    s32 count;
    SLOT_HDR *hdr;

    g_4975d0[0] = MRAllocMem_446c60(g_part_list_count_494764 * 0x6800, "Map poly groups");
    for (i = 1; i < g_part_list_count_494764; i++)
        g_4975d0[i] = g_4975d0[i - 1] + 0x80;
    slot = g_4975d0[0];
    n = g_part_list_count_494764 * 0x80;
    while (n--) {
        slot->field_00 = NULL;
        slot->field_04 = 0;
        slot++;
    }
    g_497a00[0] = MRAllocMem_446c60(g_part_list_count_494764 * 0xd8, "Map poly nodes");
    for (i = 1; i < g_part_list_count_494764; i++)
        (&g_497a00[0])[i] = (&g_497a00[0])[i - 1] + 9;
    hdr = g_497a00[0];
    n = g_part_list_count_494764 * 9;
    while (n--) {
        hdr->field_00 = 0;
        hdr++;
    }
    if (g_Game_map_theme_g_495118 == 8) {
        MRLoadResource_459120(0x2a0);
        MRProcessResource_4593a0(0x2a0);
        Func_41a040();
        Func_45a870();
        g_4975c0 = MRGetResourceAddr_459500(0x2a0);
        g_497a40 = g_4975c0 + 2;
        g_497a20 = MRAllocMem_446c60((g_4975c0[1] + 1) * (g_4975c0[0] + 1) * 8, "SKY LAND VERTICES");
        g_497a50.x = 0;
        g_497a50.y = 0;
        g_497a50.z = 0;
        g_4975e0.x = 0;
        g_4975e0.y = 0;
        g_4975e0.z = 0;
        g_497a30.x = 0;
        g_497a30.y = 0;
        g_497a30.z = 0;
        count = g_4975c0[1] * g_4975c0[0];
        g_497a70[0] = MRAllocMem_446c60(g_part_list_count_494764 * count * 0x60, "SKY LAND QUADS");
        g_497a70[1] = g_497a70[0] + count;
        for (i = 1; i < g_part_list_count_494764; i++) {
            g_497a70[i * 2] = g_497a70[i * 2 - 1] + count;
            g_497a70[i * 2 + 1] = g_497a70[i * 2] + count;
        }
        poly = g_497a70[0];
        for (i = 0; i < g_part_list_count_494764; i++) {
            k = 2;
            do {
                map = g_497a40;
                for (y = 0; y < g_4975c0[1]; y++) {
                    for (x = 0; x < g_4975c0[0]; x++) {
                        tex = g_478858[g_47b020[*map & 0x3fff]];
                        poly->field_00[3] = g_474b90[g_Game_map_494768 - 42];
                        poly->field_00[1] = 0x20003;
                        poly->v[0].z = 1;
                        poly->v[1].z = 1;
                        poly->v[2].z = 1;
                        poly->v[3].z = 1;
                        switch (*map >> 14) {
                        case 0:
                            poly->v[0].uv = *(u16 *)&tex->u0;
                            poly->v[1].uv = tex->field_08;
                            poly->v[2].uv = tex->field_0c;
                            poly->v[3].uv = tex->field_0e;
                            break;
                        case 1:
                            poly->v[0].uv = tex->field_0c;
                            poly->v[1].uv = *(u16 *)&tex->u0;
                            poly->v[2].uv = tex->field_0e;
                            poly->v[3].uv = tex->field_08;
                            break;
                        case 2:
                            poly->v[0].uv = tex->field_0e;
                            poly->v[1].uv = tex->field_0c;
                            poly->v[2].uv = tex->field_08;
                            poly->v[3].uv = *(u16 *)&tex->u0;
                            break;
                        case 3:
                            poly->v[0].uv = tex->field_08;
                            poly->v[1].uv = tex->field_0e;
                            poly->v[2].uv = *(u16 *)&tex->u0;
                            poly->v[3].uv = tex->field_0c;
                            break;
                        }
                        poly->field_00[2] = tex->tpage;
                        map++;
                        ((u8 *)poly)[0xf] = 0x80;
                        if (g_4975c0[1] - y != 1 || g_4975c0[0] - x != 1)
                            Func_44ce50(poly, poly + 1);
                        poly++;
                    }
                }
            } while (--k);
        }
        v = g_497a20;
        for (y = 0; y <= g_4975c0[1]; y++) {
            for (x = 0; x <= g_4975c0[0]; x++) {
                v->x = (s16)x * 0x400 - (s16)((g_4975c0[0] * 0x400) / 2);
                v->y = 0x1800;
                v->z = (s16)y * 0x400 - (s16)((g_4975c0[1] * 0x400) / 2);
                v++;
            }
        }
    }
    if (g_Game_map_494768 == 5) {
        g_Map_light_max_r2_497a10 = 0x800000;
        g_Map_light_min_r2_a_497a60 = 0x800000;
    }
    MapCreateWireframeLines_419ee0();
    MapCreateWibbleWater_41efb0();
    WaterInitialiseSinOffsetsTable_427c40();
}

/* Unused names: they keep the next functions identical. */
typedef char pad_417f00_0[1], pad_417f00_1[1], pad_417f00_2[1], pad_417f00_3[1], pad_417f00_4[1], pad_417f00_5[1], pad_417f00_6[1], pad_417f00_7[1], pad_417f00_8[1], pad_417f00_9[1], pad_417f00_10[1], pad_417f00_11[1], pad_417f00_12[1], pad_417f00_13[1], pad_417f00_14[1], pad_417f00_15[1], pad_417f00_16[1], pad_417f00_17[1], pad_417f00_18[1], pad_417f00_19[1], pad_417f00_20[1], pad_417f00_21[1], pad_417f00_22[1], pad_417f00_23[1], pad_417f00_24[1], pad_417f00_25[1], pad_417f00_26[1], pad_417f00_27[1], pad_417f00_28[1], pad_417f00_29[1];

/* FUNCTION 0x00417f00 */
void DeinitialiseMapDisplay_417f00(void)
{
    if (g_Game_map_theme_g_495118 == 8) {
        MRFreeMem_446e00(g_497a20);
        MRFreeMem_446e00(g_497a70[0]);
        MRUnloadResource_459480(0x2a0);
    }
    MapCleanUpWibbleWater_41f470();
}

/* FUNCTION 0x00417f40 */
SLOT *__fastcall FindFreePolyGroup_417f40(s32 index)
{
    SLOT *slot = g_4975d0[index];
    s32 n = 0x80;
    while (n--) {
        if (slot->field_00 == NULL)
            return slot;
        slot++;
    }
    return NULL;
}

/* FUNCTION 0x00417f70 */
s32 __fastcall ExpandMapGroup_417f70(s16 value, s32 index, s32 budget)
{
    s32 total;
    CELL_48 *cell = &g_497024[value];
    u8 *mem;
    SLOT_HDR *hdr = (&g_497a00[0])[index];
    u8 *e;
    u8 *p1;
    u8 *src;
    s32 size;
    s32 n;
    u8 *p0;
    SLOT *slot;

    for (e = *(PTR32(u8) *)(cell->field_44 + 0x10); e != NULL; e = *(PTR32(u8) *)(e + 0x10)) {
        if (*(PTR32(u8) *)(e + 8) != NULL) {
            if (!(W16(e, 6) & 1))
                W32(*(PTR32(u8) *)(e + 8), 0xc) &= ~1;
        } else if (!(W16(e, 6) & 1)) {
            CreateLiveEntity_42a350(e);
        }
    }
    total = cell->counts[0] + cell->counts[1] + cell->counts[2] + cell->counts[3]
          + cell->counts[4] + cell->counts[5] + cell->counts[6] + cell->counts[7];
    if (cell->slots[index] != NULL) {
        if (cell->slots[index]->field_04 < 2)
            return budget - total;
        cell->slots[index]->field_04 = 3;
    } else {
    if (total == 0)
        return budget;
    slot = FindFreePolyGroup_417f40(index);
    if (slot == NULL)
        return budget;
    if (budget < total)
        return budget;
    cell->slots[index] = slot;
    slot->field_00 = (SLOT_OBJ *)cell;
    slot->field_04 = 3;
    size = cell->counts[0] * 0x20 + cell->counts[1] * 0x24 + cell->counts[2] * 0x28
         + cell->counts[3] * 0x30 + cell->counts[4] * 0x28 + cell->counts[5] * 0x30
         + cell->counts[6] * 0x30 + cell->counts[7] * 0x3c;
    slot->field_06 = 0;
    mem = (u8 *)MRAllocMem_446c60(size * 2, "POLY_GROUP_PRIMS");
    slot->field_c8 = mem;
    p1 = mem + size;
    slot->field_cc = ADDR32(p1);
    p0 = slot->field_c8;

    if ((SET(0).count = cell->counts[0]) != 0) {
        src = cell->lists[0];
        LINK_SET(&SET(0), &hdr[0]);
        SET(0).prims0 = p0;
        SET(0).prims1 = p1;
        SET(0).src = src;
        n = SET(0).count;
        while (n--) {
            W32(p0, 8) = W32(src, 8);
            W32(p1, 8) = W32(src, 8);
            W32(p0, 4) = 0;
            W16(p0, 0x18) = 1;
            W16(p0, 0x1a) = 1;
            W16(p0, 0x1c) = 1;
            W32(p1, 4) = 0;
            W16(p1, 0x18) = 1;
            W16(p1, 0x1a) = 1;
            W16(p1, 0x1c) = 1;
            p0 += 0x20;
            p1 += 0x20;
            src += 0xc;
        }
    }
    if ((SET(1).count = cell->counts[1]) != 0) {
        src = cell->lists[1];
        LINK_SET(&SET(1), &hdr[1]);
        SET(1).prims0 = p0;
        SET(1).prims1 = p1;
        SET(1).src = src;
        n = SET(1).count;
        while (n--) {
            W32(p0, 8) = W32(src, 8);
            W32(p1, 8) = W32(src, 8);
            W32(p0, 4) = 1;
            W16(p0, 0x1c) = 1;
            W16(p0, 0x1e) = 1;
            W16(p0, 0x20) = 1;
            W16(p0, 0x22) = 1;
            W32(p1, 4) = 1;
            W16(p1, 0x1c) = 1;
            W16(p1, 0x1e) = 1;
            W16(p1, 0x20) = 1;
            W16(p1, 0x22) = 1;
            p0 += 0x24;
            p1 += 0x24;
            src += 0xc;
        }
    }
    if ((SET(2).count = cell->counts[2]) != 0) {
        src = cell->lists[2];
        LINK_SET(&SET(2), &hdr[2]);
        SET(2).prims0 = p0;
        SET(2).prims1 = p1;
        SET(2).src = src;
        n = SET(2).count;
        while (n--) {
            W32(p0, 0xc) = W32(src, 0x18);
            W32(p1, 0xc) = W32(src, 0x18);
            W32(p0, 4) = 0x20002;
            W16(p0, 0x16) = 1;
            W16(p0, 0x1e) = 1;
            W16(p0, 0x26) = 1;
            W32(p1, 4) = 0x20002;
            W16(p1, 0x16) = 1;
            W16(p1, 0x1e) = 1;
            W16(p1, 0x26) = 1;
            if (W16(src, 8) & 0x20) {
                W32(p0, 4) |= 0x100000;
                W32(p1, 4) |= 0x100000;
            } else if (W16(src, 8) & 1) {
                W32(p0, 4) |= 0x40000;
                W32(p1, 4) |= 0x40000;
            }
            W16(p0, 0x14) = W16(src, 0xc);
            W16(p0, 0x1c) = W16(src, 0x10);
            W32(p0, 8) = W16(src, 0x12);
            W16(p1, 0x14) = W16(src, 0xc);
            W16(p1, 0x1c) = W16(src, 0x10);
            W32(p1, 8) = W16(src, 0x12);
            W16(p0, 0x24) = W16(src, 0x14);
            W16(p1, 0x24) = W16(src, 0x14);
            p0 += 0x28;
            p1 += 0x28;
            src += 0x1c;
        }
    }
    if ((SET(3).count = cell->counts[3]) != 0) {
        src = cell->lists[3];
        LINK_SET(&SET(3), &hdr[3]);
        SET(3).prims0 = p0;
        SET(3).prims1 = p1;
        SET(3).src = src;
        n = SET(3).count;
        while (n--) {
            W32(p0, 0xc) = W32(src, 0x18);
            W32(p1, 0xc) = W32(src, 0x18);
            W32(p0, 4) = 0x20003;
            W16(p0, 0x16) = 1;
            W16(p0, 0x1e) = 1;
            W16(p0, 0x26) = 1;
            W16(p0, 0x2e) = 1;
            W32(p1, 4) = 0x20003;
            W16(p1, 0x16) = 1;
            W16(p1, 0x1e) = 1;
            W16(p1, 0x26) = 1;
            W16(p1, 0x2e) = 1;
            if (W16(src, 8) & 0x20) {
                W32(p0, 4) |= 0x100000;
                W32(p1, 4) |= 0x100000;
            } else if (W16(src, 8) & 1) {
                W32(p0, 4) |= 0x40000;
                W32(p1, 4) |= 0x40000;
            }
            W16(p0, 0x14) = W16(src, 0xc);
            W16(p0, 0x1c) = W16(src, 0x10);
            W32(p0, 8) = W16(src, 0x12);
            W16(p1, 0x14) = W16(src, 0xc);
            W16(p1, 0x1c) = W16(src, 0x10);
            W32(p1, 8) = W16(src, 0x12);
            W16(p0, 0x24) = W16(src, 0x14);
            W16(p0, 0x2c) = W16(src, 0x16);
            W16(p1, 0x24) = W16(src, 0x14);
            W16(p1, 0x2c) = W16(src, 0x16);
            p0 += 0x30;
            p1 += 0x30;
            src += 0x1c;
        }
    }
    if ((SET(4).count = cell->counts[4]) != 0) {
        src = cell->lists[4];
        LINK_SET(&SET(4), &hdr[4]);
        SET(4).prims0 = p0;
        SET(4).prims1 = p1;
        SET(4).src = src;
        n = SET(4).count;
        while (n--) {
            W32(p0, 8) = W32(src, 8);
            W32(p1, 8) = W32(src, 8);
            W32(p0, 0x10) = W32(src, 0xc);
            W32(p1, 0x10) = W32(src, 0xc);
            W32(p0, 0x18) = W32(src, 0x10);
            W32(p1, 0x18) = W32(src, 0x10);
            W32(p0, 4) = 0x10004;
            W16(p0, 0x20) = 1;
            W16(p0, 0x22) = 1;
            W16(p0, 0x24) = 1;
            W32(p1, 4) = 0x10004;
            W16(p1, 0x20) = 1;
            W16(p1, 0x22) = 1;
            W16(p1, 0x24) = 1;
            p0 += 0x28;
            p1 += 0x28;
            src += 0x14;
        }
    }
    if ((SET(5).count = cell->counts[5]) != 0) {
        src = cell->lists[5];
        LINK_SET(&SET(5), &hdr[5]);
        SET(5).prims0 = p0;
        SET(5).prims1 = p1;
        SET(5).src = src;
        n = SET(5).count;
        while (n--) {
            W32(p0, 8) = W32(src, 8);
            W32(p1, 8) = W32(src, 8);
            W32(p0, 0x10) = W32(src, 0xc);
            W32(p1, 0x10) = W32(src, 0xc);
            W32(p0, 0x18) = W32(src, 0x10);
            W32(p1, 0x18) = W32(src, 0x10);
            W32(p0, 0x20) = W32(src, 0x14);
            W32(p1, 0x20) = W32(src, 0x14);
            W32(p0, 4) = 0x10005;
            W16(p0, 0x28) = 1;
            W16(p0, 0x2a) = 1;
            W16(p0, 0x2c) = 1;
            W16(p0, 0x2e) = 1;
            W32(p1, 4) = 0x10005;
            W16(p1, 0x28) = 1;
            W16(p1, 0x2a) = 1;
            W16(p1, 0x2c) = 1;
            W16(p1, 0x2e) = 1;
            p0 += 0x30;
            p1 += 0x30;
            src += 0x18;
        }
    }
    if ((SET(6).count = cell->counts[6]) != 0) {
        src = cell->lists[6];
        LINK_SET(&SET(6), &hdr[6]);
        SET(6).prims0 = p0;
        SET(6).prims1 = p1;
        SET(6).src = src;
        n = SET(6).count;
        while (n--) {
            W32(p0, 0xc) = W32(src, 0x18);
            W32(p1, 0xc) = W32(src, 0x18);
            W32(p0, 0x18) = W32(src, 0x1c);
            W32(p1, 0x18) = W32(src, 0x1c);
            W32(p0, 0x24) = W32(src, 0x20);
            W32(p1, 0x24) = W32(src, 0x20);
            W32(p0, 4) = 0x30006;
            W16(p0, 0x16) = 1;
            W16(p0, 0x22) = 1;
            W16(p0, 0x2e) = 1;
            W32(p1, 4) = 0x30006;
            W16(p1, 0x16) = 1;
            W16(p1, 0x22) = 1;
            W16(p1, 0x2e) = 1;
            if (W16(src, 8) & 0x20) {
                W32(p0, 4) |= 0x100000;
                W32(p1, 4) |= 0x100000;
            } else if (W16(src, 8) & 1) {
                W32(p0, 4) |= 0x40000;
                W32(p1, 4) |= 0x40000;
            }
            W16(p0, 0x14) = W16(src, 0xc);
            W16(p0, 0x20) = W16(src, 0x10);
            W32(p0, 8) = W16(src, 0x12);
            W16(p1, 0x14) = W16(src, 0xc);
            W16(p1, 0x20) = W16(src, 0x10);
            W32(p1, 8) = W16(src, 0x12);
            W16(p0, 0x2c) = W16(src, 0x14);
            W16(p1, 0x2c) = W16(src, 0x14);
            p0 += 0x30;
            p1 += 0x30;
            src += 0x24;
        }
    }
    if ((SET(7).count = cell->counts[7]) != 0) {
        src = cell->lists[7];
        LINK_SET(&SET(7), &hdr[7]);
        SET(7).prims0 = p0;
        SET(7).prims1 = p1;
        SET(7).src = src;
        n = SET(7).count;
        while (n--) {
            W32(p0, 0xc) = W32(src, 0x18);
            W32(p1, 0xc) = W32(src, 0x18);
            W32(p0, 0x18) = W32(src, 0x1c);
            W32(p1, 0x18) = W32(src, 0x1c);
            W32(p0, 0x24) = W32(src, 0x20);
            W32(p1, 0x24) = W32(src, 0x20);
            W32(p0, 0x30) = W32(src, 0x24);
            W32(p1, 0x30) = W32(src, 0x24);
            W32(p0, 4) = 0x30007;
            W16(p0, 0x16) = 1;
            W16(p0, 0x22) = 1;
            W16(p0, 0x2e) = 1;
            W16(p0, 0x3a) = 1;
            W32(p1, 4) = 0x30007;
            W16(p1, 0x16) = 1;
            W16(p1, 0x22) = 1;
            W16(p1, 0x2e) = 1;
            W16(p1, 0x3a) = 1;
            if (W16(src, 8) & 0x20) {
                W32(p0, 4) |= 0x100000;
                W32(p1, 4) |= 0x100000;
            } else if (W16(src, 8) & 1) {
                W32(p0, 4) |= 0x40000;
                W32(p1, 4) |= 0x40000;
            }
            W16(p0, 0x14) = W16(src, 0xc);
            W16(p0, 0x20) = W16(src, 0x10);
            W32(p0, 8) = W16(src, 0x12);
            W16(p1, 0x14) = W16(src, 0xc);
            W16(p1, 0x20) = W16(src, 0x10);
            W32(p1, 8) = W16(src, 0x12);
            W16(p0, 0x2c) = W16(src, 0x14);
            W16(p0, 0x38) = W16(src, 0x16);
            W16(p1, 0x2c) = W16(src, 0x14);
            W16(p1, 0x38) = W16(src, 0x16);
            p0 += 0x3c;
            p1 += 0x3c;
            src += 0x28;
        }
    }
    }
    return budget - total;
}

/* Calls 0x417f70 for each cell in list number index, until the list ends or the budget is used up. */
/* FUNCTION 0x004188b0 */
void __fastcall CreateMapGroups_4188b0(s32 index)
{
    s16 *list = &g_4975f0[index * 0x81];
    s32 budget = 0x9c4;
    while (*list >= 0 && budget > 0) {
        budget = ExpandMapGroup_417f70(*list, index, budget);
        list++;
    }
}

/* Unused names: they keep the next functions identical. */
typedef char pad_4188f0_0[1], pad_4188f0_1[1], pad_4188f0_2[1], pad_4188f0_3[1], pad_4188f0_4[1], pad_4188f0_5[1], pad_4188f0_6[1], pad_4188f0_7[1], pad_4188f0_8[1], pad_4188f0_9[1], pad_4188f0_10[1], pad_4188f0_11[1];

/* FUNCTION 0x004188f0 */
void __fastcall RenderMap_4188f0(s32 index)
{
    SLOT *slot = g_4975d0[index];
    SLOT_HDR *hdr = (&g_497a00[0])[index];
    GRID_OWNER *owner = (GRID_OWNER *)g_495080[index];
    POLY_DESC desc;
    POLY_DESC *dp = &desc;
    s32 n;

    g_MRTemp_svec_h_4ab678[0] = -(s16)owner->field_a0;
    g_MRTemp_svec_h_4ab678[1] = -(s16)owner->field_a4;
    g_MRTemp_svec_h_4ab678[2] = -(s16)owner->field_a8;
    ((u32 *)g_488720)[0] = owner->matrix[0];
    ((u32 *)g_488720)[1] = owner->matrix[1];
    ((u32 *)g_488720)[2] = owner->matrix[2];
    ((u32 *)g_488720)[3] = owner->matrix[3];
    ((u32 *)g_488720)[4] = owner->matrix[4];
    Func_447660((SVEC *)g_MRTemp_svec_h_4ab678, g_4ab700->t);
    g_488720->t[0] = g_4ab700->t[0];
    g_488720->t[1] = g_4ab700->t[1];
    g_488720->t[2] = g_4ab700->t[2];

    n = 0x80;
    while (n--) {
        switch (slot->field_04) {
        case 1:
            (&slot->field_00->field_34)[index] = 0;
            slot->field_00 = NULL;
            MRFreeMem_446e00(slot->field_c8);
            slot->field_04--;
            break;
        case 2:
            UNLINK(0)
            UNLINK(1)
            UNLINK(2)
            UNLINK(3)
            UNLINK(4)
            UNLINK(5)
            UNLINK(6)
            UNLINK(7)
            slot->field_04--;
            break;
        case 3:
            slot->field_04--;
            break;
        }
        slot++;
    }

    dp->x = (PTR_OF(MATRIX *, g_players_498650[0].matrix))->t[0];
    dp->y = (PTR_OF(MATRIX *, g_players_498650[0].matrix))->t[1];
    dp->z = (PTR_OF(MATRIX *, g_players_498650[0].matrix))->t[2];
    dp->src_stride = 0xc;
    dp->dst_stride = 0x20;
    dp->vert_stride = 4;
    dp->flags = 0;
    dp->xy_offset = 0xc;
    dp->z_offset = 0x18;
    dp->z_stride = 2;
    if (hdr[0].field_00)
        MapRenderTris_419400((PTR32(POLY_NODE) *)&hdr[0], dp);
    dp->src_stride = 0x1c;
    dp->dst_stride = 0x28;
    dp->vert_stride = 8;
    dp->flags = 1;
    dp->xy_offset = 0x10;
    dp->z_offset = 0x16;
    dp->z_stride = 8;
    MapRenderTris_419400((PTR32(POLY_NODE) *)&hdr[2], dp);
    dp->src_stride = 0x14;
    dp->dst_stride = 0x28;
    dp->vert_stride = 8;
    dp->flags = 2;
    if (g_Map_library_471110[g_Game_map_494768 * 9] & 1)
        dp->flags = 6;
    dp->xy_offset = 0xc;
    dp->z_offset = 0x20;
    dp->z_stride = 2;
    MapRenderTris_419400((PTR32(POLY_NODE) *)&hdr[4], dp);
    dp->src_stride = 0x24;
    dp->dst_stride = 0x30;
    dp->vert_stride = 0xc;
    dp->flags = 3;
    if (g_Map_library_471110[g_Game_map_494768 * 9] & 1)
        dp->flags = 7;
    dp->xy_offset = 0x10;
    dp->z_offset = 0x16;
    dp->z_stride = 0xc;
    MapRenderTris_419400((PTR32(POLY_NODE) *)&hdr[6], dp);
    dp->src_stride = 0xc;
    dp->dst_stride = 0x24;
    dp->vert_stride = 4;
    dp->flags = 0;
    dp->xy_offset = 0xc;
    dp->z_offset = 0x1c;
    dp->z_stride = 2;
    MapRenderQuads_418e90((PTR32(POLY_NODE) *)&hdr[1], dp);
    dp->src_stride = 0x1c;
    dp->dst_stride = 0x30;
    dp->vert_stride = 8;
    dp->flags = 1;
    dp->xy_offset = 0x10;
    dp->z_offset = 0x16;
    dp->z_stride = 8;
    MapRenderQuads_418e90((PTR32(POLY_NODE) *)&hdr[3], dp);
    dp->src_stride = 0x18;
    dp->dst_stride = 0x30;
    dp->vert_stride = 8;
    dp->flags = 2;
    if (g_Map_library_471110[g_Game_map_494768 * 9] & 1)
        dp->flags = 6;
    dp->xy_offset = 0xc;
    dp->z_offset = 0x28;
    dp->z_stride = 2;
    MapRenderQuads_418e90((PTR32(POLY_NODE) *)&hdr[5], dp);
    dp->src_stride = 0x28;
    dp->dst_stride = 0x3c;
    dp->vert_stride = 0xc;
    dp->flags = 3;
    if (g_Map_library_471110[g_Game_map_494768 * 9] & 1)
        dp->flags = 7;
    dp->xy_offset = 0x10;
    dp->z_offset = 0x16;
    dp->z_stride = 0xc;
    MapRenderQuads_418e90((PTR32(POLY_NODE) *)&hdr[7], dp);
    if (g_Game_map_theme_g_495118 == 8)
        RenderSkyLand_4199f0(index);
}

/* FUNCTION 0x00418df0 */
void FreeAllPolyGroups_418df0(void)
{
    SLOT *slot;
    SLOT_HDR *hdr;
    s32 n;

    n = g_part_list_count_494764 * 0x80;
    slot = g_4975d0[0];
    while (n--) {
        if (slot->field_00 != 0) {
            slot->field_00->field_34 = 0;
            slot->field_00->field_38 = 0;
            slot->field_00->field_3c = 0;
            slot->field_00->field_40 = 0;
            slot->field_00 = NULL;
            slot->field_04 = 0;
            MRFreeMem_446e00(slot->field_c8);
        }
        slot++;
    }
    hdr = g_497a00[0];
    n = g_part_list_count_494764 * 8;
    while (n--) {
        hdr->field_00 = 0;
        hdr++;
    }
    MRFreeMem_446e00(g_4975d0[0]);
    MRFreeMem_446e00(g_497a00[0]);
}

/* GTE results are copied as words into locals; d's u16 stores also keep d in memory. */

/* FUNCTION 0x00418e90 */
void __fastcall MapRenderQuads_418e90(PTR32(POLY_NODE) *list, POLY_DESC *desc)
{
    s32 off0 = desc->xy_offset;
    s32 otz;
    s32 off1 = off0 + desc->vert_stride;
    s32 off2 = off1 + desc->vert_stride;
    s32 off3 = off2 + desc->vert_stride;
    s32 z0 = desc->z_offset;
    s32 dist[4];
    u8 *dst;
    s32 z1 = z0 + desc->z_stride;
    u16 *src;
    s32 z2 = z1 + desc->z_stride;
    s32 z3 = z2 + desc->z_stride;
    s32 opz;
    VEC sz;
    POLY_NODE *node;
    s32 scale;
    SVEC4 d;
    SVEC4 *v[4];
    s32 u;
    s32 w;
    s32 i;
    u32 col[4];
    s32 j;
    u32 lim;

    if (desc->flags & 4)
        scale = 0x800000u / (u32)(g_Map_light_max_r2_497a10 - g_Map_light_min_r2_a_497a60);
    else
        scale = 0;
    for (node = *list; node != NULL; node = node->next) {
        s32 n;

        dst = node->dst[g_MRFrame_index_49aaa0];
        src = node->src;
        n = node->count;
        for (i = 0; i < 4; i++)
            v[i] = &g_Map_vertices_496ff8[src[i]];
        while (n--) {
            if (desc->flags & 4) {
                for (j = 0; j < 4; j++) {
                    *(u16 *)&d.x = v[j]->x - desc->x;
                    *(u16 *)&d.y = v[j]->y - desc->y;
                    *(u16 *)&d.z = v[j]->z - desc->z;
                    dist[j] = d.x * d.x + d.y * d.y + d.z * d.z;
                    if (dist[j] < g_Map_light_min_r2_a_497a60)
                        col[j] = 0x10808080;
                    else if (dist[j] > g_Map_light_max_r2_497a10)
                        col[j] = 0x10000000;
                    else
                        col[j] = (0x80 - ((u32)((dist[j] - g_Map_light_min_r2_a_497a60) * scale) >> 16)) * 0x10101 | 0x10000000;
                }
                dst[off0 - 4] = ((u8 *)col)[0];
                dst[off0 - 3] = ((u8 *)col)[1];
                dst[off0 - 2] = ((u8 *)col)[2];
                *(u32 *)(dst + off1 - 4) = col[1];
                *(u32 *)(dst + off2 - 4) = col[2];
                *(u32 *)(dst + off3 - 4) = col[3];
            }
            otz = 0;
            if (desc->flags & 1) {
                if (src[4] & 2) {
                    u = v[0]->x + g_MRTemp_svec_h_4ab678[0];
                    w = v[0]->z + g_MRTemp_svec_h_4ab678[2];
                    dst[off0 + 4] = (u >> 5) - 0x80;
                    dst[off0 + 5] = (w >> 5) - 0x80;
                    u = v[1]->x + g_MRTemp_svec_h_4ab678[0];
                    w = v[1]->z + g_MRTemp_svec_h_4ab678[2];
                    dst[off1 + 4] = (u >> 5) - 0x80;
                    dst[off1 + 5] = (w >> 5) - 0x80;
                    u = v[2]->x + g_MRTemp_svec_h_4ab678[0];
                    w = v[2]->z + g_MRTemp_svec_h_4ab678[2];
                    dst[off2 + 4] = (u >> 5) - 0x80;
                    dst[off2 + 5] = (w >> 5) - 0x80;
                    u = v[3]->x + g_MRTemp_svec_h_4ab678[0];
                    w = v[3]->z + g_MRTemp_svec_h_4ab678[2];
                    dst[off3 + 4] = (u >> 5) - 0x80;
                    dst[off3 + 5] = (w >> 5) - 0x80;
                    otz = g_49aa5c - 2;
                } else if (src[4] & 4) {
                    otz = g_49aa5c - 1;
                }
                if (src[4] & 0x18) {
                    *(u16 *)(dst + off0 + 4) = src[6];
                    *(u16 *)(dst + off1 + 4) = src[8];
                    *(u16 *)(dst + 8) = src[9];
                    *(u16 *)(dst + off2 + 4) = src[10];
                    *(u16 *)(dst + off3 + 4) = src[11];
                }
            }
            COPY_SVEC4(&g_48871c->v0, v[0]);
            COPY_SVEC4(&g_48871c->v1, v[1]);
            COPY_SVEC4(&g_48871c->v2, v[2]);
            Func_448860();
            src = (u16 *)((u8 *)src + desc->src_stride);
            v[0] = &g_Map_vertices_496ff8[src[0]];
            v[1] = &g_Map_vertices_496ff8[src[1]];
            v[2] = &g_Map_vertices_496ff8[src[2]];
            Func_44ba40();
            *(u32 *)(dst + off0) = g_48871c->sxy0;
            COPY_SVEC4(&g_48871c->v0, v[3]);
            *(u32 *)&opz = ((u32 *)g_48871c)[0x18];
            Func_448600();
            v[3] = &g_Map_vertices_496ff8[src[3]];
            if (opz <= 0) {
                Func_44ba40();
                *(u32 *)&opz = ((u32 *)g_48871c)[0x18];
                if (opz >= 0)
                    goto next;
            }
            *(u32 *)(dst + off1) = g_48871c->sxy0;
            *(u32 *)(dst + off2) = g_48871c->sxy1;
            *(u32 *)(dst + off3) = g_48871c->sxy2;
            ((u32 *)&sz)[0] = ((u32 *)&g_48871c->sz)[0];
            ((u32 *)&sz)[1] = ((u32 *)&g_48871c->sz)[1];
            ((u32 *)&sz)[2] = ((u32 *)&g_48871c->sz)[2];
            ((u32 *)&sz)[3] = ((u32 *)&g_48871c->sz)[3];
            lim = ((u32 *)g_488720)[0x1a] >> 1;
            if (sz.x < lim && sz.y < lim && sz.z < lim && sz.pad < lim) {
                *(s16 *)(dst + z0) = sz.x;
                *(s16 *)(dst + z1) = sz.y;
                *(s16 *)(dst + z2) = sz.z;
                *(s16 *)(dst + z3) = sz.pad;
            } else {
                *(s16 *)(dst + z0) = 1;
                *(s16 *)(dst + z1) = 1;
                *(s16 *)(dst + z2) = 1;
                *(s16 *)(dst + z3) = 1;
            }
            if (otz == 0) {
                Func_44ba10();
                *(u32 *)&otz = g_48871c->field_18[1];
                if (otz <= 0x10)
                    goto next;
                otz >>= g_49aa66;
                otz += 0x40;
                if (otz >= g_49aa5c)
                    goto next;
            }
            Func_44ce30(g_49a85c + otz * 4, (GRID_POLY *)dst);
        next:
            dst += desc->dst_stride;
        }
    }
    /* needs a readable rewrite: the u16 casts on the stores to d */
}

/* Unused names: they keep the next functions identical. */
typedef char pad_419400_0[1], pad_419400_1[1], pad_419400_2[1];

/* Three-vertex version of MapRenderQuads_418e90. */

/* FUNCTION 0x00419400 */
void __fastcall MapRenderTris_419400(PTR32(POLY_NODE) *list, POLY_DESC *desc)
{
    s32 off0 = desc->xy_offset;
    s32 off1 = off0 + desc->vert_stride;
    s32 off2 = off1 + desc->vert_stride;
    s32 z0 = desc->z_offset;
    s32 z1 = z0 + desc->z_stride;
    u8 *dst;
    s32 z2 = z1 + desc->z_stride;
    u16 *src;
    POLY_NODE *node;
    s32 i, j;
    s32 n;
    SVEC4 d;
    s32 scale;
    s32 otz;
    s32 opz;
    u32 lim;
    s32 u0, w0, u1, w1, u2, w2;
    SVEC4 *v[3];
    VEC sz;
    s32 dist[3];
    u32 col[3];

    if (desc->flags & 4)
        scale = 0x800000u / (u32)(g_Map_light_max_r2_497a10 - g_Map_light_min_r2_a_497a60);
    else
        scale = 0;
    for (node = *list; node != NULL; node = node->next) {
        dst = node->dst[g_MRFrame_index_49aaa0];
        src = node->src;
        n = node->count;
        for (i = 0; i < 3; i++)
            v[i] = &g_Map_vertices_496ff8[src[i]];
        while (n--) {
            if (desc->flags & 4) {
                for (j = 0; j < 3; j++) {
                    *(u16 *)&d.x = v[j]->x - desc->x;
                    *(u16 *)&d.y = v[j]->y - desc->y;
                    *(u16 *)&d.z = v[j]->z - desc->z;
                    dist[j] = d.x * d.x + d.y * d.y + d.z * d.z;
                    if (dist[j] < g_Map_light_min_r2_a_497a60)
                        col[j] = 0x808080;
                    else if (dist[j] > g_Map_light_max_r2_497a10)
                        col[j] = 0;
                    else
                        col[j] = (0x80 - ((u32)((dist[j] - g_Map_light_min_r2_a_497a60) * scale) >> 16)) * 0x10101;
                }
                dst[off0 - 4] = ((u8 *)col)[0];
                dst[off0 - 3] = ((u8 *)col)[1];
                dst[off0 - 2] = ((u8 *)col)[2];
                *(u32 *)(dst + off1 - 4) = col[1];
                *(u32 *)(dst + off2 - 4) = col[2];
            }
            otz = 0;
            if (desc->flags & 1) {
                if (src[4] & 2) {
                    u0 = v[0]->x + g_MRTemp_svec_h_4ab678[0];
                    w0 = v[0]->z + g_MRTemp_svec_h_4ab678[2];
                    dst[off0 + 4] = (u0 >> 5) - 0x80;
                    dst[off0 + 5] = (w0 >> 5) - 0x80;
                    u1 = v[1]->x + g_MRTemp_svec_h_4ab678[0];
                    w1 = v[1]->z + g_MRTemp_svec_h_4ab678[2];
                    dst[off1 + 4] = (u1 >> 5) - 0x80;
                    dst[off1 + 5] = (w1 >> 5) - 0x80;
                    u2 = v[2]->x + g_MRTemp_svec_h_4ab678[0];
                    w2 = v[2]->z + g_MRTemp_svec_h_4ab678[2];
                    dst[off2 + 4] = (u2 >> 5) - 0x80;
                    dst[off2 + 5] = (w2 >> 5) - 0x80;
                    otz = g_49aa5c - 2;
                } else if (src[4] & 4) {
                    otz = g_49aa5c - 1;
                }
                if (src[4] & 0x18) {
                    *(u16 *)(dst + off0 + 4) = src[6];
                    *(u16 *)(dst + off1 + 4) = src[8];
                    *(u16 *)(dst + 8) = src[9];
                    *(u16 *)(dst + off2 + 4) = src[10];
                }
            }
            COPY_SVEC4(&g_48871c->v0, v[0]);
            COPY_SVEC4(&g_48871c->v1, v[1]);
            COPY_SVEC4(&g_48871c->v2, v[2]);
            Func_448860();
            src = (u16 *)((u8 *)src + desc->src_stride);
            for (i = 0; i < 3; i++)
                v[i] = &g_Map_vertices_496ff8[src[i]];
            Func_44ba40();
            *(u32 *)&opz = ((u32 *)g_48871c)[0x18];
            if (opz > 0) {
                *(u32 *)(dst + off0) = g_48871c->sxy0;
                *(u32 *)(dst + off1) = g_48871c->sxy1;
                *(u32 *)(dst + off2) = g_48871c->sxy2;
                ((u32 *)&sz)[0] = ((u32 *)&g_48871c->sz)[1];
                ((u32 *)&sz)[1] = ((u32 *)&g_48871c->sz)[2];
                ((u32 *)&sz)[2] = ((u32 *)&g_48871c->sz)[3];
                lim = ((u32 *)g_488720)[0x1a] >> 1;
                if (sz.x < lim && sz.y < lim && sz.z < lim) {
                    *(s16 *)(dst + z0) = sz.x;
                    *(s16 *)(dst + z1) = sz.y;
                    *(s16 *)(dst + z2) = sz.z;
                } else {
                    *(s16 *)(dst + z0) = 1;
                    *(s16 *)(dst + z1) = 1;
                    *(s16 *)(dst + z2) = 1;
                }
                if (otz == 0) {
                    Func_44b9e0();
                    *(u32 *)&otz = g_48871c->field_18[1];
                    if (otz <= 0x10)
                        goto next;
                    otz >>= g_49aa66;
                    otz += 0x40;
                    if (otz >= g_49aa5c)
                        goto next;
                }
                Func_44ce30(g_49a85c + otz * 4, (GRID_POLY *)dst);
            }
        next:
            dst += desc->dst_stride;
        }
    }
    /* needs a readable rewrite: the u16 casts on the stores to d */
}

/* FUNCTION 0x00419880 */
void CreateMapLights_419880(void)
{
    ITEM_28 *item;
    s32 n;
    FRAME *parent;
    u32 flags;
    VEC vec;
    s32 ok;

    n = g_Map_light_header_496fc8->count;
    item = g_Map_lights_497018;
    parent = NULL;
    while (n--) {
        ok = 0;
        flags = 0;
        switch (item->type) {
        case 1:
            if (item->kind == 2) {
                flags = 0;
                item->frame = MRCreateFrame_4584a0(g_Null_vector_475768, g_475778, parent);
                vec.x = item->field_14.x;
                vec.y = item->field_14.y;
                vec.z = item->field_14.z;
                Func_447000(&vec, &vec);
                item->frame->matrix.m[0][2] = vec.x;
                item->frame->matrix.m[1][2] = vec.y;
                item->frame->matrix.m[2][2] = vec.z;
                MRGenerateYXMatrixFromZColumn_45af60(&item->frame->matrix);
                COPY_ROT3(&item->frame->field_60, &item->frame->matrix);
                ok = 1;
            } else if (item->kind == 1) {
                flags = 0x80;
                item->frame = parent;
                ok = 1;
            }
            break;
        }
        if (ok == 1) {
            item->field_24 = (s32)ADDR32(MRCreateLight_458830(item->kind, item->field_08, item->frame, flags));
            GameAddObjectToViewports_430fb0(PTR_OF(void *, item->field_24));
        }
        item++;
    }
}

/* FUNCTION 0x004199b0 */
void KillMapLightsFrames_4199b0(void)
{
    ITEM_28 *item;
    s32 n;
    n = g_Map_light_header_496fc8->count;
    item = g_Map_lights_497018;
    while (n--) {
        if (item->frame != NULL)
            MRKillFrame_458560(item->frame);
        item++;
    }
}

/* FUNCTION 0x004199f0 */
void __fastcall RenderSkyLand_4199f0(s32 index)
{
    SVEC4 pos;
    SVEC4 *p2;
    SVEC4 *p0;
    GRID_OWNER *owner;
    SVEC4 *p1;
    u32 i;
    VEC z;
    SVEC4 *p3;
    GRID_POLY *poly;
    u32 row;
    u32 col;

    owner = (GRID_OWNER *)g_495080[index];
    pos.x = g_497a50.x >> 16;
    pos.y = g_497a50.y >> 16;
    pos.z = g_497a50.z >> 16;
    ((u32 *)g_488720)[0] = owner->matrix[0];
    ((u32 *)g_488720)[1] = owner->matrix[1];
    ((u32 *)g_488720)[2] = owner->matrix[2];
    ((u32 *)g_488720)[3] = owner->matrix[3];
    ((u32 *)g_488720)[4] = owner->matrix[4];
    Func_447660((SVEC *)&pos, g_4ab700->t);
    g_488720->t[0] = g_4ab700->t[0];
    g_488720->t[1] = g_4ab700->t[1];
    g_488720->t[2] = g_4ab700->t[2];

    p2 = g_497a20 + g_4975c0[0] + 1;
    p3 = g_497a20 + g_4975c0[0] + 2;
    p0 = g_497a20;
    p1 = g_497a20 + 1;
    poly = ((POLY_PAIR *)g_497a70)[index].p[g_MRFrame_index_49aaa0];
    for (row = 0; row < g_4975c0[1]; row++) {
        for (col = 0; col < g_4975c0[0]; col++) {
            COPY_SVEC4(&g_48871c->v0, p2);
            COPY_SVEC4(&g_48871c->v1, p3);
            COPY_SVEC4(&g_48871c->v2, p0);
            p2++;
            p3++;
            Func_448860();
            p0++;
            poly->v[0].xy = g_48871c->sxy0;
            poly->v[1].xy = g_48871c->sxy1;
            poly->v[2].xy = g_48871c->sxy2;
            COPY_SVEC4(&g_48871c->v0, p1);
            p1++;
            Func_448600();
            poly->v[3].xy = g_48871c->sxy2;
            ((u32 *)&z)[0] = ((u32 *)&g_48871c->sz)[0];
            ((u32 *)&z)[1] = ((u32 *)&g_48871c->sz)[1];
            ((u32 *)&z)[2] = ((u32 *)&g_48871c->sz)[2];
            ((u32 *)&z)[3] = ((u32 *)&g_48871c->sz)[3];
            poly->v[0].z = z.x;
            poly->v[1].z = z.y;
            poly->v[2].z = z.z;
            poly->v[3].z = z.pad;
            poly++;
        }
        p2++;
        p3++;
        p0++;
        p1++;
    }

    poly = ((POLY_PAIR *)g_497a70)[index].p[g_MRFrame_index_49aaa0];
    for (i = 0; i < (u32)g_4975c0[0] * g_4975c0[1]; i++) {
        if (abs(((SVEC *)&poly->v[0])->x - ((SVEC *)&poly->v[3])->x) < 0x100 &&
            abs(((SVEC *)&poly->v[0])->y - ((SVEC *)&poly->v[3])->y) < 0x100)
            Func_44ce30(owner->field_64 + owner->field_50 * 4 - 4, poly);
        poly++;
    }
}

/* FUNCTION 0x00419d00 */
void UpdateSkyLand_419d00(void)
{
    if (g_Game_map_theme_g_495118 == 8) {
        if ((g_Game_timer_4950c4 & 0x7f) == 0) {
            if ((g_497a50.x >> 16) <= 0xb00 && (g_497a50.x >> 16) >= -0xb00 &&
                (g_497a50.z >> 16) <= 0xb00 && (g_497a50.z >> 16) >= -0xb00) {
                g_497a30.x = rand() & 0x3ff;
                g_497a30.y = 0;
                g_497a30.z = rand() & 0x3ff;
            } else {
                g_497a30.x = -g_497a50.x >> 16;
                g_497a30.y = -g_497a50.y >> 16;
                g_497a30.z = -g_497a50.z >> 16;
            }
            Func_447000(&g_497a30, &g_497a30);
            g_497a30.x <<= 3;
            g_497a30.y <<= 3;
            g_497a30.z <<= 3;
        } else if ((u8)g_Game_timer_4950c4 < 0x60) {
            g_4975e0.x += g_497a30.x;
            g_4975e0.y += g_497a30.y;
            g_4975e0.z += g_497a30.z;
        } else {
            g_4975e0.x = (g_4975e0.x >> 5) * 31;
            g_4975e0.y = (g_4975e0.y >> 5) * 31;
            g_4975e0.z = (g_4975e0.z >> 5) * 31;
        }
        g_497a50.x += g_4975e0.x;
        g_497a50.y += g_4975e0.y;
        g_497a50.z += g_4975e0.z;
    }
    g_497a50.x = CLAMP(g_497a50.x, -0x10000000, 0x10000000);
    g_497a50.z = CLAMP(g_497a50.z, -0x10000000, 0x10000000);
}

/* FUNCTION 0x00419ee0 */
void MapCreateWireframeLines_419ee0(void)
{
}

/* FUNCTION 0x00419ef0 */
void MapUpdateAnimatedPolys_419ef0(void)
{
    UV_ANIM *anim = g_496fe0;
    s32 n = g_497008->count;
    while (n--) {
        if (anim->flags & 1) {
            if (++anim->scroll_pos == anim->scroll_len) {
                *(u32 *)&anim->scroll = 0;
            } else {
                anim->scroll.offset += anim->step;
            }
        }
        if ((anim->flags & 2) && ++anim->delay_pos >= anim->delay) {
            anim->delay_pos = 0;
            if (++anim->frame == anim->frame_count)
                anim->frame = 0;
            anim->texture = g_478858[anim->frames[anim->frame]];
        }
        {
            UV_ENTRY *entry = anim->polys;
            u32 count = anim->poly_count;
            if (count != 0) {
                u8 u = anim->scroll.uv.u + anim->texture->u0;
                u8 v = anim->scroll.uv.v + anim->texture->v0;
                while (count--) {
                    entry->poly->u0 = entry->u0 + u;
                    entry->poly->v0 = entry->v0 + v;
                    entry->poly->u1 = entry->u1 + u;
                    entry->poly->v1 = entry->v1 + v;
                    entry->poly->u2 = entry->u2 + u;
                    entry->poly->v2 = entry->v2 + v;
                    entry->poly->u3 = entry->u3 + u;
                    entry->poly->v3 = entry->v3 + v;
                    if (anim->flags & 2)
                        entry->poly->tpage = anim->texture->tpage;
                    entry++;
                }
            }
        }
        anim++;
    }
}

/* FUNCTION 0x0041a040 */
void Func_41a040(void)
{
    u32 value = g_474ba0[g_Game_map_494768 - 42];
    PTR32(void) *p;
    if ((g_495124 & 4) == 0) {
        p = g_474bb0;
        for (; *p != NULL; p++)
            Func_45adf0(*p, &value, 1);
    }
}

/* ---- Variables ---- */
#ifndef FROGGER_PORT
PTR32(u16) g_4975c0;
PTR32(SLOT) g_4975d0[4];
VEC g_4975e0;
s16 g_4975f0[520];
PTR32(SLOT_HDR) g_497a00[4];
s32 g_Map_light_max_r2_497a10;
u8 g_497a18[8];
PTR32(SVEC4) g_497a20;
VEC g_497a30;
PTR32(u16) g_497a40;
VEC g_497a50;
s32 g_Map_light_min_r2_a_497a60;
PTR32(GRID_POLY) g_497a70[8];
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u417a80.h"
u32 g_474b40[20] = {
#include "474b40.h"
};
u32 g_474b90[4] = {
#include "474b90.h"
};
u32 g_474ba0[4] = {
#include "474ba0.h"
};
PTR32(void) g_474bb0[76] = {
#include "474bb0.h"
};
#endif
