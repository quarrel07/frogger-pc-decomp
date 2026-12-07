/* FROGGER.EXE, functions 0x41db20 to 0x41f470. */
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

typedef struct ENTITY_41e7a0 {
    u16 map;
    u8 pad2[2];
    u16 form;
    u16 flags;
    u8 pad8[4];
    PTR32(PATH_RUNNER) inst;    /* 0x0c */
    u32 field_10[2];
    u16 a, b, c;          /* 0x18 */
    u16 inst_flags;
    u16 field_20;
    u8 pad22[0xa];
    u8 field_2c[1];
} ENTITY_41e7a0;

/* A 0x20-byte object type entry. */
typedef struct FORM_41e7a0 {
    s32 type;
    s32 model;
    u8 pad8[4];
    u32 flags;
    u8 pad10[4];
    s32 radius;
    u8 pad18[8];
} FORM_41e7a0;

/* One level's resource ids (table at 0x471100). */
typedef struct LEVEL_INFO {
    s32 field_00[2];
    PTR32(u16) field_8;
    PTR32(u16) field_c;
    s32 field_10;
    s32 field_14;
    s32 field_18[2];
    s32 field_20;
} LEVEL_INFO;

/* One theme's resource ids (table at 0x471974). */
typedef struct THEME_INFO {
    PTR32(FORM_41e7a0) field_00;
    s32 field_04;
    s32 field_08[2];
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1c;
    s32 field_20;
    s32 field_24;
} THEME_INFO;

/* A map cell record (0x48 bytes) with one 0x18-byte entity root each. */
typedef struct MAP_ENTITY {
    u8 field_00[8];
    u8 field_08;
    u8 field_09[3];
    s32 field_0c[8];
    s32 field_2c;
    s32 field_30;
    s32 field_34[4];
    PTR32(u8) root;
} MAP_ENTITY;

typedef struct ENT { s32 first; s32 count; s32 ptrs[1]; } ENT;
typedef struct REC { s32 a; s32 b; s32 c; } REC;
typedef struct ENT2 { u16 count; u16 pad[5]; PTR32(REC) recs[1]; } ENT2;

typedef struct TEX_41e0f0 {
    u8 pad0[2];
    u8 scale_r;
    u8 scale_g;
    u8 add_r;
    u8 add_g;
    u8 pad6[4];
    u16 id;           /* 0x0a */
} TEX_41e0f0;

typedef struct PRIMS_41e0f0 {
    u8 pad0[4];
    u16 count[9];     /* 0x04 */
    u8 pad16[2];
    PTR32(u8) list[9];      /* 0x18 */
} PRIMS_41e0f0;

typedef struct SVEC4 {
    s16 vx, vy, vz, pad;
} SVEC4;

typedef struct PRIM_41e7a0 {
    u16 type;
    u16 flags;
    u8 pad4[8];
    s16 x, y, z;      /* 0x0c */
    u8 pad12[2];
    s32 base;         /* 0x14 */
    u16 sx, sy, sz;   /* 0x18 */
    u8 pad1e[6];
} PRIM_41e7a0;

typedef struct MESH_41e7a0 {
    u8 pad0[8];
    PTR32(SVEC4) verts;
    u8 padc[4];
} MESH_41e7a0;

typedef struct MESH8_41e7a0 {
    u8 pad0[0xc];
    PTR32(SVEC4) verts;
} MESH8_41e7a0;

typedef struct PART_41e7a0 {
    u8 pad0[2];
    u16 count;
    u8 pad4[8];
    PTR32(MESH_41e7a0) meshes;  /* 0x0c */
    u8 pad10[0xc];
    PTR32(PRIM_41e7a0) prims;   /* 0x1c */
    u8 pad20[0xc];
} PART_41e7a0;

typedef struct MODEL_41e7a0 {
    u8 pad0[8];
    u32 flags;
    s32 count;
    PART_41e7a0 parts[1];
} MODEL_41e7a0;

typedef struct TYPE_41DB20 {
    u8 pad0[0xc];
    u32 flags;
    u8 pad10[4];
} TYPE_41DB20;

/* Bit 15 of an id picks the table (g_4984d8[0] or [1]), the low 15 bits the entry. */
#ifdef FROGGER_PORT
#define FORM_OF(id) (&(*(PTR32(FORM_41e7a0) *)((u8 *)g_4984d8 + (((id) & 0x9fff) >> 13)))[(id) & 0x7fff])
#else
#define FORM_OF(id) (&g_4984d8[((id) & 0x9fff) >> 15][(id) & 0x7fff])
#endif

/* Path placement data inside a path object. */
typedef struct PATH_INFO {
    u16 field_00;
    u16 segment;
    u16 distance;
    u16 runner_flags;
    u16 field_08;
} PATH_INFO;

typedef struct POLY_REF {
    PTR32(u8) poly;
    u8 rest[8];
} POLY_REF;

typedef struct GROUP {
    u8 pad0[0xc];
    PTR32(u16) field_c;
    u8 pad10[4];
    u16 flags;        /* 0x14 */
    u16 count;        /* 0x16 */
    PTR32(void) field_18;
    PTR32(POLY_REF) refs;   /* 0x1c */
} GROUP;

typedef struct GROUP_LIST {
    u32 pad0;
    s32 count;
    PTR32(GROUP) groups;
} GROUP_LIST;

typedef struct WIBBLE_497A18 {
    s32 count;
    PTR32(void) vertices;
} WIBBLE_497A18;

typedef struct POLY4_41efb0 { u16 v[4]; u16 flags; u8 pada[0x12]; } POLY4_41efb0;
typedef struct POLYG4_41efb0 { u16 v[4]; u16 flags; u8 pada[0x1e]; } POLYG4_41efb0;

