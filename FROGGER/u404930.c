/* FROGGER.EXE, functions 0x404930 to 0x409d90. */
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
    PTR32(s16) field_e8;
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
    s32 field_188;                /* +0x188 */
    u8 pad_18c[0x34];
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
void __fastcall UpdateFrogCameraZone_409890(GAME_OBJECT *object);
extern u32 g_player_count_495180;

typedef struct LIGHT {
    u32 field_00;
    u16 field_04;
    u16 field_06;
    u16 field_08;
    u16 field_0a;
    u32 field_0c[7];
    s16 red, green, blue;   /* +0x28 */
} LIGHT;
extern PTR32(LIGHT) g_Map_general_header_496fd8;

extern GAME_OBJECT g_players_498650[];

extern s32 g_498620[];

/* Unused names: they keep the next functions identical. */
typedef char pad_404930_0[1], pad_404930_1[1];
void MRReadInput_450da0(void);
GAME_OBJECT *__fastcall CreateFrog_404a30(u32, u32, u32, u32);
void UpdateFrogAnimationScripts_429260(void);

/* Puts the players in a row from the start point, in the direction it faces. */
/* FUNCTION 0x00404930 */
void InitialiseFrogs_404930(void)
{
    s32 dx;
    s32 dz;
    u32 i;
    u32 kind;
    s32 placed;
    GAME_OBJECT *object;

    switch (g_Map_general_header_496fd8->field_08) {
    case 0:
        dx = -1;
        dz = 0;
        break;
    case 1:
        dx = 0;
        dz = 1;
        break;
    case 2:
        dx = 1;
        dz = 0;
        break;
    case 3:
        dx = 0;
        dz = -1;
        break;
    default:
        dx = 1;
        dz = 0;
        break;
    }
    MRReadInput_450da0();
    if (g_player_count_495180 != 0) {
        i = 0;
        do {
            kind = g_498620[i * 3 + 1];
            CreateFrog_404a30(i, kind, g_Map_general_header_496fd8->field_04 + i * dx, g_Map_general_header_496fd8->field_06 + i * dz);
            object = &g_players_498650[i];
            UpdateFrogCameraZone_409890(object);
            i++;
        } while (i < g_player_count_495180);
        placed = i;
        if (placed > 3)
            placed = 3;
        else if (placed < 1)
            placed = 1;
    }
    UpdateFrogAnimationScripts_429260();
    /* needs a readable rewrite: placed is never read; its copy of i decides which counter shares a register with the zero */
}

void *MRAllocMem_446c60(u32, const char *name);
extern u32 g_part_list_count_494764;
extern u32 g_multiplayer_494760;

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
    QUAD_PRIM prims[2][8];      /* +0x8 */
    u32 field_308[0x14];
    u32 field_358;
    u32 field_35c[4];
} SHADOW_DATA;
ENTRY *CreateShadow_4010d0(TEXTURE_INFO *texture, void *a, void *b);

