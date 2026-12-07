/* FROGGER.EXE, functions 0x43d080 to 0x43d5d0. */
#include <stddef.h>
#include "frogger.h"

#ifdef FROGGER_PORT   /* the port's stand-in fills a native handle; the game keeps it in 4 bytes below */
__declspec(dllimport) s32 __stdcall RegOpenKeyExA(void *key, const char *sub, u32 opt, u32 sam, void **out);
#else
__declspec(dllimport) s32 __stdcall RegOpenKeyExA(void *key, const char *sub, u32 opt, u32 sam, PTR32(void) *out);
#endif
extern s32 g_48ad54;
extern PTR32(void) g_48bd5c;

/* FUNCTION 0x0043d080 */
void OptionsGetRegistryStatus_43d080(void)
{
    g_48ad54 = 0;
#ifdef FROGGER_PORT
    {
        void *key;
        if (RegOpenKeyExA((void *)0x80000002, "Software\\Hasbro Interactive\\Frogger\\Save", 0, 0xf003f, &key) == 0) {
            g_48bd5c = key;
            g_48ad54 = 1;
        }
    }
#else
    if (RegOpenKeyExA((void *)0x80000002, "Software\\Hasbro Interactive\\Frogger\\Save", 0, 0xf003f, &g_48bd5c) == 0)
        g_48ad54 = 1;
#endif
}
__declspec(dllimport) s32 __stdcall RegCloseKey(void *key);

/* FUNCTION 0x0043d0c0 */
void OptionsCloseRegistry_43d0c0(void)
{
    if (g_48ad54 == 1)
        RegCloseKey(g_48bd5c);
}

/* Frog selection rows, 0x84 bytes each. */
typedef struct SET9 {
    s32 v[9];
} SET9;

typedef struct ROW84 {
    s32 field_00;
    s32 field_04;
    SET9 field_08;
    s32 field_2c[6];
    s32 field_44;
    SET9 field_48;
    s32 field_6c[6];
} ROW84;

extern ROW84 g_47d070[4];
void OptionsSaveSaveData_43d0e0(void);

__declspec(dllimport) s32 __stdcall RegCreateKeyExA(void *key, const char *sub, u32 res, char *cls, u32 opt, u32 sam, void *sa, void **out, u32 *disp);
__declspec(dllimport) s32 __stdcall RegSetValueExA(void *key, const char *name, u32 res, u32 type, const u8 *data, u32 size);
int sprintf(char *d, const char *fmt, ...);

typedef struct B200_43D5D0 {
    s32 v[0x32];
} B200_43D5D0;

typedef struct B3600_43D5D0 {
    s32 v[0x384];
} B3600_43D5D0;

typedef struct B16_43D5D0 {
    s32 v[4];
} B16_43D5D0;

/* What the registry key holds, as this game has it (0x48ad60) and as it was read (0x48bd60). */
typedef struct SAVE_43D080 {
    s32 music;
    s32 sound;
    s32 language;
    s32 video;
    B16_43D5D0 field_10;
    s32 field_20[4];
    s32 levels[0x3c];       /* 0x30 */
    s32 frogs;              /* 0x120 */
    B200_43D5D0 scores;     /* 0x124 */
    B3600_43D5D0 level_scores;
} SAVE_43D080;              /* 0xffc */

extern SAVE_43D080 g_48ad60;
/* Unused names: they keep the next functions identical. */
typedef char pad_43d0e0_s0[1], pad_43d0e0_s1[1], pad_43d0e0_s2[1];
void EncodeSaveData_43d5d0(void);

/* Unused names: they keep the next functions identical. */
typedef char pad_43d0e0_0[1], pad_43d0e0_1[1], pad_43d0e0_2[1], pad_43d0e0_3[1], pad_43d0e0_4[1];

