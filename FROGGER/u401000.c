/* FROGGER.EXE, functions 0x401000 to 0x404860. */
#include <stddef.h>
#include "frogger.h"

/* An entry in the list rooted at g_list_root_4991b0. prev_link points at the
 * previous entry's next field (or at the root), so unlinking needs no special case. */
typedef struct ENTRY_DATA {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    PTR32(void) field_14;
    u32 field_18[0x6ac];
    u32 field_1ac8;
    u32 field_1acc[5];
    u32 field_1ae0;
} ENTRY_DATA;

typedef struct ENTRY {
    PTR32(struct ENTRY) next;
    PTR32(PTR32(struct ENTRY)) prev_link;
    u16 flags;
    u8 kind;
    u8 field_0b;
    PTR32(ENTRY_DATA) data;
} ENTRY;

typedef struct PARTICLE {
    s32 x, y, z;
    s32 field_0c;
    s32 vx, vy, vz;
    s32 field_1c;
} PARTICLE;

typedef struct PARTICLE_GROUP {
    u32 field_00;
    u32 count;
    u32 frames_left;
    u32 field_0c[3];
    s16 x, y, z;
    s16 field_1e;
    s16 vx, vy, vz;
    s16 field_26;
    u32 field_28;
    PTR32(PARTICLE) particles;
} PARTICLE_GROUP;

typedef struct LINK_TARGET {
    u32 field_00[3];
    u32 field_0c;
    PTR32(struct MATRIX) matrix;  /* +0x10 */
} LINK_TARGET;

typedef struct LINK_HOLDER {
    u32 field_00[2];
    PTR32(LINK_TARGET) target;  /* +0x08 */
} LINK_HOLDER;

typedef struct PART {
    u32 field_00[4];
    s32 field_10;
    s32 field_14;
    u16 field_18[3];
    u16 field_1e;
} PART;

typedef struct PART_LIST {
    u32 field_00[4];
    u16 count;  /* +0x10 */
    u16 field_12;
    PTR32(PTR32(PART)) parts;  /* +0x14 */
} PART_LIST;

typedef struct POSITION_FRAME {
    u32 field_00[5];
    s32 x;      /* +0x14 */
    s32 y;      /* +0x18 */
    s32 z;      /* +0x1c */
} POSITION_FRAME;

/* A game object passed in ECX (__fastcall) by many functions in this file. */
typedef struct GAME_OBJECT {
    u32 flags;                    /* +0x0 */
    u32 state;                    /* +0x4 */
    u32 index;                    /* +0x8 */
    u32 field_0c;                 /* +0xc */
    u32 field_10;                 /* +0x10 */
    PTR32(u32) field_14;                /* +0x14 */
    u8 pad_018[0x8];
    s32 field_20;                 /* +0x20 */
    s32 field_24;                 /* +0x24 */
    s32 field_28;                 /* +0x28 */
    s32 field_2c;                 /* +0x2c */
    s32 field_30;                 /* +0x30 */
    s32 field_34;                 /* +0x34 */
    s32 field_38;                 /* +0x38 */
    u8 pad_03c[0x4];
    s32 field_40;                 /* +0x40 */
    s32 field_44;                 /* +0x44 */
    s32 field_48;                 /* +0x48 */
    s32 field_4c;                 /* +0x4c */
    s32 field_50;                 /* +0x50 */
    s32 field_54;                 /* +0x54 */
    s32 field_58;                 /* +0x58 */
    u32 field_5c;                 /* +0x5c */
    u32 field_60;                 /* +0x60 */
    u32 field_64;                 /* +0x64 */
    u32 field_68;                 /* +0x68 */
    u32 field_6c;                 /* +0x6c */
    u32 field_70;                 /* +0x70 */
    u32 field_74;                 /* +0x74 */
    u32 field_78;                 /* +0x78 */
    u32 field_7c;                 /* +0x7c */
    s16 field_80;                 /* +0x80 */
    s16 field_82;
    s16 field_84;
    u16 field_86;
    PTR32(POSITION_FRAME) frame;       /* +0x88 */
    u8 pad_08c[0x20];
    PTR32(void) field_ac;               /* +0xac */
    PTR32(PART_LIST) part_lists[4];    /* +0xb0 */
    u32 field_0c0;                  /* +0xc0 */
    u32 field_c4[1];              /* +0xc4 */
    s32 field_c8;                 /* +0xc8 */
    u32 field_cc;
    PTR32(void) field_d0[4];            /* +0xd0 */
    s32 field_e0;                 /* +0xe0 */
    s32 field_e4;
    s32 field_e8;
    PTR32(LINK_HOLDER) field_0ec;         /* +0xec */
    s32 field_f0;                 /* +0xf0, a VECTOR */
    s32 field_f4;
    s32 field_f8;
    u32 field_fc;
    u32 field_100;                /* +0x100 */
    s32 field_104;                /* +0x104 */
    s32 field_108;                /* +0x108 */
    u8 field_10c[0x20];           /* +0x10c, a MATRIX */
    u32 field_12c;                /* +0x12c */
    PTR32(u8) field_130;                /* +0x130 */
    u8 pad_134[0xc];
    s32 field_140;                /* +0x140 */
    u8 pad_144[0xc];
    PTR32(ENTRY) field_150;             /* +0x150 */
    PTR32(ENTRY) field_154;             /* +0x154 */
    PTR32(ENTRY) field_158;             /* +0x158 */
    PTR32(void) field_15c;              /* +0x15c */
    u32 field_160;                /* +0x160 */
    u32 field_164;                /* +0x164 */
    u32 field_168;                /* +0x168 */
    u32 field_16c;                /* +0x16c */
    u32 field_170;                /* +0x170 */
    s32 field_174;                /* +0x174 */
    u8 pad_178[0xc];
    s32 field_184;                /* +0x184 */
    u8 pad_188[0x38];
    u32 field_1c0;                /* +0x1c0 */
    u32 field_1c4;                /* +0x1c4 */
    u32 field_1c8;                /* +0x1c8 */
    u8 pad_1cc[0x74];
    u32 field_240;                /* +0x240 */
    s32 field_244;                /* +0x244, zoom phase */
    u32 field_248;                /* +0x248 */
    u32 field_24c;                /* +0x24c */
    u32 field_250;                /* +0x250 */
    u32 field_254;                /* +0x254 */
    u32 field_258;                /* +0x258 */
    s16 field_25c[0x10];          /* +0x25c, a MATRIX */
    u32 field_27c;                /* +0x27c */
    s16 field_280;                /* +0x280 */
    s16 field_282;
    s16 field_284;
    u16 field_286;
    PTR32(struct GAME_OBJECT) field_288;  /* +0x288 */
    PTR32(struct GAME_OBJECT) field_28c; /* +0x28c */
    u8 field_290[0x20];           /* +0x290 */
    s32 field_2b0;                /* +0x2b0 */
    PTR32(PARTICLE_GROUP) field_2b4;    /* +0x2b4 */
    u32 field_2b8;                /* +0x2b8 */
    u32 field_2bc;
    u32 field_2c0;                /* +0x2c0 */
    u32 field_2c4;                /* +0x2c4 */
    s32 field_2c8;                /* +0x2c8 */
    PTR32(struct GAME_OBJECT) field_2cc; /* +0x2cc */
    PTR32(struct GAME_OBJECT) field_2d0; /* +0x2d0 */
} GAME_OBJECT;

/* One record per object index, 0x128 bytes. */
typedef struct OBJECT_RECORD {
    u32 field_00[6];
    s32 field_18;
    u32 field_1c[4];
    s16 field_2c;
    s16 field_2e;
    s16 field_30;
    s16 field_32;
    s16 field_34;
    s16 field_36;
    s16 field_38;
    u8 pad_3a[0xee];
} OBJECT_RECORD;

/* Effect kinds, named after the labels the game gives their allocations. */
#define EFFECT_SHADOW 0
#define EFFECT_SIGHTS 1
#define EFFECT_TRAIL  3
#define EFFECT_TONGUE 4

typedef struct TEXTURE_INFO {
    u32 field_00;
    u16 field_04;
    u16 field_06;
    u16 field_08;
    u16 field_0a;
    u16 field_0c;
    u16 field_0e;
} TEXTURE_INFO;

/* A 0x30-byte textured quad as the renderer stores it. */
typedef struct QUAD_PRIM {
    u32 tag;
    u32 flags;          /* +0x4 */
    u32 texture;        /* +0x8 */
    u8 r, g, b, code;   /* +0xc */
    u32 field_10;
    u16 u0;             /* +0x14 */
    u16 field_16;
    u32 field_18;
    u16 u1;             /* +0x1c */
    u16 field_1e;
    u32 field_20;
    u16 u2;             /* +0x24 */
    u16 field_26;
    u32 field_28;
    u16 u3;             /* +0x2c */
    u16 field_2e;
} QUAD_PRIM;

typedef struct SHADOW_DATA {
    PTR32(TEXTURE_INFO) texture;
    u32 field_04;
    QUAD_PRIM prims[2][4][2];   /* +0x8 */
    u32 field_308[0x14];
    u32 field_358;
    u32 field_35c[4];
} SHADOW_DATA;

typedef struct UNKNOWN_403250 {
    u32 field_00;
    u32 field_04;
    u32 field_08;
} UNKNOWN_403250;

