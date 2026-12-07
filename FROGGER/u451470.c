/* FROGGER.EXE, functions 0x451470 to 0x451560. */
#include <stddef.h>
#include <string.h>
#include "frogger.h"

void *MRAllocMem_446c60(u32 size, const char *name);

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
    u32 field_08[2];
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
    u32 field_0c[3];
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

extern u16 g_MRNumber_of_anim_envs_499dfc;

/* FUNCTION 0x00451470 */
ANIM_ENV *MRAnimEnvFlipbookCreate_451470(void)
{
    ANIM_ENV *env = (ANIM_ENV *)MRAllocMem_446c60(0x38, "MRAN_ENV");

    env->prev = 0;
    env->next = 0;
    env->flags = 0x5c00;
    env->field_0a = 0;
    env->field_0c = 0;
    env->field_0e = 1;
    env->field_10 = 0;
    env->field_14 = 0;
    env->field_18 = 0;
    env->field_20.s = (ENV_SINGLE *)(env + 1);
    env->field_20.s->field_10 = 0;
    g_MRNumber_of_anim_envs_499dfc++;
    return env;
}

/* FUNCTION 0x004514c0 */
void MRAnimEnvFlipbookLoad_4514c0(ANIM_ENV *env, ANIM_DATA *data)
{
    env->field_14 = data;
}

void MRAnimEnvCreateMeshes_452a20(ANIM_ENV *env, void *p, u16 n);
void MRAnimLinkEnv_452b40(ANIM_ENV *env);

/* FUNCTION 0x004514d0 */
ANIM_ENV *MRAnimEnvFlipbookCreateWhole_4514d0(ANIM_DATA *data, u16 n, void *p)
{
    ANIM_ENV *env = MRAnimEnvFlipbookCreate_451470();

    MRAnimEnvFlipbookLoad_4514c0(env, data);
    MRAnimEnvCreateMeshes_452a20(env, p, n);
    MRAnimLinkEnv_452b40(env);
    return env;
}

/* FUNCTION 0x00451510 */
void MRAnimEnvFlipbookSetAction_451510(ANIM_ENV *env, s16 n)
{
    ENV_SINGLE_B *s = env->field_20.b;

    if (n == -1) {
        s->field_0e = -1;
        s->field_06 = -1;
        s->field_0c = -1;
    } else {
        s->field_0e = n;
        s->field_06 = env->field_14->field_38->entries[n].field_00;
        s->field_0c = -1;
    }
}

/* FUNCTION 0x00451560 */
void MRAnimEnvFlipbookSetCel_451560(ANIM_ENV *env, s16 n)
{
    ENV_SINGLE_B *s = env->field_20.b;

    if (n == -1)
        s->field_0c = -1;
    else
        s->field_0c = n;
}