/* Save the options, key layouts, high scores and unlocked levels. */
/* FUNCTION 0x0043d0e0 */
void OptionsSaveSaveData_43d0e0(void)
{
    void *key;
    s32 sum;
    char name[0x100];
    s32 i;

    EncodeSaveData_43d5d0();
    RegCreateKeyExA((void *)0x80000002, "Software\\Hasbro Interactive\\Frogger\\Save", 0, 0, 0, 0xf003f, 0, &key, 0);
    RegSetValueExA(key, "Music Volume", 0, 4, (u8 *)&g_48ad60.music, 4);
    RegSetValueExA(key, "Sound Volume", 0, 4, (u8 *)&g_48ad60.sound, 4);
    RegSetValueExA(key, "Language", 0, 4, (u8 *)&g_48ad60.language, 4);
    RegSetValueExA(key, "Video", 0, 4, (u8 *)&g_48ad60.video, 4);
    for (i = 0; i < 4; i++) {
        sprintf(name, "keyboard %d", i);
        RegSetValueExA(key, name, 0, 3, (u8 *)&g_47d070[i], sizeof(ROW84));
    }
    RegSetValueExA(key, "Game high scores", 0, 3, (u8 *)&g_48ad60.scores, sizeof(g_48ad60.scores));
    RegSetValueExA(key, "Level high scores", 0, 3, (u8 *)&g_48ad60.level_scores, sizeof(g_48ad60.level_scores));
    RegSetValueExA(key, "Selectable Levels", 0, 3, (u8 *)g_48ad60.levels, sizeof(g_48ad60.levels));
    RegSetValueExA(key, "Number Of Golden Frogs", 0, 4, (u8 *)&g_48ad60.frogs, 4);
    sum = g_48ad60.frogs;
    for (i = 0; i < 0x3c; i++)
        sum += g_48ad60.levels[i];
    sum += g_48ad60.music;
    RegSetValueExA(key, "Security", 0, 4, (u8 *)&sum, 4);
    RegCloseKey(key);
}

__declspec(dllimport) s32 __stdcall RegQueryValueExA(void *key, const char *name, u32 *res, u32 *type, u8 *data, u32 *size);
extern SAVE_43D080 g_48bd60;
/* Unused names: they keep the next functions identical. */
typedef char pad_43d280_s0[1], pad_43d280_s1[1], pad_43d280_s2[1], pad_43d280_s3[1], pad_43d280_s4[1], pad_43d280_s5[1], pad_43d280_s6[1];
extern B200_43D5D0 g_hiscores_477400;
extern B3600_43D5D0 g_Level_high_scores_4774c8;
extern u8 g_4853d8;
extern u8 g_4853dc;
extern s32 g_47f618;
extern s32 g_Sel_arcade_levels_471cb8[][0x17];
extern u32 g_Gold_frogs_496d68;
void DecodeSaveData_43d570(void);

/* Load the options, key layouts, high scores and unlocked levels. */
/* FUNCTION 0x0043d280 */
void OptionsLoadSaveData_43d280(void)
{
    u32 size;
    u32 type;
    s32 frogs;
    s32 security;
    s32 levels_ok;
    ROW84 row;
    char name[0x100];
    s32 i;
    s32 sum;
    s32 *q;
    s32 *r;
    s32 *p;

    OptionsGetRegistryStatus_43d080();
    if (g_48ad54 == 1) {
        size = 0xf0;
        if (RegQueryValueExA(g_48bd5c, "Selectable Levels", 0, &type, (u8 *)g_48bd60.levels, &size) == 0)
            levels_ok = 1;
        else
            levels_ok = 0;
        size = 4;
        if (RegQueryValueExA(g_48bd5c, "Number Of Golden Frogs", 0, &type, (u8 *)&g_48bd60.frogs, &size) == 0)
            frogs = g_48bd60.frogs;
        else
            frogs = 0;
        size = 0xc8;
        if (RegQueryValueExA(g_48bd5c, "Game high scores", 0, &type, (u8 *)&g_48bd60.scores, &size) == 0)
            g_hiscores_477400 = g_48bd60.scores;
        size = 0xe10;
        if (RegQueryValueExA(g_48bd5c, "Level high scores", 0, &type, (u8 *)&g_48bd60.level_scores, &size) == 0)
            g_Level_high_scores_4774c8 = g_48bd60.level_scores;
        size = 4;
        if (RegQueryValueExA(g_48bd5c, "Music Volume", 0, &type, (u8 *)&g_48bd60.music, &size) == 0)
            g_4853d8 = (u8)g_48bd60.music;
        if (RegQueryValueExA(g_48bd5c, "Sound Volume", 0, &type, (u8 *)&g_48bd60.sound, &size) == 0)
            g_4853dc = (u8)g_48bd60.sound;
        if (RegQueryValueExA(g_48bd5c, "Video", 0, &type, (u8 *)&g_48bd60.video, &size) == 0)
            g_47f618 = g_48bd60.video;
        RegQueryValueExA(g_48bd5c, "Language", 0, &type, (u8 *)&g_48bd60.language, &size);
        for (i = 0; i < 4; i++) {
            sprintf(name, "keyboard %d", i);
            size = sizeof(ROW84);
            if (RegQueryValueExA(g_48bd5c, name, 0, &type, (u8 *)&row, &size) == 0)
                g_47d070[i] = row;
        }
        size = 4;
        if (RegQueryValueExA(g_48bd5c, "Security", 0, &type, (u8 *)&security, &size) == 0) {
            sum = frogs + g_4853d8;
            for (r = g_48bd60.levels; r < &g_48bd60.levels[0x3c]; r++)
                sum += *r;
            if (sum == security) {
                if (levels_ok == 1) {
                    p = g_Sel_arcade_levels_471cb8[0];
                    if (*p != -1) {
                        q = g_48bd60.levels;
                        do {
                            p[0xc] = *q;
                            p += 0x17;
                            q++;
                        } while (*p != -1);
                    }
                }
                g_Gold_frogs_496d68 = frogs;
            }
        }
        DecodeSaveData_43d570();
        OptionsCloseRegistry_43d0c0();
    }
}