typedef struct MATRIX {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct VECTOR {
    s32 vx, vy, vz, pad;
} VECTOR;

typedef struct SVECTOR {
    s16 vx, vy, vz, pad;
} SVECTOR;

/* Effect data holding a run of identical line segments. */
typedef struct SEGMENT_DATA {
    s32 count;
    s32 field_04;
    u32 field_08;
    u32 field_0c;
    PTR32(SVECTOR) segments;      /* +0x10, two per segment */
    PTR32(struct TRI_PRIM) tris[8];  /* +0x14 */
    UNKNOWN_403250 items[8];   /* +0x34 */
    u32 field_94;
    u16 field_98;
    u16 field_9a;
    PTR32(MATRIX) matrix;         /* +0x9c */
    PTR32(SVECTOR) ends;          /* +0xa0 */
    u32 field_a4[5];
    u32 field_b8;
    u32 field_bc;
} SEGMENT_DATA;

/* A 0x30-byte shaded quad as the renderer stores it. */
typedef struct SHADED_PRIM {
    u32 tag;
    u32 flags;          /* +0x4 */
    u8 r0, g0, b0, code0;   /* +0x8 */
    u32 field_0c;
    u8 r1, g1, b1, code1;   /* +0x10 */
    u32 field_14;
    u8 r2, g2, b2, code2;   /* +0x18 */
    u32 field_1c;
    u8 r3, g3, b3, code3;   /* +0x20 */
    u32 field_24;
    u16 field_28;
    u16 field_2a;
    u16 field_2c;
    u16 field_2e;
} SHADED_PRIM;

typedef struct TONGUE_DATA {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c[54];
    SHADED_PRIM segments[4][2][8][2];   /* +0xe4 */
    UNKNOWN_403250 items[4][2];         /* +0x18e4 */
    QUAD_PRIM tips[4][2];               /* +0x1944 */
    u32 field_1ac4;
    u32 field_1ac8;
    u32 field_1acc[4];
    u32 field_1adc;
    u32 field_1ae0;
} TONGUE_DATA;

typedef struct COLL_ENTRY {
    u32 field_00;
    u32 field_04[7];
} COLL_ENTRY;

typedef struct TERRAIN_POLY {
    u32 field_00;
    PTR32(u16) verts;     /* +0x4 */
} TERRAIN_POLY;

typedef void (__fastcall *COLL_HANDLER)(void *object, void *target, s32 arg);
#define SH_FRAME PTR_OF(MATRIX *, data->field_358)
#define SH_CORNER PTR_OF(SVECTOR *, data->field_04)
#define SH_W ((s16 *)data->field_308)
#define SH_UV ((u16 *)&data->field_308[16])
#define SH_UVB ((u8 *)&data->field_308[16])
#define TG_M PTR_OF(MATRIX *, data->field_1ac4)

/* A view (one per player) the effects are drawn into. */
typedef struct VIEW {
    u32 field_00[4];
    s16 field_10;
    s16 field_12;
    u32 field_14[15];
    s32 ot_size;      /* +0x50 */
    u16 field_54;
    u8 ot_shift;      /* +0x56 */
    u8 field_57;
    u32 field_58[3];
    PTR32(u32) ot;          /* +0x64 */
    u32 field_68[9];
    MATRIX matrix;    /* +0x8c */
} VIEW;

typedef struct OT_HOLDER {
    u32 field_00[3];
    u8 shift;         /* +0xc */
    u8 field_0d[3];
    u32 field_10[4];
    PTR32(u32) ot[2];       /* +0x20 */
} OT_HOLDER;

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* Store GTE results in the caller's variables as 32-bit words, as the PlayStation's gte_stsxy01,
   gte_stsxy3 and gte_stsz do. */
#define GTE_STSXY01(p0, p1) (*(s32 *)(p0) = g_48871c[12], *(s32 *)(p1) = g_48871c[13])
#define GTE_STSXY3(p0, p1, p2) (*(s32 *)(p0) = g_48871c[12], *(s32 *)(p1) = g_48871c[13], *(s32 *)(p2) = g_48871c[14])
#define GTE_STSZ(p) (*(u32 *)(p) = g_48871c[7])

typedef struct TRI_PRIM {
    u32 tag;
    u32 flags;      /* +0x4 */
    u32 field_08[6];
    u16 field_20;
    u16 field_22;
    u16 field_24;
    u16 field_26;
} TRI_PRIM;

#ifdef FROGGER_PORT   /* a named type: P<> needs one */
typedef struct LINKED_ITEM_DATA { u32 field_00[3]; u32 flags; } LINKED_ITEM_DATA;
#endif

typedef struct LINKED_ITEM {
    u32 field_00;
    u32 field_04;
#ifdef FROGGER_PORT
    PTR32(LINKED_ITEM_DATA) field_08;
#else
    struct { u32 field_00[3]; u32 flags; } *field_08;
#endif
} LINKED_ITEM;

/* One 0x38-byte piece: corners relative to the center, then the center. */
typedef struct POLY_PIECE {
    SVECTOR v[4];
    SVECTOR center;     /* +0x20 */
    u32 field_28[4];
} POLY_PIECE;

typedef struct PIECE_MESH {
    u32 field_00[2];
    u16 count;          /* +0x8 */
    u16 field_0a;
    PTR32(PTR32(SVECTOR)) verts;    /* +0xc */
    PTR32(u16) prims;         /* +0x10 */
    u32 field_14;
    s32 prim_bytes;           /* +0x18 */
} PIECE_MESH;

typedef struct PIECE_MODEL {
    u32 field_00[4];
    PIECE_MESH mesh;    /* +0x10 */
} PIECE_MODEL;

/* A model instance as the flat-shaded model renderer reads it. */
typedef struct FLAT_MODEL {
    PTR32(u8) header;           /* +0x0: faces at +0x20, prim bytes per buffer at +0x28 */
    u32 count;            /* +0x4 */
    s32 scale;            /* +0x8 */
    u32 field_0c;
    s32 depth;            /* +0x10 */
    PTR32(MATRIX) matrix;       /* +0x14 */
    SVECTOR rotation;     /* +0x18 */
    u32 field_20[2];
    PTR32(u32) verts;           /* +0x28, 0x38 bytes each */
    PTR32(s32) positions;       /* +0x2c, 0x20 bytes each */
} FLAT_MODEL;

/* Loads the three or four corners of a face into the GTE and projects them. */
#define FACE_VERTS(v, a, b)                    \
    g_4ab700->t[0] = (v)[10];                  \
    g_4ab700->t[1] = (v)[11];                  \
    g_4ab700->t[2] = (v)[12];                  \
    g_488720[5] = g_4ab700->t[0];              \
    g_488720[6] = g_4ab700->t[1];              \
    g_488720[7] = g_4ab700->t[2];              \
    g_48871c[0] = (v)[0];                      \
    g_48871c[1] = (v)[1];                      \
    g_48871c[2] = (v)[2];                      \
    g_48871c[3] = (v)[3];                      \
    g_48871c[4] = (v)[a];                      \
    g_48871c[5] = (v)[b];                      \
    Func_448860()

#define FACE_COLOR(p, f, at)                   \
    ((u8 *)(p))[at] = ((u8 *)(f))[0];          \
    ((u8 *)(p))[at + 1] = ((u8 *)(f))[1];      \
    ((u8 *)(p))[at + 2] = ((u8 *)(f))[2];      \
    ((u8 *)(p))[at + 3] = 0x80

typedef struct MODEL_ENTRY {
    u32 flags;
    PTR32(void) model_one_player;
    PTR32(void) model_multiplayer;
} MODEL_ENTRY;

#ifdef FROGGER_PORT   /* named types: P<> needs them */
typedef struct MODEL_INSTANCE_DATA { u32 field_00[14]; PTR32(GAME_OBJECT) owner; } MODEL_INSTANCE_DATA;
#endif

typedef struct MODEL_INSTANCE {
    u32 field_00[11];
#ifdef FROGGER_PORT
    PTR32(MODEL_INSTANCE_DATA) field_2c;
#else
    struct { u32 field_00[14]; GAME_OBJECT *owner; } *field_2c;
#endif
} MODEL_INSTANCE;

PTR32(PTR32(ENTRY)) g_list_head_4991a4;
ENTRY g_list_root_4991b0;
extern u32 g_part_list_count_494764;
extern s32 g_origin_x_48aca4;
extern s32 g_origin_z_48aca0;
extern PTR32(SVECTOR) g_Map_vertices_496ff8;
extern u32 g_Game_flags_494774;
extern PTR32(COLL_ENTRY) g_4984d8[];

#ifdef FROGGER_PORT
extern volatile PTR32(u32) g_488720;
#else
extern u32 *volatile g_488720;
#endif

extern MATRIX g_4ab600;
extern SVECTOR g_46f030[];
extern u32 g_476a58[];
extern PTR32(VIEW) g_495080[];
extern PTR32(u32) g_48871c;
extern PTR32(MATRIX) g_4ab700;
extern s32 g_MRFrame_index_49aaa0;
extern u32 g_475778[];
extern TEXTURE_INFO g_493d40;
extern u16 g_488a08[];
extern MATRIX g_4ab630;
extern MODEL_ENTRY g_model_entries_4760d8[];
extern u32 g_player_count_495180;

void *MRAllocMem_446c60(u32 size, const char *name);
void MRFreeMem_446e00(void *memory);
s32 MRSNDPlaySound_44c290(s32 id, s16 *pos, s32 a, s32 b);
void AddFrogScore_411ba0(GAME_OBJECT *object, int a, int b);
void __fastcall FrogSetScaling_408440(GAME_OBJECT *object, u32 b, u32 c, u32 d);
u32 GetWorldYQuadrantFromMatrix_427b70(POSITION_FRAME *frame);
void Func_447660(SVECTOR *in, VECTOR *out);
void ResetTrail_4033e0(ENTRY *entry);
s32 Func_446f00(s32 value);
s32 Func_446ee0(s32 angle);
void Func_447000(VECTOR *in, VECTOR *out);
void Func_4472c0(VECTOR *a, VECTOR *b, VECTOR *out);
s32 __fastcall GetHeightFromWorldXYZ_43f3d0(s32 x, s32 y, s32 z, TERRAIN_POLY **poly);
void MRCalculateSplineBezierMatrix_44baa0(SVECTOR *points, s32 *spline);
void MRCalculateSplinePoint_44bc70(s32 *spline, s32 t, SVECTOR *out);
void MRCalculateSplineTangentNormalised_44bd20(s32 *spline, s32 t, VECTOR *out);
void WriteAxesAsMatrix_427b20(MATRIX *out, VECTOR *a, VECTOR *b, VECTOR *c);
void Func_447400(MATRIX *m, SVECTOR *in, VECTOR *out);
void MRSetActiveViewport_44ea80(VIEW *view);
void Func_448860(void);
void Func_448600(void);
void Func_44ba10(void);
void Func_44b9e0(void);
void Func_44ce30(u32 *ot, void *prim);

#ifdef FROGGER_PORT   /* the definition's parameter types */
void Func_447c70(void *a, void *b, void *out);
#else
void Func_447c70(void *a, POSITION_FRAME *b, POSITION_FRAME *c);
#endif

void Func_447ab0(MATRIX *rotation, MATRIX *matrix);
void Func_4478f0(void *dst, MATRIX *src);
void Func_447170(SVECTOR *rotation, MATRIX *out);
void Func_447ab0(MATRIX *scale, MATRIX *m);
void Func_447c70(void *a, void *b, void *out);
MODEL_INSTANCE *MRCreatePgen_44fb80(void *model, POSITION_FRAME *frame, int flags, s16 *position);
void GameAddObjectToViewports_430fb0(MODEL_INSTANCE *instance);

void InitialiseEffects_401000(void);
ENTRY *CreateEffect_401020(u16 kind);
ENTRY *CreateShadow_4010d0(TEXTURE_INFO *texture, void *a, void *b);

/* FUNCTION 0x00401000 */
void InitialiseEffects_401000(void)
{
    g_list_head_4991a4 = &g_list_root_4991b0.next;
    g_list_root_4991b0.next = 0;
}

/* FUNCTION 0x00401020 */
ENTRY *CreateEffect_401020(u16 kind)
{
    ENTRY *entry = 0;

    switch (kind) {
    case EFFECT_SHADOW:
        entry = (ENTRY *)MRAllocMem_446c60(0x37c, "SHADOW EFFECT");
        break;
    case EFFECT_SIGHTS:
        entry = (ENTRY *)MRAllocMem_446c60(0x7c, "SIGHTS EFFECT");
        break;
    case EFFECT_TRAIL:
        entry = (ENTRY *)MRAllocMem_446c60(0xd0, "TRAIL EFFECT");
        break;
    case EFFECT_TONGUE:
        entry = (ENTRY *)MRAllocMem_446c60(0x1af4, "TONGUE EFFECT");
        break;
    }
    entry->next = *g_list_head_4991a4;
    if (entry->next != 0) {
        (*g_list_head_4991a4)->prev_link = &entry->next;
    }
    *g_list_head_4991a4 = entry;
    entry->prev_link = g_list_head_4991a4;
    entry->flags = 0x10;
    entry->kind = (u8)kind;
    entry->field_0b = 0;
    entry->data = (ENTRY_DATA *)(entry + 1);
    return entry;
}

/* FUNCTION 0x004010d0 */
ENTRY *CreateShadow_4010d0(TEXTURE_INFO *texture, void *a, void *b)
{
    ENTRY *entry = CreateEffect_401020(EFFECT_SHADOW);
    SHADOW_DATA *data = (SHADOW_DATA *)entry->data;
    u16 buffer;
    u16 i;
    u16 k;
    QUAD_PRIM *prim;
    u16 j;

    for (buffer = 0; buffer < 2; buffer++) {
        prim = data->prims[buffer][0];
        for (i = 0; i < g_part_list_count_494764; i++) {
            for (k = 0; k < 2; k++) {
                prim->flags = 0x20003;
                prim->field_16 = 1;
                prim->field_1e = 1;
                prim->field_26 = 1;
                prim->field_2e = 1;
                prim->texture = texture->field_0a;
                prim->u0 = texture->field_04;
                prim->u1 = texture->field_08;
                prim->u2 = texture->field_0c;
                prim->u3 = texture->field_0e;
                prim->r = 0x20;
                prim->g = 0x20;
                prim->b = 0x20;
                prim->code = 0x80;
                prim->flags |= 0x40000;
                prim++;
            }
        }
    }
    texture->field_0a &= 0xff;
    data->texture = texture;
    data->field_358 = ADDR32(a);
    data->field_04 = ADDR32(b);
    for (j = 0; j < g_part_list_count_494764; j++) {
        data->field_35c[j] = 0;
    }
    return entry;
}

/* FUNCTION 0x00401220 */
void KillEffect_401220(ENTRY *entry)
{
    *entry->prev_link = entry->next;
    if (entry->next != 0) {
        entry->next->prev_link = entry->prev_link;
    }
    switch (entry->kind) {
    case 3:
        MRFreeMem_446e00(entry->data->field_14);
        break;
    }
    MRFreeMem_446e00(entry);
}

/* FUNCTION 0x00401260 */
void KillAllEffects_401260(void)
{
    while (*g_list_head_4991a4 != 0) {
        KillEffect_401220(*g_list_head_4991a4);
    }
}
/* Updates every effect in the list once per frame. */
/* FUNCTION 0x00401290 */
void UpdateEffects_401290(void)
{
    s32 top;
    ENTRY *entry;
    u16 flags;
    s32 z1;
    s32 base;
    s32 x1;
    s32 x0;
    s32 z0;
    s32 dz;
    SVECTOR pts[4];
    VECTOR c[4];
    s32 spline[12];
    TERRAIN_POLY *poly0;
    VECTOR v;
    s32 i;
    TERRAIN_POLY *poly1;
    s32 y;
    s32 span;

    for (entry = *g_list_head_4991a4; entry != 0; entry = entry->next) {
        COLL_ENTRY *kind;

        if (entry->field_0b != 0) {
            continue;
        }
        flags = entry->flags;
        if (flags & 2) {
            continue;
        }
        switch (entry->kind) {
        case EFFECT_SHADOW:
            if (!(g_Game_flags_494774 & 0x100)) {
                SHADOW_DATA *data = (SHADOW_DATA *)entry->data;
                TEXTURE_INFO *tex = data->texture;
                if (flags & 1) {
                    entry->flags = flags | 0x20;
                    g_488720[0] = (PTR_OF(u32 *, data->field_358))[0];
                    g_488720[1] = (PTR_OF(u32 *, data->field_358))[1];
                    g_488720[2] = (PTR_OF(u32 *, data->field_358))[2];
                    g_488720[3] = (PTR_OF(u32 *, data->field_358))[3];
                    g_488720[4] = (PTR_OF(u32 *, data->field_358))[4];
                    for (i = 0; i < 4; i++) {
                        Func_447660(&SH_CORNER[i], &c[i]);
                        SH_W[i * 4] = (s16)SH_FRAME->t[0] + (s16)c[i].vx;
                        SH_W[i * 4 + 1] = (s16)SH_FRAME->t[1] + (s16)c[i].vy;
                        SH_W[i * 4 + 2] = (s16)SH_FRAME->t[2] + (s16)c[i].vz;
                    }
                    SH_UV[0] = tex->field_04;
                    SH_UV[1] = tex->field_08;
                    SH_UV[2] = tex->field_0c;
                    SH_UV[3] = tex->field_0e;
                    break;
                }
                if (flags & 0x40) {
                    for (i = 0; i < 4; i++) {
                        c[i].vx = SH_CORNER[i].vx + SH_FRAME->t[0];
                        c[i].vy = SH_CORNER[i].vy + SH_FRAME->t[1];
                        c[i].vz = SH_CORNER[i].vz + SH_FRAME->t[2];
                    }
                    x0 = (c[0].vx - g_origin_x_48aca4) >> 8;
                    z0 = (c[0].vz - g_origin_z_48aca0) >> 8;
                    x1 = (c[2].vx - g_origin_x_48aca4) >> 8;
                    z1 = (c[2].vz - g_origin_z_48aca0) >> 8;
                    if ((c[1].vx - g_origin_x_48aca4) >> 8 != x0) {
                        /* Rotate the corners so the first edge crosses a cell boundary. */
                        v.vx = c[2].vx;
                        v.vy = c[2].vy;
                        v.vz = c[2].vz;
                        c[2].vx = c[0].vx;
                        c[2].vy = c[0].vy;
                        c[2].vz = c[0].vz;
                        c[0].vx = c[1].vx;
                        c[0].vy = c[1].vy;
                        c[0].vz = c[1].vz;
                        c[1].vx = c[3].vx;
                        c[1].vy = c[3].vy;
                        c[1].vz = c[3].vz;
                        c[3].vx = v.vx;
                        c[3].vy = v.vy;
                        c[3].vz = v.vz;
                        x1 = x0;
                        z1 = z0;
                        z0 = (c[0].vz - g_origin_z_48aca0) >> 8;
                    }
                } else {
                    s32 cs;
                    s32 angle;
                    s32 sn;
                    angle = GetWorldYQuadrantFromMatrix_427b70(PTR_OF(POSITION_FRAME *, data->field_358)) << 10;
                    cs = Func_446f00(angle);
                    sn = Func_446ee0(angle);
                    g_4ab600.m[0][0] = (s16)cs;
                    g_4ab600.m[0][1] = 0;
                    g_4ab600.m[0][2] = (s16)sn;
                    g_4ab600.m[1][0] = 0;
                    g_4ab600.m[1][1] = 0x1000;
                    g_4ab600.m[1][2] = 0;
                    g_4ab600.m[2][0] = -(s16)sn;
                    g_4ab600.m[2][1] = 0;
                    g_4ab600.m[2][2] = (s16)cs;
                    g_488720[0] = ((u32 *)&g_4ab600)[0];
                    g_488720[1] = ((u32 *)&g_4ab600)[1];
                    g_488720[2] = ((u32 *)&g_4ab600)[2];
                    g_488720[3] = ((u32 *)&g_4ab600)[3];
                    g_488720[4] = ((u32 *)&g_4ab600)[4];
                    for (i = 0; i < 4; i++) {
                        Func_447660(&SH_CORNER[i], &c[i]);
                        c[i].vx += SH_FRAME->t[0];
                        c[i].vy += SH_FRAME->t[1];
                        c[i].vz += SH_FRAME->t[2];
                    }
                    x0 = (c[0].vx - g_origin_x_48aca4) >> 8;
                    x1 = (c[2].vx - g_origin_x_48aca4) >> 8;
                    z0 = (c[0].vz - g_origin_z_48aca0) >> 8;
                    z1 = (c[2].vz - g_origin_z_48aca0) >> 8;
                }
                span = SH_CORNER[0].vz - SH_CORNER[2].vz;
                if (x0 == x1 && z0 == z1) {
                    entry->flags |= 0x20;
                    for (i = 0; i < 4; i++) {
                        SH_W[i * 4] = (s16)c[i].vx;
                        y = GetHeightFromWorldXYZ_43f3d0(c[i].vx, c[i].vy, c[i].vz, 0);
                        SH_W[i * 4 + 1] = (s16)y;
                        SH_W[i * 4 + 2] = (s16)c[i].vz;
                    }
                    SH_UV[0] = tex->field_04;
                    SH_UV[1] = tex->field_08;
                    SH_UV[2] = tex->field_0c;
                    SH_UV[3] = tex->field_0e;
                    break;
                }
                entry->flags &= ~0x20;
                SH_W[0] = (s16)c[0].vx;
                y = GetHeightFromWorldXYZ_43f3d0(c[0].vx, c[0].vy, c[0].vz, &poly0);
                if (y != 0xbabe) {
                    SH_W[1] = (s16)y;
                    SH_W[2] = (s16)c[0].vz;
                    SH_W[4] = (s16)c[1].vx;
                    y = GetHeightFromWorldXYZ_43f3d0(c[1].vx, c[1].vy, c[1].vz, 0);
                    if (y != 0xbabe) {
                        SH_W[5] = (s16)y;
                        SH_W[6] = (s16)c[1].vz;
                        SH_UV[0] = tex->field_04;
                        SH_UV[1] = tex->field_08;
                        SH_W[24] = (s16)c[2].vx;
                        y = GetHeightFromWorldXYZ_43f3d0(c[2].vx, c[2].vy, c[2].vz, &poly1);
                        if (y != 0xbabe) {
                            SH_W[25] = (s16)y;
                            SH_W[26] = (s16)c[2].vz;
                            SH_W[28] = (s16)c[3].vx;
                            y = GetHeightFromWorldXYZ_43f3d0(c[3].vx, c[3].vy, c[3].vz, 0);
                            if (y != 0xbabe) {
                                SH_W[29] = (s16)y;
                                SH_W[30] = (s16)c[3].vz;
                                SH_UV[6] = tex->field_0c;
                                SH_UV[7] = tex->field_0e;
                                dz = c[0].vz - c[2].vz;
                                if (dz > 0x40) {
                                    SH_W[8] = (s16)c[0].vx;
                                    SH_W[12] = (s16)c[1].vx;
                                    SH_W[10] = (s16)c[0].vz & 0xff00;
                                    SH_W[14] = (s16)c[1].vz & 0xff00;
                                    base = g_Map_vertices_496ff8[poly0->verts[2]].vy;
                                    top = g_Map_vertices_496ff8[poly0->verts[3]].vy;
                                    SH_W[9] = (s16)(((c[0].vx & 0xff) * (top - base)) >> 8) + base;
                                    SH_W[13] = (s16)(((c[1].vx & 0xff) * (top - base)) >> 8) + base;
                                    SH_UVB[5] = ((u8 *)tex)[5] + (u8)(((u8 *)tex)[3] * (c[0].vz & 0xff) / span);
                                    SH_W[16] = (s16)c[2].vx;
                                    SH_W[20] = (s16)c[3].vx;
                                    SH_W[18] = (s16)c[0].vz & 0xff00;
                                    SH_W[22] = (s16)c[1].vz & 0xff00;
                                    base = g_Map_vertices_496ff8[poly1->verts[0]].vy;
                                    top = g_Map_vertices_496ff8[poly1->verts[1]].vy;
                                    SH_W[17] = (s16)(((c[2].vx & 0xff) * (top - base)) >> 8) + base;
                                    SH_W[21] = (s16)(((c[3].vx & 0xff) * (top - base)) >> 8) + base;
                                } else if (c[0].vx - c[2].vx > 0x40) {
                                    SH_W[10] = (s16)c[0].vz;
                                    SH_W[14] = (s16)c[1].vz;
                                    SH_W[8] = (s16)c[0].vx & 0xff00;
                                    SH_W[12] = (s16)c[1].vx & 0xff00;
                                    top = g_Map_vertices_496ff8[poly0->verts[0]].vy;
                                    base = g_Map_vertices_496ff8[poly0->verts[2]].vy;
                                    SH_W[9] = (s16)(((c[0].vz & 0xff) * (top - base)) >> 8) + base;
                                    SH_W[13] = (s16)(((c[1].vz & 0xff) * (top - base)) >> 8) + base;
                                    SH_UVB[5] = ((u8 *)tex)[5] + (u8)(((u8 *)tex)[3] * (c[0].vx & 0xff) / span);
                                    SH_W[18] = (s16)c[2].vz;
                                    SH_W[22] = (s16)c[3].vz;
                                    SH_W[16] = (s16)c[0].vx & 0xff00;
                                    SH_W[20] = (s16)c[1].vx & 0xff00;
                                    top = g_Map_vertices_496ff8[poly1->verts[1]].vy;
                                    base = g_Map_vertices_496ff8[poly1->verts[3]].vy;
                                    SH_W[17] = (s16)(((c[2].vz & 0xff) * (top - base)) >> 8) + base;
                                    SH_W[21] = (s16)(((c[3].vz & 0xff) * (top - base)) >> 8) + base;
                                } else if (dz < -0x40) {
                                    SH_W[8] = (s16)c[0].vx;
                                    SH_W[12] = (s16)c[1].vx;
                                    SH_W[10] = (s16)c[2].vz & 0xff00;
                                    SH_W[14] = (s16)c[3].vz & 0xff00;
                                    base = g_Map_vertices_496ff8[poly0->verts[0]].vy;
                                    top = g_Map_vertices_496ff8[poly0->verts[1]].vy;
                                    SH_W[9] = (s16)(((c[0].vx & 0xff) * (top - base)) >> 8) + base;
                                    SH_W[13] = (s16)(((c[1].vx & 0xff) * (top - base)) >> 8) + base;
                                    SH_UVB[5] = ((u8 *)tex)[5] + (u8)(((u8 *)tex)[3] * (0x100 - (c[0].vz & 0xff)) / span);
                                    SH_W[16] = (s16)c[2].vx;
                                    SH_W[20] = (s16)c[3].vx;
                                    SH_W[18] = (s16)c[2].vz & 0xff00;
                                    SH_W[22] = (s16)c[3].vz & 0xff00;
                                    base = g_Map_vertices_496ff8[poly1->verts[2]].vy;
                                    top = g_Map_vertices_496ff8[poly1->verts[3]].vy;
                                    SH_W[17] = (s16)(((c[2].vx & 0xff) * (top - base)) >> 8) + base;
                                    SH_W[21] = (s16)(((c[3].vx & 0xff) * (top - base)) >> 8) + base;
                                } else {
                                    SH_W[10] = (s16)c[0].vz;
                                    SH_W[14] = (s16)c[1].vz;
                                    SH_W[8] = (s16)c[2].vx & 0xff00;
                                    SH_W[12] = (s16)c[3].vx & 0xff00;
                                    top = g_Map_vertices_496ff8[poly0->verts[1]].vy;
                                    base = g_Map_vertices_496ff8[poly0->verts[3]].vy;
                                    SH_W[9] = (s16)(((c[0].vz & 0xff) * (top - base)) >> 8) + base;
                                    SH_W[13] = (s16)(((c[1].vz & 0xff) * (top - base)) >> 8) + base;
                                    SH_UVB[5] = ((u8 *)tex)[5] + (u8)(((u8 *)tex)[3] * (0x100 - (c[0].vx & 0xff)) / span);
                                    SH_W[18] = (s16)c[2].vz;
                                    SH_W[22] = (s16)c[3].vz;
                                    SH_W[16] = (s16)c[2].vx & 0xff00;
                                    SH_W[20] = (s16)c[3].vx & 0xff00;
                                    top = g_Map_vertices_496ff8[poly1->verts[0]].vy;
                                    base = g_Map_vertices_496ff8[poly1->verts[2]].vy;
                                    SH_W[17] = (s16)(((c[2].vz & 0xff) * (top - base)) >> 8) + base;
                                    SH_W[21] = (s16)(((c[3].vz & 0xff) * (top - base)) >> 8) + base;
                                }
                                SH_UVB[8] = ((u8 *)tex)[4];
                                SH_UVB[0xa] = ((u8 *)tex)[8];
                                SH_UVB[4] = ((u8 *)tex)[0xc];
                                SH_UVB[6] = ((u8 *)tex)[0xe];
                                SH_UVB[7] = SH_UVB[5];
                                SH_UVB[9] = SH_UVB[5];
                                SH_UVB[0xb] = SH_UVB[5];
                                break;
                            }
                        }
                    }
                }
                entry->flags |= 4;
            }
            break;
        case EFFECT_SIGHTS:
            if (!(g_Game_flags_494774 & 0x100)) {
                *(s16 *)((u8 *)entry->data + 0x66) += 1;
            }
            break;
        case EFFECT_TRAIL:
            if (!(g_Game_flags_494774 & 0x100)) {
                SEGMENT_DATA *trail;
                if (flags & 0x80) {
                    ResetTrail_4033e0(entry);
                    entry->flags &= ~0x80;
                }
                trail = (SEGMENT_DATA *)entry->data;
                if (trail->field_08 != 0) {
                    if (--trail->field_08 == 0 && (entry->flags & 0x10)) {
                        entry->field_0b = 2;
                    } else {
                        SVECTOR *seg = trail->segments;
                        i = trail->count * 2;
                        while (i--) {
                            seg->vx += ((s16 *)&trail->field_94)[0];
                            seg->vy += ((s16 *)&trail->field_94)[1];
                            seg->vz += (s16)trail->field_98;
                            seg++;
                        }
                        if (trail->field_08 <= 0xc) {
                            if (trail->field_a4[4] != 0) {
                                trail->field_a4[4] -= trail->field_bc;
                            }
                        } else if (trail->field_a4[4] < 0x606060) {
                            trail->field_a4[4] += trail->field_b8;
                        }
                        g_488720[0] = ((u32 *)trail->matrix)[0];
                        g_488720[1] = ((u32 *)trail->matrix)[1];
                        g_488720[2] = ((u32 *)trail->matrix)[2];
                        g_488720[3] = ((u32 *)trail->matrix)[3];
                        g_488720[4] = ((u32 *)trail->matrix)[4];
                        Func_447660(&trail->ends[0], &c[0]);
                        trail->segments[trail->field_04 * 2].vx = (s16)trail->matrix->t[0] + (s16)c[0].vx;
                        trail->segments[trail->field_04 * 2].vy = (s16)trail->matrix->t[1] + (s16)c[0].vy;
                        trail->segments[trail->field_04 * 2].vz = (s16)trail->matrix->t[2] + (s16)c[0].vz;
                        Func_447660(&trail->ends[1], &c[0]);
                        trail->segments[trail->field_04 * 2 + 1].vx = (s16)trail->matrix->t[0] + (s16)c[0].vx;
                        trail->segments[trail->field_04 * 2 + 1].vy = (s16)trail->matrix->t[1] + (s16)c[0].vy;
                        trail->segments[trail->field_04 * 2 + 1].vz = (s16)trail->matrix->t[2] + (s16)c[0].vz;
                        trail->field_04 = trail->field_04 == 0 ? trail->count - 1 : trail->field_04 - 1;
                        trail->field_0c = ((u32)trail->count - 1 < trail->field_0c + 1) ? (u32)trail->count - 1 : trail->field_0c + 1;
                    }
                }
            }
            break;
        case EFFECT_TONGUE:
            if (!(g_Game_flags_494774 & 0x100)) {
                TONGUE_DATA *data = (TONGUE_DATA *)entry->data;
                LINK_TARGET *held;
                s16 *seg;
                if (data->field_1ac8 != 0) {
                    held = PTR_OF(LINK_HOLDER *, data->field_1ac8)->target;
                } else {
                    held = 0;
                }
                if (data->field_00 & 1) {
                    if (++data->field_08 == 8) {
                        data->field_00 &= ~1;
                        data->field_00 |= 4;
                        if (data->field_1ac8 != 0) {
                            data->field_04 = 4;
                        } else {
                            data->field_04 = 8;
                        }
                        if (data->field_1ac8 != 0) {
                            *PTR_OF(u16 *, (data->field_1ac8 + 6)) |= 4;
                            if (held != 0) {
                                held->field_0c |= 0x800;
                            }
                        }
                    }
                } else if (data->field_00 & 2) {
                    if (--data->field_08 == 0) {
                        entry->flags |= 6;
                        if (data->field_1ac8 != 0) {
                            u16 id;
                            *PTR_OF(u16 *, (data->field_1ac8 + 6)) |= 1;
                            id = *PTR_OF(u16 *, (data->field_1ac8 + 4));
                            kind = &g_4984d8[(id & 0x9fff) >> 15][id & 0x7fff];
                            FrogSetScaling_408440(PTR_OF(GAME_OBJECT *, data->field_1adc), 0x1400, 4, 4);
                            if (kind->field_04[6] != 0) {
                                PTR_OF(COLL_HANDLER, kind->field_04[6])(PTR_OF(void *, data->field_1adc), PTR_OF(void *, data->field_1ac8), 0);
                            } else {
                                AddFrogScore_411ba0(PTR_OF(GAME_OBJECT *, data->field_1adc), g_476a58[*PTR_OF(u16 *, (data->field_1ac8 + 0x38))], 0);
                            }
                            MRSNDPlaySound_44c290(5, 0, 0, 0);
                            data->field_1ac8 = 0;
                        }
                    }
                } else {
                    if (--data->field_04 == 0) {
                        data->field_00 &= ~4;
                        data->field_00 |= 2;
                    }
                }
                g_488720[0] = (PTR_OF(u32 *, data->field_1ac4))[0];
                g_488720[1] = (PTR_OF(u32 *, data->field_1ac4))[1];
                g_488720[2] = (PTR_OF(u32 *, data->field_1ac4))[2];
                g_488720[3] = (PTR_OF(u32 *, data->field_1ac4))[3];
                g_488720[4] = (PTR_OF(u32 *, data->field_1ac4))[4];
                Func_447660(&g_46f030[2], &v);
                pts[0].vx = (s16)TG_M->t[0] + (s16)v.vx;
                pts[0].vy = (s16)TG_M->t[1] + (s16)v.vy;
                pts[0].vz = (s16)TG_M->t[2] + (s16)v.vz;
                if (held != 0) {
                    pts[3].vx = (s16)held->matrix->t[0];
                    pts[3].vy = (s16)held->matrix->t[1];
                    pts[3].vz = (s16)held->matrix->t[2];
                    pts[1].vx = (TG_M->m[0][2] >> 4) + pts[0].vx;
                    pts[1].vy = (TG_M->m[1][2] >> 4) + pts[0].vy;
                    pts[1].vz = (TG_M->m[2][2] >> 4) + pts[0].vz;
                    pts[2].vx = (pts[3].vx + pts[1].vx) >> 1;
                    pts[2].vy = (pts[3].vy + pts[1].vy) >> 1;
                    pts[2].vz = (pts[3].vz + pts[1].vz) >> 1;
                } else {
                    Func_447660(&g_46f030[3], &v);
                    pts[3].vx = (s16)TG_M->t[0] + (s16)v.vx;
                    pts[3].vy = (s16)TG_M->t[1] + (s16)v.vy;
                    pts[3].vz = (s16)TG_M->t[2] + (s16)v.vz;
                    pts[1].vx = (TG_M->m[0][2] >> 5) + (TG_M->m[0][0] >> 5) + pts[0].vx;
                    pts[1].vy = (TG_M->m[1][2] >> 5) + (TG_M->m[1][0] >> 5) + pts[0].vy;
                    pts[1].vz = (TG_M->m[2][0] >> 5) + (TG_M->m[2][2] >> 5) + pts[0].vz;
                    pts[2].vx = ((TG_M->m[0][2] >> 5) - (TG_M->m[0][0] >> 5)) + pts[0].vx;
                    pts[2].vy = ((TG_M->m[1][2] >> 5) - (TG_M->m[1][0] >> 5)) + pts[0].vy;
                    pts[2].vz = ((TG_M->m[2][2] >> 5) - (TG_M->m[2][0] >> 5)) + pts[0].vz;
                }
                MRCalculateSplineBezierMatrix_44baa0(pts, spline);
                seg = (s16 *)data->field_0c;
                for (i = 0; i <= (s32)data->field_08; i++) {
                    MRCalculateSplinePoint_44bc70(spline, (i * 0x800) / 8, (SVECTOR *)seg);
                    MRCalculateSplineTangentNormalised_44bd20(spline, (i * 0x800) / 8, &c[2]);
                    c[1].vx = TG_M->m[0][1];
                    c[1].vy = TG_M->m[1][1];
                    c[1].vz = TG_M->m[2][1];
                    Func_4472c0(&c[1], &c[2], &c[0]);
                    Func_447000(&c[0], &c[0]);
                    Func_4472c0(&c[2], &c[0], &c[1]);
                    WriteAxesAsMatrix_427b20(&g_4ab600, &c[0], &c[1], &c[2]);
                    g_488720[0] = ((u32 *)&g_4ab600)[0];
                    g_488720[1] = ((u32 *)&g_4ab600)[1];
                    g_488720[2] = ((u32 *)&g_4ab600)[2];
                    g_488720[3] = ((u32 *)&g_4ab600)[3];
                    g_488720[4] = ((u32 *)&g_4ab600)[4];
                    Func_447660(&g_46f030[0], &c[1]);
                    seg[4] = seg[0] + (s16)c[1].vx;
                    seg[5] = seg[1] + (s16)c[1].vy;
                    seg[6] = seg[2] + (s16)c[1].vz;
                    Func_447660(&g_46f030[1], &c[1]);
                    seg[8] = seg[0] + (s16)c[1].vx;
                    seg[9] = seg[1] + (s16)c[1].vy;
                    seg[10] = seg[2] + (s16)c[1].vz;
                    seg += 12;
                }
                if ((data->field_00 & 2) && held != 0) {
                    held->matrix->t[0] = ((s16 *)data->field_0c)[data->field_08 * 12];
                    held->matrix->t[1] = ((s16 *)data->field_0c)[data->field_08 * 12 + 1];
                    held->matrix->t[2] = ((s16 *)data->field_0c)[data->field_08 * 12 + 2];
                }
            }
            break;
        }
    }
}

/* Draws every effect in the list into each view. */
/* FUNCTION 0x004025d0 */
void RenderEffects_4025d0(void)
{
    ENTRY *next;
    u32 xy2;
    u32 j;
    OT_HOLDER *holder;
    ENTRY *entry;
    s32 z;
    u32 xy1;
    s32 n;
    u32 k;
    u32 xy0;
    s32 color;
    SVECTOR sv;
    VIEW *view;
    SEGMENT_DATA *trail;

    entry = *g_list_head_4991a4;
    while (entry != 0) {
        if (entry->field_0b != 0 && --entry->field_0b == 0) {
            next = (ENTRY *)entry->prev_link;
            KillEffect_401220(entry);
            entry = next;
        }
        entry = entry->next;
    }
    for (j = 0; j < g_part_list_count_494764; j++) {
        view = g_495080[j];
        if (view == 0) {
            continue;
        }
        MRSetActiveViewport_44ea80(view);
        sv.vx = -(s16)view->matrix.t[0];
        sv.vy = -(s16)view->matrix.t[1];
        sv.vz = -(s16)view->matrix.t[2];
        Func_447400(&view->matrix, &sv, (VECTOR *)g_4ab700->t);
        g_488720[0] = ((u32 *)&view->matrix)[0];
        g_488720[1] = ((u32 *)&view->matrix)[1];
        g_488720[2] = ((u32 *)&view->matrix)[2];
        g_488720[3] = ((u32 *)&view->matrix)[3];
        g_488720[4] = ((u32 *)&view->matrix)[4];
        g_488720[5] = g_4ab700->t[0];
        g_488720[6] = g_4ab700->t[1];
        g_488720[7] = g_4ab700->t[2];
        for (entry = *g_list_head_4991a4; entry != 0; entry = entry->next) {
            SHADOW_DATA *data;
            if (entry->field_0b != 0 || (entry->flags & 4)) {
                continue;
            }
            switch (entry->kind) {
            case EFFECT_SHADOW:
            data = (SHADOW_DATA *)entry->data;
            k = (entry->flags & 0x20) ? 1 : 2;
            while (k--) {
                QUAD_PRIM *prim = &data->prims[k][j][g_MRFrame_index_49aaa0];
                u32 *verts = &data->field_308[k * 8];
                u16 *uv = (u16 *)&data->field_308[16 + k * 2];
                g_48871c[0] = verts[0];
                g_48871c[1] = verts[1];
                g_48871c[2] = verts[2];
                g_48871c[3] = verts[3];
                g_48871c[4] = verts[4];
                g_48871c[5] = verts[5];
                Func_448860();
                prim->field_10 = g_48871c[12];
                prim->field_18 = g_48871c[13];
                prim->field_20 = g_48871c[14];
                g_48871c[0] = verts[6];
                g_48871c[1] = verts[7];
                Func_448600();
                prim->field_28 = g_48871c[14];
                if (*(s16 *)&prim->field_10 < view->field_10 || *(s16 *)&prim->field_18 < view->field_10 ||
                    *(s16 *)&prim->field_20 < view->field_10 || *(s16 *)&prim->field_28 < view->field_10) {
                    prim->u0 = uv[0];
                    prim->u1 = uv[1];
                    prim->texture = data->texture->field_0a;
                    prim->u2 = uv[2];
                    prim->u3 = uv[3];
                    Func_44ba10();
                    GTE_STSZ(&z);
                    z >>= view->ot_shift;
                    if (z > 0 && z < view->ot_size) {
                        z = MAX(z - 4, 2);
                        Func_44ce30(view->ot + z, prim);
                    }
                }
            }
            break;
            }
        }
    }
    for (j = 0; j < g_part_list_count_494764; j++) {
        view = g_495080[j];
        if (view == 0) {
            continue;
        }
        MRSetActiveViewport_44ea80(view);
        for (entry = *g_list_head_4991a4; entry != 0; entry = entry->next) {
            if (entry->field_0b != 0 || (entry->flags & 4)) {
                continue;
            }
            switch (entry->kind) {
            case EFFECT_TRAIL: {
                u32 *tri;
                u32 rgb;
                SVECTOR *point;

                trail = (SEGMENT_DATA *)entry->data;
                if (trail->field_08 == 0) {
                    break;
                }
                tri = (u32 *)trail->tris[j * 2 + g_MRFrame_index_49aaa0];
                k = trail->field_04 + 1;
                if (trail->count == k) {
                    k = 0;
                }
                point = &trail->segments[k * 2];
                sv.vx = -(s16)view->matrix.t[0];
                sv.vy = -(s16)view->matrix.t[1];
                sv.vz = -(s16)view->matrix.t[2];
                g_488720[0] = ((u32 *)&view->matrix)[0];
                g_488720[1] = ((u32 *)&view->matrix)[1];
                g_488720[2] = ((u32 *)&view->matrix)[2];
                g_488720[3] = ((u32 *)&view->matrix)[3];
                g_488720[4] = ((u32 *)&view->matrix)[4];
                Func_447660(&sv, (VECTOR *)g_4ab700->t);
                g_488720[5] = g_4ab700->t[0];
                g_488720[6] = g_4ab700->t[1];
                g_488720[7] = g_4ab700->t[2];
                g_48871c[0] = ((u32 *)point)[0];
                g_48871c[1] = ((u32 *)point)[1];
                g_48871c[2] = ((u32 *)point)[2];
                g_48871c[3] = ((u32 *)point)[3];
                g_48871c[4] = g_475778[0];
                g_48871c[5] = g_475778[1];
                Func_448860();
                GTE_STSXY01(&xy0, &xy1);
                n = trail->field_0c;
                color = trail->field_a4[4];
                rgb = color + 0x32000000;
                while (n--) {
                    tri[3] = xy0;
                    tri[5] = xy1;
                    tri[15] = xy1;
                    tri[2] = rgb;
                    tri[4] = rgb;
                    tri[14] = rgb;
                    if (trail->count == ++k) {
                        k = 0;
                        point = trail->segments;
                    } else {
                        point += 2;
                    }
                    g_48871c[0] = ((u32 *)point)[0];
                    g_48871c[1] = ((u32 *)point)[1];
                    g_48871c[2] = ((u32 *)point)[2];
                    g_48871c[3] = ((u32 *)point)[3];
                    g_48871c[4] = g_475778[0];
                    g_48871c[5] = g_475778[1];
                    Func_448860();
                    GTE_STSXY01(&xy0, &xy1);
                    color = MAX(color - 0x101010, 0);
                    rgb = color + 0x32000000;
                    tri[7] = xy0;
                    tri[13] = xy0;
                    tri[17] = xy1;
                    tri[6] = rgb;
                    tri[12] = rgb;
                    tri[16] = rgb;
                    holder = PTR_OF(OT_HOLDER *, trail->field_a4[j]);
                    if (holder != 0) {
                        Func_44ce30(holder->ot[g_MRFrame_index_49aaa0] + (1 << holder->shift) - 1, tri);
                        Func_44ce30(PTR_OF(OT_HOLDER *, trail->field_a4[j])->ot[g_MRFrame_index_49aaa0] +
                                    (1 << PTR_OF(OT_HOLDER *, trail->field_a4[j])->shift) - 1, tri + 10);
                    } else {
                        GTE_STSZ(&z);
                        z >>= view->ot_shift;
                        z = MIN(MAX(z, 2), view->ot_size - 1);
                        Func_44ce30(view->ot + z, tri);
                        Func_44ce30(view->ot + z, tri + 10);
                    }
                    tri += 20;
                }
                holder = PTR_OF(OT_HOLDER *, trail->field_a4[j]);
                if (holder != 0) {
                    Func_44ce30(holder->ot[g_MRFrame_index_49aaa0] + (1 << holder->shift) - 1, &trail->items[j * 2 + g_MRFrame_index_49aaa0]);
                } else {
                    Func_44ce30(view->ot + z, &trail->items[j * 2 + g_MRFrame_index_49aaa0]);
                }
                break;
            }
            case EFFECT_TONGUE: {
                SHADED_PRIM *segment;
                TONGUE_DATA *data;
                u32 *point;
                QUAD_PRIM *tip;
                s32 half;
                data = (TONGUE_DATA *)entry->data;
                point = data->field_0c;
                segment = data->segments[j][g_MRFrame_index_49aaa0][0];
                sv.vx = -(s16)view->matrix.t[0];
                sv.vy = -(s16)view->matrix.t[1];
                sv.vz = -(s16)view->matrix.t[2];
                Func_447400(&view->matrix, &sv, (VECTOR *)g_4ab700->t);
                g_488720[0] = ((u32 *)&view->matrix)[0];
                g_488720[1] = ((u32 *)&view->matrix)[1];
                g_488720[2] = ((u32 *)&view->matrix)[2];
                g_488720[3] = ((u32 *)&view->matrix)[3];
                g_488720[4] = ((u32 *)&view->matrix)[4];
                g_488720[5] = g_4ab700->t[0];
                g_488720[6] = g_4ab700->t[1];
                g_488720[7] = g_4ab700->t[2];
                g_48871c[0] = point[0];
                g_48871c[1] = point[1];
                g_48871c[2] = point[2];
                g_48871c[3] = point[3];
                g_48871c[4] = point[4];
                g_48871c[5] = point[5];
                Func_448860();
                GTE_STSXY3(&xy0, &xy1, &xy2);
                Func_44b9e0();
                GTE_STSZ(&z);
                z >>= view->ot_shift;
                z = MIN(MAX(z, 2), view->ot_size - 1);
                if (PTR_OF(GAME_OBJECT *, data->field_1adc)->field_27c & 1) {
                    if (data->field_00 & 8) {
                        if (data->field_1ae0 < 0x8f) {
                            data->field_1ae0 += (u16)PTR_OF(GAME_OBJECT *, data->field_1adc)->field_282 >> 4;
                            data->field_1ae0 &= 0xff;
                        } else {
                            data->field_00 &= ~8;
                            data->field_00 |= 0x10;
                        }
                    } else if (data->field_1ae0 > 0x4f) {
                        data->field_1ae0 -= (u16)PTR_OF(GAME_OBJECT *, data->field_1adc)->field_282 >> 4;
                        data->field_1ae0 &= 0xff;
                    } else {
                        data->field_00 &= ~0x10;
                        data->field_00 |= 8;
                    }
                } else {
                    data->field_1ae0 = 0;
                }
                n = data->field_08;
                while (n--) {
                    segment[0].field_0c = xy0;
                    segment[1].field_0c = xy0;
                    segment[0].field_1c = xy2;
                    segment[1].field_1c = xy1;
                    point += 6;
                    g_48871c[0] = point[0];
                    g_48871c[1] = point[1];
                    g_48871c[2] = point[2];
                    g_48871c[3] = point[3];
                    g_48871c[4] = point[4];
                    g_48871c[5] = point[5];
                    Func_448860();
                    GTE_STSXY3(&xy0, &xy1, &xy2);
                    segment[0].field_14 = xy0;
                    segment[1].field_14 = xy0;
                    segment[0].field_24 = xy2;
                    segment[1].field_24 = xy1;
                    segment[0].r0 = 0xff;
                    segment[0].g0 = (u8)data->field_1ae0;
                    segment[0].b0 = 0;
                    segment[0].code0 = 0x80;
                    segment[0].r1 = 0xff;
                    segment[0].g1 = (u8)data->field_1ae0;
                    segment[0].b1 = 0;
                    segment[0].code1 = 0x80;
                    segment[1].r0 = 0xff;
                    segment[1].g0 = (u8)data->field_1ae0;
                    segment[1].b0 = 0;
                    segment[1].code0 = 0x80;
                    segment[1].r1 = 0xff;
                    segment[1].g1 = (u8)data->field_1ae0;
                    segment[1].b1 = 0;
                    segment[1].code1 = 0x80;
                    Func_44ce30(view->ot + z, &segment[0]);
                    Func_44ce30(view->ot + z, &segment[1]);
                    segment += 2;
                }
                if (data->field_08 == 0) {
                    break;
                }
                Func_44ce30(view->ot + z, &data->items[j][g_MRFrame_index_49aaa0]);
                tip = &data->tips[j][g_MRFrame_index_49aaa0];
                Func_44b9e0();
                GTE_STSZ(&z);
                z >>= view->ot_shift;
                z = MIN(MAX(z + 0x10, 2), view->ot_size - 1);
                half = 0x1000 / z;
                if (data->field_00 & 4) {
                    if (data->field_1ac8 != 0) {
                        half += data->field_04 * 4;
                        tip->r = 0x60;
                        tip->g = 0x60;
                        tip->b = 0x60;
                    } else {
                        half -= (data->field_04 & 1) << 4;
                        tip->r = 0xc0;
                        tip->g = (u8)data->field_1ae0;
                        tip->b = 0;
                    }
                } else {
                    tip->r = 0xc0;
                    tip->g = (u8)data->field_1ae0;
                    tip->b = 0;
                }
                tip->code = 0x80;
                *(s16 *)&tip->field_10 = (s16)xy0 - half;
                *(s16 *)&tip->field_18 = (s16)xy0 + half;
                *(s16 *)&tip->field_20 = (s16)xy0 - half;
                *(s16 *)&tip->field_28 = (s16)xy0 + half;
                ((s16 *)&tip->field_10)[1] = ((s32)xy0 >> 16) - half;
                ((s16 *)&tip->field_18)[1] = ((s32)xy0 >> 16) - half;
                ((s16 *)&tip->field_20)[1] = ((s32)xy0 >> 16) + half;
                ((s16 *)&tip->field_28)[1] = ((s32)xy0 >> 16) + half;
                z = MIN(view->ot_size - 1, z + 0x10);
                Func_44ce30(view->ot + z, tip);
                break;
            }
            }
        }
    }
}

/* FUNCTION 0x00403250 */
void SetupABRChangeFT3_403250(UNKNOWN_403250 *item, u32 value)
{
    item->field_04 = 0x20011;
    item->field_08 = (value & 0xffff) << 8;
}

/* FUNCTION 0x00403270 */
ENTRY *CreateTrail_403270(MATRIX *matrix, SVECTOR *ends, u32 count)
{
    ENTRY *entry = CreateEffect_401020(EFFECT_TRAIL);
    SEGMENT_DATA *data = (SEGMENT_DATA *)entry->data;
    u32 size;
    u16 i;
    u16 j;
    u16 k;
    u16 n;
    TRI_PRIM *tri;
    UNKNOWN_403250 *item;

    data->count = count;
    data->field_08 = 0;
    data->field_0c = 0;
    data->matrix = matrix;
    data->ends = ends;
    data->field_94 = 0;
    data->field_98 = 0;
    data->field_b8 = 0x80808;
    data->field_bc = 0x80808;
    data->tris[0] = MRAllocMem_446c60(count * 0x290, "TRA_TRIS");
    size = count * 0x50;
    data->tris[1] = (TRI_PRIM *)((u8 *)data->tris[0] + size);
    for (i = 1; i < 4; i++) {
        data->tris[i * 2] = (TRI_PRIM *)((u8 *)data->tris[i * 2 - 1] + size);
        data->tris[i * 2 + 1] = (TRI_PRIM *)((u8 *)data->tris[i * 2] + size);
    }
    data->segments = (SVECTOR *)((u8 *)data->tris[0] + count * 0x280);
    tri = data->tris[0];
    item = data->items;
    for (j = 0; j < g_part_list_count_494764; j++) {
        for (k = 0; k < 2; k++) {
            for (n = 0; n < count; n++) {
                tri->flags = 0x10004;
                tri->field_20 = 1;
                tri->field_22 = 1;
                tri->field_24 = 1;
                tri->flags |= 0x40000;
                tri++;
                tri->flags = 0x10004;
                tri->field_20 = 1;
                tri->field_22 = 1;
                tri->field_24 = 1;
                tri->flags |= 0x40000;
                tri++;
            }
            SetupABRChangeFT3_403250(item, 1);
            item++;
        }
    }
    ResetTrail_4033e0(entry);
    return entry;
}

/* FUNCTION 0x004033e0 */
void ResetTrail_4033e0(ENTRY *entry)
{
    SEGMENT_DATA *data = (SEGMENT_DATA *)entry->data;
    s32 i = 0;
    SVECTOR start;
    SVECTOR end;
    VECTOR v;
    SVECTOR *segment;

    data->field_04 = data->count - 2;
    data->field_0c = 0;
    Func_447400(data->matrix, data->ends, &v);
    start.vx = (s16)data->matrix->t[0] + (s16)v.vx;
    start.vy = (s16)data->matrix->t[1] + (s16)v.vy;
    start.vz = (s16)data->matrix->t[2] + (s16)v.vz;
    Func_447660(&data->ends[1], &v);
    end.vx = (s16)data->matrix->t[0] + (s16)v.vx;
    end.vy = (s16)data->matrix->t[1] + (s16)v.vy;
    end.vz = (s16)data->matrix->t[2] + (s16)v.vz;
    segment = data->segments;
    for (i = 0; i < data->count; i++) {
        *(u32 *)&segment->vx = *(u32 *)&start.vx;
        segment->vz = start.vz;
        segment++;
        *(u32 *)&segment->vx = *(u32 *)&end.vx;
        segment->vz = end.vz;
        segment++;
    }
}

/* FUNCTION 0x004034d0 */
ENTRY *CreateTongue_4034d0(u32 a, u32 b)
{
    ENTRY *entry = CreateEffect_401020(EFFECT_TONGUE);
    TONGUE_DATA *data = (TONGUE_DATA *)entry->data;
    SHADED_PRIM *segment;
    QUAD_PRIM *tip;
    UNKNOWN_403250 *item;
    u16 j;
    u16 k;
    u16 n;

    j = 0;
    data->field_00 = 0;
    data->field_08 = 0;
    data->field_1ac4 = a;
    data->field_1ac8 = 0;
    data->field_1adc = b;
    segment = data->segments[0][0][0];
    item = data->items[0];
    tip = data->tips[0];
    for (; j < g_part_list_count_494764; j++) {
        for (k = 0; k < 2; k++) {
            for (n = 0; n < 8; n++) {
                segment->flags = 0x10005;
                segment->field_28 = 1;
                segment->field_2a = 1;
                segment->field_2c = 1;
                segment->field_2e = 1;
                segment->flags |= 0x40000;
                segment->r0 = 0xa0;
                segment->g0 = 0x20;
                segment->b0 = 0x20;
                segment->code0 = 0x80;
                segment->r1 = 0xa0;
                segment->g1 = 0x20;
                segment->b1 = 0x20;
                segment->code1 = 0x80;
                segment->r2 = 0;
                segment->g2 = 0;
                segment->b2 = 0;
                segment->code2 = 0x80;
                segment->r3 = 0;
                segment->g3 = 0;
                segment->b3 = 0;
                segment->code3 = 0x80;
                segment++;
                segment->flags = 0x10005;
                segment->field_28 = 1;
                segment->field_2a = 1;
                segment->field_2c = 1;
                segment->field_2e = 1;
                segment->flags |= 0x40000;
                segment->r0 = 0xa0;
                segment->g0 = 0x20;
                segment->b0 = 0x20;
                segment->code0 = 0x80;
                segment->r1 = 0xa0;
                segment->g1 = 0x20;
                segment->b1 = 0x20;
                segment->code1 = 0x80;
                segment->r2 = 0;
                segment->g2 = 0;
                segment->b2 = 0;
                segment->code2 = 0x80;
                segment->r3 = 0;
                segment->g3 = 0;
                segment->b3 = 0;
                segment->code3 = 0x80;
                segment++;
            }
            SetupABRChangeFT3_403250(item, 0);
            item++;
            tip->flags = 0x20003;
            tip->field_16 = 1;
            tip->field_1e = 1;
            tip->field_26 = 1;
            tip->field_2e = 1;
            tip->flags |= 0x40000;
            tip->r = 0xc0;
            tip->g = 0;
            tip->b = 0;
            tip->code = 0x80;
            tip->texture = g_493d40.field_0a;
            tip->u0 = g_493d40.field_04;
            tip->u1 = g_493d40.field_08;
            tip->u2 = g_493d40.field_0c;
            tip->u3 = g_493d40.field_0e;
            tip++;
        }
    }
    return entry;
}

/* FUNCTION 0x004036d0 */
void StartTongue_4036d0(ENTRY *entry, LINKED_ITEM *item)
{
    ENTRY_DATA *data = entry->data;

    entry->flags &= 0xfff9;
    data->field_00 = 9;
    data->field_1ac8 = ADDR32(item);
    data->field_08 = 0;
    data->field_1ae0 = 0x40;
    if (item != 0) {
        item->field_08->flags |= 0x400;
    }
}

/* FUNCTION 0x00403710 */
void ResetTongue_403710(ENTRY *entry)
{
    ENTRY_DATA *data = entry->data;

    entry->flags |= 6;
    data->field_00 = 0;
    data->field_1ac8 = 0;
    data->field_08 = 0;
}

/* FUNCTION 0x00403730 */
POLY_PIECE *CreateMeshPolyPieces_403730(PIECE_MODEL *model)
{
    u32 kind;
    u16 *prim;
    SVECTOR *verts;
    POLY_PIECE *p;
    u32 left;
    PIECE_MESH *mesh;
    POLY_PIECE *pieces;
    u32 n;

    mesh = &model->mesh;
    left = mesh->count;
    prim = mesh->prims;
    pieces = p = (POLY_PIECE *)MRAllocMem_446c60(left * 0x38, "POLY PIECES");
    verts = *mesh->verts;
    while (left != 0) {
        kind = prim[0];
        n = prim[1];
        prim += 2;
        left -= n;
        switch (kind) {
        case 0:
        case 2:
        case 4:
        case 6:
        case 8:
        case 0xe:
            while (n--) {
                *(u32 *)&p->v[0].vx = *(u32 *)&verts[prim[0]].vx;
                p->v[0].vz = verts[prim[0]].vz;
                *(u32 *)&p->v[1].vx = *(u32 *)&verts[prim[1]].vx;
                p->v[1].vz = verts[prim[1]].vz;
                *(u32 *)&p->v[2].vx = *(u32 *)&verts[prim[2]].vx;
                p->v[2].vz = verts[prim[2]].vz;
                p->center.vx = (p->v[0].vx + p->v[1].vx + p->v[2].vx) / 3;
                p->center.vy = (p->v[0].vy + p->v[1].vy + p->v[2].vy) / 3;
                p->center.vz = (p->v[0].vz + p->v[1].vz + p->v[2].vz) / 3;
                p->v[0].vx -= p->center.vx;
                p->v[0].vy -= p->center.vy;
                p->v[0].vz -= p->center.vz;
                p->v[1].vx -= p->center.vx;
                p->v[1].vy -= p->center.vy;
                p->v[1].vz -= p->center.vz;
                p->v[2].vx -= p->center.vx;
                p->v[2].vy -= p->center.vy;
                p->v[2].vz -= p->center.vz;
                p++;
                prim += g_488a08[kind] * 2;
            }
            break;
        case 1:
        case 3:
        case 5:
        case 7:
        case 9:
        case 0xf:
            while (n--) {
                *(u32 *)&p->v[0].vx = *(u32 *)&verts[prim[0]].vx;
                p->v[0].vz = verts[prim[0]].vz;
                *(u32 *)&p->v[1].vx = *(u32 *)&verts[prim[1]].vx;
                p->v[1].vz = verts[prim[1]].vz;
                *(u32 *)&p->v[2].vx = *(u32 *)&verts[prim[2]].vx;
                p->v[2].vz = verts[prim[2]].vz;
                *(u32 *)&p->v[3].vx = *(u32 *)&verts[prim[3]].vx;
                p->v[3].vz = verts[prim[3]].vz;
                p->center.vx = (p->v[0].vx + p->v[1].vx + p->v[2].vx + p->v[3].vx) >> 2;
                p->center.vy = (p->v[0].vy + p->v[1].vy + p->v[2].vy + p->v[3].vy) >> 2;
                p->center.vz = (p->v[0].vz + p->v[1].vz + p->v[2].vz + p->v[3].vz) >> 2;
                p->v[0].vx -= p->center.vx;
                p->v[0].vy -= p->center.vy;
                p->v[0].vz -= p->center.vz;
                p->v[1].vx -= p->center.vx;
                p->v[1].vy -= p->center.vy;
                p->v[1].vz -= p->center.vz;
                p->v[2].vx -= p->center.vx;
                p->v[2].vy -= p->center.vy;
                p->v[2].vz -= p->center.vz;
                p->v[3].vx -= p->center.vx;
                p->v[3].vy -= p->center.vy;
                p->v[3].vz -= p->center.vz;
                p++;
                prim += g_488a08[kind] * 2;
            }
            break;
        }
    }
    return pieces;
}

/* FUNCTION 0x00403a70 */
void UpdatePolyPiecePop_403a70(PARTICLE_GROUP *group)
{
    u32 i;
    PARTICLE *particle;

    if (group->frames_left != 0) {
        group->frames_left--;
        group->x += group->vx;
        group->y += group->vy;
        group->z += group->vz;
        group->vx += 8;
        group->vy += 12;
        group->vz += 16;
        i = group->count;
        particle = group->particles;
        while (i--) {
            particle->vy += 0x5b000;
            particle->x += particle->vx;
            particle->y += particle->vy;
            particle->z += particle->vz;
            particle++;
        }
    }
}

/* Draws a model's faces into one view's ordering table. */
/* FUNCTION 0x00403b00 */
void RenderPolyPiecePop_403b00(FLAT_MODEL *model, u8 *owner, u32 index)
{
    s32 scale;
    PIECE_MESH *mesh;
    u32 *vert;
    s32 depth;
    u16 *face;
    u32 *prim;
    SVECTOR sv;
    MATRIX m;
    VIEW *view;
    u32 n;
    s32 *pos;
    u16 type;
    s32 left;

    view = g_495080[index];
    mesh = &((PIECE_MODEL *)model->header)->mesh;
    face = mesh->prims;
    prim = PTR_OF(u32 *, (mesh->prim_bytes * g_MRFrame_index_49aaa0 + **(PTR32(u32) *)(owner + 0x18)));
    depth = model->depth;
    Func_447170(&model->rotation, &m);
    Func_4478f0(&m, model->matrix);
    scale = model->scale << 8;
    scale = scale < 0x1200 ? scale : 0x1200;
    g_4ab630.m[0][0] = scale;
    g_4ab630.m[1][1] = scale;
    g_4ab630.m[2][2] = scale;
    Func_447ab0(&g_4ab630, &m);
    Func_447c70(&view->matrix, &m, g_4ab700);
    left = model->count;
    vert = model->verts;
    pos = model->positions;
    g_488720[0] = ((u32 *)&view->matrix)[0];
    g_488720[1] = ((u32 *)&view->matrix)[1];
    g_488720[2] = ((u32 *)&view->matrix)[2];
    g_488720[3] = ((u32 *)&view->matrix)[3];
    g_488720[4] = ((u32 *)&view->matrix)[4];
    while (left--) {
        sv.vx = (s16)(pos[0] >> 16) - (s16)view->matrix.t[0];
        sv.vy = (s16)(pos[1] >> 16) - (s16)view->matrix.t[1];
        sv.vz = (s16)(pos[2] >> 16) - (s16)view->matrix.t[2];
        Func_447660(&sv, (VECTOR *)&vert[10]);
        vert += 14;
        pos += 8;
    }
    left = model->count;
    vert = model->verts;
    g_488720[0] = ((u32 *)g_4ab700)[0];
    g_488720[1] = ((u32 *)g_4ab700)[1];
    g_488720[2] = ((u32 *)g_4ab700)[2];
    g_488720[3] = ((u32 *)g_4ab700)[3];
    g_488720[4] = ((u32 *)g_4ab700)[4];
    while (left != 0) {
        type = face[0];
        n = face[1];
        face += 2;
        left -= n;
        switch (type) {
        case 0:
            while (n--) {
                FACE_VERTS(vert, 4, 5);
                vert += 14;
                prim[3] = g_48871c[12];
                prim[4] = g_48871c[13];
                prim[5] = g_48871c[14];
                FACE_COLOR(prim, face + 4, 8);
                prim[1] &= ~0x200;
                Func_44ce30(view->ot + depth, prim);
                face += 6;
                prim += 8;
            }
            break;
        case 1:
            while (n--) {
                FACE_VERTS(vert, 6, 7);
                prim[3] = g_48871c[12];
                prim[4] = g_48871c[13];
                prim[5] = g_48871c[14];
                g_48871c[0] = vert[4];
                g_48871c[1] = vert[5];
                Func_448600();
                vert += 14;
                prim[6] = g_48871c[14];
                FACE_COLOR(prim, face + 6, 8);
                prim[1] &= ~0x200;
                Func_44ce30(view->ot + depth, prim);
                face += 8;
                prim += 9;
            }
            break;
        case 2:
            while (n--) {
                FACE_VERTS(vert, 4, 5);
                vert += 14;
                prim[4] = g_48871c[12];
                prim[6] = g_48871c[13];
                prim[8] = g_48871c[14];
                FACE_COLOR(prim, face + 10, 0xc);
                prim[1] &= ~0x200;
                Func_44ce30(view->ot + depth, prim);
                face += 12;
                prim += 10;
            }
            break;
        case 3:
            while (n--) {
                FACE_VERTS(vert, 6, 7);
                prim[4] = g_48871c[12];
                prim[6] = g_48871c[13];
                prim[8] = g_48871c[14];
                g_48871c[0] = vert[4];
                g_48871c[1] = vert[5];
                Func_448600();
                vert += 14;
                prim[10] = g_48871c[14];
                FACE_COLOR(prim, face + 12, 0xc);
                prim[1] &= ~0x200;
                Func_44ce30(view->ot + depth, prim);
                face += 14;
                prim += 12;
            }
            break;
        case 4:
            while (n--) {
                FACE_VERTS(vert, 4, 5);
                vert += 14;
                prim[3] = g_48871c[12];
                prim[5] = g_48871c[13];
                prim[7] = g_48871c[14];
                FACE_COLOR(prim, face + 6, 8);
                FACE_COLOR(prim, face + 6, 0x10);
                FACE_COLOR(prim, face + 6, 0x18);
                prim[1] &= ~0x200;
                Func_44ce30(view->ot + depth, prim);
                face += 8;
                prim += 10;
            }
            break;
        case 5:
            while (n--) {
                FACE_VERTS(vert, 6, 7);
                prim[3] = g_48871c[12];
                prim[5] = g_48871c[13];
                prim[7] = g_48871c[14];
                g_48871c[0] = vert[4];
                g_48871c[1] = vert[5];
                Func_448600();
                vert += 14;
                prim[9] = g_48871c[14];
                FACE_COLOR(prim, face + 8, 8);
                FACE_COLOR(prim, face + 8, 0x10);
                FACE_COLOR(prim, face + 8, 0x18);
                FACE_COLOR(prim, face + 8, 0x20);
                prim[1] &= ~0x200;
                Func_44ce30(view->ot + depth, prim);
                face += 10;
                prim += 12;
            }
            break;
        case 6:
            while (n--) {
                FACE_VERTS(vert, 4, 5);
                vert += 14;
                prim[4] = g_48871c[12];
                prim[7] = g_48871c[13];
                prim[10] = g_48871c[14];
                FACE_COLOR(prim, face + 12, 0xc);
                FACE_COLOR(prim, face + 12, 0x18);
                FACE_COLOR(prim, face + 12, 0x24);
                prim[1] &= ~0x200;
                Func_44ce30(view->ot + depth, prim);
                face += 14;
                prim += 12;
            }
            break;
        case 7:
            while (n--) {
                FACE_VERTS(vert, 6, 7);
                prim[4] = g_48871c[12];
                prim[7] = g_48871c[13];
                prim[10] = g_48871c[14];
                g_48871c[0] = vert[4];
                g_48871c[1] = vert[5];
                Func_448600();
                vert += 14;
                prim[13] = g_48871c[14];
                FACE_COLOR(prim, face + 16, 0xc);
                FACE_COLOR(prim, face + 16, 0x18);
                FACE_COLOR(prim, face + 16, 0x24);
                FACE_COLOR(prim, face + 16, 0x30);
                prim[1] &= ~0x200;
                Func_44ce30(view->ot + depth, prim);
                face += 18;
                prim += 15;
            }
            break;
        }
    }
}

/* FUNCTION 0x00404860 */
MODEL_INSTANCE *CreateParticleEffect_404860(GAME_OBJECT *object, int kind, s16 *position)
{
    void *model;
    s16 local[3];
    MODEL_INSTANCE *instance;

    if (g_player_count_495180 <= 1) {
        model = g_model_entries_4760d8[kind].model_one_player;
    } else {
        model = g_model_entries_4760d8[kind].model_multiplayer;
    }
    if (model != 0) {
        if (position != 0) {
            instance = MRCreatePgen_44fb80(model, object->frame, 0x80, position);
        } else {
            position = local;
            position[0] = (s16)object->frame->x;
            position[1] = (s16)object->frame->y;
            position[2] = (s16)object->frame->z;
            instance = MRCreatePgen_44fb80(model, object->frame, 0x80, position);
        }
        instance->field_2c->owner = object;
        GameAddObjectToViewports_430fb0(instance);
        object->field_160 |= g_model_entries_4760d8[kind].flags;
        return instance;
    }
    return 0;
}

/* ---- Variables ---- */
#ifndef FROGGER_PORT
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u401000.h"
SVECTOR g_46f030[4] = {
#include "46f030.h"
};
#endif