typedef struct POLYS_41efb0 {
    u8 pad0[0xa];
    u16 f4_count;
    u8 padc[6];
    u16 g4_count;
    u8 pad14[0x10];
    PTR32(POLY4_41efb0) f4;     /* 0x24 */
    u8 pad28[0xc];
    PTR32(POLYG4_41efb0) g4;    /* 0x34 */
} POLYS_41efb0;

/* Marks vertex v once and appends it to the list. */
#define WIBBLE_ADD(v) \
    if (g_Map_vertices_496ff8[(v) * 4 + 3] == 0) { g_Map_vertices_496ff8[(v) * 4 + 3] = 1; *q++ = (v); }

void *__cdecl MRAllocMem_446c60(u32 size, const char *name);
s32 __cdecl MRLoadResource_459120(s32 id);
void __cdecl MRProcessResource_4593a0(s32 id);
void *__cdecl MRGetResourceAddr_459500(s32 id);
void __cdecl MRUnloadResource_459480(s32 id);
void __cdecl Func_423920(s32 id, const char *path);
void __cdecl MRSetEnvMap_44ec30(s32 id);
void InitialiseVab_40e590(void);
void MapCalculateVertexLimits_41ec90(void);
void ResolveMapForms_41ec20(void);
void ResolveMapAnimMapPolys_41eed0(void);
void ResolveMapPolys_41e0f0(void);
void ResolveMapAnims_41ed90(void);
void ResolveMapPaths_41ebc0(void);
void ResolveMapEntities_41e7a0(void);
void Func_45a870(void);
PATH_RUNNER *__fastcall CreatePathRunner_41cc90(void *path, u32 b, u32 c);
void __fastcall CreateLiveEntity_42a350(ENTITY_41e7a0 *e);
void __fastcall EntityLinkToMapGroup_42b560(ENTITY_41e7a0 *e, void *sub);
void MRFreeMem_446e00(void *memory);

extern PTR32(FORM_41e7a0) g_4984d8[];
extern PTR32(u8) g_49702c;
extern PTR32(PTR32(ENTITY_41e7a0)) g_496fdc;
extern u32 g_48acb4;
extern u32 g_48acb8;
extern u32 g_48acac;
extern u32 g_48acb0;
extern s32 g_48aca8;
extern s32 g_48acbc;
extern s32 g_origin_x_48aca4;
extern s32 g_origin_z_48aca0;
extern PTR32(u8) g_48acc0;
extern PTR32(u8) g_48ac9c;
extern LEVEL_INFO g_471100[];
extern THEME_INFO g_471974[];
extern PTR32(LEVEL_INFO) g_497020;
extern u32 g_Game_map_494768;
extern s32 g_49476c;
extern u32 g_player_count_495180;
extern PTR32(s32) g_map_base_497004;
extern PTR32(s32) g_Map_graphical_header_497014;
extern PTR32(u8) g_Map_general_header_496fd8;
extern u32 g_Game_map_theme_g_495118;
extern PTR32(u8) g_49700c;
extern s16 g_496a08[3];
extern u32 g_496a14;
extern u32 g_496a00;
extern u32 g_496a10;
extern u32 g_496d30;

#ifdef FROGGER_PORT
extern volatile PTR32(MAP_ENTITY) g_497024;
#else
extern MAP_ENTITY *volatile g_497024;
#endif

extern u32 g_496fd4;
extern PTR32(u8) g_497000;
extern PTR32(u8) g_496fcc;
extern s16 g_Fade_bottom_right_pos_a_496908[3];
extern s16 g_Fade_top_left_pos_496988[3];
extern PTR32(s16) g_Map_vertices_496ff8;
extern s32 g_497034;
extern PTR32(PTR32(ENT2)) g_497028;
extern s32 g_496ffc;
extern PTR32(s32) g_496fd0;
extern s32 g_Map_light_header_496fc8;
extern s32 g_Map_lights_497018;
extern s32 g_497010;
extern PTR32(PTR32(ENT)) g_49701c;
extern PTR32(void) g_478858[];
extern TYPE_41DB20 g_476180[];
extern PTR32(MODEL_41e7a0) g_Map_mof_ptrs_48d030[];
extern s16 g_496ff0[3];
extern s16 g_496fe8[3];
extern PTR32(GROUP_LIST) g_497008;
extern PTR32(GROUP) g_496fe0;
extern WIBBLE_497A18 g_497a18;
extern s32 g_497030;

void InitialiseMap_41db20(void);
void MapCreateWibbleWater_41efb0(void);
void MapCleanUpWibbleWater_41f470(void);

/* Unused names: they keep the next functions identical. */
typedef char pad_41db20_0[1], pad_41db20_1[1], pad_41db20_2[1], pad_41db20_3[1], pad_41db20_4[1];

