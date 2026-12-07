/* FROGGER.EXE, functions 0x451580 to 0x453e70. */
#include <stddef.h>
#include <string.h>
#include "frogger.h"

/* Loaded animation file: offsets inside it are turned into pointers once. */
typedef struct RES_PART {
    u32 field_00[2];
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    u32 field_14;
} RES_PART;

typedef struct RES_KEY16 {
    u32 field_00[2];
    u32 field_08;
    u32 field_0c;
} RES_KEY16;

typedef struct RES_KEY20 {
    u32 field_00[2];
    u32 field_08;
    u32 field_0c;
    u32 field_10;
} RES_KEY20;

typedef struct RES_LIST {
    s16 count;
    s16 field_02;
    u32 keys;
} RES_LIST;

typedef struct RES_LINK {
    u32 field_00;
    u32 field_04;
} RES_LINK;

typedef struct RES_MODEL {
    u32 field_00;
    u8 n_parts;
    u8 n_lists;
    u8 n_links;
    u8 field_07;
    u32 parts;
    u32 lists;
    u32 links;
} RES_MODEL;

typedef struct RES_INFO {
    u32 flags;
    u32 field_04[2];
    u32 field_0c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
} RES_INFO;

typedef struct RES_HDR {
    u32 field_00[2];
    u32 flags;
    s16 n_models;
    s16 n_items;
    u32 models;
    u32 info;
    u32 items;
} RES_HDR;

void MRStaticResolveMOF_45bdf0(void *item);

/* An environment list: a count and an array of pointers. */
typedef struct ENV_LIST {
    u32 field_00[3];
    u16 field_0c;
    s16 count;
    u32 field_10[2];
    PTR32(PTR32(void)) items;
} ENV_LIST;

void MRStaticPatchMOFTranslucency_45c6c0(void *item, s32 arg);