extern s32 g_Sel_arcade_levels_471cb8[][0x17];
extern u32 g_Gold_frogs_496d68;

/* FUNCTION 0x0043d570 */
void DecodeSaveData_43d570(void)
{
    s32 *p;

    if (g_Gold_frogs_496d68 & 0x10) {
        p = g_Sel_arcade_levels_471cb8[0];
        for (; *p != -1; p += 0x17) {
            if (*p == 0x12) {
                *p = 0x13;
                return;
            }
        }
    } else {
        p = g_Sel_arcade_levels_471cb8[0];
        for (; *p != -1; p += 0x17) {
            if (*p == 0x13) {
                *p = 0x12;
                return;
            }
        }
    }
}

/* Unused names: they keep the next functions identical. */
typedef char pad_43d5d0_s0[1];

extern u8 g_4853d8;
extern u8 g_4853dc;
extern B16_43D5D0 g_Frog_current_control_methods_46f0a8;
extern B200_43D5D0 g_hiscores_477400;
extern B3600_43D5D0 g_Level_high_scores_4774c8;
void SelectSetLevelFlags_40eaa0(s32 id, s32 flags);

/* FUNCTION 0x0043d5d0 */
void EncodeSaveData_43d5d0(void)
{
    s32 *p;
    s32 i;

    g_48ad60.music = g_4853d8;
    g_48ad60.sound = g_4853dc;
    for (p = g_Sel_arcade_levels_471cb8[0]; *p != -1; p += 0x17) {
        if (*p == 0x13) {
            SelectSetLevelFlags_40eaa0(0x13, 7);
            break;
        }
    }
    g_48ad60.field_10.v[0] = g_Frog_current_control_methods_46f0a8.v[0];
    g_48ad60.field_10.v[1] = g_Frog_current_control_methods_46f0a8.v[1];
    g_48ad60.field_10.v[2] = g_Frog_current_control_methods_46f0a8.v[2];
    g_48ad60.field_10.v[3] = g_Frog_current_control_methods_46f0a8.v[3];
    g_48ad60.scores = g_hiscores_477400;
    g_48ad60.level_scores = g_Level_high_scores_4774c8;
    for (p = g_Sel_arcade_levels_471cb8[0], i = 0; *p != -1; p += 0x17, i++)
        g_48ad60.levels[i] = p[0xc];
    g_48ad60.frogs = g_Gold_frogs_496d68;
}
/* ---- Variables ---- */
#ifndef FROGGER_PORT
s32 g_48ad54;
SAVE_43D080 g_48ad60;
PTR32(void) g_48bd5c;
SAVE_43D080 g_48bd60;
#endif