/* Loads the current level's resources and relocates the map data. */
/* FUNCTION 0x0041db20 */
void InitialiseMap_41db20(void)
{
    s32 base;
    u32 n;
    u32 max;
    u32 v;
    MAP_ENTITY *e;
    u8 *c;
    s32 *h;
    g_497020 = &g_471100[g_Game_map_494768];
    if (g_49476c == 1) {
        MRLoadResource_459120(g_497020->field_00[0]);
        MRProcessResource_4593a0(g_497020->field_00[0]);
    } else {
        MRLoadResource_459120(g_497020->field_00[1]);
        MRProcessResource_4593a0(g_497020->field_00[1]);
    }
    if (g_49476c == 1) {
        g_map_base_497004 = (s32 *)MRGetResourceAddr_459500(g_497020->field_00[0]);
    } else {
        g_map_base_497004 = (s32 *)MRGetResourceAddr_459500(g_497020->field_00[1]);
    }
    base = (s32)g_map_base_497004;
    Func_423920(g_497020->field_20, "");
    g_map_base_497004[19] += base;
    g_map_base_497004[20] += base;
    g_map_base_497004[21] += base;
    g_map_base_497004[22] += base;
    g_map_base_497004[23] += base;
    g_map_base_497004[24] += base;
    g_Map_graphical_header_497014 = PTR_OF(s32 *, g_map_base_497004[20]);
    g_Map_graphical_header_497014[1] += base;
    g_Map_graphical_header_497014[2] += base;
    g_Map_graphical_header_497014[3] += base;
    g_Map_graphical_header_497014[4] += base;
    g_Map_graphical_header_497014[5] += base;
    g_Map_graphical_header_497014[6] += base;
    g_Map_general_header_496fd8 = PTR_OF(u8 *, g_map_base_497004[19]);
    g_Game_map_theme_g_495118 = *(u16 *)(g_Map_general_header_496fd8 + 10);
    g_4984d8[0] = g_471974[g_Game_map_theme_g_495118].field_00;
    g_4984d8[1] = g_471974[0].field_00;
    InitialiseVab_40e590();
    if (g_player_count_495180 <= 1) {
        if (g_49476c == 1) {
            MRLoadResource_459120(g_471974[g_Game_map_theme_g_495118].field_04);
            MRProcessResource_4593a0(g_471974[g_Game_map_theme_g_495118].field_04);
            MRUnloadResource_459480(g_471974[g_Game_map_theme_g_495118].field_04);
        } else {
            MRLoadResource_459120(g_471974[g_Game_map_theme_g_495118].field_18);
            MRProcessResource_4593a0(g_471974[g_Game_map_theme_g_495118].field_18);
            MRUnloadResource_459480(g_471974[g_Game_map_theme_g_495118].field_18);
        }
    } else if (g_49476c == 1) {
        MRLoadResource_459120(g_471974[g_Game_map_theme_g_495118].field_10);
        MRProcessResource_4593a0(g_471974[g_Game_map_theme_g_495118].field_10);
        MRUnloadResource_459480(g_471974[g_Game_map_theme_g_495118].field_10);
    } else {
        MRLoadResource_459120(g_471974[g_Game_map_theme_g_495118].field_20);
        MRProcessResource_4593a0(g_471974[g_Game_map_theme_g_495118].field_20);
        MRUnloadResource_459480(g_471974[g_Game_map_theme_g_495118].field_20);
    }
    if (g_49476c == 1) {
        MRLoadResource_459120(g_497020->field_18[0]);
        MRProcessResource_4593a0(g_497020->field_18[0]);
    } else {
        MRLoadResource_459120(g_497020->field_18[1]);
        MRProcessResource_4593a0(g_497020->field_18[1]);
    }
    g_49700c = PTR_OF(u8 *, g_Map_graphical_header_497014[2]);
    *(s32 *)g_496a08 = *(s32 *)(g_49700c + 4);
    g_496a08[2] = *(s16 *)(g_49700c + 8);
    g_496a14 = *(u16 *)(g_49700c + 0x10);
    g_496a00 = *(u16 *)(g_49700c + 0x12);
    g_496a10 = *(u16 *)(g_49700c + 0xc);
    g_496d30 = *(u16 *)(g_49700c + 0xe);
    g_497024 = (MAP_ENTITY *)(g_49700c + 0x14);
    g_496fd4 = g_496d30 * g_496a10;
    e = g_497024;
    n = g_496fd4;
    g_497000 = MRAllocMem_446c60(n * 0x18, "ENTITY ROOT");
    while (n--) {
        e->field_0c[0] += base;
        e->field_0c[1] += base;
        e->field_0c[2] += base;
        e->field_0c[3] += base;
        e->field_0c[4] += base;
        e->field_0c[5] += base;
        e->field_0c[6] += base;
        e->field_0c[7] += base;
        if (e->field_30 != 0) {
            e->field_30 += base;
        }
        e->field_08 = 0;
        e->field_2c = 0;
        e->field_34[0] = 0;
        e->field_34[1] = 0;
        e->field_34[2] = 0;
        e->field_34[3] = 0;
        e->root = g_497000 + n * 0x18;
        *(s32 *)(g_497000 + n * 0x18 + 0x10) = 0;
        *(s32 *)(g_497000 + n * 0x18 + 0x14) = 0;
        e++;
    }
    g_496fcc = PTR_OF(u8 *, g_Map_graphical_header_497014[5]);
    g_48acb4 = *(u16 *)(g_496fcc + 4);
    g_48acb8 = *(u16 *)(g_496fcc + 6);
    g_48acac = *(u16 *)(g_496fcc + 8);
    g_48acb0 = *(u16 *)(g_496fcc + 10);
    g_48aca8 = 8;
    g_48acbc = 8;
    g_origin_x_48aca4 = -(s32)(g_48acac * g_48acb4) >> 1;
    g_origin_z_48aca0 = -(s32)(g_48acb0 * g_48acb8) >> 1;
    g_48acc0 = g_496fcc + 0xc;
    n = g_48acb8 * g_48acb4;
    g_48ac9c = g_48acc0 + n * 4;
    g_Fade_top_left_pos_496988[0] = -0x7fff;
    g_Fade_top_left_pos_496988[1] = 0;
    g_Fade_top_left_pos_496988[2] = 0x7fff;
    g_Fade_bottom_right_pos_a_496908[0] = 0x7fff;
    g_Fade_bottom_right_pos_a_496908[1] = 0;
    g_Fade_bottom_right_pos_a_496908[2] = -0x7fff;
    c = g_48acc0;
    max = 0;
    while (n--) {
        v = *(u16 *)(c + 2) + *c;
        max = v > max ? v : max;
        c += 4;
    }
    c = g_48ac9c;
    while (max--) {
        *(s32 *)(c + 4) += base;
        c += 8;
    }
    g_Map_vertices_496ff8 = PTR_OF(s16 *, (g_Map_graphical_header_497014[4] + 8));
    MapCalculateVertexLimits_41ec90();
    g_497034 = g_map_base_497004[21];
    g_497028 = PTR_OF(PTR32(ENT2) *, (g_497034 + 8));
    ResolveMapForms_41ec20();
    g_496ffc = g_map_base_497004[23];
    g_496fd0 = PTR_OF(s32 *, (g_496ffc + 8));
    h = g_496fd0;
    n = *PTR_OF(u32 *, (g_496ffc + 4));
    while (n--) {
        *h += base;
        if (*PTR_OF(s16 *, (*h + 2)) != 0) {
            *PTR_OF(s32 *, (*h + 0xc)) += base;
        }
        h++;
    }
    g_Map_light_header_496fc8 = g_Map_graphical_header_497014[1];
    g_Map_lights_497018 = g_Map_graphical_header_497014[1] + 8;
    ResolveMapAnimMapPolys_41eed0();
    ResolveMapPolys_41e0f0();
    ResolveMapAnims_41ed90();
    g_497010 = g_map_base_497004[24];
    g_49701c = PTR_OF(PTR32(ENT) *, (g_497010 + 8));
    ResolveMapPaths_41ebc0();
    g_49702c = PTR_OF(u8 *, g_map_base_497004[22]);
    g_496fdc = (PTR32(ENTITY_41e7a0) *)(g_49702c + 0xc);
    if (g_471100[g_Game_map_494768].field_14 != 0) {
        MRSetEnvMap_44ec30(g_471100[g_Game_map_494768].field_14);
    }
    ResolveMapEntities_41e7a0();
    Func_45a870();
}