typedef struct MATRIX {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct SVECTOR {
    s16 vx, vy, vz, pad;
} SVECTOR;
ENTRY *CreateTrail_403270(MATRIX *matrix, SVECTOR *ends, u32 count);
ENTRY *CreateTongue_4034d0(u32 a, u32 b);
extern u32 g_Frog_jump_shadow_offsets_46f248[];
extern u32 g_Frog_jump_shadow_textures_46f260[];
void __fastcall ResetFrog_404f10(GAME_OBJECT *object, u32 a, u32 b, u32 c);
extern u32 g_495124;
extern s32 g_498620[];
void MRAnimEnvSingleSetPartFlags_4533b0(void *model, int a, int b);
void MRAnimEnvSingleClearPartFlags_453430(void *model, int a, int b);
void __fastcall FrogInitialiseAnimation_4290e0(GAME_OBJECT *object, s32 a, s32 b);

#ifndef FROGGER_PORT   /* declared by the system headers */
void *memset(void *dst, int value, unsigned int size);
#endif
typedef struct ROW84 {        /* as in u43a3a0.c */
    u32 field_00;
    s32 field_04;
    u32 field_08[15];
    u32 field_44;
    u32 field_48[15];
} ROW84;
extern ROW84 g_47d070[4];
extern u32 g_Frog_control_methods_46f0b8[4][10];    /* rows of 10 button masks */
typedef struct FROG_MODELS {
    u32 field_00[7];
    u32 headers[4];    /* 0x1c */
    u32 sets_2c[4];    /* 0x2c */
    u32 field_3c[10];
    u32 field_64[7]; /* guess: not used; the size comes from the next variable */
} FROG_MODELS;
extern FROG_MODELS g_Model_MOF_ptrs_48acd0;
extern u32 g_Frog_model_pieces_polys_d_48acc8;
extern u32 g_48accc;
extern u32 g_46f264[];
extern u32 g_46f268[];
extern SVECTOR g_46f1b0[];
void *MRAnimEnvSingleCreateWhole_452f40(void *, int, int, POSITION_FRAME *);
void MRAnimEnvSingleCreateLWTransforms_4534b0(void *env);
void MRAnimEnvSingleSetImportedTransform_4534e0(void *, int, s16 *);
void *MRAnimEnvFlipbookCreateWhole_4514d0(void *, int, POSITION_FRAME *);
void MRAnimEnvFlipbookSetAction_451510(void *, int);
void MRAnimEnvFlipbookSetCel_451560(void *, int);
void *MRCreateOT_44ce90(int, int, POSITION_FRAME *);
void GameAddAnimEnvToViewportsStoreInstances_431080(void *model, PTR32(PART_LIST) *out);
void MRSNDSetMovingSoundTarget_44ccd0(int a, s32 *b, s32 *c, POSITION_FRAME *frame);

/* FUNCTION 0x00404a30 */
GAME_OBJECT *__fastcall CreateFrog_404a30(u32 index, u32 kind, u32 x, u32 z)
{
    GAME_OBJECT *object = &g_players_498650[index];
    u32 n;
    u32 i;
    ENTRY *e;
    PTR32(void) *p;
    PTR32(void) *models;

    object->field_10 = g_47d070[kind].field_44;
    object->field_14 = g_Frog_control_methods_46f0b8[0];
    object->index = index;
    object->frame = (POSITION_FRAME *)object->pad_08c;
    *(u32 *)&object->pad_018[0] = 0xffffffff;
    *(u32 *)&object->pad_018[4] = 0xffffffff;
    if (g_player_count_495180 <= 1) {
        object->field_ac = MRAnimEnvSingleCreateWhole_452f40(PTR_OF(void *, g_Model_MOF_ptrs_48acd0.headers[g_498620[index * 3]]), 0, 0x80, object->frame);
        MRAnimEnvSingleCreateLWTransforms_4534b0(object->field_ac);
        *(u32 *)&object->field_25c[0] = 0x1000;
        *(u32 *)&object->field_25c[2] = 0;
        *(u32 *)&object->field_25c[4] = 0x1000;
        *(u32 *)&object->field_25c[6] = 0;
        object->field_25c[8] = 0x1000;
        MRAnimEnvSingleSetPartFlags_4533b0(object->field_ac, 0xf, 2);
        MRAnimEnvSingleSetImportedTransform_4534e0(object->field_ac, 0xf, object->field_25c);
        *(u16 *)((u8 *)object->field_ac + 0xa) |= 1;
        MRAnimEnvSingleClearPartFlags_453430(object->field_ac, 0xf, 1);
    } else {
        object->field_ac = MRAnimEnvFlipbookCreateWhole_4514d0(PTR_OF(void *, g_Model_MOF_ptrs_48acd0.sets_2c[g_498620[index * 3]]), 0x80, object->frame);
        MRAnimEnvFlipbookSetAction_451510(object->field_ac, 0);
        MRAnimEnvFlipbookSetCel_451560(object->field_ac, 0);
        *(u16 *)((u8 *)object->field_ac + 8) |= 0x100;
        *(u16 *)((u8 *)object->field_ac + 8) &= ~0x400;
    }
    FrogInitialiseAnimation_4290e0(object, 0xe, 0);
    models = object->field_d0;
    p = models;
    n = g_part_list_count_494764;
    while (n--) {
        *p = MRCreateOT_44ce90(7, 2, object->frame);
        ((s32 *)*p++)[10] = -0x30;
    }
    GameAddAnimEnvToViewportsStoreInstances_431080(object->field_ac, object->part_lists);
    p = models;
    for (i = 0; i < g_part_list_count_494764; i++)
        *(PTR32(void) *)((u8 *)object->part_lists[i]->parts[0] + 0x20) = *p++;
    MRSNDSetMovingSoundTarget_44ccd0(0, &object->frame->x, &object->frame->x, object->frame);
    if (g_multiplayer_494760 == 0) {
        e = CreateShadow_4010d0(PTR_OF(TEXTURE_INFO *, g_Frog_jump_shadow_textures_46f260[0]), object->frame, PTR_OF(void *, g_Frog_jump_shadow_offsets_46f248[0]));
        object->field_150 = e;
        e->flags &= ~0x10;
        for (i = 0; i < g_part_list_count_494764; i++)
            ((SHADOW_DATA *)object->field_150->data)->field_35c[i] = (u32)models[i];
    } else {
        object->field_150 = NULL;
    }
    (PTR_OF(TEXTURE_INFO *, g_Frog_jump_shadow_textures_46f260[0]))->field_0a &= 0xff;
    (PTR_OF(TEXTURE_INFO *, g_46f264[0]))->field_0a &= 0xff;
    (PTR_OF(TEXTURE_INFO *, g_46f268[0]))->field_0a &= 0xff;
    e = CreateTongue_4034d0((u32)object->frame, ADDR32(object));
    object->field_154 = e;
    e->flags = 6;
    if (g_495124 & 1) {
        object->field_158 = CreateTrail_403270((MATRIX *)object->frame, g_46f1b0, 6);
        object->field_158->flags &= ~0x10;
        for (i = 0; i < g_part_list_count_494764; i++)
            object->field_158->data->field_18[0x23 + i] = 0;
    } else {
        object->field_158 = NULL;
    }
    object->field_15c = NULL;
    object->field_174 = 0x1000;
    if (g_player_count_495180 > 1) {
        object->field_2b4 = MRAllocMem_446c60(g_Frog_model_pieces_polys_d_48acc8 * 0x20 + 0x34, "FROG POLY PIECE POP");
        object->field_2b4->field_00 = g_Model_MOF_ptrs_48acd0.sets_2c[g_498620[index * 3]];
        object->field_2b4->count = g_Frog_model_pieces_polys_d_48acc8;
        object->field_2b4->frames_left = 0;
        object->field_2b4->field_0c[2] = (u32)object->frame;
        object->field_2b4->field_28 = g_48accc;
        object->field_2b4->particles = (PARTICLE *)((u8 *)object->field_2b4 + 0x34);
    } else {
        object->field_2b4 = NULL;
    }
    memset(object->pad_1cc, 0, 0x3c);
    memset(object->pad_1cc + 0x3c, 0, 0x38);
    object->field_60 = x;
    object->field_64 = z;
    ResetFrog_404f10(object, object->field_60, z, 0);
    return object;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_404e30_2[1], pad_404e30_3[1], pad_404e30_4[1], pad_404e30_5[1], pad_404e30_6[1], pad_404e30_7[1], pad_404e30_8[1], pad_404e30_9[1], pad_404e30_10[1], pad_404e30_11[1], pad_404e30_12[1], pad_404e30_13[1], pad_404e30_14[1], pad_404e30_15[1], pad_404e30_16[1], pad_404e30_17[1], pad_404e30_18[1], pad_404e30_19[1], pad_404e30_20[1], pad_404e30_21[1], pad_404e30_22[1];
/* FUNCTION 0x00404e30 */
void __fastcall FrogInitCustomAmbient_404e30(GAME_OBJECT *object)
{
    s32 color = (g_Map_general_header_496fd8->red * 0x100 + g_Map_general_header_496fd8->green) * 0x100 + g_Map_general_header_496fd8->blue + 0x808080;
    u32 i;
    PART_LIST *list;
    PTR32(PART) *parts;
    PART *part;
    u32 n;

    for (i = 0; i < g_part_list_count_494764; i++) {
        list = object->part_lists[i];
        if (list != 0) {
            parts = list->parts;
            n = list->count;
            while (n--) {
                part = *parts;
                if (g_Map_general_header_496fd8->red == 0 && g_Map_general_header_496fd8->green == 0 && g_Map_general_header_496fd8->blue == 0) {
                    part->field_1e &= ~1;
                    part->field_1e &= ~2;
                } else {
                    part->field_1e |= 1;
                    part->field_1e &= ~2;
                    part->field_14 = color;
                }
                parts++;
            }
        }
    }
}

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

extern OBJECT_RECORD g_Cameras_497120[];
extern s32 g_origin_x_48aca4;
extern s32 g_origin_z_48aca0;

s32 Func_446f00(s32 value);
PTR32(GAME_OBJECT) g_current_object_4991a0;
s32 Func_446ee0(s32 angle);
void ResetTongue_403710(ENTRY *entry);
#ifdef FROGGER_PORT   /* the definition's parameter types */
void Func_447c70(void *a, void *b, void *out);
#else
void Func_447c70(void *a, POSITION_FRAME *b, POSITION_FRAME *c);
#endif
void Func_447c70(void *a, void *b, void *out);
void __fastcall UpdateFrogPositionalInfo_4058d0(GAME_OBJECT *object);
void __fastcall UpdateFrogOldPositionalInfo_405930(GAME_OBJECT *object);
void __fastcall SetFrogUserMode_405960(GAME_OBJECT *object, int state);
void __fastcall GetGridSquareCentre_43f0a0(void *a, s16 *out);

typedef struct MAP_CELL {
    u8 count;
    u8 field_01;
    u16 poly;  /* +0x2 */
} MAP_CELL;
typedef struct MAP_POLY {
    u32 field_00;
    PTR32(u16) verts;  /* +0x4 */
} MAP_POLY;
extern PTR32(MAP_POLY) g_48ac9c;
MAP_CELL *__fastcall GetGridStack_43f080(s32 x, s32 z);
extern u32 g_481450;
void __fastcall LiveEntityChangeVolume_42bd60(int a, int b);
void Func_447860(MATRIX *in, MATRIX *out);
void Func_43a360(u32 index);

extern u32 g_498610;
extern u8 g_4853d8;
void __fastcall SetTemporaryMusicVolume_40e830(u8 a);
void SnapFrogRotationToMatrix_40c6b0(GAME_OBJECT *object, POSITION_FRAME *frame, MATRIX *m);

/* Unused names: they keep the next functions identical. */
typedef char pad_404f10_23[1], pad_404f10_24[1];
/* FUNCTION 0x00404f10 */
void __fastcall ResetFrog_404f10(GAME_OBJECT *object, u32 x, u32 z, u32 mode)
{
    u32 gx;
    GAME_OBJECT *cur;
    PTR32(void) *limb;
    OBJECT_RECORD *record;
    POSITION_FRAME *frame;
    SVECTOR p;
    MATRIX m;
    s32 c;
    u32 dir;
    MAP_CELL *cell;
    s32 n;
    s32 s;
    GAME_OBJECT *other;
    u32 gz;

    object->flags = 0x801;
    object->field_0c = g_Map_general_header_496fd8->field_08;
    object->field_280 = 0;
    object->field_282 = 0;
    object->field_284 = 0;
    object->field_68 = 0;
    object->field_27c = 0;
    object->field_c8 = 0;
    object->field_cc = 0;
    object->field_2bc = 0;
    object->field_1c0 = 0x80;
    limb = object->field_d0;
    n = g_part_list_count_494764;
    while (n--) {
        ((u32 *)*limb++)[2] &= ~2;
    }
    if (g_498620[object->index * 3 + 2] == 1) {
        object->flags &= ~0x1000;
        g_498610 = object->index;
        g_current_object_4991a0 = object;
    } else {
        object->flags |= 0x1000;
    }
    cell = GetGridStack_43f080(x, z);
    object->field_28 = (s32)ADDR32(&g_48ac9c[cell->poly + cell->count - 1]);
    GetGridSquareCentre_43f0a0(PTR_OF(void *, object->field_28), &p.vx);
    object->field_30 = p.vx << 16;
    object->field_34 = p.vy << 16;
    object->field_38 = p.vz << 16;
    record = &g_Cameras_497120[object->index];
    record->field_00[3] &= ~2;
    switch (mode) {
    case 0:
    start:
        SetFrogUserMode_405960(object, 0x109);
        object->field_e0 = p.vy << 16;
        object->field_34 += 0xfe700000;
        break;
    case 3:
    case 6:
    case 10:
        if (mode < 0)
            goto start;
    default:
        object->state = 3;
    }
    UpdateFrogPositionalInfo_4058d0(object);
    object->field_2c = object->frame->y;
    UpdateFrogOldPositionalInfo_405930(object);
    *(s32 *)&record->pad_3a[10] = object->frame->x;
    *(s32 *)&record->pad_3a[14] = object->frame->y;
    *(s32 *)&record->pad_3a[18] = object->frame->z;
    ((u32 *)object->frame)[0] = 0x1000;
    ((u32 *)object->frame)[1] = 0;
    ((u32 *)object->frame)[2] = 0x1000;
    ((u32 *)object->frame)[3] = 0;
    ((MATRIX *)object->frame)->m[2][2] = 0x1000;
    dir = object->field_0c;
    c = Func_446f00(dir << 10);
    s = Func_446ee0(dir << 10);
    ((MATRIX *)object->frame)->m[0][0] = (s16)c;
    ((MATRIX *)object->frame)->m[0][2] = (s16)s;
    ((MATRIX *)object->frame)->m[2][0] = -(s16)s;
    ((MATRIX *)object->frame)->m[2][2] = (s16)c;
    object->field_e4 = 0;
    object->field_e8 = 0;
    object->field_0ec = 0;
    object->field_12c = 0;
    object->field_244 = 0;
    object->field_248 = 0;
    object->field_24c = 0x200;
    FrogInitialiseAnimation_4290e0(object, 0xe, 0);
    if (object->field_158 != 0) {
        object->field_158->flags |= 0x80;
        object->field_158->data->field_08 = 0;
    }
    if (object->field_154 != 0) {
        ResetTongue_403710(object->field_154);
    }
    if (object->field_288 != 0) {
        object->field_288->field_28c = 0;
        object->field_288 = 0;
    }
    if (object->field_28c != 0) {
        object->field_28c->field_288 = 0;
        object->field_28c = 0;
    }
    if (g_multiplayer_494760 != 0) {
        Func_43a360(object->index);
    }
    n = g_player_count_495180;
    other = g_players_498650;
    while (n--) {
        if (other != object && (other->flags & 1) && other->state == 0 && (frame = other->frame) != 0) {
            gz = (frame->z - g_origin_z_48aca0) >> 8;
            gx = (frame->x - g_origin_x_48aca4) >> 8;
            if (gx == x && z == gz && other->field_28c == 0) {
                if (g_multiplayer_494760 == 0) {
                    other->field_28c = object;
                    object->field_288 = other;
                    cur = object;
                    while (other != 0) {
                        Func_447860((MATRIX *)cur->frame, &m);
                        SnapFrogRotationToMatrix_40c6b0(cur->field_288, cur->frame, &m);
                        Func_447c70(cur->field_288->frame, (POSITION_FRAME *)&m,
                                    (POSITION_FRAME *)cur->field_288->field_290);
                        cur = cur->field_288;
                        other = cur->field_288;
                    }
                }
                break;
            }
        }
        other++;
    }
    if (g_player_count_495180 > 1) {
        *(u16 *)(((PTR32(u8) *)((PTR32(void) *)object->field_ac)[8])[0] + 10) &= ~0x40;
    } else {
        *(u16 *)(((PTR32(u8) *)((PTR32(void) *)object->field_ac)[8])[1] + 10) &= ~0x40;
    }
    if (object->field_2b4 != 0) {
        object->field_2b4->frames_left = 0;
    }
    if (g_player_count_495180 == 1) {
        object->field_130[0xb6] |= 0x20;
    }
    FrogInitCustomAmbient_404e30(object);
    if (object->field_15c != 0 && (object->field_160 & 0x200)) {
        *((u8 *)object->field_15c + 0xb) |= 1;
        object->field_15c = 0;
    }
    object->flags &= ~0x100000;
    if (g_481450 == 1) {
        g_481450 = 0;
    }
    SetTemporaryMusicVolume_40e830(g_4853d8);
    LiveEntityChangeVolume_42bd60(0, 1);
    if (g_multiplayer_494760 != 0) {
        object->state = 0;
    }
    object->field_2bc = object->state;
    object->field_2c4 = 0;
    object->field_2c8 = 0;
    object->field_2cc = 0;
    object->field_2d0 = 0;
    /* needs a readable rewrite: the goto is never taken (mode is unsigned). It stands for a second way
       into case 0 that the compiler removes late: that puts case 0 last and keeps 3, 6 and 10 in the jump table. */
}

void MRFreeMem_446e00(void *memory);
void KillEffect_401220(ENTRY *entry);

void MRAnimEnvDestroyByDisplay_453d80(void *a);
void MRKillOT_44cf60(void *a);

/* Frees or lets go of what the object owns, such as its model, list entries and part models. */
/* FUNCTION 0x004053f0 */
void __fastcall KillFrog_4053f0(GAME_OBJECT *object)
{
    u32 i;

    MRAnimEnvDestroyByDisplay_453d80(object->field_ac);
    object->field_ac = 0;
    for (i = 0; i < g_part_list_count_494764; i++) {
        object->part_lists[i] = 0;
    }
    if (object->field_150 != 0) {
        KillEffect_401220(object->field_150);
    }
    if (object->field_154 != 0) {
        KillEffect_401220(object->field_154);
    }
    if (object->field_158 != 0) {
        KillEffect_401220(object->field_158);
    }
    if (object->field_15c != 0) {
        *((u8 *)object->field_15c + 0xb) |= 1;
        object->field_15c = 0;
    }
    if (object->field_2b4 != 0) {
        MRFreeMem_446e00(object->field_2b4);
        object->field_2b4 = 0;
    }
    for (i = 0; i < g_part_list_count_494764; i++) {
        if (object->field_d0[i] != 0) {
            MRKillOT_44cf60(object->field_d0[i]);
            object->field_d0[i] = 0;
        }
    }
}
void __fastcall ControlFrog_405720(GAME_OBJECT *object);

extern u32 g_Game_flags_494774;
void __fastcall Func_4056d0(GAME_OBJECT *object);
void __fastcall MoveFrog_4057d0(GAME_OBJECT *object);
void __fastcall UpdateFrogEffects_407c60(GAME_OBJECT *object);
void __fastcall UpdateFrogPowerUps_409300(GAME_OBJECT *object);
void __fastcall UpdateFrogStackMaster_409430(GAME_OBJECT *object, GAME_OBJECT *other);
void __fastcall Func_409a00(GAME_OBJECT *object, s32 reason);
void CollideFrog_40ab30(GAME_OBJECT *object);
void __fastcall UpdateFrogBaseColour_4090b0(GAME_OBJECT *object);
void __fastcall UpdateFrogEffects_407c60(GAME_OBJECT *object);

/* FUNCTION 0x004054e0 */
void UpdateFrogs_4054e0(void)
{
    GAME_OBJECT *object = g_players_498650;
    s32 n = g_player_count_495180;
    GAME_OBJECT *p;

    if (g_multiplayer_494760 == 0) {
        while (n--) {
            ControlFrog_405720(object);
            MoveFrog_4057d0(object);
            UpdateFrogPowerUps_409300(object);
            object++;
        }
    } else {
        while (n--) {
            if (object == g_current_object_4991a0 && !(g_Game_flags_494774 & 0x10000)) {
                Func_4056d0(object);
            }
            MoveFrog_4057d0(object);
            UpdateFrogPowerUps_409300(object);
            object++;
        }
    }
    object = g_players_498650;
    n = g_player_count_495180;
    while (n--) {
        if (object->field_288 != 0 && object->field_28c == 0) {
            if (object->field_2b0 != 0) {
                object->field_2b0--;
            }
            for (p = object; p->field_288 != 0; p = p->field_288) {
                UpdateFrogStackMaster_409430(p, object);
            }
        }
        object++;
    }
    object = g_players_498650;
    n = g_player_count_495180;
    while (n--) {
        if (g_multiplayer_494760 != 0) {
            if (object == g_current_object_4991a0) {
                if (object->flags & 1) {
                    CollideFrog_40ab30(object);
                }
            }
        } else if (object->flags & 1) {
            CollideFrog_40ab30(object);
        }
        UpdateFrogEffects_407c60(object);
        UpdateFrogBaseColour_4090b0(object);
        object++;
    }
    if (g_multiplayer_494760 != 0 && g_current_object_4991a0->field_2c4 == 1 &&
        --g_current_object_4991a0->field_2c8 == 0) {
        g_current_object_4991a0->field_2c4 = 0;
        if (g_current_object_4991a0->field_2cc != 0) {
            if (g_current_object_4991a0->field_28c == g_current_object_4991a0->field_2cc) {
                Func_409a00(g_current_object_4991a0, g_current_object_4991a0->field_2c0);
            }
        } else if (g_current_object_4991a0->field_2d0 != 0 &&
                   g_current_object_4991a0->field_288 == g_current_object_4991a0->field_2d0) {
            Func_409a00(g_current_object_4991a0, g_current_object_4991a0->field_2c0);
        }
    }
}

/* FUNCTION 0x004056c0 */
void Func_4056c0(void)
{
    ControlFrog_405720(g_current_object_4991a0);
}

void Func_409d90(GAME_OBJECT *object, u32 dir, u32 how, s32 dist, s32 height);

/* Makes the move that waits in field_1c0 (0x80 means none) and clears it. */
/* FUNCTION 0x004056d0 */
void __fastcall Func_4056d0(GAME_OBJECT *object)
{
    if (object->field_1c0 != 0x80) {
        object->field_0c0 = 0;
        Func_409d90(object, object->field_1c0, object->field_1c4, 1, object->field_1c8);
        object->field_1c0 = 0x80;
    }
}
typedef void (__fastcall *OBJECT_HANDLER)(GAME_OBJECT *object, u32 state);
extern u32 g_flag_4950a4;
#ifdef FROGGER_PORT   /* 4-byte addresses in the exe's data */
extern FP<void (GAME_OBJECT *object, u32 state)> g_handlers_46f278[];
extern FP<void (GAME_OBJECT *object, u32 state)> g_handlers_475170[];
#else
extern OBJECT_HANDLER g_handlers_46f278[];
extern OBJECT_HANDLER g_handlers_475170[];
#endif
void __fastcall FrogUpdateCroak_408740(GAME_OBJECT *object);

/* FUNCTION 0x00405720 */
void __fastcall ControlFrog_405720(GAME_OBJECT *object)
{
    u32 flags = object->flags;
    OBJECT_RECORD *record;
    u32 state;

    if (flags & 8) {
        flags &= ~8;
        object->flags = flags;
        if (object->state != 1 || !(flags & 0x40)) {
            object->field_68 = 0;
        }
        record = &g_Cameras_497120[object->index];
        object->state = 2;
        object->field_6c = 0x46;
        record->field_2c = 0;
        record->field_2e = -1000;
        record->field_30 = -100;
        record->field_34 = 0;
        record->field_36 = 0;
        record->field_38 = 0;
        record->field_18 = 0x2d;
    }
    if (g_flag_4950a4 == 0 && (object->flags & 0x800)) {
        state = object->state;
        if (state < 0x100) {
            if (g_handlers_46f278[state] != 0) {
                g_handlers_46f278[state](object, state);
                FrogUpdateCroak_408740(object);
                return;
            }
        } else if (g_handlers_475170[state - 0x100] != 0) {
            g_handlers_475170[state - 0x100](object, state);
        }
    }
    FrogUpdateCroak_408740(object);
}

typedef u32 (__fastcall *UPDATE_HANDLER)(GAME_OBJECT *object, u32 state, u32 *out);
#ifdef FROGGER_PORT   /* 4-byte addresses in the exe's data */
extern FP<u32 (GAME_OBJECT *object, u32 state, u32 *out)> g_update_handlers_46f2a0[];
extern FP<u32 (GAME_OBJECT *object, u32 state, u32 *out)> g_update_handlers_4751a8[];
#else
extern UPDATE_HANDLER g_update_handlers_46f2a0[];
extern UPDATE_HANDLER g_update_handlers_4751a8[];
#endif
void __fastcall UpdateFrogMatrix_4080d0(GAME_OBJECT *object);
void ReactFrogWithGridFlags_40b430(GAME_OBJECT *object, u16 value);

/* FUNCTION 0x004057d0 */
void __fastcall MoveFrog_4057d0(GAME_OBJECT *object)
{
    UPDATE_HANDLER handler;
    u32 result;
    u32 state;
    u32 value;

    object->field_50 = object->field_30;
    object->field_54 = object->field_34;
    object->field_58 = object->field_38;
    state = object->state;
    result = 0;
    if (state < 0x100) {
        handler = g_update_handlers_46f2a0[state];
        if (handler != 0) {
            result = handler(object, state, &value);
        }
    } else {
        handler = g_update_handlers_4751a8[state - 0x100];
        if (handler != 0) {
            result = handler(object, state, &value);
        }
    }
    if (result & 1) {
        UpdateFrogPositionalInfo_4058d0(object);
    }
    if (result & 8) {
        UpdateFrogMatrix_4080d0(object);
    }
    if (result & 4) {
        ReactFrogWithGridFlags_40b430(object, value);
    }
    if (result & 2) {
        UpdateFrogOldPositionalInfo_405930(object);
    }
    if (g_multiplayer_494760 == 0) {
        if (object->flags & 4) {
            if (object->field_0ec->target == 0) {
                object->flags &= ~4;
                object->field_0ec = 0;
            } else {
                object->field_0ec->target->field_0c |= 4 << object->index;
            }
        }
    } else if (object == g_current_object_4991a0 && (object->flags & 4)) {
        if (object->field_0ec == 0) {
            object->flags &= ~4;
        } else if (object->field_0ec->target == 0) {
            object->flags &= ~4;
            object->field_0ec = 0;
        } else {
            object->field_0ec->target->field_0c |= 4 << object->index;
        }
    }
    UpdateFrogCameraZone_409890(object);
}

/* Puts the object's 16.16 position in its frame, and works out its map cell. */
/* FUNCTION 0x004058d0 */
void __fastcall UpdateFrogPositionalInfo_4058d0(GAME_OBJECT *object)
{
    object->frame->x = object->field_30 >> 16;
    object->frame->y = object->field_34 >> 16;
    object->frame->z = object->field_38 >> 16;
    object->field_20 = (object->frame->x - g_origin_x_48aca4) >> 8;
    object->field_24 = (object->frame->z - g_origin_z_48aca0) >> 8;
}

/* Keeps the position, the map cell, the polygon and the height as the previous ones. */
/* FUNCTION 0x00405930 */
void __fastcall UpdateFrogOldPositionalInfo_405930(GAME_OBJECT *object)
{
    object->field_50 = object->field_30;
    object->field_54 = object->field_34;
    object->field_58 = object->field_38;
    object->field_40 = object->field_20;
    object->field_44 = object->field_24;
    object->field_48 = object->field_28;
    object->field_4c = object->field_2c;
}

typedef void (*STATE_HANDLER)(void);

#ifdef FROGGER_PORT   /* 4-byte addresses in the exe's data */
extern FP<void (void *)> g_state_handlers_475138[];
#else
extern STATE_HANDLER g_state_handlers_475138[];
#endif

/* Calls the new state's handler, if it has one, and then sets the state. */
/* FUNCTION 0x00405960 */
void __fastcall SetFrogUserMode_405960(GAME_OBJECT *object, int state)
{
    if (g_state_handlers_475138[state - 0x100] != 0) {
#ifdef FROGGER_PORT   /* the handlers are __fastcall and read the object VC left in ecx */
        g_state_handlers_475138[state - 0x100](object);
#else
        g_state_handlers_475138[state - 0x100]();
#endif
    }
    object->state = state;
}
s32 MRSNDPlaySound_44c290(s32 id, s16 *pos, s32 a, s32 b);
void AddFrogScore_411ba0(GAME_OBJECT *object, int a, int b);
typedef struct VECTOR {
    s32 vx, vy, vz, pad;
} VECTOR;

typedef struct COLL_ENTRY {
    u32 field_00;
    u32 field_04[2];
    u32 flags;          /* +0xc */
    u32 field_10;
    s32 radius2;        /* +0x14 */
    u32 kind;           /* +0x18 */
    u32 field_1c;
} COLL_ENTRY;
extern PTR32(COLL_ENTRY) g_4984d8[];
extern MATRIX g_4ab600;
void Func_447400(MATRIX *m, SVECTOR *in, VECTOR *out);
void Func_4478f0(void *dst, MATRIX *src);
void __fastcall FrogRequestAnimation_429160(GAME_OBJECT *object, s32 a, s32 b, s32 c);
void DisplayHUDHelp_4144e0(u32 index, int a, int b, int c);
void Func_439930(GAME_OBJECT *object, GAME_OBJECT *other);

/* Per-model terrain-height table reached through g_497028. */
typedef struct HEIGHT_GRID {
    u32 field_00;
    PTR32(u16) cells;           /* +0x4 */
} HEIGHT_GRID;
typedef struct MODEL_GRID {
    s16 field_00;
    s16 max_y;            /* +0x2 */
    s16 width;            /* +0x4 */
    s16 depth;            /* +0x6 */
    s16 x;                /* +0x8 */
    s16 z;                /* +0xa */
    PTR32(HEIGHT_GRID) grid;    /* +0xc */
} MODEL_GRID;
extern PTR32(PTR32(MODEL_GRID)) g_497028;
void ProjectMatrixOntoWorldXZ_427bc0(void *src, MATRIX *out);
s32 __fastcall GetGridSquareHeight_43f1c0(MAP_POLY *poly);
void JumpFrog_405980(GAME_OBJECT *object, u32 dir, u32 mode, s32 steps, u32 speed);

extern GAME_OBJECT g_players_498650[];
extern s32 g_48acb4;
extern s32 g_48acb8;
extern u32 g_MRFrame_number_l_49aa98;
s32 __fastcall GetGridStackHeight_43fbb0(MAP_CELL *cell);

typedef struct LINE_TARGET {
    u32 field_00[4];
    PTR32(MATRIX) matrix;  /* +0x10 */
} LINE_TARGET;
#define HOLDER_MATRIX(h) (*(PTR32(MATRIX) *)(*(PTR32(u8) *)((u8 *)(h) + 8) + 0x10))
typedef struct MAP_OBJ {
    u16 model;        /* index into g_497028 */
    u16 field_02;
    u16 id;           /* 0x04 */
    u16 flags;        /* 0x06 */
    PTR32(LINE_TARGET) holder;   /* 0x08 */
    u32 field_0c;
    PTR32(struct MAP_OBJ) next;   /* 0x10 */
} MAP_OBJ;
typedef struct PLAYER_MOVE {
    u32 field_00[45];
    VECTOR dirs[4];   /* 0xb4 */
    u32 dir_map[4];   /* 0xf4 */
    u32 field_104[9];
} PLAYER_MOVE;
typedef struct INDEX_RECORD {
    u32 field_00[15];
    s32 field_3c;
    u32 field_40[45];
    u32 field_f4;       /* +0xf4 */
    u32 field_f8[12];
} INDEX_RECORD;

/* Unused names: they keep the next functions identical. */
typedef char pad_405980_25[1], pad_405980_26[1], pad_405980_27[1], pad_405980_28[1], pad_405980_29[1], pad_405980_30[1], pad_405980_31[1], pad_405980_32[1], pad_405980_33[1], pad_405980_34[1];

/* Starts a hop of the object in direction dir (relative to the camera). */

/* Unused names: they keep the next functions identical. */
typedef char pad_405980_35[1], pad_405980_36[1], pad_405980_37[1], pad_405980_38[1], pad_405980_39[1], pad_405980_40[1], pad_405980_41[1], pad_405980_42[1], pad_405980_43[1];

/* FUNCTION 0x00405980 */
void JumpFrog_405980(GAME_OBJECT *object, u32 dir, u32 mode, s32 steps, u32 speed)
{
    MODEL_GRID *model;
    s32 gz;
    s16 *box;
    s32 limit;
    MAP_CELL *pc;
    u32 bits;
    s32 dz;
    COLL_ENTRY *entry;
    GAME_OBJECT *other;
    SVECTOR sv;
    VECTOR v;
    s32 cur;
    s32 b;
    s32 landed;
    s32 y;
    MAP_OBJ *obj;
    s32 gx;
    s32 old_z;
    s32 cell;
    s32 dx;
    s32 a;
    s32 vy;
    u16 id;
    s32 z;
    s32 x;
    u32 new_dir;
    u32 flags;
    PLAYER_MOVE *player;
    s32 old_x;
    u32 old_dir;
    u32 f;
    MAP_POLY *p;
    s32 n;
    s32 h;

    player = (PLAYER_MOVE *)&g_Cameras_497120[object->index];
    landed = 0;
    dx = 0;
    dz = 0;
    h = 0;
    old_x = object->field_104;
    old_z = object->field_108;
    old_dir = object->field_0c;
    obj = (MAP_OBJ *)object->field_0ec;
    if (mode & 1)
        limit = 0x1c0;
    else if (mode & 2)
        limit = 0x7fff;
    else if (object->field_28 != 0 && (*PTR_OF(u32 *, object->field_28) & 0x200))
        limit = 0xff;
    else
        limit = 200;
    new_dir = player->dir_map[dir & 3];
    flags = object->flags;
    if (flags & 4) {
        model = (MODEL_GRID *)g_497028[obj->model];
        id = obj->id;
        entry = &g_4984d8[(id & 0x9fff) >> 15][id & 0x7fff];
        flags &= ~4;
        object->flags = flags;
        if (entry->flags & 4) {
            object->field_80 = (s16)((player->dirs[dir].vx * steps) >> 4) + (s16)object->frame->x;
            object->field_82 = (s16)((player->dirs[dir].vy * steps) >> 4) + (s16)object->frame->y;
            object->field_84 = (s16)((player->dirs[dir].vz * steps) >> 4) + (s16)object->frame->z;
            object->field_0c = player->dir_map[dir];
            x = (object->field_80 - g_origin_x_48aca4) >> 8;
            z = (object->field_84 - g_origin_z_48aca0) >> 8;
            goto check;
        }
        old_dir = object->field_0c;
        object->field_0c = (object->field_100 + dir) & 3;
        switch (object->field_0c) {
        case 0:
            dx = 0;
            dz = 1;
            break;
        case 1:
            dx = 1;
            dz = 0;
            break;
        case 2:
            dx = 0;
            dz = -1;
            break;
        case 3:
            dx = -1;
            dz = 0;
            break;
        }
        object->field_70 = steps * dx << 24;
        object->field_74 = 0;
        object->field_78 = steps * dx << 24;
        gx = object->field_104 + steps * dx;
        object->field_104 = gx;
        gz = object->field_108 + steps * dz;
        object->field_108 = gz;
        box = (s16 *)model->grid;
        if (gx >= 0 && gx < model->width && gz >= 0 && gz < model->depth) {
            cell = (gz * model->width + gx) * 2;
            bits = *(u16 *)(*(PTR32(u8) *)(box + 2) + cell);
            switch (*(u16 *)box) {
            case 0:
                h = box[1];
                break;
            case 1:
                h = *(s16 *)(*(PTR32(u8) *)(box + 4) + cell);
                break;
            }
            if (bits & 1) {
                flags |= 0x12;
                object->flags = flags;
                object->field_80 = model->x + (s16)gx * 0x100 + 0x80;
                object->field_82 = h;
                object->field_84 = model->z + (s16)gz * 0x100 + 0x80;
                landed = 1;
                goto after;
            }
            if (bits & 0x4000)
                goto off_model;
            goto blocked;
        }
        h = box[1];
off_model:
        flags &= ~2;
        object->flags = flags;
        flags |= 0x10;
        object->flags = flags;
        new_dir = player->dir_map[dir & 3];
        switch (new_dir) {
        case 0:
            dx = 0;
            dz = 1;
            break;
        case 1:
            dx = 1;
            dz = 0;
            break;
        case 2:
            dx = 0;
            dz = -1;
            break;
        case 3:
            dx = -1;
            dz = 0;
            break;
        }
        x = steps * dx + object->field_20;
        z = steps * dz + object->field_24;
check:
        object->field_12c = (u32)object->field_0ec;
        pc = GetGridStack_43f080(x, z);
        n = pc->count;
        if (n != 0) {
            p = &g_48ac9c[pc->poly];
            while (n--) {
                if (!(p->field_00 & 1))
                    goto blocked;
                y = GetGridSquareHeight_43f1c0(p);
                cur = object->frame->y;
                if (((cur >= y && cur - y <= limit) || (cur <= y && y - cur <= 0x100)) && !(p->field_00 & 8)) {
                    object->flags |= 0x40;
                    goto store;
                }
                p++;
            }
        }
        object->field_20 = x;
        object->flags |= 0x10;
        object->field_24 = z;
        object->field_28 = 0;
        object->flags &= ~0x42;
        if (entry->flags & 4) {
            ProjectMatrixOntoWorldXZ_427bc0(HOLDER_MATRIX(object->field_0ec), &g_4ab600);
            Func_4478f0(&player->field_00[21], &g_4ab600);
            object->field_0ec = NULL;
            object->flags &= ~0x10;
        } else {
            object->field_80 = model->x + (s16)object->field_104 * 0x100 + 0x80;
            object->field_82 = h;
            object->field_84 = model->z + (s16)object->field_108 * 0x100 + 0x80;
        }
        landed = 1;
        goto after;
blocked:
        FrogRequestAnimation_429160(object, 0xd, 0, 0);
        object->field_104 = old_x;
        object->field_108 = old_z;
        f = object->flags;
        object->field_70 = 0;
        object->field_74 = 0;
        object->field_78 = 0;
        object->flags = f & ~0x10;
        object->flags = (f & ~0x10) | 4;
        a = Func_446f00(object->field_0c << 10);
        b = Func_446ee0(object->field_0c << 10);
        ((MATRIX *)object->field_10c)->m[0][0] = a;
        ((MATRIX *)object->field_10c)->m[1][1] = 0x1000;
        ((MATRIX *)object->field_10c)->m[0][1] = 0;
        ((MATRIX *)object->field_10c)->m[0][2] = b;
        ((MATRIX *)object->field_10c)->m[1][0] = 0;
        ((MATRIX *)object->field_10c)->m[1][2] = 0;
        ((MATRIX *)object->field_10c)->m[2][0] = -b;
        ((MATRIX *)object->field_10c)->m[2][1] = 0;
        ((MATRIX *)object->field_10c)->m[2][2] = a;
        goto after;
    }
    switch (new_dir) {
    case 0:
        dx = 0;
        dz = 1;
        break;
    case 1:
        dx = 1;
        dz = 0;
        break;
    case 2:
        dx = 0;
        dz = -1;
        break;
    case 3:
        dx = -1;
        dz = 0;
        break;
    }
    x = steps * dx + object->field_20;
    z = steps * dz + object->field_24;
    n = steps;
    while (n-- && (x < 0 || x >= g_48acb4 || z < 0 || z >= g_48acb8)) {
        x += dx;
        z += dz;
    }
    if (n < 0)
        goto none;
    if (dz == 1) {
        p = PTR_OF(MAP_POLY *, object->field_28);
        if (p->field_00 & 0x4000) {
            object->field_184 = x;
            object->field_188 = z;
            object->field_0c = new_dir;
            SetFrogUserMode_405960(object, 0x105);
            return;
        }
    } else if (dz == -1) {
        pc = GetGridStack_43f080(x, z);
        n = pc->count;
        if (n != 0) {
            p = &g_48ac9c[pc->poly];
            while (n--) {
                if (p->field_00 & 0x4000) {
                    object->field_184 = x;
                    object->field_188 = z;
                    object->field_0c = new_dir;
                    SetFrogUserMode_405960(object, 0x105);
                    return;
                }
                p++;
            }
        }
    } else if (dx == 1) {
        p = PTR_OF(MAP_POLY *, object->field_28);
        if (p->field_00 & 0x8000) {
            object->field_184 = x;
            object->field_188 = z;
            object->field_0c = new_dir;
            SetFrogUserMode_405960(object, 0x105);
            return;
        }
    } else if (dx == -1) {
        pc = GetGridStack_43f080(x, z);
        n = pc->count;
        if (n != 0) {
            p = &g_48ac9c[pc->poly];
            while (n--) {
                if (p->field_00 & 0x8000) {
                    object->field_184 = x;
                    object->field_188 = z;
                    object->field_0c = new_dir;
                    SetFrogUserMode_405960(object, 0x105);
                    return;
                }
                p++;
            }
        }
    }
    pc = GetGridStack_43f080(x, z);
    n = pc->count;
    if (n == 0)
        goto none;
    p = &g_48ac9c[pc->poly];
    while (n--) {
        if (p->field_00 & 1) {
            if (p->field_00 & 0x800) {
                y = -GetGridStackHeight_43fbb0(pc);
                if (object->frame->y >= y) {
                    object->field_184 = x;
                    object->field_188 = z;
                    object->field_0c = new_dir;
                    SetFrogUserMode_405960(object, 0x105);
                    return;
                }
            }
            y = GetGridSquareHeight_43f1c0(p);
            cur = object->frame->y;
            if (cur >= y && cur - y <= limit) {
                object->flags |= 0x40;
                goto store;
            }
            if (cur <= y && y - cur <= 0x100) {
                object->flags |= 0x40;
                goto store;
            }
        }
        p++;
    }
    n = pc->count;
    p = &g_48ac9c[pc->poly + n - 1];
    while (n--) {
        y = GetGridSquareHeight_43f1c0(p);
        if ((p->field_00 & 1) && object->frame->y <= y) {
            object->flags &= ~0x42;
            goto store;
        }
        p--;
    }
    if (mode & 2) {
        object->flags &= ~0x42;
    } else {
        object->field_2b8 = object->field_0c;
        object->field_0c = new_dir;
        FrogRequestAnimation_429160(object, 0xd, 0, 0);
        return;
    }
    goto store;
none:
    object->flags &= ~0x42;
    p = NULL;
store:
    object->field_20 = x;
    object->field_24 = z;
    object->field_28 = ADDR32(p);
    object->field_0c = new_dir;
    object->field_80 = (s16)x * 0x100 + (s16)g_origin_x_48aca4 + 0x80;
    object->field_84 = (s16)z * 0x100 + (s16)g_origin_z_48aca0 + 0x80;
    landed = 1;
after:
    if (g_multiplayer_494760 != 0) {
        if (object->field_28c != NULL)
            Func_439930(object, object->field_28c);
        Func_43a360(object->index);
    }
    if (object->field_288 != NULL) {
        object->field_288->field_28c = NULL;
        object->field_288 = NULL;
    }
    if (object->field_28c != NULL) {
        object->field_28c->field_288 = NULL;
        object->field_28c = NULL;
    }
    if (landed != 1)
        return;
    object->state = 1;
    if (mode & 1) {
        object->flags |= 0x20;
        MRSNDPlaySound_44c290(7, NULL, 0, 0);
        FrogRequestAnimation_429160(object, 0x11, 0, 0);
        AddFrogScore_411ba0(object, 1, 0);
        DisplayHUDHelp_4144e0(object->index, 0, 0, 1);
        if (object->field_158 != NULL) {
            *(u16 *)((u8 *)object->field_158 + 8) |= 0x80;
            *(u32 *)(*(PTR32(u8) *)((u8 *)object->field_158 + 0xc) + 0xb4) = 0x404040;
            *(u32 *)(*(PTR32(u8) *)((u8 *)object->field_158 + 0xc) + 8) = 0x1a;
        }
    } else {
        MRSNDPlaySound_44c290(6, NULL, 0, (g_MRFrame_number_l_49aa98 & 3) << 7);
        if (object->field_27c & 2) {
            FrogRequestAnimation_429160(object, 0x14, 0, 0);
            AddFrogScore_411ba0(object, 3, 0);
        } else if (object->field_27c & 4) {
            FrogRequestAnimation_429160(object, 0, 0, 0);
        } else if (object->field_0c == old_dir) {
            if ((s32)object->field_cc > 3) {
                FrogRequestAnimation_429160(object, 0xf, 0, 0);
                AddFrogScore_411ba0(object, 3, 0);
                object->field_cc = 0;
            } else {
                FrogRequestAnimation_429160(object, 0x10, 0, 0);
                AddFrogScore_411ba0(object, 0, 0);
            }
        } else {
            FrogRequestAnimation_429160(object, 0x10, 0, 0);
            AddFrogScore_411ba0(object, 0, 0);
        }
        if (object->field_158 != NULL) {
            *(u16 *)((u8 *)object->field_158 + 8) |= 0x80;
            *(u32 *)(*(PTR32(u8) *)((u8 *)object->field_158 + 0xc) + 0xb4) = 0x404040;
            *(u32 *)(*(PTR32(u8) *)((u8 *)object->field_158 + 0xc) + 8) = 0x10;
        }
    }
    object->field_68 = speed;
    object->field_4c = object->field_2c;
    f = object->flags;
    if (f & 0x40) {
        other = g_players_498650;
        n = g_player_count_495180;
        while (n--) {
            if (object != other && object->field_28 == other->field_28 && object->field_20 == other->field_20
                && object->field_24 == other->field_24 && other->field_288 == NULL) {
                object->field_2c = other->frame->y - 100;
                goto got1;
            }
            other++;
        }
        object->field_2c = GetGridSquareHeight_43f1c0(PTR_OF(MAP_POLY *, object->field_28));
got1:
        vy = ((object->field_2c - object->frame->y) << 16) / (s32)(object->field_68 + 1)
            - ((s32)((object->field_68 + 1) << 20) >> 1);
    } else if ((f & 0x10) && (f & 2)) {
        other = g_players_498650;
        n = g_player_count_495180;
        while (n--) {
            if (object != other && other->field_0ec == object->field_0ec && other->field_288 == NULL) {
                object->field_2c = other->frame->y - 100;
                goto got;
            }
            other++;
        }
        sv.vx = 0;
        sv.vy = object->field_82;
        sv.vz = 0;
        Func_447400(HOLDER_MATRIX(object->field_0ec), &sv, &v);
        object->field_2c = HOLDER_MATRIX(object->field_0ec)->t[1] + v.vy;
got:
        vy = ((object->field_2c - object->frame->y) << 16) / (s32)(object->field_68 + 1)
            - ((s32)((object->field_68 + 1) << 20) >> 1);
    } else {
        object->field_2c = object->frame->y;
        vy = -((s32)((speed + 1) << 20) >> 1);
    }
    if (object->field_0ec != NULL && !(object->flags & 0x40)) {
        object->field_70 = ((s32)object->field_80 * 0x10000 - (s32)object->field_f0) / (s32)object->field_68;
        object->field_74 = vy;
        object->field_78 = ((s32)object->field_84 * 0x10000 - (s32)object->field_f8) / (s32)object->field_68;
        return;
    }
    object->field_70 = ((s32)object->field_80 * 0x10000 - (s32)object->field_30) / (s32)object->field_68;
    object->field_74 = vy;
    object->field_78 = ((s32)object->field_84 * 0x10000 - (s32)object->field_38) / (s32)object->field_68;
}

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
u32 GetWorldYQuadrantFromMatrix_427b70(POSITION_FRAME *frame);
void StartTongue_4036d0(ENTRY *entry, LINKED_ITEM *item);

/* Records of 0x128 bytes at 0x497120, one per object index. */
/* A 400-byte input slot (SLOT_499FC0 in u44fd00.c), with 64 button bits at +0x40. */
typedef struct INPUT_RECORD {
    u8 field_00[0x40];
    unsigned __int64 buttons;
    u8 field_48[0x148];
} INPUT_RECORD;
extern INPUT_RECORD g_slots_499fc0[4];
s32 __fastcall FrogGetNearestTongueTarget_407e60(GAME_OBJECT *object);

extern u32 g_475930;

extern u32 g_484418;
extern PTR32(u8) g_48a9f0;

/* Unused names: they keep the next functions identical. */
typedef char pad_4066c0_44[1], pad_4066c0_45[1], pad_4066c0_46[1], pad_4066c0_47[1], pad_4066c0_48[1], pad_4066c0_49[1], pad_4066c0_50[1];

/* FUNCTION 0x004066c0 */
void __fastcall FrogModeControlStationary_4066c0(GAME_OBJECT *object)
{
    u32 mode = 0;
    u32 index = object->index;
    INDEX_RECORD *record;
    u32 *queue;
    u32 left;
    __int64 held;
    __int64 buttons;
    u32 *map;
    u8 dir;
    u32 speed;
    u8 *entry;
    MATRIX *mat;
    s32 k;
    MATRIX m;

    record = (INDEX_RECORD *)&g_Cameras_497120[index];
    object->field_0c0++;
    dir = 0x80;
    *(u32 *)&object->pad_178[0] = *(u32 *)&object->pad_178[4];
    if (g_484418 != 1) {
        queue = object->field_c4;
        left = object->field_c8;
        while (left--) {
            switch (*queue) {
            case 0:
                if (*(unsigned __int64 *)g_slots_499fc0[object->field_10].field_48 & object->field_14[0]) {
                    dir = (u8)*queue;
                    object->field_cc++;
                    goto done;
                }
                break;
            case 1:
                if (*(unsigned __int64 *)g_slots_499fc0[object->field_10].field_48 & object->field_14[1]) {
                    dir = (u8)*queue;
                    object->field_cc++;
                    goto done;
                }
                break;
            case 2:
                if (*(unsigned __int64 *)g_slots_499fc0[object->field_10].field_48 & object->field_14[2]) {
                    dir = (u8)*queue;
                    object->field_cc++;
                    goto done;
                }
                break;
            case 3:
                if (*(unsigned __int64 *)g_slots_499fc0[object->field_10].field_48 & object->field_14[3]) {
                    dir = (u8)*queue;
                    object->field_cc++;
                    goto done;
                }
                break;
            case 8:
                if (*(unsigned __int64 *)g_slots_499fc0[object->field_10].field_48 & object->field_14[7]) {
                    dir = (u8)*queue;
                    object->field_cc++;
                    goto done;
                }
                break;
            }
            queue++;
        }
        if ((s32)object->field_cc > 0)
            object->field_cc--;
    }
done:
    object->field_c8 = 0;
    if (dir == 0x80) {
        if (g_475930 == 0) {
            buttons = g_slots_499fc0[object->field_10].buttons;
            map = object->field_14;
            if (map[4] & buttons)
                dir |= 0x40;
            if (map[5] & buttons)
                dir |= 0x20;
            if (map[6] & buttons)
                dir |= 0x10;
            if ((map[7] & buttons) && object->field_288 == 0)
                dir |= 8;
        }
        if (g_475930 == 0 && object->field_288 == 0) {
            held = g_slots_499fc0[object->field_10].buttons;
            map = object->field_14;
            if (held & map[0])
                dir = 0;
            else if (map[1] & held)
                dir = 1;
            else if (map[2] & held)
                dir = 2;
            else if (map[3] & held)
                dir = 3;
            if (object->field_27c & 4) {
                held = *(unsigned __int64 *)g_slots_499fc0[object->field_10].field_48;
                if (held & map[0])
                    dir = 0;
                else if (map[1] & held)
                    dir = 1;
                else if (map[2] & held)
                    dir = 2;
                else if (map[3] & held)
                    dir = 3;
            }
        }
        if (g_484418 == 1)
            *g_48a9f0++ = dir;
        if (g_Game_flags_494774 & 0x400)
            dir = *g_48a9f0++;
        if (dir & 0x40) {
            entry = PTR_OF(u8 *, record->field_00[5]);
            if (entry == 0 || *(s16 *)(entry + 0x12) < 0 || (*(u16 *)(entry + 0x10) & 4)) {
                if (object->state == 0 || object->state == 7)
                    object->state = 3;
                record->field_3c = 1;
                record->field_40[0] = 1;
                record->field_00[6] = 8;
                if (object->field_e4 != 0) {
                    if (object->field_0ec != 0) {
                        ProjectMatrixOntoWorldXZ_427bc0(object->field_0ec->target->matrix, &g_4ab600);
                        Func_447c70(&record->field_40[5], (POSITION_FRAME *)&g_4ab600, (POSITION_FRAME *)&m);
                        mat = &m;
                    } else {
                        mat = (MATRIX *)&record->field_40[5];
                    }
                    k = ((GetWorldYQuadrantFromMatrix_427b70((POSITION_FRAME *)mat) + 1) & 3) * 0x10;
                    record->field_00[11] = *(u32 *)(PTR_OF(u8 *, record->field_00[5]) + 0x14 + k);
                    *(u16 *)&record->field_00[12] = *(u16 *)(PTR_OF(u8 *, record->field_00[5]) + 0x18 + k);
                    record->field_00[13] = *(u32 *)(PTR_OF(u8 *, record->field_00[5]) + 0x1c + k);
                    *(u16 *)&record->field_00[14] = *(u16 *)(PTR_OF(u8 *, record->field_00[5]) + 0x20 + k);
                    return;
                }
                record->field_00[11] = *(u32 *)((u8 *)g_Map_general_header_496fd8 + 0x18);
                *(u16 *)&record->field_00[12] = *(u16 *)((u8 *)g_Map_general_header_496fd8 + 0x1c);
                record->field_00[13] = *(u32 *)((u8 *)g_Map_general_header_496fd8 + 0x20);
                *(u16 *)&record->field_00[14] = *(u16 *)((u8 *)g_Map_general_header_496fd8 + 0x24);
                return;
            }
        }
        if (dir & 0x20) {
            entry = PTR_OF(u8 *, record->field_00[5]);
            if (entry == 0 || *(s16 *)(entry + 0x12) < 0 || (*(u16 *)(entry + 0x10) & 4)) {
                if (object->state == 0 || object->state == 7)
                    object->state = 3;
                record->field_3c = -1;
                record->field_40[0] = 1;
                record->field_00[6] = 8;
                if (object->field_e4 != 0) {
                    if (object->field_0ec != 0) {
                        ProjectMatrixOntoWorldXZ_427bc0(object->field_0ec->target->matrix, &g_4ab600);
                        Func_447c70(&record->field_40[5], (POSITION_FRAME *)&g_4ab600, (POSITION_FRAME *)&m);
                        mat = &m;
                    } else {
                        mat = (MATRIX *)&record->field_40[5];
                    }
                    k = ((GetWorldYQuadrantFromMatrix_427b70((POSITION_FRAME *)mat) - 1) & 3) * 0x10;
                    record->field_00[11] = *(u32 *)(PTR_OF(u8 *, record->field_00[5]) + 0x14 + k);
                    *(u16 *)&record->field_00[12] = *(u16 *)(PTR_OF(u8 *, record->field_00[5]) + 0x18 + k);
                    record->field_00[13] = *(u32 *)(PTR_OF(u8 *, record->field_00[5]) + 0x1c + k);
                    *(u16 *)&record->field_00[14] = *(u16 *)(PTR_OF(u8 *, record->field_00[5]) + 0x20 + k);
                    return;
                }
                record->field_00[11] = *(u32 *)((u8 *)g_Map_general_header_496fd8 + 0x18);
                *(u16 *)&record->field_00[12] = *(u16 *)((u8 *)g_Map_general_header_496fd8 + 0x1c);
                record->field_00[13] = *(u32 *)((u8 *)g_Map_general_header_496fd8 + 0x20);
                *(u16 *)&record->field_00[14] = *(u16 *)((u8 *)g_Map_general_header_496fd8 + 0x24);
                return;
            }
        }
        if ((dir & 0x10) && object->field_154 != 0 && (object->field_154->flags & 6)) {
            LINKED_ITEM *item;
            object->field_0c0 = 0;
            item = PTR_OF(LINKED_ITEM *, FrogGetNearestTongueTarget_407e60(object));
            if (item != 0)
                StartTongue_4036d0(object->field_154, item);
            else
                StartTongue_4036d0(object->field_154, 0);
            DisplayHUDHelp_4144e0(object->index, 1, 0, 1);
            MRSNDPlaySound_44c290(0x14, 0, 0, 0);
        }
    }
    if (dir & 8) {
        if (object->flags & 4)
            dir = (u8)object->field_0c - (u8)object->field_100;
        else
            dir = (u8)object->field_0c - (u8)record->field_f4;
        speed = 0xf;
        mode = 1;
        dir &= 3;
    } else {
        speed = (object->field_27c & 2) ? 3 : 6;
    }
    if (!(dir & 0x80)) {
        if (g_multiplayer_494760 == 0) {
            object->field_0c0 = 0;
            JumpFrog_405980(object, dir, mode, 1, speed);
        } else {
            object->field_1c0 = dir;
            object->field_1c4 = mode;
            object->field_1c8 = speed;
        }
    }
    *(u32 *)&object->pad_178[4] = dir;
}

typedef struct LINK_POINT {
    u32 field_00[12];
    s32 x, y, z;    /* +0x30 */
} LINK_POINT;
typedef struct LINK_HOLDER2 {
    u32 field_00[2];
    PTR32(LINK_TARGET) target;  /* +0x08 */
    PTR32(LINK_POINT) point;    /* +0x0c */
} LINK_HOLDER2;

/* FUNCTION 0x00406e00 */
u32 __fastcall FrogModeMovementStationary_406e00(GAME_OBJECT *object, u32 state, u32 *out)
{
    u32 result = 0;
    LINK_TARGET *target;
    LINK_HOLDER2 *holder;
    SVECTOR sv;
    VECTOR v;

    if (g_multiplayer_494760 != 0) {
        if (object->flags & 4) {
            holder = (LINK_HOLDER2 *)object->field_0ec;
            target = holder->target;
            if (target != 0) {
                sv.vx = (s16)(object->field_f0 >> 16);
                sv.vy = (s16)(object->field_f4 >> 16);
                sv.vz = (s16)(object->field_f8 >> 16);
                Func_447400(target->matrix, &sv, &v);
                object->field_30 = (target->matrix->t[0] + v.vx) << 16;
                object->field_34 = (target->matrix->t[1] + v.vy) << 16;
                object->field_38 = (target->matrix->t[2] + v.vz) << 16;
            } else if (holder->point != 0) {
                object->field_30 = holder->point->x << 16;
                object->field_34 = holder->point->y << 16;
                object->field_38 = holder->point->z << 16;
            }
            result = 1;
            object->field_2c = object->field_34 >> 16;
        }
    } else if (object->flags & 4) {
        target = object->field_0ec->target;
        if (target != 0) {
            sv.vx = (s16)(object->field_f0 >> 16);
            sv.vy = (s16)(object->field_f4 >> 16);
            sv.vz = (s16)(object->field_f8 >> 16);
            Func_447400(target->matrix, &sv, &v);
            object->field_30 = (target->matrix->t[0] + v.vx) << 16;
            object->field_34 = (target->matrix->t[1] + v.vy) << 16;
            object->field_38 = (target->matrix->t[2] + v.vz) << 16;
        }
        result = 1;
        object->field_2c = object->field_34 >> 16;
    }
    if (g_Cameras_497120[object->index].field_18 == 0 &&
        *(s32 *)&g_Cameras_497120[object->index].pad_3a[2] == 0) {
        object->state = 0;
        object->field_c8 = 0;
    }
    result |= 8;
    if (g_multiplayer_494760 != 0 && object != g_current_object_4991a0) {
        result &= ~8;
    }
    return result;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_406fd0_51[1], pad_406fd0_52[1], pad_406fd0_53[1], pad_406fd0_54[1];

/* FUNCTION 0x00406fd0 */
u32 __fastcall FrogModeMovementCentring_406fd0(GAME_OBJECT *object, u32 state, u16 *out)
{
    LINK_TARGET *target;
    SVECTOR sv;
    VECTOR v;

    if (--object->field_68 == 0) {
        object->field_f0 = object->field_80 << 16;
        object->field_f4 = object->field_82 << 16;
        object->field_f8 = object->field_84 << 16;
        object->field_70 = 0;
        object->field_74 = 0;
        object->field_78 = 0;
        object->state = 0;
        FrogRequestAnimation_429160(object, 0xe, 0, 0);
    } else {
        object->field_f0 += object->field_70;
        object->field_f4 += object->field_74;
        object->field_f8 += object->field_78;
    }
    target = object->field_0ec->target;
    sv.vx = (s16)(object->field_f0 >> 16);
    sv.vy = (s16)(object->field_f4 >> 16);
    sv.vz = (s16)(object->field_f8 >> 16);
    Func_447400(target->matrix, &sv, &v);
    object->field_30 = (target->matrix->t[0] + v.vx) << 16;
    object->field_34 = (target->matrix->t[1] + v.vy) << 16;
    object->field_38 = (target->matrix->t[2] + v.vz) << 16;
    return 9;
}
void Func_447ab0(MATRIX *rotation, MATRIX *matrix);
void Func_447ab0(MATRIX *scale, MATRIX *m);

extern u32 g_4950c8;

/* Target object reached through field_184. */
typedef struct HELD_ITEM {
    u32 field_00[4];
    PTR32(MATRIX) matrix;     /* +0x10 */
} HELD_ITEM;
typedef struct HELD_TARGET {
    u32 field_00[2];
    PTR32(HELD_ITEM) item;    /* +0x8 */
} HELD_TARGET;
extern MATRIX g_4ab6e0;
void ResetCamera_41a210(INDEX_RECORD *record);
void Func_438740(GAME_OBJECT *object, int a, int b);
u32 __fastcall FrogModeMovementJumping_407340(GAME_OBJECT *object, s32 unused, u32 *out);

/* Unused names: they keep the next functions identical. */
typedef char pad_407100_55[1], pad_407100_56[1], pad_407100_57[1], pad_407100_58[1], pad_407100_59[1], pad_407100_60[1], pad_407100_61[1], pad_407100_62[1], pad_407100_63[1], pad_407100_64[1], pad_407100_65[1], pad_407100_66[1], pad_407100_67[1], pad_407100_68[1], pad_407100_69[1], pad_407100_70[1], pad_407100_71[1], pad_407100_72[1], pad_407100_73[1], pad_407100_74[1], pad_407100_75[1], pad_407100_76[1], pad_407100_77[1], pad_407100_78[1], pad_407100_79[1];

/* FUNCTION 0x00407100 */
u32 __fastcall FrogModeMovementHitCheckpoint_407100(GAME_OBJECT *object, u32 state, u32 *out)
{
    u32 result = 0;
    HELD_TARGET *target;
    HELD_ITEM *item;
    s32 c;
    s32 s;

    if (g_player_count_495180 > 1) {
        if (object->field_68 != 0) {
            if (--object->field_68 == 0) {
                if (g_4950c8 != 9) {
                    if (object->flags & 1) {
                        ResetFrog_404f10(object, object->field_60, object->field_64, 0xb);
                        ResetCamera_41a210((INDEX_RECORD *)&g_Cameras_497120[object->index]);
                        if (g_multiplayer_494760 != 0 && object == g_current_object_4991a0) {
                            Func_438740(object, 5, 0);
                        }
                    } else {
                        object->state = 8;
                    }
                } else {
                    object->flags &= ~0x800;
                }
            }
            target = PTR_OF(HELD_TARGET *, object->field_184);
            if (target != 0) {
                item = target->item;
                if (item != 0) {
                    c = Func_446f00(0x40);
                    s = Func_446ee0(0x40);
                    g_4ab6e0.m[0][0] = c;
                    g_4ab6e0.m[0][2] = s;
                    g_4ab6e0.m[2][0] = -s;
                    g_4ab6e0.m[2][2] = c;
                    item->matrix->t[1] -= 0x1e;
                    Func_447ab0(&g_4ab6e0, item->matrix);
                }
            }
        }
    } else {
        if (object->field_68 != 0) {
            FrogModeMovementJumping_407340(object, state, out);
            result = 3;
        } else {
            result = 0xb;
        }
        object->state = 4;
    }
    return result;
}
extern u32 g_Game_map_494768;

void Func_447500(MATRIX *m, VECTOR *in, VECTOR *out);

/* FUNCTION 0x00407230 */
void __fastcall FrogUpdateFreefall_407230(GAME_OBJECT *object)
{
    VECTOR v;
    LINK_TARGET *target;

    object->field_74 += 0x100000;
    if ((object->flags & 0x80) && (object->flags & 0x2000) && object->frame->y - object->field_4c >= 0) {
        if (g_Game_map_494768 <= 0x29 || g_Game_map_494768 >= 0x30) {
            FrogRequestAnimation_429160(object, 6, 0, 0);
        } else {
            FrogRequestAnimation_429160(object, 0xb, 0, 0);
        }
        object->flags &= ~0x2000;
    }
    if (object->field_0ec != 0 && !(object->flags & 0x40)) {
        object->field_f0 += object->field_70;
        object->field_f8 += object->field_78;
        target = object->field_0ec->target;
        Func_447500(target->matrix, (VECTOR *)&object->field_f0, &v);
        object->field_30 = (target->matrix->t[0] << 16) + v.vx;
        object->field_34 += object->field_74;
        object->field_38 = (target->matrix->t[2] << 16) + v.vz;
        return;
    }
    object->field_30 += object->field_70;
    object->field_34 += object->field_74;
    object->field_38 += object->field_78;
}
void __fastcall FrogReactToFallDistance_407a10(GAME_OBJECT *object, s32 a, u16 b);
void __fastcall FrogLandedOnLand_407930(GAME_OBJECT *object);
void __fastcall FrogReactToFallDistance_407a10(GAME_OBJECT *object, s32 value, u16 flags);

/* FUNCTION 0x00407340 */
u32 __fastcall FrogModeMovementJumping_407340(GAME_OBJECT *object, s32 unused, u32 *out)
{
    OBJECT_RECORD *record = &g_Cameras_497120[object->index];
    u32 result = 0;
    u32 flags;
    LINK_TARGET *target;
    MAP_CELL *cell;
    MAP_POLY *poly;
    u32 n;
    u32 bits;
    MODEL_GRID *model;
    SVECTOR sv;
    VECTOR v;
    MATRIX m;

    if (object->field_68 == 0) {
        goto done;
    }
    if (--object->field_68 == 0) {
        flags = object->flags;
        if (flags & 0x10) {
            if (flags & 2) {
                target = object->field_0ec->target;
                object->flags = flags & 0xfffebe0d;
                object->state = 0;
                object->flags = (flags & 0xfffebe0d) | 4;
                FrogRequestAnimation_429160(object, 0xe, 0, 0);
                object->field_f0 = object->field_80 << 16;
                object->field_f4 = object->field_82 << 16;
                object->field_f8 = object->field_84 << 16;
                Func_447860(target->matrix, &m);
                Func_447c70(object->frame, (POSITION_FRAME *)&m, (POSITION_FRAME *)object->field_10c);
                ProjectMatrixOntoWorldXZ_427bc0(object->field_10c, (MATRIX *)object->field_10c);
                target = object->field_0ec->target;
                sv.vx = (s16)(object->field_f0 >> 16);
                sv.vy = (s16)(object->field_f4 >> 16);
                sv.vz = (s16)(object->field_f8 >> 16);
                Func_447400(target->matrix, &sv, &v);
                object->field_30 = (target->matrix->t[0] + v.vx) << 16;
                object->field_34 = (target->matrix->t[1] + v.vy) << 16;
                object->field_38 = (target->matrix->t[2] + v.vz) << 16;
                object->field_70 = 0;
                object->field_74 = 0;
                object->field_78 = 0;
                model = g_497028[*PTR_OF(u16 *, target->field_00[2])];
                bits = model->grid->cells[model->width * object->field_108 + object->field_104];
                result = 7;
                *out = bits;
                if (!(bits & 0x100)) {
                    FrogReactToFallDistance_407a10(object, object->frame->y - object->field_4c, bits);
                } else {
                    object->state = 0;
                    FrogRequestAnimation_429160(object, 0xe, 0, 0);
                }
                goto done;
            }
            if (flags & 0x40) {
                goto landed;
            }
            FrogUpdateFreefall_407230(object);
            result = 1;
        } else {
            object->field_30 = object->field_80 << 16;
            object->field_38 = object->field_84 << 16;
            if (flags & 2) {
                object->flags = flags & 0xfffebe0d;
                object->field_70 = 0;
                result = 3;
                object->field_78 = 0;
                object->field_68 = 0x7ffffff;
                goto done;
            }
            if (flags & 0x40) {
landed:
                if (object->field_0ec != 0) {
                    ProjectMatrixOntoWorldXZ_427bc0(object->field_0ec->target->matrix, &g_4ab600);
                    Func_4478f0(&record->field_00[0x15], &g_4ab600);
                    object->field_0ec = 0;
                }
                FrogLandedOnLand_407930(object);
                result = 7;
                *out = *PTR_OF(u32 *, object->field_28);
                goto done;
            }
        }
        if (object->field_0ec != 0) {
            ProjectMatrixOntoWorldXZ_427bc0(object->field_0ec->target->matrix, &g_4ab600);
            Func_4478f0(&record->field_00[0x15], &g_4ab600);
            object->field_0ec = 0;
        }
        if (object->field_28 == 0) {
            cell = GetGridStack_43f080(object->field_20, object->field_24);
            n = cell->count;
            poly = &g_48ac9c[cell->poly + n - 1];
            while (n--) {
                s32 y = GetGridSquareHeight_43f1c0(poly);
                if ((poly->field_00 & 1) && object->frame->y <= y) {
                    goto found;
                }
                poly--;
            }
            poly = 0;
found:
            object->field_28 = (s32)ADDR32(poly);
        }
        object->field_68 = 0x7ffffff;
        object->flags &= 0xfffebe0d;
        object->flags |= 0x2080;
        object->field_70 = 0;
        object->field_78 = 0;
        result |= 1;
        result |= 2;
    } else {
        FrogUpdateFreefall_407230(object);
        result = 1;
    }
done:
    result |= 8;
    return result;
}
void SetGameMainloopMode_434c40(s32 a);

extern PTR32(void) g_4950a0;
void LevelEnd_430870(void);
void LevelStart_4306c0(s32 mode);

/* Unused names: they keep the next functions identical. */
typedef char pad_4076a0_80[1], pad_4076a0_81[1], pad_4076a0_82[1], pad_4076a0_83[1], pad_4076a0_84[1], pad_4076a0_85[1], pad_4076a0_86[1], pad_4076a0_87[1], pad_4076a0_88[1], pad_4076a0_89[1], pad_4076a0_90[1], pad_4076a0_91[1], pad_4076a0_92[1], pad_4076a0_93[1];
/* FUNCTION 0x004076a0 */
u32 __fastcall FrogModeMovementDying_4076a0(GAME_OBJECT *object, u32 state, u32 *out)
{
    LINK_TARGET *target;
    SVECTOR sv;
    VECTOR v;
    u32 result = 1;

    if ((object->flags & 4) && (target = object->field_0ec->target) != 0) {
        sv.vx = (s16)(object->field_f0 >> 16);
        sv.vy = (s16)(object->field_f4 >> 16);
        sv.vz = (s16)(object->field_f8 >> 16);
        Func_447400(target->matrix, &sv, &v);
        object->field_30 = (target->matrix->t[0] + v.vx) << 16;
        object->field_34 = (target->matrix->t[1] + v.vy) << 16;
        object->field_38 = (target->matrix->t[2] + v.vz) << 16;
        result = 1;
        object->field_2c = object->field_34 >> 16;
    }
    if (--object->field_6c == 0) {
        if (g_player_count_495180 > 1) {
            object->flags &= ~0x800;
            if (object->flags & 1) {
                ResetFrog_404f10(object, object->field_60, object->field_64, 10);
                ResetCamera_41a210((INDEX_RECORD *)&g_Cameras_497120[object->index]);
                if (g_multiplayer_494760 != 0 && object == g_current_object_4991a0) {
                    Func_438740(object, 5, 0);
                }
            } else {
                object->state = 8;
            }
        } else {
            object->flags &= ~0x800;
            if (object->field_140 == 0) {
                object->flags &= ~1;
            }
            if (g_4950c8 == 0xc) {
                if (object->field_140 == 0) {
                    MRFreeMem_446e00(g_4950a0);
                    g_4950a0 = 0;
                    SetGameMainloopMode_434c40(2);
                } else {
                    LevelEnd_430870();
                    LevelStart_4306c0(10);
                }
            } else {
                SetGameMainloopMode_434c40(3);
            }
        }
    }
    if (object->field_240 == 0x21 || object->field_240 == 10) {
        result = 0;
    } else {
        if (object->field_0ec != 0 && object->field_0ec->target == 0) {
            object->field_0ec = 0;
            object->field_68 = 0;
            object->flags &= 0xfffebe09;
        }
        if (object->field_68 != 0) {
            FrogModeMovementJumping_407340(object, state, out);
            result |= 2;
            object->state = 2;
        } else {
            object->field_30 += object->field_70;
            object->field_34 += object->field_74;
            object->field_38 += object->field_78;
            if (g_Game_map_494768 == 2) {
                object->field_70 = (s32)(object->field_70 * 0xe) >> 4;
                object->field_74 = (s32)(object->field_74 * 0xe) >> 4;
                object->field_78 = (s32)(object->field_78 * 0xe) >> 4;
            }
            result |= 8;
        }
    }
    if (g_multiplayer_494760 != 0 && object != g_current_object_4991a0) {
        result &= ~8;
    }
    return result;
}

/* Counts field_68 down. At 0 the object goes back to state 0. */
/* FUNCTION 0x00407900 */
u32 __fastcall FrogModeMovementStunned_407900(GAME_OBJECT *object, u32 state, u32 *out)
{
    if (--object->field_68 == 0) {
        object->state = 0;
        FrogRequestAnimation_429160(object, 0xe, 0, 0);
    }
    return 8;
}
void SetupCameraYRotation_41aec0(INDEX_RECORD *record);

/* FUNCTION 0x00407930 */
void __fastcall FrogLandedOnLand_407930(GAME_OBJECT *object)
{
    INDEX_RECORD *record = (INDEX_RECORD *)&g_Cameras_497120[object->index];
    s16 v[3];
    u32 flags;

    GetGridSquareCentre_43f0a0(PTR_OF(void *, object->field_28), v);
    if (!(*PTR_OF(u32 *, object->field_28) & 0x100c)) {
        object->field_30 = v[0] << 16;
        object->field_34 = v[1] << 16;
        object->field_38 = v[2] << 16;
    }
    object->field_2c = object->field_34 >> 16;
    flags = *PTR_OF(u32 *, object->field_28);
    if (!(flags & 0x100)) {
        FrogReactToFallDistance_407a10(object, (object->field_34 >> 16) - object->field_4c, (u16)flags);
    } else {
        object->state = 0;
        FrogRequestAnimation_429160(object, 0xe, 0, 0);
    }
    object->field_4c = object->field_2c;
    object->flags &= 0xfffebe09;
    object->field_0ec = 0;
    object->field_12c = 0;
    object->field_70 = 0;
    object->field_74 = 0;
    object->field_78 = 0;
    if (record->field_3c == 0) {
        SetupCameraYRotation_41aec0(record);
    }
    object->field_2b8 = object->field_0c;
    object->field_0c = GetWorldYQuadrantFromMatrix_427b70(object->frame);
}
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
void GameAddObjectToViewports_430fb0(MODEL_INSTANCE *instance);
MODEL_INSTANCE *CreateParticleEffect_404860(GAME_OBJECT *object, int kind, s16 *position);
extern u32 g_Game_map_theme_g_495118;

void __fastcall FrogKill_408c50(GAME_OBJECT *object, s32 state, VECTOR *v);
MODEL_INSTANCE *MRCreate3DSprite_4540a0(MATRIX *m, s32 a, char *name);
void ShakeCamera_41ae30(OBJECT_RECORD *record, s32 a, u32 b, s32 c);
extern MATRIX g_4985f0;
extern char g_46f2d8[];

/* FUNCTION 0x00407a10 */
void __fastcall FrogReactToFallDistance_407a10(GAME_OBJECT *object, s32 value, u16 flags)
{
    VECTOR v;
    MODEL_INSTANCE *e;
    s32 n;
    OBJECT_RECORD *record;
    PTR32(u32) *limb;

    if (value <= 0x200) {
        object->state = 0;
        FrogRequestAnimation_429160(object, 0xe, 0, 0);
        return;
    }
    if (value <= 0x400) {
        object->state = 6;
        object->field_68 = 0x2d;
        MRSNDPlaySound_44c290(0x1e, 0, 0, 0);
        FrogRequestAnimation_429160(object, 0x1a, 0, 0);
        record = &g_Cameras_497120[object->index];
        ShakeCamera_41ae30(record, 0x80, object->field_68, 0x5000);
        return;
    }
    object->state = 0;
    if (flags & 4) {
        if (g_Game_map_theme_g_495118 == 3) {
            MRSNDPlaySound_44c290(0xe, 0, 0, 0);
            FrogKill_408c50(object, 0xc, 0);
        } else {
            v.vx = 0;
            v.vy = 0x10000;
            v.vz = 0;
            FrogKill_408c50(object, 8, &v);
        }
    } else if (flags & 0x1000) {
        FrogKill_408c50(object, 0x17, 0);
    } else if (flags & 8) {
        v.vx = 0;
        v.vy = 0x10000;
        v.vz = 0;
        FrogKill_408c50(object, 8, &v);
        g_4985f0.m[2][2] = 0x1000;
        ((u32 *)&g_4985f0)[0] = 0x1000;
        ((u32 *)&g_4985f0)[1] = 0;
        ((u32 *)&g_4985f0)[2] = 0x1000;
        ((u32 *)&g_4985f0)[3] = 0;
        g_4985f0.t[0] = object->frame->x;
        g_4985f0.t[1] = object->frame->y;
        g_4985f0.t[2] = object->frame->z;
        e = MRCreate3DSprite_4540a0(&g_4985f0, 0x80, g_46f2d8);
        *(u16 *)((u8 *)e->field_2c + 0xc) |= 0x1000;
        *(u16 *)((u8 *)e->field_2c + 0xe) = 0xfff0;
        GameAddObjectToViewports_430fb0(e);
        if (object->field_15c == 0) {
            object->field_15c = CreateParticleEffect_404860(object, 1, 0);
        }
        MRSNDPlaySound_44c290(2, 0, 0, 0);
        if (g_Game_map_theme_g_495118 == 5 || g_Game_map_theme_g_495118 == 9) {
            n = g_part_list_count_494764;
            limb = (PTR32(u32) *)object->field_d0;
            while (n--) {
                (*limb++)[2] |= 2;
            }
        }
    } else {
        FrogKill_408c50(object, 2, 0);
    }
}
void UpdatePolyPiecePop_403a70(PARTICLE_GROUP *group);

/* FUNCTION 0x00407c60 */
void __fastcall UpdateFrogEffects_407c60(GAME_OBJECT *object)
{
    ENTRY *entry = object->field_150;
    ENTRY_DATA *data;
    s32 level;

    if (entry != 0) {
        if (object->field_0ec == 0 && (object->flags & 1) && object->state != 2 && object->state != 0x108 &&
            (object->state != 1 || (object->flags & 0x40)) && g_4950c8 != 4) {
            data = entry->data;
            if (object->state == 1 && !(object->flags & 0x4000)) {
                if (object->flags & 0x20) {
                    level = (0xf - (s32)object->field_68) * 6 / 0xf;
                } else {
                    level = (6 - (s32)object->field_68) * 6 / 6;
                }
                if (level >= 5) {
                    level = 5;
                }
                level = level > 0 ? level : 0;
            } else {
                level = 0;
            }
            data->field_04 = g_Frog_jump_shadow_offsets_46f248[level];
            data->field_00 = g_Frog_jump_shadow_textures_46f260[level];
            entry->flags &= 0xfff9;
        } else {
            entry->flags |= 6;
        }
    }
    if (object->field_2b4 != 0 && object->field_2b4->frames_left != 0) {
        UpdatePolyPiecePop_403a70(object->field_2b4);
    }
}
extern PTR32(SVECTOR) g_Map_vertices_496ff8;
/* State of a walk along the grid cells between two points. */
typedef struct GRID_WALK {
    u16 status;
    u16 field_02[12];
    s16 field_1a;
    u32 field_1c[4];
} GRID_WALK;
typedef struct GRID_POS {
    s16 x, z;
} GRID_POS;
void __fastcall GetNextGridLineIntersectionInit_43f6b0(SVECTOR *from, SVECTOR *to, GRID_WALK *walk);
GRID_POS __fastcall GetNextTileInteresectingLine_43f780(GRID_WALK *walk);

/* FUNCTION 0x00407d50 */
s32 __fastcall TestFrogHasLineOfSight_407d50(GAME_OBJECT *object, LINE_TARGET *target)
{
    SVECTOR from;
    SVECTOR to;
    GRID_WALK walk;
    GRID_POS pos;
    MAP_CELL *cell;
    MAP_POLY *poly;
    u32 n;

    from.vx = (s16)object->frame->x;
    from.vy = (s16)object->frame->y;
    from.vz = (s16)object->frame->z;
    to.vx = (s16)target->matrix->t[0];
    to.vy = (s16)target->matrix->t[1];
    to.vz = (s16)target->matrix->t[2];
    GetNextGridLineIntersectionInit_43f6b0(&from, &to, &walk);
    while (1) {
        pos = GetNextTileInteresectingLine_43f780(&walk);
        cell = GetGridStack_43f080(pos.x, pos.z);
        n = cell->count;
        if (n != 0) {
            poly = &g_48ac9c[cell->poly];
            while (n--) {
                if (g_Map_vertices_496ff8[poly->verts[0]].vy < walk.field_1a - 200 ||
                    g_Map_vertices_496ff8[poly->verts[1]].vy < walk.field_1a - 200 ||
                    g_Map_vertices_496ff8[poly->verts[2]].vy < walk.field_1a - 200) {
                    return 0;
                }
                poly++;
            }
        }
        if (walk.status == 3) {
            return 1;
        }
    }
}
void Func_447660(SVECTOR *in, VECTOR *out);
#ifdef FROGGER_PORT
extern volatile PTR32(u32) g_488720;
#else
extern u32 *volatile g_488720;
#endif
void Func_447000(VECTOR *in, VECTOR *out);

/* Map grid: each 0x48-byte cell points at a list of objects standing in it. */
typedef struct GRID_NODE {
    u32 field_00;
    u16 id;               /* +0x4 */
    u16 field_06;
    PTR32(LINE_TARGET) holder;  /* +0x8 */
    u32 field_0c;
    PTR32(struct GRID_NODE) next;  /* +0x10 */
} GRID_NODE;
typedef struct GRID_LIST {
    u32 field_00[4];
    PTR32(GRID_NODE) first;     /* +0x10 */
} GRID_LIST;
typedef struct GRID_CELL {
    u32 field_00[17];
    PTR32(GRID_LIST) list;      /* +0x44 */
} GRID_CELL;
typedef struct KIND_INFO {
    u32 flags;
    u32 field_04[4];
} KIND_INFO;
extern s32 g_496a00;
extern s16 g_496a08[3];

/* Unused names: they keep the next functions identical. */
typedef char pad_407e60_94[1];
extern s32 g_496a14;
extern s32 g_496a10;
extern s32 g_496d30;
extern PTR32(GRID_CELL) g_497024;
extern u8 g_476180[];

/* FUNCTION 0x00407e60 */
s32 __fastcall FrogGetNearestTongueTarget_407e60(GAME_OBJECT *object)
{
    GRID_NODE *node;
    POSITION_FRAME *frame;
    s32 x;
    s32 z;
    LINE_TARGET *holder;
    s32 dist;
    s32 x0;
    s32 x1;
    s32 z0;
    s32 z1;
    s32 best_dist;
    s32 gx;
    s32 gz;
    LINE_TARGET *best;
    MATRIX m;
    VECTOR v;
    SVECTOR rel;

    Func_447860((MATRIX *)object->frame, &m);
    g_488720[0] = ((u32 *)&m)[0];
    g_488720[1] = ((u32 *)&m)[1];
    g_488720[2] = ((u32 *)&m)[2];
    g_488720[3] = ((u32 *)&m)[3];
    g_488720[4] = ((u32 *)&m)[4];
    best = 0;
    if (object->field_27c & 1) {
        best_dist = 0x144000;
    } else {
        best_dist = 0x64000;
    }
    gx = (object->frame->x - g_496a08[0]) / g_496a14;
    gz = (object->frame->z - g_496a08[2]) / g_496a00;
    x0 = gx - 1;
    x0 = x0 <= 0 ? 0 : x0;
    x1 = gx + 1;
    x1 = x1 >= g_496a10 - 1 ? g_496a10 - 1 : x1;
    z1 = gz + 1;
    z1 = z1 >= g_496d30 - 1 ? g_496d30 - 1 : z1;
    z0 = gz - 1;
    z0 = z0 <= 0 ? 0 : z0;
    for (z = z0; z <= z1; z++) {
        for (x = x0; x <= x1; x++) {
                    for (node = g_497024[z * g_496a10 + x].list->first; node != 0; node = node->next) {
                        holder = node->holder;
                        if (holder != 0 && !(holder->field_00[3] & 0x400) &&
                            (((KIND_INFO *)(g_476180 + 0xc))[g_4984d8[(node->id & 0x9fff) >> 15][node->id & 0x7fff].field_00].flags & 0x10)) {
                            frame = object->frame;
                            rel.vx = (s16)holder->matrix->t[0] - (s16)frame->x;
                            rel.vy = (s16)holder->matrix->t[1] - (s16)frame->y;
                            rel.vz = (s16)holder->matrix->t[2] - (s16)frame->z;
                            Func_447660(&rel, &v);
                            Func_447000(&v, &v);
                            dist = rel.vy * rel.vy + rel.vz * rel.vz + rel.vx * rel.vx;
                            if (dist < best_dist && TestFrogHasLineOfSight_407d50(object, holder)) {
                                best = holder;
                                best_dist = dist;
                            }
                        }
                    }
        }
    }
    if (best != 0) {
        return best->field_00[2];
    }
    return 0;
}
void Func_4472c0(VECTOR *a, VECTOR *b, VECTOR *out);
extern MATRIX g_4ab630;
extern MATRIX g_4ab630;

extern VECTOR g_Frog_fixed_vectors_46f158[];
void __fastcall GetGridSquareAverageNormal_43f210(void *poly, VECTOR *out);

/* Unused names: they keep the next functions identical. */
typedef char pad_4080d0_95[1], pad_4080d0_96[1];

/* FUNCTION 0x004080d0 */
void __fastcall UpdateFrogMatrix_4080d0(GAME_OBJECT *object)
{
    u32 flags;
    u32 n;
    VECTOR up;
    SVECTOR sv;
    VECTOR fwd;
    VECTOR side;
    VECTOR third;
    VECTOR *dir;
    MATRIX *m;
    s32 scale;
    u32 k;

    flags = object->flags;
    if (flags & 4) {
        if (object->field_0ec->target != 0) {
            Func_447c70(object->field_0ec->target->matrix, (POSITION_FRAME *)object->field_10c, object->frame);
        }
    } else if (flags & 0x80) {
        m = (MATRIX *)object->frame;
        up.vx = -m->m[0][1];
        up.vy = -m->m[1][1];
        up.vz = -m->m[2][1];
        fwd.vx = m->m[0][2];
        fwd.vy = m->m[1][2];
        fwd.vz = m->m[2][2];
        Func_447000(&up, &up);
        Func_447000(&fwd, &fwd);
    } else {
        if ((flags & 0x10) && !(flags & 0x40)) {
            m = object->field_0ec->target->matrix;
            k = object->field_0c;
            sv.vx = (s16)g_Frog_fixed_vectors_46f158[k].vx;
            sv.vy = (s16)g_Frog_fixed_vectors_46f158[k].vy;
            sv.vz = (s16)g_Frog_fixed_vectors_46f158[k].vz;
            Func_447400(m, &sv, &fwd);
            dir = &fwd;
            m = (MATRIX *)object->frame;
            up.vx = -m->m[0][1];
            up.vy = -m->m[1][1];
            up.vz = -m->m[2][1];
            Func_447000(&up, &up);
        } else {
            if (!(flags & 2) && object->field_28 != 0) {
                GetGridSquareAverageNormal_43f210(PTR_OF(void *, object->field_28), &up);
                dir = &g_Frog_fixed_vectors_46f158[object->field_0c];
            } else {
                m = (MATRIX *)object->frame;
                up.vx = -m->m[0][1];
                up.vy = -m->m[1][1];
                up.vz = -m->m[2][1];
                Func_447000(&up, &up);
                dir = &g_Frog_fixed_vectors_46f158[object->field_0c];
            }
        }
        Func_4472c0(dir, &up, &side);
        Func_447000(&side, &side);
        Func_4472c0(&up, &side, &third);
        ((MATRIX *)object->frame)->m[0][0] = (s16)side.vx;
        ((MATRIX *)object->frame)->m[1][0] = (s16)side.vy;
        ((MATRIX *)object->frame)->m[2][0] = (s16)side.vz;
        ((MATRIX *)object->frame)->m[0][1] = -(s16)up.vx;
        ((MATRIX *)object->frame)->m[1][1] = -(s16)up.vy;
        ((MATRIX *)object->frame)->m[2][1] = -(s16)up.vz;
        ((MATRIX *)object->frame)->m[0][2] = (s16)third.vx;
        ((MATRIX *)object->frame)->m[1][2] = (s16)third.vy;
        ((MATRIX *)object->frame)->m[2][2] = (s16)third.vz;
    }
    flags = object->flags;
    if (flags & 0x200) {
        scale = (s32)(object->field_170 - object->field_174) / (s32)(object->field_164 - object->field_16c) +
                object->field_174;
        n = object->field_16c + 1;
        object->field_174 = scale;
        object->field_16c = n;
        if (n == object->field_164) {
            object->flags = flags & ~0x200;
            object->field_16c = object->field_168;
            object->flags = (flags & ~0x200) | 0x400;
        }
        g_4ab630.m[0][0] = (s16)scale;
        g_4ab630.m[1][1] = (s16)object->field_174;
        g_4ab630.m[2][2] = (s16)object->field_174;
        Func_447ab0(&g_4ab630, (MATRIX *)object->frame);
        return;
    }
    if (flags & 0x400) {
        scale = (0x1000 - object->field_174) / (s32)object->field_16c + object->field_174;
        n = object->field_16c - 1;
        object->field_174 = scale;
        object->field_16c = n;
        if (n == 0) {
            object->flags = flags & ~0x400;
        }
        g_4ab630.m[0][0] = (s16)scale;
        g_4ab630.m[1][1] = (s16)object->field_174;
        g_4ab630.m[2][2] = (s16)object->field_174;
        Func_447ab0(&g_4ab630, (MATRIX *)object->frame);
    }
}
void __fastcall FrogSetScaling_408440(GAME_OBJECT *object, u32 b, u32 c, u32 d);

/* FUNCTION 0x00408440 */
void __fastcall FrogSetScaling_408440(GAME_OBJECT *object, u32 b, u32 c, u32 d)
{
    object->field_164 = c;
    object->field_168 = d;
    object->field_170 = b;
    object->flags |= 0x200;
    object->field_16c = 0;
}
extern struct { s32 field_00; u32 field_04; } g_table_470f20[];
void __fastcall FrogCollectGoldFrog_4086b0(GAME_OBJECT *object, void *other);
typedef struct COLL_OBJECT {
    u32 field_00;
    u16 id;      /* +0x4 */
} COLL_OBJECT;
/* Five 0x5c-byte slots at 0x496d70. */
typedef struct GOAL_SLOT {
    u32 flags;
    u32 field_04;
    s32 owner;          /* +0x8 */
    u32 field_0c[2];
    u32 time;           /* +0x14 */
    PTR32(struct NEAR_TARGET) target;  /* +0x18 */
    u32 field_1c[16];
} GOAL_SLOT;
extern u32 g_Checkpoints_496d64;
extern u32 g_Checkpoint_last_collected_496d38;
extern GOAL_SLOT g_Checkpoint_data_496d70[5];
extern s32 g_49519c;
extern u32 g_49830c;
extern s16 g_4953e0[];
void Func_439420(u8 slot, u8 index);
void DampenMusicVolumeTemporarily_40e800(void);
void Func_435590(u8 slot, u8 index);
void Func_4357a0(u8 index);

/* FUNCTION 0x00408480 */
void __fastcall FrogCollectCheckPoint_408480(GAME_OBJECT *object, COLL_OBJECT *other)
{
    u32 kind = g_4984d8[(other->id & 0x9fff) >> 15][other->id & 0x7fff].field_00;
    s32 slot;
    u32 bit;
    GOAL_SLOT *goal;

    if (!(object->flags & 8) && object->state != 2) {
        if (kind == 0x2d) {
            FrogCollectGoldFrog_4086b0(object, other);
            return;
        }
        if (object->field_15c != 0) {
            *((u8 *)object->field_15c + 0xb) |= 1;
            object->field_15c = 0;
        }
        slot = other->id & 0x7fff;
        if (slot > 4) {
            slot -= 0xb;
        }
        bit = 1 << slot;
        if (!(g_Checkpoints_496d64 & bit)) {
            if (g_multiplayer_494760 != 0) {
                Func_439420((u8)slot, (u8)object->index);
                return;
            }
            DampenMusicVolumeTemporarily_40e800();
            g_481450 = 1;
            LiveEntityChangeVolume_42bd60(0, 0);
            g_Checkpoints_496d64 |= bit;
            g_Checkpoint_last_collected_496d38 = slot;
            goal = &g_Checkpoint_data_496d70[slot];
            goal->owner = object->index;
            goal->time = g_49519c;
            if (g_player_count_495180 == 1) {
                goal->flags |= 0x20;
            }
            AddFrogScore_411ba0(object, 9, 0);
            if (g_49830c == 0) {
                while (g_49519c != 0 && g_49519c % 30 != 0) {
                    g_49519c++;
                }
                if (g_49519c > 0xb9a) {
                    g_4953e0[slot] = 99;
                } else {
                    g_4953e0[slot] = g_49519c / 30;
                }
            }
            if (g_player_count_495180 > 1) {
                Func_435590((u8)slot, (u8)object->index);
                object->state = 4;
                object->field_68 = 0x5a;
                object->field_184 = (s32)g_Checkpoint_data_496d70[g_Checkpoint_last_collected_496d38].target;
                FrogRequestAnimation_429160(object, 9, 0, 0);
                return;
            }
            MRSNDPlaySound_44c290(9, 0, 0, g_table_470f20[g_Game_map_494768].field_00 << 7);
            FrogRequestAnimation_429160(object, 9, 0, 0);
            if (object->state != 1) {
                object->field_68 = 0;
            }
            object->state = 4;
            Func_4357a0((u8)object->index);
            SetGameMainloopMode_434c40(1);
        }
    }
}
extern u32 g_Gold_frogs_496d68;
extern u32 g_event_bits_496d34;

/* Unused names: they keep the next functions identical. */
typedef char pad_4086b0_97[1];
/* 0x24 bytes at most (the next variable is 0x496d64). Its fields are those of a slot record (0x496d70) from +4, up to
 * the matrix; FrogGetNearestCheckpoint_408b60 tests it after the five slots in the same way. */
typedef struct EXTRA_GOAL {
    u32 field_00;
    s32 owner;                  /* +0x04: a player index, or -1 */
    s16 x;                      /* +0x08 */
    s16 y;
    s16 z;
    s16 field_0e;
    u32 field_10;
    PTR32(struct NEAR_TARGET) target;  /* +0x14 */
    u32 field_18[3];
} EXTRA_GOAL;
extern EXTRA_GOAL g_496d40;
void SelectLevelCollectGoldFrog_411850(void);
void OptionsSaveSaveData_43d0e0(void);

/* FUNCTION 0x004086b0 */
void __fastcall FrogCollectGoldFrog_4086b0(GAME_OBJECT *object, void *other)
{
    if (!(g_Gold_frogs_496d68 & (1 << g_Game_map_theme_g_495118))) {
        MRSNDPlaySound_44c290(0x16, 0, 0, g_table_470f20[g_Game_map_494768].field_00 << 7);
        AddFrogScore_411ba0(object, 10, 0);
        g_Gold_frogs_496d68 |= 1 << g_Game_map_theme_g_495118;
        g_496d40.owner = g_players_498650[0].index;
        g_event_bits_496d34 |= 1 << g_Game_map_theme_g_495118;
        SelectLevelCollectGoldFrog_411850();
        OptionsSaveSaveData_43d0e0();
    }
}

typedef struct NEAR_TARGET {
    u32 field_00[6];
    MATRIX matrix;  /* +0x18 */
} NEAR_TARGET;
NEAR_TARGET *__fastcall FrogGetNearestCheckpoint_408b60(GAME_OBJECT *object);
extern u32 g_Map_light_max_r2_497a10;
extern u32 g_Map_light_min_r2_a_497a60;
extern u32 g_Cav_light_switch_48cd5c;
void __fastcall JumpFrogOnSpot_4095d0(GAME_OBJECT *object, u32 height);
void Func_439d30(u32 a, u32 b);
void __fastcall PlayMovingSound_40e770(void *e, s32 b, s32 c, s32 d);
int abs(int);

/* FUNCTION 0x00408740 */
void __fastcall FrogUpdateCroak_408740(GAME_OBJECT *object)
{
    GAME_OBJECT *other;
    s32 n;
    u32 *hit;
    GOAL_SLOT *goal;
    void *e;
    SVECTOR d;
    VECTOR v;
    MATRIX m;

    if (!(g_Game_flags_494774 & 0x400)) {
        switch (object->field_244) {
        case 0:
            if (g_475930 == 0 && (object->flags & 0x800) && object->state != 4 &&
                (g_slots_499fc0[object->field_10].buttons & object->field_14[9])) {
                DisplayHUDHelp_4144e0(object->index, 2, 0, 1);
                if (g_player_count_495180 <= 1) {
                    MRAnimEnvSingleSetPartFlags_4533b0(object->field_ac, 0xf, 1);
                    object->field_244 = 1;
                    object->field_248 = 6;
                }
                object->field_254 = g_Map_light_max_r2_497a10;
                object->field_250 = g_Map_light_min_r2_a_497a60;
                g_Cav_light_switch_48cd5c = 0;
                object->field_258 = g_Map_light_max_r2_497a10 / 6;
                MRSNDPlaySound_44c290(3, 0, 0, 0);
                other = g_players_498650;
                n = g_player_count_495180;
                while (n--) {
                    if (other != object && other->field_288 == 0 && other->field_28c == 0) {
                        Func_447860((MATRIX *)other->frame, &m);
                        d.vx = (s16)object->frame->x - (s16)other->frame->x;
                        d.vy = (s16)object->frame->y - (s16)other->frame->y;
                        d.vz = (s16)object->frame->z - (s16)other->frame->z;
                        Func_447400(&m, &d, &v);
                        if (v.vz < 0 && v.vz > -0x140 && v.vz < -0x14 - abs(v.vx) && other->state == 0) {
                            if (g_multiplayer_494760 != 0) {
                                Func_439d30(object->index, other->index);
                            } else {
                                JumpFrogOnSpot_4095d0(other, 0xc);
                                MRSNDPlaySound_44c290(0x1f, 0, 0, 0);
                            }
                        }
                    }
                    other++;
                }
            }
            break;
        case 1:
            object->field_248--;
            object->field_24c = (6 - object->field_248) * 0xa00 / 6 + 0x200;
            g_Map_light_max_r2_497a10 += object->field_258;
            g_Map_light_min_r2_a_497a60 += object->field_258;
            if (object->field_248 == 0) {
                object->field_244 = 2;
                object->field_248 = 4;
            }
            break;
        case 2:
            if (--object->field_248 == 0) {
                object->field_244 = 3;
                object->field_248 = 6;
            }
            break;
        case 3:
            object->field_248--;
            object->field_24c = object->field_248 * 0xa00 / 6 + 0x200;
            g_Map_light_max_r2_497a10 -= object->field_258;
            g_Map_light_min_r2_a_497a60 -= object->field_258;
            if (object->field_248 == 0) {
                object->field_244 = 0;
                g_Map_light_max_r2_497a10 = object->field_254;
                g_Map_light_min_r2_a_497a60 = object->field_250;
                g_Cav_light_switch_48cd5c = 1;
                if (g_player_count_495180 <= 1) {
                    MRAnimEnvSingleClearPartFlags_453430(object->field_ac, 0xf, 1);
                }
                hit = (u32 *)FrogGetNearestCheckpoint_408b60(object);
                if (hit != 0) {
                    if (g_4984d8[(*(u16 *)&hit[1] & 0x9fff) >> 15][*(u16 *)&hit[1] & 0x7fff].field_00 == 0x2d) {
                        e = PTR_OF(void *, hit[2]);
                        if (e != 0) {
                            PlayMovingSound_40e770(e, 0x12, -1, -1);
                        }
                    } else {
                        goal = &g_Checkpoint_data_496d70[*(u16 *)&hit[0xe]];
                        goal->field_1c[1] = 1;
                        goal->field_1c[2] = 6;
                        e = PTR_OF(void *, hit[2]);
                        if (e != 0) {
                            PlayMovingSound_40e770(e, 0x10, -1, -1);
                        }
                    }
                }
            }
            break;
        }
    }
    object->field_25c[0] = (s16)object->field_24c;
    object->field_25c[4] = (s16)object->field_24c;
    object->field_25c[8] = (s16)object->field_24c;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_408b60_98[1], pad_408b60_99[1], pad_408b60_100[1], pad_408b60_101[1], pad_408b60_102[1];

/* FUNCTION 0x00408b60 */
NEAR_TARGET *__fastcall FrogGetNearestCheckpoint_408b60(GAME_OBJECT *object)
{
    NEAR_TARGET *best = 0;
    u32 i;
    NEAR_TARGET *target;
    VECTOR d;
    MATRIX *m;
    s32 dist;
    s32 best_dist = 0x1000000;
    s32 dist2;

    for (i = 0; i < 5; i++) {
        if (g_Checkpoint_data_496d70[i].owner == -1 && (target = g_Checkpoint_data_496d70[i].target) != 0) {
            m = &target->matrix;
            ((s32 *)&d)[0] = m->t[0] - object->frame->x;
            ((s32 *)&d)[1] = m->t[1] - object->frame->y;
            ((s32 *)&d)[2] = m->t[2] - object->frame->z;
            dist = ((s32 *)&d)[0] * ((s32 *)&d)[0] + ((s32 *)&d)[1] * ((s32 *)&d)[1] + ((s32 *)&d)[2] * ((s32 *)&d)[2];
            if (dist < best_dist) {
                best = target;
                best_dist = dist;
            }
        }
    }
    if (g_496d40.target != 0 && g_496d40.owner == -1) {
        ((s32 *)&d)[0] = g_496d40.x - object->frame->x;
        ((s32 *)&d)[1] = g_496d40.y - object->frame->y;
        ((s32 *)&d)[2] = g_496d40.z - object->frame->z;
        dist2 = ((s32 *)&d)[0] * ((s32 *)&d)[0] + ((s32 *)&d)[1] * ((s32 *)&d)[1] + ((s32 *)&d)[2] * ((s32 *)&d)[2];
        if (dist2 < best_dist) {
            best = g_496d40.target;
            best_dist = dist2;
        }
    }
    return best;
    /* needs a readable rewrite: the deltas go through a cast, which keeps them in memory */
}
MODEL_INSTANCE *MRCreatePgen_44fb80(void *model, POSITION_FRAME *frame, int flags, s16 *position);
void __fastcall SetFrogScaleColours_409290(GAME_OBJECT *object, int red, int green, int blue);

extern u32 g_475934;
extern u32 g_47593c;
extern char g_475eb0[];
extern u32 g_475f90[];
void __fastcall FrogStartPolyPiecePop_4096b0(GAME_OBJECT *object);

/* FUNCTION 0x00408c50 */
void __fastcall FrogKill_408c50(GAME_OBJECT *object, s32 state, VECTOR *v)
{
    MODEL_INSTANCE *e;
    SVECTOR offset;

    if (g_multiplayer_494760 != 0 && object != g_current_object_4991a0) {
        return;
    }
    if (object->field_15c != 0 && (object->field_160 & 0x100)) {
        *((u8 *)object->field_15c + 0xb) |= 1;
        object->field_15c = 0;
    }
    if (object->state == 2 || object->state == 4 || g_475934 != 0 || (object->flags & 8) ||
        object->state == 2) {
        return;
    }
    if (g_multiplayer_494760 != 0) {
        Func_438740(object, 2, state);
        if (object->field_28c != 0) {
            GAME_OBJECT *other = object->field_28c;

            Func_439930(object, other);
        }
        Func_43a360(object->index);
    }
    if (object->field_288 != 0) {
        object->field_288->field_28c = 0;
        object->field_288 = 0;
    }
    if (object->field_28c != 0) {
        object->field_28c->field_288 = 0;
        object->field_28c = 0;
    }
    object->flags &= ~0x800;
    g_Cameras_497120[object->index].field_00[2] = 4;
    if (g_player_count_495180 == 1) {
        if (g_47593c == 0) {
            if (object->field_140 > 0) {
                (object->field_140)--;
            }
            if (object->field_140 == 0) {
                object->field_130[0xb6] |= 0x20;
            }
        }
        if (object->field_140 == 0) {
            object->flags &= ~1;
        }
    }
    object->flags |= 8;
    if (state != -1) {
        FrogRequestAnimation_429160(object, state, 0, 0);
        object->field_240 = state;
    }
    if (object->field_2b4 != 0) {
        FrogStartPolyPiecePop_4096b0(object);
        if (g_495124 & 1) {
            e = MRCreatePgen_44fb80(g_475eb0, PTR_OF(POSITION_FRAME *, object->field_2b4->field_0c[2]), 0x80, 0);
            *(u32 *)((u8 *)e->field_2c + 0x30) = g_475f90[g_498620[object->index * 3]];
            GameAddObjectToViewports_430fb0(e);
        }
    } else {
        if (g_495124 & 1) {
            e = MRCreatePgen_44fb80(g_475eb0, object->frame, 0x80, 0);
            *(u32 *)((u8 *)e->field_2c + 0x30) = g_475f90[g_498620[object->index * 3]];
            GameAddObjectToViewports_430fb0(e);
        }
    }
    if (v != 0) {
        object->field_70 = v->vx;
        object->field_74 = v->vy;
        object->field_78 = v->vz;
    } else if (object->state != 1 || !(object->flags & 0x40)) {
        object->field_70 = 0;
        object->field_74 = 0;
        object->field_78 = 0;
    }
    if (g_Game_map_theme_g_495118 == 10 && (state == 8 || state == 0xc)) {
        if (object->field_15c == 0) {
            offset.vx = 0;
            offset.vy = -0x50;
            offset.vz = 0x28;
            object->field_15c = CreateParticleEffect_404860(object, 2, &offset.vx);
        }
        SetFrogScaleColours_409290(object, 0x18, 0, 0);
        FrogRequestAnimation_429160(object, 8, 0, 0);
    }
}

/* FUNCTION 0x00408f10 */
void __fastcall FrogModeControlJumping_408f10(GAME_OBJECT *object)
{
    u32 dir;
    INDEX_RECORD *record;
    unsigned __int64 buttons;
    u32 *map;
    LINKED_ITEM *item;

    if (!(g_Game_flags_494774 & 0x400)) {
        dir = 0x80;
        record = (INDEX_RECORD *)&g_Cameras_497120[object->index];
        buttons = g_slots_499fc0[object->field_10].buttons;
        map = object->field_14;
        if (map[0] & buttons) {
            dir = 0;
        } else if (map[1] & buttons) {
            dir = 1;
        } else if (map[2] & buttons) {
            dir = 2;
        } else if (map[3] & buttons) {
            dir = 3;
        } else if (map[7] & buttons) {
            dir = 8;
        }
        if ((map[6] & buttons) && object->field_154 != 0 && (object->field_154->flags & 6)) {
            object->field_0c0 = 0;
            item = PTR_OF(LINKED_ITEM *, FrogGetNearestTongueTarget_407e60(object));
            if (item != 0) {
                StartTongue_4036d0(object->field_154, item);
            } else {
                StartTongue_4036d0(object->field_154, 0);
            }
            DisplayHUDHelp_4144e0(object->index, 1, 0, 1);
            MRSNDPlaySound_44c290(0x14, 0, 0, 0);
        }
        if (dir != 0x80) {
            if (dir != 8) {
                if (object->flags & 4) {
                    dir -= object->field_100;
                } else {
                    dir = (dir - record->field_f4) & 3;
                }
            }
            if (object->field_c8 < 1) {
                object->field_c4[object->field_c8] = dir;
                object->field_c8++;
            }
        }
    }
}

/* 0x24-byte entries at 0x471110, indexed by g_Game_map_494768. */
typedef struct LEVEL_ENTRY {
    u32 flags;
    u32 field_04[8];
} LEVEL_ENTRY;
extern LEVEL_ENTRY g_Map_library_471110[];
extern s16 g_Fade_top_left_pos_496988[3];
extern s16 g_Fade_bottom_right_pos_a_496908[3];

/* Unused names: they keep the next functions identical. */
typedef char pad_4090b0_103[1], pad_4090b0_104[1], pad_4090b0_105[1], pad_4090b0_106[1], pad_4090b0_107[1], pad_4090b0_108[1], pad_4090b0_109[1], pad_4090b0_110[1], pad_4090b0_111[1], pad_4090b0_112[1], pad_4090b0_113[1], pad_4090b0_114[1], pad_4090b0_115[1], pad_4090b0_116[1], pad_4090b0_117[1];

/* FUNCTION 0x004090b0 */
void __fastcall UpdateFrogBaseColour_4090b0(GAME_OBJECT *object)
{
    u32 n;
    s32 v;
    PTR32(PART) *parts;
    u32 i;
    s32 level;
    s32 dx;
    s32 dz;
    PART_LIST *list;
    POSITION_FRAME *frame;
    PART *part;
    s32 h;
    s32 r;
    s32 g;
    s32 b;
    s32 color;

    if (!(g_Map_library_471110[g_Game_map_494768].flags & 1)) {
        dx = 0;
        dz = 0;
        frame = object->frame;
        v = frame->x;
        if (v < g_Fade_top_left_pos_496988[0]) {
            dx = g_Fade_top_left_pos_496988[0] - v;
        } else if (v > g_Fade_bottom_right_pos_a_496908[0]) {
            dx = v - g_Fade_bottom_right_pos_a_496908[0];
        }
        v = frame->z;
        if (v < g_Fade_bottom_right_pos_a_496908[2]) {
            dz = g_Fade_bottom_right_pos_a_496908[2] - v;
        } else if (v > g_Fade_top_left_pos_496988[2]) {
            dz = v - g_Fade_top_left_pos_496988[2];
        }
        level = 0x80 - ((u32)(dx + dz) >> 1);
        level = level <= 0 ? 0 : level;
        color = level * 0x10000 + level * 0x100 + level;
        for (i = 0; i < g_part_list_count_494764; i++) {
            list = object->part_lists[i];
            if (list != 0) {
                parts = list->parts;
                n = list->count;
                while (n--) {
                    part = *parts++;
                    part->field_1e |= 2;
                    part->field_10 = color;
                }
            }
        }
    }
    if (object->state == 2 && object->field_240 == 8) {
        h = object->frame->y - object->field_4c;
        if (g_Game_map_theme_g_495118 == 7) {
            r = -(h * 0x10) >> 9;
            if (r <= 0) {
                r = 0;
            }
            g = (h * 0x20 >> 9) + 0x80;
            if (g <= 0) {
                g = 0;
            }
            b = (-(h * 0x20) >> 9) + 0x20;
            if (b <= 0) {
                b = 0;
            }
        } else {
            r = -(h * 0x10) >> 9;
            if (r <= 0) {
                r = 0;
            }
            b = -(h * 0x20) >> 9;
            g = b + 0x40;
            if (g <= 0) {
                g = 0;
            }
            b += 0xc0;
            if (b <= 0) {
                b = 0;
            }
        }
        for (i = 0; i < g_part_list_count_494764; i++) {
            list = object->part_lists[i];
            if (list != 0) {
                parts = list->parts;
                n = list->count;
                while (n--) {
                    part = *parts++;
                    part->field_1e |= 3;
                    ((u8 *)&part->field_14)[0] = 0x20;
                    ((u8 *)&part->field_14)[1] = 0x40;
                    ((u8 *)&part->field_14)[2] = 0x40;
                    ((u8 *)&part->field_10)[0] = r;
                    ((u8 *)&part->field_10)[1] = g;
                    ((u8 *)&part->field_10)[2] = b;
                }
            }
        }
    }
}

/* FUNCTION 0x00409290 */
void __fastcall SetFrogScaleColours_409290(GAME_OBJECT *object, int red, int green, int blue)
{
    PART_LIST *list;
    PART *part;
    u32 n;
    u32 i;
    PTR32(PART) *parts;
    s32 color = (blue * 0x100 + green) * 0x100 + red;

    for (i = 0; i < g_part_list_count_494764; i++) {
        list = object->part_lists[i];
        if (list != 0) {
            parts = list->parts;
            n = list->count;
            while (n--) {
                part = *parts++;
                part->field_1e |= 3;
                part->field_14 = color;
                part->field_10 = color;
            }
        }
    }
}

extern u8 g_494770;
extern s32 g_495188;
extern s32 g_Game_map_timer_speed_495190;

/* FUNCTION 0x00409300 */
void __fastcall UpdateFrogPowerUps_409300(GAME_OBJECT *object)
{
    if (object->field_27c & 4) {
        if (object->field_280 != 0) {
            object->field_280--;
        } else {
            object->field_27c &= ~4;
        }
    }
    if (object->field_27c & 1) {
        if (object->field_282 != 0) {
            object->field_282--;
        } else {
            object->field_27c &= ~1;
        }
    }
    if (object->field_27c & 2) {
        if (object->field_284 != 0) {
            object->field_284--;
        } else {
            object->field_27c &= ~2;
        }
    }
    if (object->field_27c & 8) {
        if (g_494770 & 1) {
            if (g_495188 <= 0x10000) {
                g_495188 += 0xccc;
            } else {
                g_494770 &= ~1;
                g_494770 |= 2;
                g_495188 = 0;
            }
        } else if (g_495188 >= -0x10000) {
            g_495188 -= 0xccc;
        } else {
            g_494770 &= ~2;
            g_494770 |= 1;
        }
        g_Game_map_timer_speed_495190 += g_495188;
        if (g_Game_map_timer_speed_495190 < 0x10000) {
            g_Game_map_timer_speed_495190 = 0x10000;
            object->field_27c &= ~8;
        }
    }
}

/* FUNCTION 0x00409430 */
void __fastcall UpdateFrogStackMaster_409430(GAME_OBJECT *object, GAME_OBJECT *other)
{
    GAME_OBJECT *held = object->field_288;
    s32 r;
    SVECTOR sv;
    VECTOR v;
    MAP_CELL *cell;

    r = (8 - other->field_2b0) * 0x1000;
    r = (((Func_446f00(r / 8) * 5 + 0x5000) * 10) >> 13) + 0x32;
    sv.vx = 0;
    sv.vz = 0;
    sv.vy = -r;
    Func_447400((MATRIX *)object->frame, &sv, &v);
    held->frame->x = object->frame->x + v.vx;
    held->frame->y = object->frame->y + v.vy;
    held->frame->z = object->frame->z + v.vz;
    held->field_30 = held->frame->x << 16;
    held->field_34 = held->frame->y << 16;
    held->field_38 = held->frame->z << 16;
    if (g_multiplayer_494760 == 0) {
        Func_447c70(held->field_290, object->frame, held->frame);
        held->field_20 = object->field_20;
        held->field_24 = object->field_24;
        held->field_28 = object->field_28;
        held->field_40 = object->field_40;
        held->field_44 = object->field_44;
        held->field_48 = object->field_48;
        held->field_70 = object->field_70;
        held->field_74 = object->field_74;
        held->field_78 = object->field_78;
        return;
    }
    held->field_20 = (held->frame->x - g_origin_x_48aca4) >> 8;
    held->field_24 = (held->frame->z - g_origin_z_48aca0) >> 8;
    cell = GetGridStack_43f080(held->field_20, held->field_24);
    held->field_28 = (s32)ADDR32(&g_48ac9c[cell->poly + cell->count - 1]);
}

/* FUNCTION 0x004095d0 */
void __fastcall JumpFrogOnSpot_4095d0(GAME_OBJECT *frog, u32 height)
{
    MODEL_GRID *entry;

    frog->field_68 = height;
    frog->flags |= 0x4000;
    frog->state = 1;
    if (frog->flags & 4) {
        frog->flags |= 0x12;
        frog->field_70 = 0;
        frog->field_78 = 0;
        frog->field_74 = -((s32)((height + 1) << 20) >> 1);
        frog->field_2c = frog->frame->y;
        entry = g_497028[*(u16 *)frog->field_0ec];
        frog->field_80 = (s16)frog->field_104 * 0x100 + entry->x + 0x80;
        frog->field_84 = (s16)frog->field_108 * 0x100 + entry->z + 0x80;
        return;
    }
    frog->flags |= 0x40;
    frog->field_70 = 0;
    frog->field_78 = 0;
    frog->field_74 = -((s32)((height + 1) << 20) >> 1);
    frog->field_2c = frog->frame->y;
    frog->field_80 = (s16)frog->field_20 * 0x100 + (s16)g_origin_x_48aca4 + 0x80;
    frog->field_84 = (s16)frog->field_24 * 0x100 + (s16)g_origin_z_48aca0 + 0x80;
}

typedef struct SPRITE_PART {
    u32 field_00[2];
    u16 field_08;
    u16 flags;   /* 0x0a */
} SPRITE_PART;

typedef struct SPRAY_SRC {
    u32 field_00[8];
    SVECTOR offset;   /* 0x20 */
    u32 field_28[4];
} SPRAY_SRC;

typedef struct SPRAY_OUT {
    s32 pos[3];
    s32 field_0c;
    s32 dir[3];
    s32 field_1c;
} SPRAY_OUT;

typedef struct SPRAY {
    u32 field_00;
    s32 count;          /* 0x04 */
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    PTR32(MATRIX) matrix;     /* 0x14 */
    u32 field_18;
    u16 field_1c;
    u16 field_1e;
    u32 field_20;
    u16 field_24;
    u16 field_26;
    PTR32(SPRAY_SRC) src;     /* 0x28 */
    PTR32(SPRAY_OUT) out;     /* 0x2c */
} SPRAY;

/* FUNCTION 0x004096b0 */
void __fastcall FrogStartPolyPiecePop_4096b0(GAME_OBJECT *frog)
{
    SPRAY *spray;
    s32 n;
    SPRAY_SRC *src;
    SPRAY_OUT *out;
    VECTOR v;

    ((PTR32(SPRITE_PART) *)((PTR32(void) *)frog->field_ac)[8])[0]->flags |= 0x40;
    ((SPRAY *)frog->field_2b4)->field_08 = 0x20;
    ((SPRAY *)frog->field_2b4)->field_0c = 0x20;
    ((SPRAY *)frog->field_2b4)->field_10 = 2;
    ((SPRAY *)frog->field_2b4)->field_18 = 0;
    ((SPRAY *)frog->field_2b4)->field_1c = 0;
    ((SPRAY *)frog->field_2b4)->field_20 = 0;
    ((SPRAY *)frog->field_2b4)->field_24 = 0;
    spray = (SPRAY *)frog->field_2b4;
    n = spray->count;
    src = spray->src;
    out = spray->out;
    (*(PTR32(u32) *)&g_488720)[0] = ((u32 *)spray->matrix)[0];
    (*(PTR32(u32) *)&g_488720)[1] = ((u32 *)((SPRAY *)frog->field_2b4)->matrix)[1];
    (*(PTR32(u32) *)&g_488720)[2] = ((u32 *)((SPRAY *)frog->field_2b4)->matrix)[2];
    (*(PTR32(u32) *)&g_488720)[3] = ((u32 *)((SPRAY *)frog->field_2b4)->matrix)[3];
    (*(PTR32(u32) *)&g_488720)[4] = ((u32 *)((SPRAY *)frog->field_2b4)->matrix)[4];
    for (; n--; src++, out++) {
        Func_447660(&src->offset, &v);
        out->pos[0] = (v.vx + ((SPRAY *)frog->field_2b4)->matrix->t[0]) << 16;
        out->pos[1] = (v.vy + ((SPRAY *)frog->field_2b4)->matrix->t[1]) << 16;
        out->pos[2] = (v.vz + ((SPRAY *)frog->field_2b4)->matrix->t[2]) << 16;
        v.vy -= 0x80;
        Func_447000(&v, &v);
        out->dir[0] = v.vx << 10;
        out->dir[1] = v.vy << 10;
        out->dir[2] = v.vz << 10;
    }
}

/* Sets flag 0x40 in one sprite part of each player's model: part 0 with two or more players, part 1 with one. */
/* FUNCTION 0x00409840 */
void RemoveAllFrogsFromDisplay_409840(void)
{
    GAME_OBJECT *frog = g_players_498650;
    s32 n = g_player_count_495180;

    while (n--) {
        if (g_player_count_495180 > 1)
            ((PTR32(SPRITE_PART) *)((PTR32(void) *)frog->field_ac)[8])[0]->flags |= 0x40;
        else
            ((PTR32(SPRITE_PART) *)((PTR32(void) *)frog->field_ac)[8])[1]->flags |= 0x40;
        frog++;
    }
}
s16 *CheckCoordsInZoneRegion_42eea0(s32 x, s32 z, s16 *grid);
s16 *CheckCoordsInZone_42eed0(s32 x, s32 z, void *area);
s32 CheckCoordsInZones_42ef60(s32 x, s32 z, s32 a, s32 *id, PTR32(s16) *grid);

/* FUNCTION 0x00409890 */
void __fastcall UpdateFrogCameraZone_409890(GAME_OBJECT *ref)
{
    if (!(ref->flags & 0x100000)) {
        if (ref->field_e4 != 0) {
            if (ref->field_e8 != NULL && CheckCoordsInZoneRegion_42eea0(ref->field_20, ref->field_24, ref->field_e8) != NULL)
                return;
            ref->field_e8 = CheckCoordsInZone_42eed0(ref->field_20, ref->field_24, PTR_OF(void *, ref->field_e4));
            if (ref->field_e8 != NULL)
                return;
        }
        CheckCoordsInZones_42ef60(ref->field_20, ref->field_24, 0, &ref->field_e4, &ref->field_e8);
    }
}

typedef struct SOUND_SLOT {
    u32 field_00[6];
    s32 handle;   /* 0x18 */
    s32 id;       /* 0x1c */
} SOUND_SLOT;

void __fastcall FrogKillLoopingSound_409940(SOUND_SLOT *slot);

/* Gives the slot a sound: when it had another id, that sound is let go first. */
/* FUNCTION 0x00409910 */
void __fastcall FrogPlayLoopingSound_409910(SOUND_SLOT *slot, s32 id)
{
    if (slot->id != id) {
        if (slot->handle != -1)
            FrogKillLoopingSound_409940(slot);
        slot->handle = -1;
        slot->id = id;
    }
}

void MRSNDKillSound_44c6c0(s32 handle);

/* Lets go of the sound in the slot, if there is one, and empties the slot. */
/* FUNCTION 0x00409940 */
void __fastcall FrogKillLoopingSound_409940(SOUND_SLOT *slot)
{
    if (slot->handle != -1)
        MRSNDKillSound_44c6c0(slot->handle);
    slot->handle = -1;
    slot->id = -1;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_409970_118[1];

/* FUNCTION 0x00409970 */
void __fastcall FROG_FALL_409970(GAME_OBJECT *frog)
{
    MATRIX m;

    if (frog->state != 2) {
        if (frog->field_0ec != NULL) {
            ProjectMatrixOntoWorldXZ_427bc0(*(PTR32(void) *)(*(PTR32(u8) *)((u8 *)frog->field_0ec + 8) + 0x10), &m);
            Func_4478f0((u8 *)&g_Cameras_497120[frog->index] + 0x54, &m);
            frog->field_0ec = NULL;
        }
        frog->state = 1;
        frog->field_68 = 0xffff;
        frog->flags &= 0xfffebe09;
        frog->field_70 = 0;
        frog->field_74 = 0;
        frog->field_78 = 0;
        FrogRequestAnimation_429160(frog, 0xb, 0, 0);
    }
}

/* FUNCTION 0x00409a00 */
void __fastcall Func_409a00(GAME_OBJECT *frog, s32 reason)
{
    GAME_OBJECT *p;
    MODEL_INSTANCE *e;
    SVECTOR offset;

    if (frog->field_15c != NULL && (frog->field_160 & 0x100)) {
        *((u8 *)frog->field_15c + 0xb) |= 1;
        frog->field_15c = NULL;
    }
    if (frog->state == 9)
        return;
    if (g_475934 != 0)
        return;
    for (p = frog; p->field_288 != NULL; p = p->field_288) {
        if (g_current_object_4991a0 == p->field_288) {
            g_current_object_4991a0->field_2c4 = 1;
            g_current_object_4991a0->field_2c0 = reason;
            g_current_object_4991a0->field_2c8 = 0xc;
            g_current_object_4991a0->field_2cc = p;
            g_current_object_4991a0->field_2d0 = 0;
            break;
        }
    }
    for (p = frog; p->field_28c != NULL; p = p->field_28c) {
        if (g_current_object_4991a0 == p->field_28c) {
            g_current_object_4991a0->field_2c4 = 1;
            g_current_object_4991a0->field_2c0 = reason;
            g_current_object_4991a0->field_2c8 = 0xc;
            g_current_object_4991a0->field_2cc = 0;
            g_current_object_4991a0->field_2d0 = p;
            break;
        }
    }
    Func_43a360(frog->index);
    if (frog->field_288 != NULL) {
        frog->field_288->field_28c = NULL;
        frog->field_288 = NULL;
    }
    if (frog->field_28c != NULL) {
        frog->field_28c->field_288 = NULL;
        frog->field_28c = NULL;
    }
    if (frog->field_2b4 != NULL) {
        FrogStartPolyPiecePop_4096b0(frog);
        if (g_495124 & 1) {
            e = MRCreatePgen_44fb80(g_475eb0, (POSITION_FRAME *)((SPRAY *)frog->field_2b4)->matrix, 0x80, NULL);
            *(u32 *)((u8 *)e->field_2c + 0x30) = g_475f90[g_498620[frog->index * 3]];
            GameAddObjectToViewports_430fb0(e);
        }
    } else {
        if (g_495124 & 1) {
            e = MRCreatePgen_44fb80(g_475eb0, frog->frame, 0x80, NULL);
            *(u32 *)((u8 *)e->field_2c + 0x30) = g_475f90[g_498620[frog->index * 3]];
            GameAddObjectToViewports_430fb0(e);
        }
    }
    frog->field_70 = 0;
    frog->field_74 = 0;
    frog->field_78 = 0;
    if (g_Game_map_theme_g_495118 == 10 && (reason == 8 || reason == 0xc)) {
        if (frog->field_15c == NULL) {
            offset.vx = 0;
            offset.vy = -0x50;
            offset.vz = 0x28;
            frog->field_15c = CreateParticleEffect_404860(frog, 2, (s16 *)&offset);
        }
        SetFrogScaleColours_409290(frog, 0x18, 0, 0);
        FrogRequestAnimation_429160(frog, 8, 0, 0);
    }
}

/* FUNCTION 0x00409c90 */
void __fastcall Func_409c90(GAME_OBJECT *frog)
{
    FrogInitialiseAnimation_4290e0(frog, 0xe, 0);
    if (frog->field_158 != NULL) {
        *(u16 *)((u8 *)frog->field_158 + 8) |= 0x80;
        *(u32 *)(*(PTR32(u8) *)((u8 *)frog->field_158 + 0xc) + 8) = 0;
    }
    if (frog->field_154 != NULL)
        ResetTongue_403710(frog->field_154);
    if (frog->field_288 != NULL) {
        frog->field_288->field_28c = NULL;
        frog->field_288 = NULL;
    }
    if (frog->field_28c != NULL) {
        frog->field_28c->field_288 = NULL;
        frog->field_28c = NULL;
    }
    Func_43a360(frog->index);
    *(u16 *)(*((PTR32(u8) *)((PTR32(u8) *)frog->field_ac)[8]) + 10) &= ~0x40;
    if (frog->field_2b4 != NULL)
        *(u32 *)((u8 *)frog->field_2b4 + 8) = 0;
    FrogInitCustomAmbient_404e30(frog);
    if (frog->field_15c != NULL && (frog->field_160 & 0x200)) {
        *((u8 *)frog->field_15c + 0xb) |= 1;
        frog->field_15c = NULL;
    }
    frog->field_2bc = frog->state;
    frog->field_2c4 = 0;
    frog->field_2c8 = 0;
    frog->field_2cc = 0;
    frog->field_2d0 = 0;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_409d90_119[1], pad_409d90_120[1], pad_409d90_121[1];

/* FUNCTION 0x00409d90 */
void Func_409d90(GAME_OBJECT *frog, u32 dir, u32 how, s32 dist, s32 height)
{
    u32 old_dir;
    MODEL_GRID *model;
    s32 z;
    s32 landed;
    s32 dx;
    s32 a;
    s32 y;
    s32 old_x;
    s32 gx;
    s32 limit;
    s32 cur;
    s32 h;
    COLL_ENTRY *entry;
    s32 b;
    s32 n;
    MAP_CELL *pc;
    s32 x;
    u16 id;
    PLAYER_MOVE *player;
    MAP_OBJ *obj;
    u32 new_dir;
    s32 cell;
    s32 dz;
    MAP_POLY *p;
    u32 flags;
    u32 f;
    s32 gz;
    GAME_OBJECT *other;
    s32 old_z;
    s16 *box;
    s32 vy;
    SVECTOR sv;
    u32 bits;
    VECTOR v;

    player = (PLAYER_MOVE *)&g_Cameras_497120[frog->index];
    dx = 0;
    landed = 0;
    h = 0;
    dz = 0;
    old_x = frog->field_104;
    old_z = frog->field_108;
    old_dir = frog->field_0c;
    obj = (MAP_OBJ *)frog->field_0ec;
    if (how & 1)
        limit = 0x1c0;
    else if (how & 2)
        limit = 0x7fff;
    else if (frog->field_28 != 0 && (*PTR_OF(u32 *, frog->field_28) & 0x200))
        limit = 0xff;
    else
        limit = 200;
    new_dir = player->dir_map[dir & 3];
    flags = frog->flags;
    if (flags & 4) {
        if (frog->field_0ec == NULL || ((MAP_OBJ *)frog->field_0ec)->holder == NULL) {
            frog->field_0ec = NULL;
            frog->flags = flags & ~4;
            goto ground;
        }
        model = (MODEL_GRID *)g_497028[obj->model];
        id = obj->id;
        entry = &g_4984d8[(id & 0x9fff) >> 15][id & 0x7fff];
        flags &= ~4;
        frog->flags = flags;
        if (entry->flags & 4) {
            frog->field_80 = (s16)((player->dirs[dir].vx * dist) >> 4) + (s16)frog->frame->x;
            frog->field_82 = (s16)((player->dirs[dir].vy * dist) >> 4) + (s16)frog->frame->y;
            frog->field_84 = (s16)((player->dirs[dir].vz * dist) >> 4) + (s16)frog->frame->z;
            frog->field_0c = player->dir_map[dir];
            x = (frog->field_80 - g_origin_x_48aca4) >> 8;
            z = (frog->field_84 - g_origin_z_48aca0) >> 8;
            goto check;
        }
        new_dir = (frog->field_100 + dir) & 3;
        old_dir = frog->field_0c;
        frog->field_0c = new_dir;
        switch (new_dir) {
        case 0:
            dx = 0;
            dz = 1;
            break;
        case 1:
            dx = 1;
            dz = 0;
            break;
        case 2:
            dx = 0;
            dz = -1;
            break;
        case 3:
            dx = -1;
            dz = 0;
            break;
        }
        frog->field_70 = dist * dx << 24;
        frog->field_74 = 0;
        frog->field_78 = dist * dx << 24;
        gx = frog->field_104 + dist * dx;
        frog->field_104 = gx;
        gz = frog->field_108 + dist * dz;
        frog->field_108 = gz;
        box = (s16 *)model->grid;
        if (gx >= 0 && gx < model->width && gz >= 0 && gz < model->depth) {
            cell = (gz * model->width + gx) * 2;
            bits = *(u16 *)(*(PTR32(u8) *)(box + 2) + cell);
            switch (*(u16 *)box) {
            case 0:
                h = box[1];
                break;
            case 1:
                h = *(s16 *)(*(PTR32(u8) *)(box + 4) + cell);
                break;
            }
            if (bits & 1) {
                flags |= 0x12;
                frog->flags = flags;
                frog->field_80 = model->x + (s16)gx * 0x100 + 0x80;
                frog->field_82 = h;
                frog->field_84 = model->z + (s16)gz * 0x100 + 0x80;
                landed = 1;
                goto after;
            }
            if (bits & 0x4000)
                goto off_model;
            goto blocked;
        }
        h = box[1];
off_model:
        flags &= ~2;
        frog->flags = flags;
        flags |= 0x10;
        frog->flags = flags;
        new_dir = player->dir_map[dir & 3];
        switch (new_dir) {
        case 0:
            dx = 0;
            dz = 1;
            break;
        case 1:
            dx = 1;
            dz = 0;
            break;
        case 2:
            dx = 0;
            dz = -1;
            break;
        case 3:
            dx = -1;
            dz = 0;
            break;
        }
        x = dist * dx + frog->field_20;
        z = dist * dz + frog->field_24;
check:
        frog->field_12c = (u32)frog->field_0ec;
        pc = GetGridStack_43f080(x, z);
        n = pc->count;
        if (n != 0) {
            p = &g_48ac9c[pc->poly];
            while (n--) {
                if (!(p->field_00 & 1))
                    goto blocked;
                y = GetGridSquareHeight_43f1c0(p);
                cur = frog->frame->y;
                if (((cur >= y && cur - y <= limit) || (cur <= y && y - cur <= 0x100)) && !(p->field_00 & 8)) {
                    frog->flags |= 0x40;
                    goto store;
                }
                p++;
            }
        }
        frog->field_20 = x;
        frog->flags |= 0x10;
        frog->field_24 = z;
        frog->field_28 = 0;
        frog->flags &= ~0x42;
        if (entry->flags & 4) {
            ProjectMatrixOntoWorldXZ_427bc0(HOLDER_MATRIX(frog->field_0ec), &g_4ab600);
            Func_4478f0(&player->field_00[21], &g_4ab600);
            frog->field_0ec = NULL;
            frog->flags &= ~0x10;
        } else {
            frog->field_80 = model->x + (s16)frog->field_104 * 0x100 + 0x80;
            frog->field_82 = h;
            frog->field_84 = model->z + (s16)frog->field_108 * 0x100 + 0x80;
        }
        landed = 1;
        goto after;
blocked:
        FrogRequestAnimation_429160(frog, 0xd, 0, 0);
        frog->field_104 = old_x;
        frog->field_108 = old_z;
        f = frog->flags;
        frog->field_70 = 0;
        frog->field_74 = 0;
        frog->field_78 = 0;
        frog->flags = f & ~0x10;
        frog->flags = (f & ~0x10) | 4;
        a = Func_446f00(frog->field_0c << 10);
        b = Func_446ee0(frog->field_0c << 10);
        ((MATRIX *)frog->field_10c)->m[0][0] = a;
        ((MATRIX *)frog->field_10c)->m[1][1] = 0x1000;
        ((MATRIX *)frog->field_10c)->m[0][1] = 0;
        ((MATRIX *)frog->field_10c)->m[0][2] = b;
        ((MATRIX *)frog->field_10c)->m[1][0] = 0;
        ((MATRIX *)frog->field_10c)->m[1][2] = 0;
        ((MATRIX *)frog->field_10c)->m[2][0] = -b;
        ((MATRIX *)frog->field_10c)->m[2][1] = 0;
        ((MATRIX *)frog->field_10c)->m[2][2] = a;
        goto after;
    }
ground:
    frog->field_0ec = NULL;
    switch (new_dir) {
    case 0:
        dx = 0;
        dz = 1;
        break;
    case 1:
        dx = 1;
        dz = 0;
        break;
    case 2:
        dx = 0;
        dz = -1;
        break;
    case 3:
        dx = -1;
        dz = 0;
        break;
    }
    x = dist * dx + frog->field_20;
    z = dist * dz + frog->field_24;
    n = dist;
    while (n-- && (x < 0 || x >= g_48acb4 || z < 0 || z >= g_48acb8)) {
        x += dx;
        z += dz;
    }
    if (n < 0)
        goto none;
    p = PTR_OF(MAP_POLY *, frog->field_28);
    if (p != NULL) {
        if (dz == 1) {
            if (p->field_00 & 0x4000) {
                frog->field_184 = x;
                frog->field_188 = z;
                frog->field_0c = new_dir;
                SetFrogUserMode_405960(frog, 0x105);
                return;
            }
        } else if (dz == -1) {
            pc = GetGridStack_43f080(x, z);
            n = pc->count;
            if (n != 0) {
                p = &g_48ac9c[pc->poly];
                while (n--) {
                    if (p->field_00 & 0x4000) {
                        frog->field_184 = x;
                        frog->field_188 = z;
                        frog->field_0c = new_dir;
                        SetFrogUserMode_405960(frog, 0x105);
                        return;
                    }
                    p++;
                }
            }
        } else if (dx == 1) {
            if (p->field_00 & 0x8000) {
                frog->field_184 = x;
                frog->field_188 = z;
                frog->field_0c = new_dir;
                SetFrogUserMode_405960(frog, 0x105);
                return;
            }
        } else if (dx == -1) {
            pc = GetGridStack_43f080(x, z);
            n = pc->count;
            if (n != 0) {
                p = &g_48ac9c[pc->poly];
                while (n--) {
                    if (p->field_00 & 0x8000) {
                        frog->field_184 = x;
                        frog->field_188 = z;
                        frog->field_0c = new_dir;
                        SetFrogUserMode_405960(frog, 0x105);
                        return;
                    }
                    p++;
                }
            }
        }
    }
    pc = GetGridStack_43f080(x, z);
    n = pc->count;
    if (n == 0)
        goto none;
    p = &g_48ac9c[pc->poly];
    while (n--) {
        if (p->field_00 & 1) {
            if (p->field_00 & 0x800) {
                y = -GetGridStackHeight_43fbb0(pc);
                if (frog->frame->y >= y) {
                    frog->field_184 = x;
                    frog->field_188 = z;
                    frog->field_0c = new_dir;
                    SetFrogUserMode_405960(frog, 0x105);
                    return;
                }
            }
            y = GetGridSquareHeight_43f1c0(p);
            cur = frog->frame->y;
            if (cur >= y && cur - y <= limit) {
                frog->flags |= 0x40;
                goto store;
            }
            if (cur <= y && y - cur <= 0x100) {
                frog->flags |= 0x40;
                goto store;
            }
        }
        p++;
    }
    n = pc->count;
    p = &g_48ac9c[pc->poly + n - 1];
    while (n--) {
        y = GetGridSquareHeight_43f1c0(p);
        if ((p->field_00 & 1) && frog->frame->y <= y) {
            frog->flags &= ~0x42;
            goto store;
        }
        p--;
    }
    if (how & 2) {
        frog->flags &= ~0x42;
    } else {
        frog->field_2b8 = frog->field_0c;
        frog->field_0c = new_dir;
        FrogRequestAnimation_429160(frog, 0xd, 0, 0);
        return;
    }
    goto store;
none:
    frog->flags &= ~0x42;
    p = NULL;
store:
    frog->field_20 = x;
    frog->field_24 = z;
    frog->field_28 = ADDR32(p);
    frog->field_0c = new_dir;
    frog->field_80 = (s16)x * 0x100 + (s16)g_origin_x_48aca4 + 0x80;
    frog->field_84 = (s16)z * 0x100 + (s16)g_origin_z_48aca0 + 0x80;
    landed = 1;
after:
    if (g_multiplayer_494760 != 0) {
        if (frog->field_28c != NULL)
            Func_439930(frog, frog->field_28c);
        Func_43a360(frog->index);
    }
    if (frog->field_288 != NULL) {
        frog->field_288->field_28c = NULL;
        frog->field_288 = NULL;
    }
    if (frog->field_28c != NULL) {
        frog->field_28c->field_288 = NULL;
        frog->field_28c = NULL;
    }
    if (landed != 1)
        return;
    frog->state = 1;
    if (how & 1) {
        frog->flags |= 0x20;
        MRSNDPlaySound_44c290(7, NULL, 0, 0);
        FrogRequestAnimation_429160(frog, 0x11, 0, 0);
        AddFrogScore_411ba0(frog, 1, 0);
        DisplayHUDHelp_4144e0(frog->index, 0, 0, 1);
        if (frog->field_158 != NULL) {
            *(u16 *)((u8 *)frog->field_158 + 8) |= 0x80;
            *(u32 *)(*(PTR32(u8) *)((u8 *)frog->field_158 + 0xc) + 0xb4) = 0x404040;
            *(u32 *)(*(PTR32(u8) *)((u8 *)frog->field_158 + 0xc) + 8) = 0x1a;
        }
    } else {
        MRSNDPlaySound_44c290(6, NULL, 0, (g_MRFrame_number_l_49aa98 & 3) << 7);
        if (frog->field_27c & 2) {
            FrogRequestAnimation_429160(frog, 0x14, 0, 0);
            AddFrogScore_411ba0(frog, 3, 0);
        } else if (frog->field_27c & 4) {
            FrogRequestAnimation_429160(frog, 0, 0, 0);
        } else if (frog->field_0c == old_dir) {
            if ((s32)frog->field_cc > 3) {
                FrogRequestAnimation_429160(frog, 0xf, 0, 0);
                AddFrogScore_411ba0(frog, 3, 0);
                frog->field_cc = 0;
            } else {
                FrogRequestAnimation_429160(frog, 0x10, 0, 0);
                AddFrogScore_411ba0(frog, 0, 0);
            }
        } else {
            FrogRequestAnimation_429160(frog, 0x10, 0, 0);
            AddFrogScore_411ba0(frog, 0, 0);
        }
        if (frog->field_158 != NULL) {
            *(u16 *)((u8 *)frog->field_158 + 8) |= 0x80;
            *(u32 *)(*(PTR32(u8) *)((u8 *)frog->field_158 + 0xc) + 0xb4) = 0x404040;
            *(u32 *)(*(PTR32(u8) *)((u8 *)frog->field_158 + 0xc) + 8) = 0x10;
        }
    }
    frog->field_68 = height;
    frog->field_4c = frog->field_2c;
    f = frog->flags;
    if (f & 0x40) {
        other = g_players_498650;
        n = g_player_count_495180;
        while (n--) {
            if (frog != other && frog->field_28 == other->field_28 && frog->field_20 == other->field_20
                && frog->field_24 == other->field_24 && other->field_288 == NULL) {
                frog->field_2c = other->frame->y - 100;
                goto got1;
            }
            other++;
        }
        frog->field_2c = GetGridSquareHeight_43f1c0(PTR_OF(MAP_POLY *, frog->field_28));
got1:
        vy = ((frog->field_2c - frog->frame->y) << 16) / (s32)(frog->field_68 + 1)
            - ((s32)((frog->field_68 + 1) << 20) >> 1);
    } else if ((f & 0x10) && (f & 2)) {
        other = g_players_498650;
        n = g_player_count_495180;
        while (n--) {
            if (frog != other && other->field_0ec == frog->field_0ec && other->field_288 == NULL) {
                frog->field_2c = other->frame->y - 100;
                goto got;
            }
            other++;
        }
        sv.vx = 0;
        sv.vy = frog->field_82;
        sv.vz = 0;
        Func_447400(HOLDER_MATRIX(frog->field_0ec), &sv, &v);
        frog->field_2c = HOLDER_MATRIX(frog->field_0ec)->t[1] + v.vy;
got:
        vy = ((frog->field_2c - frog->frame->y) << 16) / (s32)(frog->field_68 + 1)
            - ((s32)((frog->field_68 + 1) << 20) >> 1);
    } else {
        frog->field_2c = frog->frame->y;
        vy = -((s32)((height + 1) << 20) >> 1);
    }
    if (frog->field_0ec != NULL && !(frog->flags & 0x40)) {
        frog->field_70 = ((s32)frog->field_80 * 0x10000 - (s32)frog->field_f0) / (s32)frog->field_68;
        frog->field_74 = vy;
        frog->field_78 = ((s32)frog->field_84 * 0x10000 - (s32)frog->field_f8) / (s32)frog->field_68;
        return;
    }
    frog->field_70 = ((s32)frog->field_80 * 0x10000 - (s32)frog->field_30) / (s32)frog->field_68;
    frog->field_74 = vy;
    frog->field_78 = ((s32)frog->field_84 * 0x10000 - (s32)frog->field_38) / (s32)frog->field_68;
}
/* ---- Variables ---- */
#ifndef FROGGER_PORT
MATRIX g_4985f0;
u32 g_498610;
s32 g_498620[12];
GAME_OBJECT g_players_498650[4];
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u404930.h"
u32 g_Frog_current_control_methods_46f0a8[4] = {
#include "46f0a8.h"
};
u32 g_Frog_control_methods_46f0b8[4][10] = {
#include "46f0b8.h"
};
VECTOR g_Frog_fixed_vectors_46f158[4] = {
#include "46f158.h"
};
s32 g_Frog_input_ports_46f198 = {
#include "46f198.h"
};
u32 g_46f19c[1] = {
#include "46f19c.h"
};
u32 g_46f1a0[4] = {
#include "46f1a0.h"
};
SVECTOR g_46f1b0[2] = {
#include "46f1b0.h"
};
s32 g_46f1c0 = {
#include "46f1c0.h"
};
u32 g_46f1c8[8] = {
#include "46f1c8.h"
};
u32 g_46f1e8[8] = {
#include "46f1e8.h"
};
u32 g_46f208[8] = {
#include "46f208.h"
};
u32 g_46f228[8] = {
#include "46f228.h"
};
u32 g_Frog_jump_shadow_offsets_46f248[6] = {
#include "46f248.h"
};
u32 g_Frog_jump_shadow_textures_46f260[1] = {
#include "46f260.h"
};
u32 g_46f264[1] = {
#include "46f264.h"
};
u32 g_46f268[4] = {
#include "46f268.h"
};
OBJECT_HANDLER g_handlers_46f278[10] = {
#include "46f278.h"
};
UPDATE_HANDLER g_update_handlers_46f2a0[9] = {
#include "46f2a0.h"
};
#endif
