/* FROGGER.EXE, functions 0x43e580 to 0x43e5a0. */
#include <stddef.h>
#include "frogger.h"

void Func_4300a0(u32 id, s32 loop);

extern s32 g_Game_map_theme_g_495118;



typedef struct OBJ_FLAGS {
    u8 pad_00[0xa];
    u16 flags;     /* 0x0a */
} OBJ_FLAGS;

typedef struct OBJ_FLAGS0C {
    u8 pad_00[0xc];
    u16 flags;     /* 0x0c */
} OBJ_FLAGS0C;

/* 400-byte input records at 0x49a000: 64 held bits first. */
typedef struct INPUT_43E {
    unsigned __int64 held;
    u8 pad_08[0x190 - 8];
} INPUT_43E;

/* PSX-style rotation matrix with translation. */
typedef struct MATRIX_43E {
    s16 m[3][3];
    s16 pad_12;
    s32 t[3];
} MATRIX_43E;



/* Animation sets: a count at 0xc, then 0x2c-byte entries from 0x10. */
typedef struct ANIM_ENTRY {
    u8 pad_00[0xc];
    s32 field_0c;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1c;
    s32 field_20;
    s32 field_24;
    s32 field_28;
} ANIM_ENTRY;

typedef struct ANIM_SET {
    u8 pad_00[0xc];
    s32 count;
    ANIM_ENTRY entries[1];
} ANIM_SET;

typedef struct FLAGS1E_442 {
    u8 pad_00[0x1e];
    u16 flags;     /* 0x1e */
} FLAGS1E_442;

typedef struct STATE_442 {
    u8 pad_00[8];
    u16 flags;     /* 0x08 */
} STATE_442;

/* Camera glide between the four views on the high-score screen. */
typedef struct OBJ2C_444 {
    u8 pad_00[0xc];
    u16 flags;     /* 0x0c */
    s16 field_0e;
    u8 pad_10[4];
    s32 field_14;
} OBJ2C_444;

typedef struct OBJ_444 {
    u8 pad_00[0x2c];
    PTR32(OBJ2C_444) field_2c;
} OBJ_444;

/* One 0x84-byte record per pad at 0x47d070. */
typedef struct PAD_441 {
    s32 kind;
    s32 field_04;
    u8 pad_08[0x3c];
    s32 input;     /* 0x44 */
    u8 pad_48[0x84 - 0x48];
} PAD_441;
typedef char check_pad_441[sizeof(PAD_441) == 0x84 ? 1 : -1];

typedef struct FLAGS08_441 {
    u8 pad_00[8];
    u16 flags;     /* 0x08 */
} FLAGS08_441;

typedef struct TEXINFO_443 {
    u8 pad_00[2];
    u8 w;          /* 0x02 */
    u8 pad_03[7];
    u16 field_0a;
    u8 pad_0c[4];
} TEXINFO_443;

typedef struct PART_443 {
    u8 pad_00[0xc];
    u16 flags;     /* 0x0c */
    u16 field_0e;
    u8 r, g, b, a; /* 0x10 */
    s32 field_14;
    u8 pad_18[0x1a];
    u16 field_32;
    u16 field_34;
} PART_443;

typedef struct MODEL_443 {
    u8 pad_00[0x2c];
    PTR32(PART_443) field_2c;
} MODEL_443;

/* Five rows of numbers, their sum, then the next entry of the zone table. */
typedef struct ZONE_444 {
    s32 id;
    s32 field_04;
    u8 pad_08[0x24];
    PTR32(u8) field_2c;
    u8 pad_30[0x2c];
} ZONE_444;

typedef struct FADE_440 {
    u8 pad_00[8];
    u8 r, g, b;    /* 0x08 */
    u8 pad_0b[0x24 - 0xb];
} FADE_440;

typedef struct APPFLAGS_440 {
    u8 pad_00[0x48];
    u32 field_48;
} APPFLAGS_440;



/* FUNCTION 0x0043E580 */
void PlayZoneComplete_43e580(void)
{
    Func_4300a0(g_Game_map_theme_g_495118 + 0x16, 0);
}
extern s32 g_481450;

/* FUNCTION 0x0043E5A0 */
void PlayLevelMusic_43e5a0(s32 id)
{
    if (id != -1) {
        Func_4300a0(id, 1);
        g_481450 = 0;
    }
}
/* ---- Variables ---- */
#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u43e580.h"
s8 g_481400[80] = {
#include "481400.h"
};
s32 g_481450 = {
#include "481450.h"
};
#endif