/* FUNCTION 0x0041e0f0 */
void ResolveMapPolys_41e0f0(void)
{
    TEX_41e0f0 *tex;
    u32 base = ADDR32(g_map_base_497004);
    u32 n;
    u8 *p;
    u16 *t;
    n = PTR_OF(PRIMS_41e0f0 *, g_Map_graphical_header_497014[3])->count[0];
    if (n != 0) {
        PTR_OF(PRIMS_41e0f0 *, g_Map_graphical_header_497014[3])->list[0] += base;
        p = PTR_OF(PRIMS_41e0f0 *, g_Map_graphical_header_497014[3])->list[0];
        while (n--) {
            p[0xb] = 0x80;
            p += 0xc;
        }
    }
    n = PTR_OF(PRIMS_41e0f0 *, g_Map_graphical_header_497014[3])->count[1];
    if (n != 0) {
        u8 *p;
        PTR_OF(PRIMS_41e0f0 *, g_Map_graphical_header_497014[3])->list[1] += base;
        p = PTR_OF(PRIMS_41e0f0 *, g_Map_graphical_header_497014[3])->list[1];
        while (n--) {
            p[0xb] = 0x80;
            p += 0xc;
        }
    }
    n = PTR_OF(PRIMS_41e0f0 *, g_Map_graphical_header_497014[3])->count[4];
    if (n != 0) {
        u8 *p;
        PTR_OF(PRIMS_41e0f0 *, g_Map_graphical_header_497014[3])->list[4] += base;
        p = PTR_OF(PRIMS_41e0f0 *, g_Map_graphical_header_497014[3])->list[4];
        while (n--) {
            p[0xb] = 0x80;
            p[0xf] = 0x80;
            p[0x13] = 0x80;
            p += 0x14;
        }
    }
    n = PTR_OF(PRIMS_41e0f0 *, g_Map_graphical_header_497014[3])->count[5];
    if (n != 0) {
        u8 *p;
        PTR_OF(PRIMS_41e0f0 *, g_Map_graphical_header_497014[3])->list[5] += base;
        p = PTR_OF(PRIMS_41e0f0 *, g_Map_graphical_header_497014[3])->list[5];
        while (n--) {
            p[0xb] = 0x80;
            p[0xf] = 0x80;
            p[0x13] = 0x80;
            p[0x17] = 0x80;
            p += 0x18;
        }
    }
    n = PTR_OF(PRIMS_41e0f0 *, g_Map_graphical_header_497014[3])->count[8];
    if (n != 0) {
        u8 *p;
        PTR_OF(PRIMS_41e0f0 *, g_Map_graphical_header_497014[3])->list[8] += base;
        p = PTR_OF(PRIMS_41e0f0 *, g_Map_graphical_header_497014[3])->list[8];
        while (n--) {
            p[0x7] = 0x80;
            p += 0xc;
        }
    }
    n = PTR_OF(PRIMS_41e0f0 *, g_Map_graphical_header_497014[3])->count[2];
    if (n != 0) {
        u16 *t;
        TEX_41e0f0 *tex;
        PTR_OF(PRIMS_41e0f0 *, g_Map_graphical_header_497014[3])->list[2] += base;
        p = PTR_OF(PRIMS_41e0f0 *, g_Map_graphical_header_497014[3])->list[2];
        while (n--) {
            p[0x1b] = 0x80;
            if (g_49476c == 1) {
                t = (u16 *)(p + 0x12);
                *t = g_497020->field_8[*t];
            } else {
                t = (u16 *)(p + 0x12);
                *t = g_497020->field_c[*t];
            }
            tex = g_478858[*t];
            *t = tex->id;
            p[0xc] = tex->scale_r * p[0xc] / 0xff;
            p[0x10] = tex->scale_r * p[0x10] / 0xff;
            p[0x14] = p[0x14] * tex->scale_r / 0xff;
            p[0xd] = tex->scale_g * p[0xd] / 0xff;
            p[0x11] = tex->scale_g * p[0x11] / 0xff;
            p[0x15] = p[0x15] * tex->scale_g / 0xff;
            if (!(*(u16 *)(p + 8) & 0x18)) {
                p[0xc] += tex->add_r;
                p[0x10] += tex->add_r;
                p[0x14] += tex->add_r;
                p[0xd] += tex->add_g;
                p[0x11] += tex->add_g;
                p[0x15] += tex->add_g;
            }
            p += 0x1c;
        }
    }
    n = PTR_OF(PRIMS_41e0f0 *, g_Map_graphical_header_497014[3])->count[3];
    if (n != 0) {
        u16 *t;
        PTR_OF(PRIMS_41e0f0 *, g_Map_graphical_header_497014[3])->list[3] += base;
        p = PTR_OF(PRIMS_41e0f0 *, g_Map_graphical_header_497014[3])->list[3];
        while (n--) {
            p[0x1b] = 0x80;
            if (g_49476c == 1) {
                t = (u16 *)(p + 0x12);
                *t = g_497020->field_8[*t];
            } else {
                t = (u16 *)(p + 0x12);
                *t = g_497020->field_c[*t];
            }
            tex = g_478858[*t];
            *t = tex->id;
            p[0xc] = tex->scale_r * p[0xc] / 0xff;
            p[0x10] = tex->scale_r * p[0x10] / 0xff;
            p[0x14] = p[0x14] * tex->scale_r / 0xff;
            p[0x16] = p[0x16] * tex->scale_r / 0xff;
            p[0xd] = tex->scale_g * p[0xd] / 0xff;
            p[0x11] = tex->scale_g * p[0x11] / 0xff;
            p[0x15] = p[0x15] * tex->scale_g / 0xff;
            p[0x17] = p[0x17] * tex->scale_g / 0xff;
            if (!(*(u16 *)(p + 8) & 0x18)) {
                p[0xc] += tex->add_r;
                p[0x10] += tex->add_r;
                p[0x14] += tex->add_r;
                p[0x16] += tex->add_r;
                p[0xd] += tex->add_g;
                p[0x11] += tex->add_g;
                p[0x15] += tex->add_g;
                p[0x17] += tex->add_g;
            }
            p += 0x1c;
        }
    }
    n = PTR_OF(PRIMS_41e0f0 *, g_Map_graphical_header_497014[3])->count[6];
    if (n != 0) {
        TEX_41e0f0 *tex;
        u8 *p;
        PTR_OF(PRIMS_41e0f0 *, g_Map_graphical_header_497014[3])->list[6] += base;
        p = PTR_OF(PRIMS_41e0f0 *, g_Map_graphical_header_497014[3])->list[6];
        while (n--) {
            p[0x1b] = 0x80;
            p[0x1f] = 0x80;
            p[0x23] = 0x80;
            if (g_49476c == 1) {
                t = (u16 *)(p + 0x12);
                *t = g_497020->field_8[*t];
            } else {
                t = (u16 *)(p + 0x12);
                *t = g_497020->field_c[*t];
            }
            tex = g_478858[*t];
            *t = tex->id;
            p[0xc] = tex->scale_r * p[0xc] / 0xff;
            p[0x10] = tex->scale_r * p[0x10] / 0xff;
            p[0x14] = tex->scale_r * p[0x14] / 0xff;
            p[0xd] = tex->scale_g * p[0xd] / 0xff;
            p[0x11] = tex->scale_g * p[0x11] / 0xff;
            p[0x15] = tex->scale_g * p[0x15] / 0xff;
            if (!(*(u16 *)(p + 8) & 0x18)) {
                p[0xc] += tex->add_r;
                p[0x10] += tex->add_r;
                p[0x14] += tex->add_r;
                p[0xd] += tex->add_g;
                p[0x11] += tex->add_g;
                p[0x15] += tex->add_g;
            }
            p += 0x24;
        }
    }
    n = PTR_OF(PRIMS_41e0f0 *, g_Map_graphical_header_497014[3])->count[7];
    if (n != 0) {
        TEX_41e0f0 *tex;
        u8 *p;
        PTR_OF(PRIMS_41e0f0 *, g_Map_graphical_header_497014[3])->list[7] += base;
        p = PTR_OF(PRIMS_41e0f0 *, g_Map_graphical_header_497014[3])->list[7];
        while (n--) {
            p[0x1b] = 0x80;
            p[0x1f] = 0x80;
            p[0x23] = 0x80;
            p[0x27] = 0x80;
            if (g_49476c == 1) {
                t = (u16 *)(p + 0x12);
                *t = g_497020->field_8[*t];
            } else {
                t = (u16 *)(p + 0x12);
                *t = g_497020->field_c[*t];
            }
            tex = g_478858[*t];
            *t = tex->id;
            p[0xc] = tex->scale_r * p[0xc] / 0xff;
            p[0x10] = tex->scale_r * p[0x10] / 0xff;
            p[0x14] = tex->scale_r * p[0x14] / 0xff;
            p[0x16] = tex->scale_r * p[0x16] / 0xff;
            p[0xd] = tex->scale_g * p[0xd] / 0xff;
            p[0x11] = tex->scale_g * p[0x11] / 0xff;
            p[0x15] = tex->scale_g * p[0x15] / 0xff;
            p[0x17] = tex->scale_g * p[0x17] / 0xff;
            if (!(*(u16 *)(p + 8) & 0x18)) {
                p[0xc] += tex->add_r;
                p[0x10] += tex->add_r;
                p[0x14] += tex->add_r;
                p[0x16] += tex->add_r;
                p[0xd] += tex->add_g;
                p[0x11] += tex->add_g;
                p[0x15] += tex->add_g;
                p[0x17] += tex->add_g;
            }
            p += 0x28;
        }
    }
}