typedef struct SVECTOR {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct COLOR6 {
    u32 field_00;
    s16 field_04;
} COLOR6;

extern COLOR6 g_488540;
extern PTR32(u32) g_48871c;
s32 MRCheckBoundingBoxOnScreen_44f710(SVECTOR *v, u32 *z);
s32 MRCheckBoundingBoxOnScreenUsingEdges_44f8a0(SVECTOR *v, u32 *z);

/* An entry of the 4-byte table walked by MRAnimEnvFlipbookSetAction_451510. */
typedef struct PAIR16 {
    s16 field_00;
    s16 field_02;
} PAIR16;

typedef struct PAIR_TABLE {
    u32 field_00;
    PAIR16 entries[1];
} PAIR_TABLE;

/* Animation data an environment points at. */
typedef struct ANIM_DATA {
    u32 field_00[4];
    PTR32(struct ANIM_MODEL) field_10;   /* 0x14-byte entries */
    u32 field_14;
    PTR32(PTR32(void)) field_18;
    u32 field_1c[7];
    PTR32(PAIR_TABLE) field_38;
} ANIM_DATA;

typedef struct ENTRY16 {
    u32 field_00;
    s16 field_04;
    s16 field_06;
    PTR32(u16) field_08;
    PTR32(s16) field_0c;
} ENTRY16;

typedef struct PART_INFO {
    u32 field_00;
    PTR32(ENTRY16) field_04;
} PART_INFO;

/* A 0x18-byte part of a model. */
typedef struct MODEL_PART {
    u32 field_00;
    u16 field_04;
    u16 field_06;
    PTR32(PART_INFO) field_08;
    u32 field_0c[3];
} MODEL_PART;

/* State of a single environment (0x14 bytes). */
typedef struct ENV_SINGLE {
    PTR32(MODEL_PART) field_00;
    PTR32(struct ANIM_OBJ) field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
} ENV_SINGLE;

/* The same state as seen by MRAnimEnvFlipbookSetAction_451510. */
typedef struct ENV_SINGLE_B {
    u32 field_00;
    u16 field_04;
    s16 field_06;
    u32 field_08;
    s16 field_0c;
    s16 field_0e;
    u32 field_10;
} ENV_SINGLE_B;

/* State of a multiple-part environment (0x2c bytes). */
typedef struct ENV_MULTI {
    PTR32(MODEL_PART) field_00;
    u32 field_04;
    u16 field_08;
    s16 field_0a;
    s16 field_0c;
    s16 field_0e;
    s16 field_10;
    s16 field_12;
    PTR32(u8) field_14;
    PTR32(PTR32(s16)) field_18;
    PTR32(void) field_1c;
    PTR32(void) field_20;
    u32 field_24;
    u32 field_28;
} ENV_MULTI;

/* State used when flag 4 is set: parallel arrays of parts and objects. */
typedef struct ENV_FLIP {
    PTR32(PTR32(MODEL_PART)) field_00;
    PTR32(PTR32(struct ANIM_OBJ)) field_04;
    u8 field_08;
    u8 field_09[3];
    PTR32(s16) field_0c;
    PTR32(s16) field_10;
    PTR32(s16) field_14;
    PTR32(s16) field_18;
    PTR32(s16) field_1c;
    u32 field_20[3];
    PTR32(PTR32(void)) field_2c;
    PTR32(PTR32(PTR32(s16))) field_30;
    PTR32(void) field_34;
    PTR32(PTR32(void)) field_38;
} ENV_FLIP;

/* An environment header (0x24 bytes); its state follows it. */
typedef struct ANIM_ENV {
    PTR32(struct ANIM_ENV) prev;
    PTR32(struct ANIM_ENV) next;
    u16 flags;
    u16 field_0a;
    u16 field_0c;
    u16 field_0e;
    u16 field_10;
    PTR32(ANIM_DATA) field_14;
    PTR32(void) field_18;
    u32 field_1c;
    union {
        PTR32(ENV_SINGLE) s;
        PTR32(ENV_SINGLE_B) b;
        PTR32(ENV_MULTI) m;
        PTR32(ENV_FLIP) f;
    } field_20;
} ANIM_ENV;

/* Key request passed to MRAnimCalculatePartTransform_453550. */
typedef struct KEY_REQ {
    PTR32(ENTRY16) entry;
    u16 part;
    u16 field_06;
    s16 field_08;
} KEY_REQ;

typedef struct KEY_OUT {
    s32 field_00;
    s32 field_04;
    s32 field_08;
    s32 field_0c;
    s16 field_10;
} KEY_OUT;

extern s16 g_MRTemp_svec_h_4ab678[3];
KEY_OUT *MRAnimCalculatePartTransform_453550(ANIM_ENV *env, KEY_REQ *req);

typedef struct MATRIX {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct VECTOR {
    s32 vx, vy, vz, pad;
} VECTOR;

extern PTR32(MATRIX) g_MRWorldtrans_ptr_4ab620;
void Func_447c70(MATRIX *a, KEY_OUT *b, MATRIX *out);
void Func_447400(MATRIX *m, s16 *v, VECTOR *out);

/* A decoded key: 3x3 rotation and a short translation. */
typedef struct KEY_MAT {
    s16 m[9];
    s16 t[3];
} KEY_MAT;

extern KEY_MAT g_4ab600;

/* Work area shared with the primitive renderers (0x48 bytes). */
typedef struct PRIM_CTX {
    u8 field_00[0x20];
    PTR32(u32) ot;            /* 0x20 */
    u16 shift;          /* 0x24 */
    s16 field_26;
    u32 ot_size;        /* 0x28 */
    s32 field_2c;
    s32 field_30;
    u32 field_34[2];
    PTR32(u32) field_3c;      /* next ordering-table slot */
    PTR32(u16) field_40;      /* next command */
    u32 field_44;       /* commands left */
} PRIM_CTX;

extern PTR32(MATRIX) g_4ab700;
extern PTR32(u32) g_488720;
extern u16 g_49aa5c;
extern u16 g_49aa66;
extern s32 g_49aa60;
extern s32 g_MRFrame_index_49aaa0;
extern PTR32(u32) g_49a85c;
extern s32 g_49a83c;
extern MATRIX g_4ab650;
extern MATRIX g_499e00;
void Func_448600(void);
s32 MRCheckBoundingBoxOnScreen_44f710(SVECTOR *v, u32 *z);
s32 MRCheckBoundingBoxOnScreenUsingEdges_44f8a0(SVECTOR *v, u32 *z);
void Func_44ce60(u32 *a, u32 b, u32 *c);
u32 MRCalculateCustomInstanceLights_4589c0(void *obj, u32 flags, u8 *a, u8 *b);
void __fastcall Func_44b760(void *verts, s32 n);
void MRDisplayMeshPolys_F3_465960(void *, void *, u16 *, u32 *, PRIM_CTX *, s32);
void MRSpecialDisplayMeshPolys_F3_465540(void *, void *, u16 *, u32 *, PRIM_CTX *, s32, u32);
void MRDisplayMeshPolys_F4_465140(void *, void *, u16 *, u32 *, PRIM_CTX *, s32);
void MRSpecialDisplayMeshPolys_F4_464ca0(void *, void *, u16 *, u32 *, PRIM_CTX *, s32, u32);
void MRDisplayMeshPolys_FT3_464920(void *, void *, u16 *, u32 *, PRIM_CTX *, s32);
void MRSpecialDisplayMeshPolys_FT3_464500(void *, void *, u16 *, u32 *, PRIM_CTX *, s32, u32);
void MRDisplayMeshPolys_FT4_4640e0(void *, void *, u16 *, u32 *, PRIM_CTX *, s32);
void MRSpecialDisplayMeshPolys_FT4_463c20(void *, void *, u16 *, u32 *, PRIM_CTX *, s32, u32);
void MRDisplayMeshPolys_G3_463850(void *, void *, u16 *, u32 *, PRIM_CTX *, s32);
void MRSpecialDisplayMeshPolys_G3_463340(void *, void *, u16 *, u32 *, PRIM_CTX *, s32, u32);
void MRDisplayMeshPolys_G4_462e60(void *, void *, u16 *, u32 *, PRIM_CTX *, s32);
void MRSpecialDisplayMeshPolys_G4_462750(void *, void *, u16 *, u32 *, PRIM_CTX *, s32, u32);
void MRDisplayMeshPolys_GT3_462380(void *, void *, u16 *, u32 *, PRIM_CTX *, s32);
void MRSpecialDisplayMeshPolys_GT3_461e60(void *, void *, u16 *, u32 *, PRIM_CTX *, s32, u32);
void MRDisplayMeshPolys_GT4_461980(void *, void *, u16 *, u32 *, PRIM_CTX *, s32);
void MRSpecialDisplayMeshPolys_GT4_461270(void *, void *, u16 *, u32 *, PRIM_CTX *, s32, u32);
void MRDisplayMeshPolys_E3_460ce0(void *, void *, u16 *, u32 *, PRIM_CTX *, s32);
void MRSpecialDisplayMeshPolys_E3_4606a0(void *, void *, u16 *, u32 *, PRIM_CTX *, s32, u32);
void MRDisplayMeshPolys_E4_460030(void *, void *, u16 *, u32 *, PRIM_CTX *, s32);
void MRSpecialDisplayMeshPolys_E4_45f8f0(void *, void *, u16 *, u32 *, PRIM_CTX *, s32, u32);
void MRDisplayMeshPolys_HLF3_45f5d0(void *, void *, u16 *, u32 *, PRIM_CTX *, s32);
void MRDisplayMeshPolys_HLF4_45f1e0(void *, void *, u16 *, u32 *, PRIM_CTX *, s32);
void MRDisplayMeshPolys_GE3_45ebd0(void *, void *, u16 *, u32 *, PRIM_CTX *, s32);
void MRSpecialDisplayMeshPolys_GE3_45e470(void *, void *, u16 *, u32 *, PRIM_CTX *, s32, u32);
void MRDisplayMeshPolys_GE4_45dd50(void *, void *, u16 *, u32 *, PRIM_CTX *, s32);
void MRSpecialDisplayMeshPolys_GE4_45d610(void *, void *, u16 *, u32 *, PRIM_CTX *, s32, u32);

#define LOAD_GTE_MATRIX(m) \
    g_488720[0] = ((u32 *)(m))[0]; \
    g_488720[1] = ((u32 *)(m))[1]; \
    g_488720[2] = ((u32 *)(m))[2]; \
    g_488720[3] = ((u32 *)(m))[3]; \
    g_488720[4] = ((u32 *)(m))[4]; \
    g_488720[5] = ((u32 *)(m))[5]; \
    g_488720[6] = ((u32 *)(m))[6]; \
    g_488720[7] = ((u32 *)(m))[7]

void MRStaticResolveMOFTextures_45c020(void *item);

void *MRAllocMem_446c60(u32 size, const char *name);

extern u16 g_MRNumber_of_anim_envs_499dfc;

typedef struct ANIM_MODEL {
    u32 field_00[2];
    PTR32(MODEL_PART) field_08;
    u32 field_0c[2];
} ANIM_MODEL;

typedef struct ENV_LINK {
    PTR32(ANIM_ENV) field_00;
    u32 field_04;
} ENV_LINK;

typedef struct ANIM_OBJ_SUB {
    u32 field_00;
    PTR32(ENV_LINK) field_04;
} ANIM_OBJ_SUB;

typedef struct ANIM_OBJ {
    u32 field_00[2];
    u16 field_08;
    u16 field_0a;
    u32 field_0c[7];
    PTR32(ANIM_ENV) field_28;
    PTR32(ANIM_OBJ_SUB) field_2c;
} ANIM_OBJ;

void MRAnimEnvCreateMeshes_452a20(ANIM_ENV *env, void *p, u16 n);

ANIM_OBJ *MRCreateMesh_457be0(void *src, void *p, u16 n, s32 kind);
void MRAnimLinkEnv_452b40(ANIM_ENV *env);

extern PTR32(ANIM_ENV) g_MRAnim_env_root_ptr_499e54;
void MRFreeMem_446e00(void *memory);

void MRAnimEnvUpdateLWTransforms_453060(ANIM_ENV *env);
void MRAnimEnvDestroyByDisplay_453d80(ANIM_ENV *env);
void MRAnimEnvCheckEvents_453e70(ANIM_ENV *env);

/* Owner of a list of environment instances. */
typedef struct INST_OWNER {
    u32 field_00[0x40];
    PTR32(struct ENV_INST) field_100;
} INST_OWNER;

/* An instance of an environment, linked into its owner's list. */
typedef struct ENV_INST {
    PTR32(struct ENV_INST) field_00;
    PTR32(struct ENV_INST) field_04;
    PTR32(ANIM_ENV) env;
    PTR32(INST_OWNER) owner;
    u16 count;
    u16 field_12;
    PTR32(PTR32(void)) items;
    u32 field_18;
    PTR32(void) inline_1c[1];
} ENV_INST;

void *MRAddObjectToViewport_44de00(void *obj, INST_OWNER *owner, s16 arg);

typedef struct KEY_RESULT {
    s32 field_00;
    s32 field_04;
    s32 field_08;
    s32 field_0c;
    s16 field_10;
    s16 pad;
    s32 field_14;
    s32 field_18;
    s32 field_1c;
} KEY_RESULT;

void MRAnimEnvUpdateModelLWTransforms_453290(ANIM_ENV *env, ENTRY16 *entry, s16 arg, u16 part);
extern MATRIX g_4ab630;
extern s32 g_488c20[6];
void Func_447ab0(MATRIX *rotation, MATRIX *matrix);
void MRQuaternionBToMatrix_45b5d0(void *key, KEY_MAT *out);
void MRInterpolateQuaternionsBToMatrix_45b410(void *a, void *b, KEY_MAT *out, u16 t);
void MRQuaternionToMatrix_45b0d0(void *key, KEY_MAT *out);
void MRInterpolateQuaternions_45b270(void *a, void *b, s16 *out, u16 t);

void MRRemoveMeshInstanceFromViewportPhysically_44e2d0(void *item, s32 arg);

/* An event key: a callback number and a parameter byte. */
typedef struct EVENT_KEY {
    u8 id;
    u8 param;
} EVENT_KEY;

typedef void (*EVENT_FN)(u16 entry, ANIM_ENV *env);
typedef struct EVENT_SET {
    u32 field_00[4];
    PTR32(EVENT_FN) field_10;
} EVENT_SET;
extern PTR32(EVENT_SET) g_events_499e20;

/* FUNCTION 0x00451580 */
void MRAnimResolveMOF_451580(void *data)
{
    RES_HDR *h = (RES_HDR *)data;
    s16 n;
    u32 *item;
    s16 m;
    RES_MODEL *model;
    RES_INFO *info;
    s16 c;

    if (h->flags & 1)
        return;
    h->models += ADDR32(h);
    h->info += ADDR32(h);
    item = PTR_OF(u32 *, (h->items + ADDR32(h)));
    h->items = ADDR32(item);
    n = h->n_items;
    while (n--) {
        *item += ADDR32(h);
        MRStaticResolveMOF_45bdf0(PTR_OF(void *, *item));
        item++;
    }
    h->flags |= 3;
    model = PTR_OF(RES_MODEL *, h->models);
    m = h->n_models;
    while (m--) {
        u16 k;

        if (model->parts) {
            RES_PART *part = PTR_OF(RES_PART *, (ADDR32(h) + model->parts));

            model->parts = ADDR32(part);
            k = model->n_parts;
            while (k--) {
                if (part->field_08)
                    part->field_08 += ADDR32(h);
                if (part->field_0c)
                    part->field_0c += ADDR32(h);
                if (part->field_10)
                    part->field_10 += ADDR32(h);
                if (part->field_14)
                    part->field_14 += ADDR32(h);
                part++;
            }
        }
        if (model->lists) {
            RES_LIST *list = PTR_OF(RES_LIST *, (ADDR32(h) + model->lists));

            model->lists = ADDR32(list);
            k = model->n_lists;
            while (k--) {
                u8 *keys = PTR_OF(u8 *, (list->keys + ADDR32(h)));
                u32 flags;

                list->keys = ADDR32(keys);
                c = list->count;
                flags = h->flags;
                if (flags & 0x20000) {
                    RES_KEY20 *key = (RES_KEY20 *)keys;

                    while (c--) {
                        key->field_0c += ADDR32(h);
                        key->field_10 += ADDR32(h);
                        key->field_08 += ADDR32(h);
                        key++;
                    }
                } else {
                    RES_KEY16 *key = (RES_KEY16 *)keys;

                    while (c--) {
                        key->field_0c += ADDR32(h);
                        key->field_08 += ADDR32(h);
                        key++;
                    }
                }
                list++;
            }
        }
        if (model->links) {
            RES_LINK *link = PTR_OF(RES_LINK *, (ADDR32(h) + model->links));

            model->links = ADDR32(link);
            k = model->n_links;
            while (k--) {
                if (link->field_04) {
                    link->field_04 += ADDR32(h);
                    (PTR_OF(RES_LINK *, link->field_04))->field_04 += ADDR32(h);
                }
                link++;
            }
        }
        model++;
    }
    info = PTR_OF(RES_INFO *, h->info);
    if (info->flags & 1)
        info->field_0c += ADDR32(h);
    if (info->flags & 2)
        info->field_10 += ADDR32(h);
    if (info->flags & 4)
        info->field_14 += ADDR32(h);
    if (info->flags & 8)
        info->field_18 += ADDR32(h);
}

/* FUNCTION 0x00451770 */
void MRAnimPatchMOFTranslucency_451770(ENV_LIST *list, s32 arg)
{
    PTR32(void) *item = list->items;
    s16 n = list->count;

    while (n--) {
        MRStaticPatchMOFTranslucency_45c6c0(*item, arg);
        item++;
    }
}

/* Draws one animated mesh instance: sets up the matrices, culls it and
 * sends every part's primitives to the renderers. */
/* FUNCTION 0x004517b0 */
void MRAnimDisplayMeshInstance_4517b0(u8 *inst, u8 *vp)
{
    s16 otz;
    u16 flags;
    u32 rflags;
    u32 mode;
    u32 z;
    SVECTOR *box;
    u16 i;
    u8 *obj;
    u16 index;
    SVECTOR v;
    MATRIX *view;
    ENTRY16 *entry;
    ANIM_ENV *env;
    VECTOR t;
    ENV_MULTI *m;
    s16 frame;
    s16 nparts;
    u8 *skip;
    MATRIX *base;
    KEY_REQ req;
    MATRIX *lw;
    u8 *part;
    MATRIX *mat;
    PTR32(MATRIX) *objmat;
    u32 *state;
    u16 sel;
    s16 key;
    PRIM_CTX ctx;
    ANIM_DATA *data;
    s32 light;
    ENV_FLIP *f;

    m = 0;
    sel = 0;
    f = 0;
    obj = *(PTR32(u8) *)(inst + 8);
    state = *(PTR32(u32) *)(obj + 0x2c);
    env = *PTR_OF(PTR32(ANIM_ENV) *, state[1]);
    lw = 0;
    flags = env->flags;
    if (!(flags & 0x1000))
        return;
    if (flags & 1)
        return;
    data = env->field_14;
    if (flags & 4) {
        f = env->field_20.f;
        sel = (PTR_OF(u16 *, state[1]))[2];
        part = (u8 *)f->field_00[(s16)sel];
        if (f->field_1c[(s16)sel] < 0)
            return;
        entry = ((MODEL_PART *)part)->field_08->field_04 + f->field_1c[(s16)sel];
        key = f->field_18[(s16)sel];
        if (key < 0)
            return;
    } else {
        m = env->field_20.m;
        part = (u8 *)m->field_00;
        if (m->field_12 < 0)
            return;
        entry = ((MODEL_PART *)part)->field_08->field_04 + m->field_12;
        key = m->field_10;
        if (key < 0)
            return;
    }
    if ((*(u16 *)(obj + 10) & 0x20) && g_49aa60)
        light = 1;
    else
        light = 0;
    if (*(u8 *)env->field_14 == '1')
        frame = ((s16 *)entry->field_08)[key];
    else
        frame = ((s16 *)entry->field_08)[key] - 1;
    nparts = *(s16 *)((u8 *)entry + 2);
    if (env->field_0a & 0x10) {
        if (flags & 4)
            lw = ((PTR32(MATRIX) *)f->field_34)[(s16)sel];
        else
            lw = (MATRIX *)m->field_1c;
    }
    if (*(u16 *)(obj + 10) & 0x80)
        base = *(PTR32(MATRIX) *)(obj + 0xc);
    else
        base = (MATRIX *)(*(PTR32(u8) *)(obj + 0xc) + 0x60);
    objmat = (PTR32(MATRIX) *)(obj + 0xc);
    if (base != g_MRWorldtrans_ptr_4ab620) {
        g_MRWorldtrans_ptr_4ab620 = base;
        Func_447c70((MATRIX *)(vp + 0x8c), (KEY_OUT *)base, g_4ab700);
    }
    Func_447400(g_MRWorldtrans_ptr_4ab620, (s16 *)(obj + 0x10), &t);
    v.vx = (s16)g_MRWorldtrans_ptr_4ab620->t[0] - *(s16 *)(vp + 0xa0) + (s16)t.vx;
    v.vy = (s16)g_MRWorldtrans_ptr_4ab620->t[1] - *(s16 *)(vp + 0xa4) + (s16)t.vy;
    v.vz = (s16)g_MRWorldtrans_ptr_4ab620->t[2] - *(s16 *)(vp + 0xa8) + (s16)t.vz;
    view = (MATRIX *)(vp + 0x8c);
    Func_447400(view, (s16 *)&v, (VECTOR *)g_4ab700->t);
    LOAD_GTE_MATRIX(g_4ab700);
    g_48871c[0] = g_488540.field_00;
    g_48871c[1] = *(u32 *)&g_488540.field_04;
    Func_448600();
    z = g_48871c[0x4c / 4];
    if (z > (u16)state[2])
        return;
    if (*(u16 *)(part + 2) & 2) {
        box = (SVECTOR *)(*(PTR32(u8) *)(*(PTR32(u8) *)(*(PTR32(u8) *)(part + 0x10) + 4) + 4) + frame * 0x40);
        if (!MRCheckBoundingBoxOnScreen_44f710(box, &z))
            return;
        if ((z >> g_49aa66) >= g_49aa5c)
            return;
    } else if (*(u16 *)(part + 2) & 1) {
        if (!MRCheckBoundingBoxOnScreen_44f710(*(PTR32(SVECTOR) *)(part + 0xc), &z))
            return;
        if ((z >> g_49aa66) >= g_49aa5c)
            return;
    } else {
        g_49a83c = 1;
    }
    {
        u8 *ot = *(PTR32(u8) *)(inst + 0x20);

        if (ot) {
            if (!(*(u32 *)(ot + 8) & 1)) {
                u8 *own;

                g_48871c[0] = *(u32 *)(ot + 0x18);
                g_48871c[1] = *(u32 *)(*(PTR32(u8) *)(inst + 0x20) + 0x1c);
                own = *(PTR32(u8) *)(*(PTR32(u8) *)(inst + 0x20) + 0x14);
                if ((MATRIX *)own != *objmat) {
                    if (*(u16 *)(obj + 10) & 0x80)
                        g_MRWorldtrans_ptr_4ab620 = *objmat;
                    else
                        g_MRWorldtrans_ptr_4ab620 = (MATRIX *)(own + 0x60);
                    Func_447c70(view, (KEY_OUT *)g_MRWorldtrans_ptr_4ab620, (MATRIX *)&g_4ab600);
                    v.vx = (s16)g_MRWorldtrans_ptr_4ab620->t[0] - *(s16 *)(vp + 0xa0);
                    v.vy = (s16)g_MRWorldtrans_ptr_4ab620->t[1] - *(s16 *)(vp + 0xa4);
                    v.vz = (s16)g_MRWorldtrans_ptr_4ab620->t[2] - *(s16 *)(vp + 0xa8);
                    Func_447400(view, (s16 *)&v, (VECTOR *)((MATRIX *)&g_4ab600)->t);
                    LOAD_GTE_MATRIX(&g_4ab600);
                    Func_448600();
                    *(u32 *)(*(PTR32(u8) *)(inst + 0x20) + 0x10) = g_48871c[0x6c / 4];
                } else {
                    Func_448600();
                    *(u32 *)(*(PTR32(u8) *)(inst + 0x20) + 0x10) = g_48871c[0x6c / 4];
                }
                ot = *(PTR32(u8) *)(inst + 0x20);
                *(s32 *)(ot + 0x10) += *(s32 *)(ot + 0x28);
            }
            ctx.ot = *(PTR32(u32) *)(*(PTR32(u8) *)(inst + 0x20) + 0x20 + g_MRFrame_index_49aaa0 * 4);
            ctx.shift = *(u16 *)(*(PTR32(u8) *)(inst + 0x20) + 0xe);
            ctx.ot_size = 1 << *(u8 *)(*(PTR32(u8) *)(inst + 0x20) + 0xc);
            ctx.field_30 = *(s32 *)(*(PTR32(u8) *)(inst + 0x20) + 0x10);
            if (*(u32 *)(*(PTR32(u8) *)(inst + 0x20) + 8) & 2) {
                otz = g_49aa5c - 1;
            } else {
                otz = (s16)(ctx.field_30 >> g_49aa66);
                if (otz < 2)
                    return;
                if (otz >= (s32)g_49aa5c)
                    return;
            }
            ctx.field_26 = (s16)(-ctx.field_30 >> (u8)ctx.shift) + (s16)(ctx.ot_size >> 1);
            if ((-(ctx.field_26 << (u8)ctx.shift) >> g_49aa66) <= 2)
                ctx.field_2c = ((2 << g_49aa66) >> (u8)ctx.shift) + ctx.field_26;
            else
                ctx.field_2c = 0;
            if (!(*(u32 *)(*(PTR32(u8) *)(inst + 0x20) + 8) & 1)) {
                *(u32 *)(*(PTR32(u8) *)(inst + 0x20) + 8) |= 1;
                Func_44ce60(g_49a85c + otz, ADDR32(ctx.ot + (ctx.ot_size - 1)), ctx.ot);
            }
        } else {
            ctx.ot = g_49a85c;
            ctx.shift = g_49aa66;
            ctx.field_2c = 2;
            ctx.ot_size = g_49aa5c;
            ctx.field_26 = 0;
            ctx.field_30 = 0;
        }
    }
    part = (u8 *)data->field_18[*(u16 *)(part + 6)] + 0x10;
    mode = (*(u16 *)(inst + 0xe) |= 1) & 0x3e;
    skip = 0;
    if (env->flags & 4) {
        if (f->field_2c)
            skip = ((PTR32(u8) *)f->field_2c)[(s16)sel];
    } else {
        skip = m->field_14;
    }
    if (!(*(u16 *)(inst + 0x1e) & 3) && (*(u16 *)(obj + 10) & 1) && (*(u16 *)(obj + 10) & 2)
        && (*(s16 *)(vp + 0x106) == 0 || !(*(u16 *)(obj + 10) & 4))) {
        ((u32 *)&g_4ab650)[0] = *(u32 *)(vp + 0x114);
        ((u32 *)&g_4ab650)[1] = *(u32 *)(vp + 0x118);
        ((u32 *)&g_4ab650)[2] = *(u32 *)(vp + 0x11c);
        ((u32 *)&g_4ab650)[3] = *(u32 *)(vp + 0x120);
        ((u16 *)&g_4ab650)[8] = *(u16 *)(vp + 0x124);
        rflags = 0;
    } else {
        rflags = MRCalculateCustomInstanceLights_4589c0(obj, *(u16 *)(inst + 0x1e), inst + 0x10, inst + 0x14);
    }
    index = 0;
    for (i = 0; (s16)i < nparts; i++) {
        void *prims;
        SVECTOR *bbox;
        u16 *cmd;
        u32 count;
        u32 *dst;
        void *verts;

        if (skip) {
            if (skip[(s16)i] & 8) {
                index--;
                goto next;
            }
            if ((env->field_0a & 1) && !(skip[(s16)i] & 1))
                goto next;
        }
        prims = (*(PTR32(PTR32(void)) *)(part + 0xc))[0];
        bbox = (SVECTOR *)(*(PTR32(PTR32(void)) *)(part + 0xc))[2];
        verts = (*(PTR32(PTR32(void)) *)(part + 0xc))[1];
        cmd = *(PTR32(u16) *)(part + 0x10);
        count = *(u16 *)(part + 8);
        dst = (u32 *)(((PTR32(u8) *)*(PTR32(u8) *)(inst + 0x18))[index] + (*(u32 *)(part + 0x18) & ~3) * g_MRFrame_index_49aaa0);
        if (env->field_0a & 0x10) {
            mat = lw;
            Func_447c70(view, (KEY_OUT *)lw, g_4ab700);
            v.vx = (s16)lw->t[0] - *(s16 *)(vp + 0xa0);
            v.vy = (s16)lw->t[1] - *(s16 *)(vp + 0xa4);
            v.vz = (s16)lw->t[2] - *(s16 *)(vp + 0xa8);
        } else {
            MATRIX *om;
            KEY_OUT *k;
            MATRIX *out;

            if (*(u16 *)(obj + 10) & 0x80)
                om = *objmat;
            else
                om = (MATRIX *)((u8 *)*objmat + 0x60);
            req.entry = entry;
            req.part = sel;
            req.field_06 = i;
            req.field_08 = key;
            k = MRAnimCalculatePartTransform_453550(env, &req);
            mat = &g_499e00;
            Func_447c70(om, k, mat);
            Func_447400(om, g_MRTemp_svec_h_4ab678, (VECTOR *)mat->t);
            mat->t[0] += om->t[0];
            mat->t[1] += om->t[1];
            mat->t[2] += om->t[2];
            out = g_4ab700;
            Func_447c70(view, (KEY_OUT *)mat, out);
            v.vx = (s16)mat->t[0] - *(s16 *)(vp + 0xa0);
            v.vy = (s16)mat->t[1] - *(s16 *)(vp + 0xa4);
            v.vz = (s16)mat->t[2] - *(s16 *)(vp + 0xa8);
        }
        g_MRWorldtrans_ptr_4ab620 = mat;
        Func_447400(view, (s16 *)&v, (VECTOR *)g_4ab700->t);
        LOAD_GTE_MATRIX(g_4ab700);
        if (!(*state & 8) && bbox) {
            if (*state & 0x10) {
                if (!MRCheckBoundingBoxOnScreenUsingEdges_44f8a0(bbox, &z))
                    goto next;
            } else if (!MRCheckBoundingBoxOnScreen_44f710(bbox, &z)) {
                goto next;
            }
            if ((z >> g_49aa66) >= g_49aa5c)
                goto next;
        }
        Func_447c70(&g_4ab650, (KEY_OUT *)mat, (MATRIX *)&g_4ab600);
        g_488720[8] = ((u32 *)&g_4ab600)[0];
        g_488720[9] = ((u32 *)&g_4ab600)[1];
        g_488720[10] = ((u32 *)&g_4ab600)[2];
        g_488720[11] = ((u32 *)&g_4ab600)[3];
        g_488720[12] = ((u32 *)&g_4ab600)[4];
        LOAD_GTE_MATRIX(g_4ab700);
        Func_44b760(prims, *(u16 *)(part + 4));
        while (count) {
            s16 type = *cmd;

            cmd += 2;
            switch (type) {
            case 0:
                ctx.field_44 = count;
                if (mode == 0)
                    MRDisplayMeshPolys_F3_465960(prims, verts, cmd, dst, &ctx, light);
                else
                    MRSpecialDisplayMeshPolys_F3_465540(prims, verts, cmd, dst, &ctx, light, mode);
                dst = ctx.field_3c;
                cmd = ctx.field_40;
                count = ctx.field_44;
                break;
            case 1:
                ctx.field_44 = count;
                if (mode == 0)
                    MRDisplayMeshPolys_F4_465140(prims, verts, cmd, dst, &ctx, light);
                else
                    MRSpecialDisplayMeshPolys_F4_464ca0(prims, verts, cmd, dst, &ctx, light, mode);
                dst = ctx.field_3c;
                cmd = ctx.field_40;
                count = ctx.field_44;
                break;
            case 2:
                ctx.field_44 = count;
                if (mode == 0)
                    MRDisplayMeshPolys_FT3_464920(prims, verts, cmd, dst, &ctx, light);
                else
                    MRSpecialDisplayMeshPolys_FT3_464500(prims, verts, cmd, dst, &ctx, light, mode);
                dst = ctx.field_3c;
                cmd = ctx.field_40;
                count = ctx.field_44;
                break;
            case 3:
                ctx.field_44 = count;
                if (mode == 0)
                    MRDisplayMeshPolys_FT4_4640e0(prims, verts, cmd, dst, &ctx, light);
                else
                    MRSpecialDisplayMeshPolys_FT4_463c20(prims, verts, cmd, dst, &ctx, light, mode);
                dst = ctx.field_3c;
                cmd = ctx.field_40;
                count = ctx.field_44;
                break;
            case 4:
                ctx.field_44 = count;
                if (mode == 0)
                    MRDisplayMeshPolys_G3_463850(prims, verts, cmd, dst, &ctx, light);
                else
                    MRSpecialDisplayMeshPolys_G3_463340(prims, verts, cmd, dst, &ctx, light, mode);
                dst = ctx.field_3c;
                cmd = ctx.field_40;
                count = ctx.field_44;
                break;
            case 5:
                ctx.field_44 = count;
                if (mode == 0)
                    MRDisplayMeshPolys_G4_462e60(prims, verts, cmd, dst, &ctx, light);
                else
                    MRSpecialDisplayMeshPolys_G4_462750(prims, verts, cmd, dst, &ctx, light, mode);
                dst = ctx.field_3c;
                cmd = ctx.field_40;
                count = ctx.field_44;
                break;
            case 6:
                ctx.field_44 = count;
                if (mode == 0)
                    MRDisplayMeshPolys_GT3_462380(prims, verts, cmd, dst, &ctx, light);
                else
                    MRSpecialDisplayMeshPolys_GT3_461e60(prims, verts, cmd, dst, &ctx, light, mode);
                dst = ctx.field_3c;
                cmd = ctx.field_40;
                count = ctx.field_44;
                break;
            case 7:
                ctx.field_44 = count;
                if (mode == 0)
                    MRDisplayMeshPolys_GT4_461980(prims, verts, cmd, dst, &ctx, light);
                else
                    MRSpecialDisplayMeshPolys_GT4_461270(prims, verts, cmd, dst, &ctx, light, mode);
                dst = ctx.field_3c;
                cmd = ctx.field_40;
                count = ctx.field_44;
                break;
            case 8:
                ctx.field_44 = count;
                if (mode == 0)
                    MRDisplayMeshPolys_E3_460ce0(prims, verts, cmd, dst, &ctx, light);
                else
                    MRSpecialDisplayMeshPolys_E3_4606a0(prims, verts, cmd, dst, &ctx, light, mode);
                dst = ctx.field_3c;
                cmd = ctx.field_40;
                count = ctx.field_44;
                break;
            case 9:
                ctx.field_44 = count;
                if (mode == 0)
                    MRDisplayMeshPolys_E4_460030(prims, verts, cmd, dst, &ctx, light);
                else
                    MRSpecialDisplayMeshPolys_E4_45f8f0(prims, verts, cmd, dst, &ctx, light, mode);
                dst = ctx.field_3c;
                cmd = ctx.field_40;
                count = ctx.field_44;
                break;
            case 12:
                ctx.field_44 = count;
                MRDisplayMeshPolys_HLF3_45f5d0(prims, verts, cmd, dst, &ctx, light);
                dst = ctx.field_3c;
                cmd = ctx.field_40;
                count = ctx.field_44;
                break;
            case 13:
                ctx.field_44 = count;
                MRDisplayMeshPolys_HLF4_45f1e0(prims, verts, cmd, dst, &ctx, light);
                dst = ctx.field_3c;
                cmd = ctx.field_40;
                count = ctx.field_44;
                break;
            case 14:
                ctx.field_44 = count;
                if (mode == 0)
                    MRDisplayMeshPolys_GE3_45ebd0(prims, verts, cmd, dst, &ctx, light);
                else
                    MRSpecialDisplayMeshPolys_GE3_45e470(prims, verts, cmd, dst, &ctx, light, mode);
                dst = ctx.field_3c;
                cmd = ctx.field_40;
                count = ctx.field_44;
                break;
            case 15:
                ctx.field_44 = count;
                if (mode == 0)
                    MRDisplayMeshPolys_GE4_45dd50(prims, verts, cmd, dst, &ctx, light);
                else
                    MRSpecialDisplayMeshPolys_GE4_45d610(prims, verts, cmd, dst, &ctx, light, mode);
                dst = ctx.field_3c;
                cmd = ctx.field_40;
                count = ctx.field_44;
                break;
            }
        }
    next:
        index++;
        part += 0x2c;
        if (env->field_0a & 0x10)
            lw++;
    }
    if (rflags & 1)
        g_488720[0x40 / 4] = *(u32 *)(vp + 0x134);
    g_488720[0x44 / 4] = *(u32 *)(vp + 0x138);
    g_488720[0x48 / 4] = *(u32 *)(vp + 0x13c);
    g_488720[0x4c / 4] = *(u32 *)(vp + 0x140);
    g_488720[0x50 / 4] = *(u32 *)(vp + 0x144);
    if (rflags & 2)
        g_488720[0x34 / 4] = *(u8 *)(vp + 0x154) << 4;
    g_488720[0x38 / 4] = *(u8 *)(vp + 0x155) << 4;
    g_488720[0x3c / 4] = *(u8 *)(vp + 0x156) << 4;
}

/* FUNCTION 0x00452900 */
void MRAnimResolveMOFTextures_452900(ENV_LIST *list)
{
    PTR32(void) *item = list->items;
    s16 n = list->count;

    while (n--) {
        MRStaticResolveMOFTextures_45c020(*item);
        item++;
    }
}

/* FUNCTION 0x00452940 */
ANIM_ENV *MRAnimEnvSingleCreate_452940(void)
{
    ANIM_ENV *env = (ANIM_ENV *)MRAllocMem_446c60(0x50, "MRAN_ENV");

    env->prev = 0;
    env->next = 0;
    env->flags = 0x1c00;
    env->field_0a = 0;
    env->field_0c = 0;
    env->field_0e = 1;
    env->field_10 = 0;
    env->field_14 = 0;
    env->field_18 = 0;
    env->field_20.m = (ENV_MULTI *)(env + 1);
    env->field_20.m->field_10 = -1;
    env->field_20.m->field_12 = -1;
    env->field_20.m->field_0c = -1;
    env->field_20.m->field_0e = -1;
    env->field_20.m->field_0a = -1;
    env->field_20.m->field_14 = 0;
    env->field_20.m->field_18 = 0;
    env->field_20.m->field_1c = 0;
    env->field_20.m->field_20 = 0;
    env->field_20.m->field_24 = 0;
    env->field_20.m->field_28 = 0;
    g_MRNumber_of_anim_envs_499dfc++;
    return env;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_4529d0_0[1], pad_4529d0_1[1], pad_4529d0_2[1], pad_4529d0_3[1], pad_4529d0_4[1], pad_4529d0_5[1], pad_4529d0_6[1], pad_4529d0_7[1], pad_4529d0_8[1], pad_4529d0_9[1];

/* FUNCTION 0x004529d0 */
void MRAnimEnvSingleLoad_4529d0(ANIM_ENV *env, ANIM_DATA *data, u16 model, u16 part)
{
    ENV_MULTI *m = env->field_20.m;
    ANIM_MODEL *mod = data->field_10 + model;
    MODEL_PART *p = mod->field_08 + part;

    env->field_14 = data;
    env->field_18 = mod;
    m->field_00 = p;
    m->field_04 = 0;
    m->field_18 = 0;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_452a20_0[1], pad_452a20_1[1], pad_452a20_2[1], pad_452a20_3[1], pad_452a20_4[1], pad_452a20_5[1];

/* FUNCTION 0x00452a20 */
void MRAnimEnvCreateMeshes_452a20(ANIM_ENV *env, void *p, u16 n)
{
    if (env->flags & 4) {
        ENV_FLIP *f = env->field_20.f;
        u16 i;

        for (i = 0; i < f->field_08; i++) {
            if (f->field_00[i]) {
                f->field_04[i] = MRCreateMesh_457be0(env->field_14->field_18[f->field_00[i]->field_06], p, n, 1);
                f->field_04[i]->field_28 = env;
                f->field_04[i]->field_2c->field_04->field_00 = env;
                f->field_04[i]->field_2c->field_04->field_04 = i;
            }
        }
    } else if (env->flags & 0x4000) {
        ENV_SINGLE *s = env->field_20.s;

        s->field_00 = (MODEL_PART *)MRCreateMesh_457be0(env->field_14, p, n, 2);
        ((ANIM_OBJ *)s->field_00)->field_28 = env;
    } else {
        ENV_SINGLE *s = env->field_20.s;

        s->field_04 = MRCreateMesh_457be0(env->field_14->field_18[s->field_00->field_06], p, n, 1);
        s->field_04->field_28 = env;
        s->field_04->field_2c->field_04->field_00 = env;
        s->field_04->field_2c->field_04->field_04 = 0;
    }
}

/* FUNCTION 0x00452b40 */
void MRAnimLinkEnv_452b40(ANIM_ENV *env)
{
    if ((env->next = g_MRAnim_env_root_ptr_499e54->next) != 0)
        g_MRAnim_env_root_ptr_499e54->next->prev = env;
    g_MRAnim_env_root_ptr_499e54->next = env;
    env->prev = g_MRAnim_env_root_ptr_499e54;
}

/* FUNCTION 0x00452b70 */
void MRAnimKillEnv_452b70(ANIM_ENV *env)
{
    if (env->prev) {
        env->prev->next = env->next;
        if (env->next)
            env->next->prev = env->prev;
    }
    if (env->flags & 4) {
        ENV_FLIP *f = env->field_20.f;
        u16 i;

        if (f->field_34)
            MRFreeMem_446e00(f->field_34);
        for (i = 0; i < f->field_08; i++) {
            if (f->field_2c[i])
                MRFreeMem_446e00(f->field_2c[i]);
            if (f->field_38[i])
                MRFreeMem_446e00(f->field_38[i]);
        }
        if (f->field_00)
            MRFreeMem_446e00(f->field_00);
    } else {
        ENV_MULTI *m = env->field_20.m;

        if ((env->field_0a & 0x21) && m->field_14)
            MRFreeMem_446e00(m->field_14);
        if ((env->field_0a & 0x10) && m->field_1c)
            MRFreeMem_446e00(m->field_1c);
        if ((env->field_0a & 0x20) && m->field_20)
            MRFreeMem_446e00(m->field_20);
    }
    g_MRNumber_of_anim_envs_499dfc--;
    MRFreeMem_446e00(env);
}

/* FUNCTION 0x00452c60 */
void MRAnimUpdateEnvironments_452c60(void)
{
    ANIM_ENV *env;

    for (env = g_MRAnim_env_root_ptr_499e54->next; env; env = env->next) {
        if (env->flags & 0x2001)
            continue;
        if (env->flags & 0x400) {
            ENV_FLIP *f = env->field_20.f;
            s16 i = 0;

            do {
                s16 *cur;
                s16 *lim;

                if (env->flags & 4) {
                    if (f->field_08 == i || !f->field_00[i])
                        break;
                    if (f->field_1c[i] >= 0) {
                        cur = &f->field_18[i];
                        lim = &f->field_0c[i];
                        i++;
                    } else {
                        i++;
                        continue;
                    }
                } else {
                    i = -1;
                    if (env->flags & 0x4000) {
                        if (env->field_20.b->field_0e < 0)
                            continue;
                        cur = &env->field_20.b->field_0c;
                        lim = &env->field_20.b->field_06;
                    } else {
                        if (env->field_20.m->field_12 < 0)
                            continue;
                        cur = &env->field_20.m->field_10;
                        lim = &env->field_20.m->field_0a;
                    }
                }
                if (++env->field_0c >= env->field_0e || *cur == -1) {
                    env->field_0c = 0;
                    if (++*cur >= *lim) {
                        if (env->flags & 0x200) {
                            MRAnimEnvDestroyByDisplay_453d80(env);
                            goto next;
                        }
                        if (env->flags & 0x100)
                            (*cur)--;
                        else
                            *cur = 0;
                    }
                }
            } while (i >= 0);
        }
        if (env->flags & 0x4000) {
            ENV_SINGLE_B *s = env->field_20.b;

            ((s16 *)(PTR_OF(ANIM_OBJ *, s->field_00))->field_2c->field_04)[1] =
                env->field_14->field_38->entries[s->field_0e].field_02 + s->field_0c;
        }
next:
        ;
    }
    for (env = g_MRAnim_env_root_ptr_499e54->next; env; env = env->next) {
        if ((env->flags & 0x800) && !(env->flags & 0x2001))
            MRAnimEnvUpdateLWTransforms_453060(env);
    }
    for (env = g_MRAnim_env_root_ptr_499e54->next; env; env = env->next) {
        if ((env->field_0a & 8) && !(env->flags & 0x2001))
            PTR_OF(void (*)(ANIM_ENV *), env->field_1c)(env);
    }
    for (env = g_MRAnim_env_root_ptr_499e54->next; env; env = env->next) {
        if ((env->field_0a & 2) && !(env->flags & 0x2001))
            MRAnimEnvCheckEvents_453e70(env);
    }
}

/* FUNCTION 0x00452e20 */
ENV_INST *MRAnimAddEnvToViewport_452e20(ANIM_ENV *env, INST_OWNER *owner, s16 arg)
{
    ENV_INST *inst;
    ENV_INST *list;

    if (env->flags & 4) {
        PTR32(ANIM_OBJ) *obj = env->field_20.f->field_04;
        PTR32(void) *item;
        u8 n = env->field_20.f->field_08;
        u16 count = n;

        inst = (ENV_INST *)MRAllocMem_446c60(count * 4 + 0x1c, "MRANENVI");
        inst->env = env;
        inst->owner = owner;
        inst->count = count;
        item = inst->items = inst->inline_1c;
        while (n--) {
            *item = MRAddObjectToViewport_44de00(*obj, owner, arg);
            obj++;
            item++;
        }
    } else {
        inst = (ENV_INST *)MRAllocMem_446c60(0x20, "MRANENVI");
        inst->env = env;
        inst->owner = owner;
        inst->count = 1;
        inst->items = inst->inline_1c;
        if (env->flags & 0x4000)
            inst->inline_1c[0] = MRAddObjectToViewport_44de00(env->field_20.s->field_00, owner, arg);
        else
            inst->inline_1c[0] = MRAddObjectToViewport_44de00(env->field_20.s->field_04, owner, arg);
    }
    env->field_10++;
    list = owner->field_100;
    if ((inst->field_00 = list->field_00) != 0)
        list->field_00->field_04 = inst;
    list->field_00 = inst;
    inst->field_04 = list;
    inst->field_12 = 0;
    inst->field_18 = 0;
    return inst;
}

/* FUNCTION 0x00452f40 */
ANIM_ENV *MRAnimEnvSingleCreateWhole_452f40(ANIM_DATA *data, u16 model, u16 n, void *p)
{
    ANIM_ENV *env = MRAnimEnvSingleCreate_452940();

    MRAnimEnvSingleLoad_4529d0(env, data, model, 0);
    MRAnimEnvCreateMeshes_452a20(env, p, n);
    MRAnimLinkEnv_452b40(env);
    return env;
}

/* FUNCTION 0x00452f80 */
void MRAnimEnvGetPartTransform_452f80(ANIM_ENV *env, KEY_RESULT *out, u16 part, u16 arg)
{
    KEY_REQ req;
    KEY_OUT *key;
    ENV_MULTI *m;

    if (env->flags & 4) {
        ENV_FLIP *f = env->field_20.f;

        req.entry = f->field_00[part]->field_08->field_04 + f->field_1c[part];
        req.part = part;
        req.field_06 = arg;
        req.field_08 = f->field_18[part];
    } else {
        m = env->field_20.m;
        req.entry = m->field_00->field_08->field_04 + m->field_12;
        req.part = 0;
        req.field_06 = arg;
        req.field_08 = m->field_10;
    }
    key = MRAnimCalculatePartTransform_453550(env, &req);
    out->field_00 = key->field_00;
    out->field_04 = key->field_04;
    out->field_08 = key->field_08;
    out->field_0c = key->field_0c;
    out->field_10 = key->field_10;
    out->field_14 = g_MRTemp_svec_h_4ab678[0];
    out->field_18 = g_MRTemp_svec_h_4ab678[1];
    out->field_1c = g_MRTemp_svec_h_4ab678[2];
}

/* FUNCTION 0x00453060 */
void MRAnimEnvUpdateLWTransforms_453060(ANIM_ENV *env)
{
    u16 key;
    ENTRY16 *e;
    u16 i;

    if (!(env->field_0a & 0x10))
        return;
    if (env->flags & 4) {
        ENV_FLIP *f = env->field_20.f;
        PTR32(MODEL_PART) *parts = f->field_00;
        PTR32(ANIM_OBJ) *objs = f->field_04;

        for (i = 0; i < f->field_08; i++, parts++, objs++) {
            s16 anim = f->field_1c[i];
            s16 frame;

            if (anim < 0)
                continue;
            frame = f->field_18[i];
            if (frame < 0)
                continue;
            e = (*parts)->field_08->field_04 + anim;
            key = frame;
            if (*(char *)env->field_14 == '1')
                key = e->field_08[key];
            else
                key = e->field_08[key] - 1;
            if (f->field_14[i] != anim || f->field_10[i] != key ||
                (!((*objs)->field_0a & 0x80) && ((PTR_OF(u8 *, (*objs)->field_0c[0]))[8] & 0x10))) {
                f->field_14[i] = anim;
                f->field_10[i] = key;
                g_MRWorldtrans_ptr_4ab620 = ((*objs)->field_0a & 0x80) ? PTR_OF(MATRIX *, (*objs)->field_0c[0])
                                                             : PTR_OF(MATRIX *, (*objs)->field_0c[0]) + 3;
                MRAnimEnvUpdateModelLWTransforms_453290(env, e, frame, i);
            }
        }
    } else {
        ENV_MULTI *m = env->field_20.m;
        s16 frame;
        ANIM_OBJ *obj = PTR_OF(ANIM_OBJ *, m->field_04);

        if (m->field_12 < 0)
            return;
        frame = m->field_10;
        if (frame < 0)
            return;
        e = m->field_00->field_08->field_04 + m->field_12;
        key = frame;
        if (*(char *)env->field_14 == '1')
            key = e->field_08[key];
        else
            key = e->field_08[key] - 1;
        if (m->field_0e != m->field_12 || m->field_0c != key ||
            (!(obj->field_0a & 0x80) && ((PTR_OF(u8 *, obj->field_0c[0]))[8] & 0x10))) {
            m->field_0e = m->field_12;
            m->field_0c = key;
            g_MRWorldtrans_ptr_4ab620 = (obj->field_0a & 0x80) ? PTR_OF(MATRIX *, obj->field_0c[0])
                                                     : PTR_OF(MATRIX *, obj->field_0c[0]) + 3;
            MRAnimEnvUpdateModelLWTransforms_453290(env, e, frame, 0);
        }
    }
}

/* FUNCTION 0x00453290 */
void MRAnimEnvUpdateModelLWTransforms_453290(ANIM_ENV *env, ENTRY16 *entry, s16 arg, u16 part)
{
    u16 count = ((u16 *)entry)[1];
    u8 *flags = 0;
    MATRIX *out;
    u16 i;
    KEY_REQ req;
    KEY_OUT *key;
    VECTOR vec;

    if (env->flags & 4) {
        out = ((PTR32(MATRIX) *)env->field_20.f->field_34)[part];
        if (env->field_20.f->field_2c)
            flags = ((PTR32(u8) *)env->field_20.f->field_2c)[part];
    } else {
        out = env->field_20.m->field_1c;
        flags = env->field_20.m->field_14;
    }
    for (i = 0; i < count; i++, out++) {
        if (!flags || !(flags[i] & 8)) {
            req.entry = entry;
            req.part = part;
            req.field_06 = i;
            req.field_08 = arg;
            key = MRAnimCalculatePartTransform_453550(env, &req);
            Func_447c70(g_MRWorldtrans_ptr_4ab620, key, out);
            Func_447400(g_MRWorldtrans_ptr_4ab620, g_MRTemp_svec_h_4ab678, &vec);
            out->t[0] = g_MRWorldtrans_ptr_4ab620->t[0] + vec.vx;
            out->t[1] = g_MRWorldtrans_ptr_4ab620->t[1] + vec.vy;
            out->t[2] = g_MRWorldtrans_ptr_4ab620->t[2] + vec.vz;
        }
    }
}

/* FUNCTION 0x004533b0 */
u8 MRAnimEnvSingleSetPartFlags_4533b0(ANIM_ENV *env, u16 part, u8 flag)
{
    ENV_MULTI *m = env->field_20.m;

    if (!m->field_14) {
        u16 n = (m->field_00->field_04 + 3) & 0xfffc;
        u8 *p = m->field_14 = MRAllocMem_446c60(n, "PARTFLGS");

        while (n--)
            *p++ = 1;
    }
    m->field_14[part] |= flag;
    return m->field_14[part];
}

/* FUNCTION 0x00453430 */
u8 MRAnimEnvSingleClearPartFlags_453430(ANIM_ENV *env, u16 part, u8 flag)
{
    ENV_MULTI *m = env->field_20.m;

    if (!m->field_14) {
        u16 n = (m->field_00->field_04 + 3) & 0xfffc;
        u8 *p = m->field_14 = MRAllocMem_446c60(n, "PARTFLGS");

        while (n--)
            *p++ = 1;
    }
    m->field_14[part] &= ~flag;
    return m->field_14[part];
}

/* FUNCTION 0x004534b0 */
void *MRAnimEnvSingleCreateLWTransforms_4534b0(ANIM_ENV *env)
{
    ENV_MULTI *m = env->field_20.m;

    m->field_1c = MRAllocMem_446c60(m->field_00->field_04 << 5, "LW_TRANS");
    env->field_0a |= 0x10;
    return m->field_1c;
}

/* FUNCTION 0x004534e0 */
void MRAnimEnvSingleSetImportedTransform_4534e0(ANIM_ENV *env, u16 part, void *value)
{
    ENV_MULTI *m = env->field_20.m;

    if (!m->field_20) {
        u16 n = m->field_00->field_04;
        PTR32(void) *p;

        m->field_20 = p = (PTR32(void) *)MRAllocMem_446c60(n << 2, "IM_TRANS");

        while (n--)
            *p++ = 0;
    }
    ((PTR32(void) *)m->field_20)[part] = value;
    env->field_0a |= 0x20;
}

/* Fetches the key for one part of an animation frame and applies any
 * part transform. */

/* FUNCTION 0x00453550 */
KEY_OUT *MRAnimCalculatePartTransform_453550(ANIM_ENV *env, KEY_REQ *req)
{
    char *hdr;
    s16 q[4];
    s8 *p1;
    MATRIX *b;
    s8 *p0;
    KEY_MAT *key;
    s8 *p;
    s16 *r0;
    u16 count;
    u16 frame;
    s16 *ps;
    u16 part;
    u8 type;
    ENTRY16 *e;
    MATRIX *a;
    u16 idx;
    s16 *r1;
    VECTOR vec;
    KEY_OUT *out;
    s32 w;
    s32 size;
    s32 x;
    s32 y;
    s32 z;

    key = 0;
    part = req->part;
    idx = req->field_06;
    e = req->entry;
    count = ((u16 *)e)[1];
    hdr = (char *)env->field_14;
    if (hdr[0] == '1')
        frame = e->field_08[(u16)*(ps = &req->field_08)];
    else
        frame = e->field_08[(u16)*(ps = &req->field_08)] - 1;
    type = hdr[1];
    switch (type) {
    case '0':
        key = (KEY_MAT *)(*(PTR32(u8) *)(*(PTR32(u8) *)(hdr + 0x14) + 0xc) +
                          e->field_0c[frame * count + idx] * 0x18);
        break;
    case '1': {
        p = (s8 *)(*(PTR32(u8) *)(*(PTR32(u8) *)(hdr + 0x14) + 0xc) +
                   e->field_0c[frame * count + idx] * 0x10);

        g_4ab600.m[0] = p[0] << 5;
        g_4ab600.m[1] = p[1] << 5;
        g_4ab600.m[2] = p[2] << 5;
        g_4ab600.m[3] = p[3] << 5;
        g_4ab600.m[4] = p[4] << 5;
        g_4ab600.m[5] = p[5] << 5;
        g_4ab600.m[6] = p[6] << 5;
        g_4ab600.m[7] = p[7] << 5;
        g_4ab600.m[8] = p[8] << 5;
        g_4ab600.t[0] = *(s16 *)(p + 10);
        g_4ab600.t[1] = *(s16 *)(p + 12);
        g_4ab600.t[2] = *(s16 *)(p + 14);
        key = &g_4ab600;
        break;
    }
    case '2':
    case '4': {
        size = g_488c20[type - '0'];

        if (e->field_06 & 2) {
            u16 *fr;
            u16 t;

            fr = e->field_08 + (u16)*ps * 3;
            p0 = (s8 *)(*(PTR32(u8) *)(*(PTR32(u8) *)(hdr + 0x14) + 0xc) + e->field_0c[fr[0] * count + idx] * size);
            p1 = (s8 *)(*(PTR32(u8) *)(*(PTR32(u8) *)(hdr + 0x14) + 0xc) + e->field_0c[fr[1] * count + idx] * size);
            t = fr[2];

            MRInterpolateQuaternionsBToMatrix_45b410(p0, p1, &g_4ab600, t);
            if (type == '4' && ((p0[13] & 1) || (p1[13] & 1))) {
                w = 0x1000 - t;

                x = ((p1[10] * t + p0[10] * w) * 0x80) >> 12;
                y = ((p1[11] * t + p0[11] * w) * 0x80) >> 12;
                z = ((p1[12] * t + p0[12] * w) * 0x80) >> 12;
                g_4ab630.m[0][0] = x;
                g_4ab630.m[1][1] = y;
                g_4ab630.m[2][2] = z;
                Func_447ab0(&g_4ab630, (MATRIX *)&g_4ab600);
            }
            w = 0x1000 - t;
            g_4ab600.t[0] = (*(s16 *)(p1 + 4) * t + *(s16 *)(p0 + 4) * w) >> 12;
            g_4ab600.t[1] = (*(s16 *)(p1 + 6) * t + *(s16 *)(p0 + 6) * w) >> 12;
            g_4ab600.t[2] = (*(s16 *)(p1 + 8) * t + *(s16 *)(p0 + 8) * w) >> 12;
        } else {
            p = (s8 *)(*(PTR32(u8) *)(*(PTR32(u8) *)(hdr + 0x14) + 0xc) +
                       e->field_0c[frame * count + idx] * size);

            MRQuaternionBToMatrix_45b5d0(p, &g_4ab600);
            if (type == '4' && (p[13] & 1)) {
                x = p[10] << 7;
                y = p[11] << 7;
                z = p[12] << 7;
                g_4ab630.m[0][0] = x;
                g_4ab630.m[1][1] = y;
                g_4ab630.m[2][2] = z;
                Func_447ab0(&g_4ab630, (MATRIX *)&g_4ab600);
            }
            g_4ab600.t[0] = *(s16 *)(p + 4);
            g_4ab600.t[1] = *(s16 *)(p + 6);
            g_4ab600.t[2] = *(s16 *)(p + 8);
        }
        key = &g_4ab600;
        break;
    }
    case '3':
    case '5': {
        size = g_488c20[type - '0'];

        if (e->field_06 & 2) {
            u16 *fr;
            u16 t;

            fr = e->field_08 + (u16)*ps * 3;
            r0 = (s16 *)(*(PTR32(u8) *)(*(PTR32(u8) *)(hdr + 0x14) + 0xc) + e->field_0c[fr[0] * count + idx] * size);
            r1 = (s16 *)(*(PTR32(u8) *)(*(PTR32(u8) *)(hdr + 0x14) + 0xc) + e->field_0c[fr[1] * count + idx] * size);
            t = fr[2];

            MRInterpolateQuaternions_45b270(r0, r1, q, t);
            MRQuaternionToMatrix_45b0d0(q, &g_4ab600);
            if (type == '5' && ((((u8 *)r0)[0x11] & 1) || (((u8 *)r1)[0x11] & 1))) {
                w = 0x1000 - t;

                x = ((((s8 *)r1)[0xe] * t + ((s8 *)r0)[0xe] * w) * 0x80) >> 12;
                y = ((((s8 *)r1)[0xf] * t + ((s8 *)r0)[0xf] * w) * 0x80) >> 12;
                z = ((((s8 *)r1)[0x10] * t + ((s8 *)r0)[0x10] * w) * 0x80) >> 12;
                g_4ab630.m[0][0] = x;
                g_4ab630.m[1][1] = y;
                g_4ab630.m[2][2] = z;
                Func_447ab0(&g_4ab630, (MATRIX *)&g_4ab600);
            }
            w = 0x1000 - t;
            g_4ab600.t[0] = (r1[4] * t + r0[4] * w) >> 12;
            g_4ab600.t[1] = (r1[5] * t + r0[5] * w) >> 12;
            g_4ab600.t[2] = (r1[6] * t + r0[6] * w) >> 12;
        } else {
            s16 *r = (s16 *)(*(PTR32(u8) *)(*(PTR32(u8) *)(hdr + 0x14) + 0xc) +
                             e->field_0c[frame * count + idx] * size);

            MRQuaternionToMatrix_45b0d0(r, &g_4ab600);
            if (type == '5' && (((u8 *)r)[0x11] & 1)) {
                x = ((s8 *)r)[0xe] << 7;
                y = ((s8 *)r)[0xf] << 7;
                z = ((s8 *)r)[0x10] << 7;
                g_4ab630.m[0][0] = x;
                g_4ab630.m[1][1] = y;
                g_4ab630.m[2][2] = z;
                Func_447ab0(&g_4ab630, (MATRIX *)&g_4ab600);
            }
            g_4ab600.t[0] = r[4];
            g_4ab600.t[1] = r[5];
            g_4ab600.t[2] = r[6];
        }
        key = &g_4ab600;
        break;
    }
    }
    a = 0;
    b = 0;
    if (env->field_0a & 0x20) {
        u8 flags;
        PTR32(void) *tab;

        if (env->flags & 4) {
            tab = ((PTR32(PTR32(void)) *)env->field_20.f->field_38)[part];
            if (tab && tab[idx]) {
                flags = ((PTR32(u8) *)env->field_20.f->field_2c)[part][idx];
                if (flags & 2)
                    a = (MATRIX *)tab[idx];
                else if (flags & 4)
                    b = (MATRIX *)tab[idx];
            }
        } else {
            tab = env->field_20.m->field_20;
            if (tab && tab[idx]) {
                flags = env->field_20.m->field_14[idx];
                if (flags & 2)
                    a = (MATRIX *)tab[idx];
                else if (flags & 4)
                    b = (MATRIX *)tab[idx];
            }
        }
    }
    if (a) {
        Func_447c70((MATRIX *)key, (KEY_OUT *)a, (MATRIX *)&g_4ab600);
        g_MRTemp_svec_h_4ab678[0] = (s16)a->t[0];
        g_MRTemp_svec_h_4ab678[1] = (s16)a->t[1];
        g_MRTemp_svec_h_4ab678[2] = (s16)a->t[2];
        Func_447400((MATRIX *)key, g_MRTemp_svec_h_4ab678, &vec);
        out = (KEY_OUT *)&g_4ab600;
        g_MRTemp_svec_h_4ab678[0] = key->t[0] + vec.vx;
        g_MRTemp_svec_h_4ab678[1] = key->t[1] + vec.vy;
        g_MRTemp_svec_h_4ab678[2] = key->t[2] + vec.vz;
    } else if (b) {
        Func_447c70(b, (KEY_OUT *)key, (MATRIX *)&g_4ab600);
        out = (KEY_OUT *)&g_4ab600;
        g_MRTemp_svec_h_4ab678[0] = key->t[0] + (s16)b->t[0];
        g_MRTemp_svec_h_4ab678[1] = key->t[1] + (s16)b->t[1];
        g_MRTemp_svec_h_4ab678[2] = (s16)b->t[2] + key->t[2];
    } else {
        out = (KEY_OUT *)key;
        g_MRTemp_svec_h_4ab678[0] = key->t[0];
        g_MRTemp_svec_h_4ab678[1] = key->t[1];
        g_MRTemp_svec_h_4ab678[2] = key->t[2];
    }
    return out;
}

/* FUNCTION 0x00453d00 */
void MRAnimRemoveEnvInstanceFromViewportPhysically_453d00(ENV_INST *inst, s32 arg)
{
    u16 i;

    inst->field_04->field_00 = inst->field_00;
    if (inst->field_00)
        inst->field_00->field_04 = inst->field_04;
    for (i = 0; i < inst->count; i++)
        MRRemoveMeshInstanceFromViewportPhysically_44e2d0(inst->items[i], arg);
    if (!inst->field_12) {
        inst->env->field_10--;
        if (!inst->env->field_10)
            MRAnimKillEnv_452b70(inst->env);
    }
    MRFreeMem_446e00(inst);
}

/* FUNCTION 0x00453d80 */
void MRAnimEnvDestroyByDisplay_453d80(ANIM_ENV *env)
{
    if (env->flags & 4) {
        ENV_FLIP *f = env->field_20.f;
        u16 i;

        for (i = 0; i < f->field_08; i++)
            f->field_04[i]->field_0a |= 0x100;
    } else if (env->flags & 0x4000) {
        ((ANIM_OBJ *)env->field_20.s->field_00)->field_0a |= 0x100;
    } else {
        env->field_20.s->field_04->field_0a |= 0x100;
    }
    env->flags |= 0x2000;
}

/* FUNCTION 0x00453e00 */
void MRAnimEnvSingleSetAction_453e00(ANIM_ENV *env, s16 n)
{
    ENV_MULTI *m = env->field_20.m;

    if (n == -1) {
        m->field_12 = -1;
        m->field_0a = -1;
        m->field_10 = -1;
    } else {
        m->field_12 = n;
        m->field_0a = m->field_00->field_08->field_04[n].field_04;
        m->field_10 = -1;
    }
}

/* FUNCTION 0x00453e50 */
void MRAnimEnvSingleSetCel_453e50(ANIM_ENV *env, s16 n)
{
    ENV_MULTI *m = env->field_20.m;

    if (n == -1)
        m->field_10 = -1;
    else
        m->field_10 = n;
}

/* FUNCTION 0x00453e70 */
void MRAnimEnvCheckEvents_453e70(ANIM_ENV *env)
{
    s16 frame;
    s16 *t;
    EVENT_KEY *e;

    if (env->flags & 4) {
        ENV_FLIP *f = env->field_20.f;
        u16 i;

        if (f->field_30) {
            for (i = 0; i < f->field_08; i++) {
                if (f->field_30[i] && (frame = f->field_18[i]) >= 0) {
                    t = f->field_30[i][f->field_1c[i]];
                    if (t) {
                        e = (EVENT_KEY *)&t[frame];
                        if (*(u16 *)e != 0xffff)
                            g_events_499e20->field_10[e->id](*(s16 *)e, env);
                    }
                }
            }
        }
    } else {
        ENV_MULTI *m;

        m = env->field_20.m;
        frame = m->field_10;
        if (frame >= 0 && m->field_18) {
            t = m->field_18[m->field_12];
            if (t) {
                e = (EVENT_KEY *)&t[frame];
                if (*(u16 *)e != 0xffff)
                    g_events_499e20->field_10[e->id](*(s16 *)e, env);
            }
        }
    }
}

/* ---- Variables ---- */
#ifndef FROGGER_PORT
u16 g_MRNumber_of_anim_envs_499dfc;
MATRIX g_499e00;
PTR32(EVENT_SET) g_events_499e20;
u8 g_499e30[36];
PTR32(ANIM_ENV) g_MRAnim_env_root_ptr_499e54;
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u451580.h"
s32 g_488c20[6] = {
#include "488c20.h"
};
#endif