/* FUNCTION 0x0041e7a0 */
void ResolveMapEntities_41e7a0(void)
{
    SVEC4 *v;
    PTR32(ENTITY_41e7a0) *p;
    PRIM_41e7a0 *q;
    PART_41e7a0 *part;
    s32 r;
    FORM_41e7a0 *f;
    u32 n;
    s32 i;
    ENTITY_41e7a0 *e;
    s32 base;
    MODEL_41e7a0 *m;
    s32 k;
    MESH_41e7a0 *mesh;
    s32 k2;
    u32 j;
    TYPE_41DB20 *t;
    base = ADDR32(g_map_base_497004);
    p = g_496fdc;
    n = *(u16 *)(g_49702c + 8);
    while (n--) {
        e = PTR_OF(ENTITY_41e7a0 *, (ADDR32(*p) + base));
        *p = e;
        t = &g_476180[FORM_OF(e->form)->type];
        if (t->flags & 1) {
            PATH_INFO *info = (PATH_INFO *)&e->a;
            e->inst = CreatePathRunner_41cc90(PTR_OF(void *, ((s32 *)g_49701c)[info->field_00]), info->segment, info->distance);
            e->inst->field_2c = info->field_08;
            e->inst->flags |= info->runner_flags;
            if (e->flags & 4)
                e->inst->flags &= ~1;
            else
                e->inst->flags |= 1;
        }
        if (t->flags & 2)
            CreateLiveEntity_42a350(e);
        f = FORM_OF(e->form);
        m = g_Map_mof_ptrs_48d030[f->model];
        if (m != NULL) {
            if (f->flags & 0x20)
                g_497028[e->map]->pad[0] = 0x7fff;
            else if (f->flags & 0x200)
                g_497028[e->map]->pad[0] = 0x100;
            else {
                if (m->flags & 8)
                    v = (*(PTR32(MESH8_41e7a0) *)((u8 *)*(PTR32(void) *)&m->parts[0] + 8))->verts;
                else
                    v = m->parts[0].meshes->verts;
                g_497028[e->map]->pad[0] = v[7].vy;
            }
            if (f->radius == 0) {
                if (m->flags & 8) {
                    v = (*(PTR32(MESH8_41e7a0) *)((u8 *)*(PTR32(void) *)&m->parts[0] + 8))->verts;
                    k = 8;
                    while (k--) {
                        r = v[k].vx * v[k].vx + v[k].vy * v[k].vy + v[k].vz * v[k].vz;
                        f->radius = (r > f->radius) ? r : f->radius;
                    }
                } else {
                    part = m->parts;
                    k2 = m->count;
                    while (k2--) {
                        mesh = part->meshes;
                        j = part->count;
                        while (j--) {
                            if (mesh->verts != NULL) {
                                v = mesh->verts;
                                i = 8;
                                while (i--) {
                                    r = v[i].vx * v[i].vx + v[i].vy * v[i].vy + v[i].vz * v[i].vz;
                                    f->radius = (r > f->radius) ? r : f->radius;
                                }
                            }
                            mesh++;
                        }
                        part++;
                    }
                }
                if (!(m->flags & 8)) {
                    PART_41e7a0 *part2;

                    part2 = m->parts;
                    k2 = m->count;
                    while (k2--) {
                        q = part2->prims;
                        if (q != NULL) {
                            do {
                                s32 sum;
                                s32 d = q->x * q->x + q->y * q->y + q->z * q->z;
                                r = 0;
                                switch (q->type) {
                                case 0:
                                    r = q->sz * q->sz + q->sx * q->sx + q->sy * q->sy;
                                    break;
                                case 1:
                                    r = q->sx * q->sx + q->base;
                                    break;
                                case 2:
                                    r = q->sy * q->sy + q->base;
                                    break;
                                case 3:
                                    r = q->sz * q->sz + q->base;
                                    break;
                                case 4:
                                    r = q->base;
                                    break;
                                }
                                sum = d + r;
                                f->radius = (sum > f->radius) ? sum : f->radius;
                            } while (!((q++)->flags & 2));
                        }
                        part2++;
                    }
                }
                f->radius += 100;
            }
        }
        e->field_10[0] = 0;
        e->field_10[1] = 0;
        if (t->flags & 8)
            EntityLinkToMapGroup_42b560(e, e->field_2c);
        p++;
    }
}

/* Makes pointers of the file offsets in the table at g_49701c: each entry, its first field and its list. */
/* FUNCTION 0x0041ebc0 */
void ResolveMapPaths_41ebc0(void)
{
    s32 base = ADDR32(g_map_base_497004);
    PTR32(ENT) *p = g_49701c;
    s32 n = *PTR_OF(s32 *, (g_497010 + 4));
    while (n--) {
        ENT *e;
        s32 *q;
        s32 k;
        e = PTR_OF(ENT *, ((s32)*p + base));
        *p = e;
        if (e->first != 0)
            e->first += base;
        q = e->ptrs;
        k = e->count;
        while (k--) {
            *q += base;
            q++;
        }
        p++;
    }
}

/* Makes pointers of the file offsets in the table at g_497028: each entry, its records, and b and c in each record. */
/* FUNCTION 0x0041ec20 */
void ResolveMapForms_41ec20(void)
{
    PTR32(ENT2) *p;
    u32 n;
    s32 base;
    p = g_497028;
    base = ADDR32(g_map_base_497004);
    n = *PTR_OF(u16 *, (g_497034 + 4));
    while (n--) {
        ENT2 *e;
        PTR32(REC) *q;
        u32 k;
        e = PTR_OF(ENT2 *, ((s32)*p + base));
        *p = e;
        q = e->recs;
        k = e->count;
        while (k--) {
            REC *r = PTR_OF(REC *, ((s32)*q + base));
            *q = r;
            r->b += base;
            r->c += base;
            q++;
        }
        p++;
    }
}

/* Finds the lowest (g_496ff0) and highest (g_496fe8) x, y and z of the map's vertices. */
/* FUNCTION 0x0041ec90 */
void MapCalculateVertexLimits_41ec90(void)
{
    s16 *v = g_Map_vertices_496ff8;
    u32 n = *PTR_OF(u16 *, (g_Map_graphical_header_497014[4] + 4));
    g_496ff0[0] = 0x7fff;
    g_496ff0[1] = 0x7fff;
    g_496ff0[2] = 0x7fff;
    g_496fe8[0] = -0x8000;
    g_496fe8[1] = -0x8000;
    g_496fe8[2] = -0x8000;
    while (n--) {
        g_496ff0[0] = (v[0] < g_496ff0[0]) ? v[0] : g_496ff0[0];
        g_496ff0[1] = (v[1] < g_496ff0[1]) ? v[1] : g_496ff0[1];
        g_496ff0[2] = (v[2] < g_496ff0[2]) ? v[2] : g_496ff0[2];
        g_496fe8[0] = (v[0] > g_496fe8[0]) ? v[0] : g_496fe8[0];
        g_496fe8[1] = (v[1] > g_496fe8[1]) ? v[1] : g_496fe8[1];
        g_496fe8[2] = (v[2] > g_496fe8[2]) ? v[2] : g_496fe8[2];
        v += 4;
    }
}

/* Replaces the texture numbers of each group with flag 2 by the level's texture ids, once for each list (bit 15 of
   the first one marks a list that is done), and copies eight bytes of every polygon to rest. */
/* FUNCTION 0x0041ed90 */
void ResolveMapAnims_41ed90(void)
{
    s32 n;
    u32 k;
    s32 base;
    GROUP *g;
    POLY_REF *r;
    g_497008 = PTR_OF(GROUP_LIST *, g_Map_graphical_header_497014[6]);
    base = ADDR32(g_map_base_497004);
    n = g_497008->count;
    if (n != 0) {
        g_496fe0 = g_497008->groups;
        g = g_496fe0;
        while (n--) {
            u32 m;

            if (g->flags & 2) {
                u16 *t = PTR_OF(u16 *, ((s32)g->field_c + base));
                g->field_c = t;
                if (!(*t & 0x8000)) {
                    m = *(u16 *)((u8 *)g + 8);
                    while (m--) {
                        if (g_49476c == 1)
                            *t = g_497020->field_8[*t];
                        else
                            *t = g_497020->field_c[*t];
                        t++;
                    }
                    ((u8 *)g->field_c)[1] |= 0x80;
                }
            }
            k = g->count;
            r = g->refs;
            while (k--) {
                r->rest[0] = r->poly[0xc];
                r->rest[1] = r->poly[0xd];
                r->rest[2] = r->poly[0x10];
                r->rest[3] = r->poly[0x11];
                r->rest[4] = r->poly[0x14];
                r->rest[5] = r->poly[0x15];
                r->rest[6] = r->poly[0x16];
                r->rest[7] = r->poly[0x17];
                r++;
            }
            g++;
        }
        n = g_497008->count;
        g = g_496fe0;
        while (n--) {
            if (g->flags & 2)
                *g->field_c &= 0x7fff;
            g++;
        }
    }
}

/* Makes pointers of the polygon groups' file offsets. The group's flags 1 and 2 set bits 3 and 4 of byte 8 in each polygon. */
/* FUNCTION 0x0041eed0 */
void ResolveMapAnimMapPolys_41eed0(void)
{
    s32 base;
    s32 n;
    GROUP *g;
    g_497008 = PTR_OF(GROUP_LIST *, g_Map_graphical_header_497014[6]);
    base = ADDR32(g_map_base_497004);
    n = g_497008->count;
    if (n != 0) {
        *(s32 *)&g_497008->groups += base;
        g_496fe0 = g_497008->groups;
        g = g_496fe0;
        while (n--) {
            u32 k;
            POLY_REF *r;
            r = PTR_OF(POLY_REF *, ((s32)g->refs + base));
            g->refs = r;
            k = g->count;
            while (k--) {
                u32 idx;
                r->poly += base;
                if (g->flags & 1)
                    r->poly[8] |= 8;
                if (g->flags & 2)
                    r->poly[8] |= 0x10;
                idx = *(u16 *)(r->poly + 0x12);
                if (g_49476c == 1)
                    g->field_18 = g_478858[g_497020->field_8[idx]];
                else
                    g->field_18 = g_478858[g_497020->field_c[idx]];
                r++;
            }
            g++;
        }
    }
}

/* Unused names: they keep the next functions identical. */
typedef char pad_41efb0_0[1], pad_41efb0_1[1], pad_41efb0_2[1], pad_41efb0_3[1], pad_41efb0_4[1], pad_41efb0_5[1], pad_41efb0_6[1], pad_41efb0_7[1], pad_41efb0_8[1], pad_41efb0_9[1], pad_41efb0_10[1], pad_41efb0_11[1], pad_41efb0_12[1], pad_41efb0_13[1];

/* Water wibble (one or two players): lists each vertex of the polygons with flag 4 once, and keeps those whose y is
   more than 50 above that of the first polygon with flag 2. Then clears the marks in the vertices. */
/* FUNCTION 0x0041efb0 */
void MapCreateWibbleWater_41efb0(void)
{
    g_497a18.count = 0;
    g_497a18.vertices = NULL;
    g_497030 = 1000;
    if (g_player_count_495180 <= 2) {
        u32 *buf;
        __int64 *dist;
        POLYG4_41efb0 *g;
        u32 count;
        u32 i;
        s16 *v;
        PTR32(s16) *verts;
        s32 kept;
        PTR32(s16) *dst;
        u32 *ip;
        u32 n;
        PTR32(s16) *src;
        u32 *q;
        POLY4_41efb0 *f;
        __int64 *dp;
        s32 k;
        if ((n = PTR_OF(POLYS_41efb0 *, g_Map_graphical_header_497014[3])->f4_count) != 0) {
            f = PTR_OF(POLYS_41efb0 *, g_Map_graphical_header_497014[3])->f4;
            while (n--) {
                if (f->flags & 2) {
                    g_497030 = g_Map_vertices_496ff8[f->v[0] * 4 + 1];
                    break;
                }
                f++;
            }
        }
        n = PTR_OF(POLYS_41efb0 *, g_Map_graphical_header_497014[3])->f4_count;
        if (n != 0) {
            f = PTR_OF(POLYS_41efb0 *, g_Map_graphical_header_497014[3])->f4;
            while (n--) {
                if (f->flags & 4)
                    g_497a18.count += 4;
                f++;
            }
        }
        n = PTR_OF(POLYS_41efb0 *, g_Map_graphical_header_497014[3])->g4_count;
        if (n != 0) {
            g = PTR_OF(POLYS_41efb0 *, g_Map_graphical_header_497014[3])->g4;
            while (n--) {
                if (g->flags & 4)
                    g_497a18.count += 4;
                g++;
            }
        }
        buf = (u32 *)MRAllocMem_446c60(g_497a18.count << 2, "Water wibble vertices buffer");
        q = buf;
        n = PTR_OF(POLYS_41efb0 *, g_Map_graphical_header_497014[3])->f4_count;
        if (n != 0) {
            f = PTR_OF(POLYS_41efb0 *, g_Map_graphical_header_497014[3])->f4;
            while (n--) {
                if (f->flags & 4) {
                    WIBBLE_ADD(f->v[0])
                    WIBBLE_ADD(f->v[1])
                    WIBBLE_ADD(f->v[2])
                    WIBBLE_ADD(f->v[3])
                }
                f++;
            }
        }
        n = PTR_OF(POLYS_41efb0 *, g_Map_graphical_header_497014[3])->g4_count;
        if (n != 0) {
            g = PTR_OF(POLYS_41efb0 *, g_Map_graphical_header_497014[3])->g4;
            while (n--) {
                if (g->flags & 4) {
                    WIBBLE_ADD(g->v[0])
                    WIBBLE_ADD(g->v[1])
                    WIBBLE_ADD(g->v[2])
                    WIBBLE_ADD(g->v[3])
                }
                g++;
            }
        }
        count = (ADDR32(q) - ADDR32(buf)) >> 2;
        if (count == 0) {
            MRFreeMem_446e00(q);
            return;
        }
        {
            PTR32(s16) *vp;

            verts = (PTR32(s16) *)MRAllocMem_446c60(count * 4, "Water wibble vertices");
            vp = verts;
            dist = (__int64 *)MRAllocMem_446c60(count * 8, "Water wibble distances");
            dp = dist;
            ip = buf;
            i = count;
            kept = 0;
            while (i--) {
                v = &g_Map_vertices_496ff8[*ip * 4];
                *vp = v;
                if (v[1] > g_497030 + 50) {
                    *dp = ((__int64)v[2] << 16) + v[0];
                    vp++;
                    dp++;
                    kept++;
                }
                ip++;
            }
        }
        g_497a18.vertices = MRAllocMem_446c60(kept << 2, "Water wibble vertices");
        {
            src = verts;
            dst = g_497a18.vertices;
            k = kept;
            while (k--) {
                *dst = *src;
                dst++;
                src++;
            }
        }
        g_497a18.count = kept;
        MRFreeMem_446e00(verts);
        MRFreeMem_446e00(buf);
        MRFreeMem_446e00(dist);
        n = PTR_OF(POLYS_41efb0 *, g_Map_graphical_header_497014[3])->f4_count;
        if (n != 0) {
            f = PTR_OF(POLYS_41efb0 *, g_Map_graphical_header_497014[3])->f4;
            while (n--) {
                g_Map_vertices_496ff8[f->v[0] * 4 + 3] = 0;
                g_Map_vertices_496ff8[f->v[1] * 4 + 3] = 0;
                g_Map_vertices_496ff8[f->v[2] * 4 + 3] = 0;
                g_Map_vertices_496ff8[f->v[3] * 4 + 3] = 0;
                f++;
            }
        }
        n = PTR_OF(POLYS_41efb0 *, g_Map_graphical_header_497014[3])->g4_count;
        if (n != 0) {
            g = PTR_OF(POLYS_41efb0 *, g_Map_graphical_header_497014[3])->g4;
            while (n--) {
                g_Map_vertices_496ff8[g->v[0] * 4 + 3] = 0;
                g_Map_vertices_496ff8[g->v[1] * 4 + 3] = 0;
                g_Map_vertices_496ff8[g->v[2] * 4 + 3] = 0;
                g_Map_vertices_496ff8[g->v[3] * 4 + 3] = 0;
                g++;
            }
        }
    }
}

/* Frees the list of water wibble vertices. */
/* FUNCTION 0x0041f470 */
void MapCleanUpWibbleWater_41f470(void)
{
    if (g_497a18.vertices != NULL) {
        MRFreeMem_446e00(g_497a18.vertices);
        g_497a18.vertices = NULL;
    }
}

/* ---- Variables ---- */
#ifndef FROGGER_PORT
s32 g_Map_light_header_496fc8;
PTR32(u8) g_496fcc;
PTR32(s32) g_496fd0;
u32 g_496fd4;
PTR32(u8) g_Map_general_header_496fd8;
PTR32(PTR32(ENTITY_41e7a0)) g_496fdc;
PTR32(GROUP) g_496fe0;
s16 g_496fe8[3];
s16 g_496ff0[3];
PTR32(s16) g_Map_vertices_496ff8;
s32 g_496ffc;
PTR32(u8) g_497000;
PTR32(s32) g_map_base_497004;
PTR32(GROUP_LIST) g_497008;
PTR32(u8) g_49700c;
s32 g_497010;
PTR32(s32) g_Map_graphical_header_497014;
s32 g_Map_lights_497018;
PTR32(PTR32(ENT)) g_49701c;
PTR32(LEVEL_INFO) g_497020;
MAP_ENTITY *volatile g_497024;
PTR32(PTR32(ENT2)) g_497028;
PTR32(u8) g_49702c;
s32 g_497030;
s32 g_497034;
#endif
