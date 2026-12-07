/* FROGGER.EXE, functions 0x4231e0 to 0x423c00. */
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <io.h>
#include <fcntl.h>
#include "frogger.h"

#ifdef FROGGER_PORT   /* the port's names for these */
#define WinMain Func_4231e0
#define open _open
#define close _close
#endif
extern u8 g_Game_map_theme_g_495118;
extern s32 g_49476c;
extern u32 g_495124;

typedef void *HKEY;
__declspec(dllimport) s32 __stdcall RegOpenKeyExA(HKEY key, const char *sub, u32 opt, u32 sam, HKEY *out);
void Func_423b00(void);

s32 MRLoadResource_459120(s32 track);
void MRProcessResource_4593a0(s32 track);
void MRUnloadResource_459480(s32 track);
void __stdcall FrameRateTimerCallBack_4238c0(u32 id, u32 msg, u32 user, u32 dw1, u32 dw2);

__declspec(dllimport) s32 __stdcall RegQueryValueExA(HKEY key, const char *name, u32 *res, u32 *type, u8 *data, u32 *size);
void Func_423a50(void);

/* CD drive letter, 0 when the disc was not found. */
extern char g_cd_drive_496f80;

typedef struct APP_WINDOW {
    PTR32(void) instance;
    PTR32(void) hwnd;
} APP_WINDOW;
extern PTR32(APP_WINDOW) g_MRDisplay_ptr_488980;
s32 Func_423a10(void);
void __stdcall Func_423900(u32 id, u32 msg, u32 user, u32 dw1, u32 dw2);

extern u32 g_Game_flags_494774;
s32 __stdcall Func_423970(void *hwnd, u32 msg, s32 wp, s32 lp);
extern s32 g_46f890;
s32 MCCloseCDAudio_4467c0(void);
void Func_4239c0(void);

/* Startup entry point: the C runtime calls it at 0x466266, in WinMainCRTStartup. */
s32 MCOpenCDAudio_4465a0(char drive);
s32 Func_457200(void *proc, void *inst, const char *name);
void Func_4485c0(void);
s32 MRInitMem_446b80(s32 size);
u32 __stdcall Func_457470(void);
s32 MRInitialiseResources_458e40(const char *file, const char *a, s32 b, const char *ext, const char *path, s32 c);
void Func_446c40(void);
void MRSetFileProcess_459100(s32 slot, void *proc);
s32 Func_437120(void);
s32 Func_437140(void);
s32 Func_437170(void);
s32 Func_4371e0(void);
s32 __stdcall Func_457aa0(void);
void __stdcall Func_4590e0(void);
s32 MRInitialiseInput_44fd00(void);
void __stdcall Func_457b20(void);
void MRInitialiseCallbacks_44d000(void);
__declspec(dllimport) s32 __stdcall RegQueryValueExA(HKEY key, const char *name, u32 *res, u32 *type, u8 *data, u32 *size);
s32 MRInitialise_447e90(void *proc, s32 a);
void Func_44fdc0(void);
void *Func_457b50(s32 count, void *proc);
void Func_4480d0(void);
s32 MRSNDInit_44bdc0(void *a, void *b, void *c);
void MRSetTextureList_44ec40(void *a);
void MRSetDefaultFont_459660(void *a);
s32 MRCreateDisplay_44d040(void);
void Func_44cd90(void);
void Func_434f60(void);
void Func_45a870(void);
void MRSetGatsoImage_44d030(void *a);
void MRInitialiseGatso_44d540(void);
void GameColdInitialise_4301c0(void);
void SelectLevelInit_40e870(void);
void OptionsLoadSaveData_43d280(void);
void InitialiseEffects_401000(void);
void Func_43ad90(void);
void MRSNDSetVolumeLevel_44cd40(s32 a, s32 b);
s32 Func_41b020(void);
void *SelectGetLevelPointer_40ebb0(s32 id);
void GameInitialise_430170(void);
void HighScoreInitialiseData_4160d0(void);
void InitialiseVab_40e590(void);
void MNStopPoll_41b2e0(void);
void MNSetGameMessageHandlerCallback_41b1b0(void *proc);
void MNIssuePlayerNumbers_41b1e0(void);
void SendGenericMessage_438a50(s32 id);
void Func_43ecd0(s32 a);
s32 OptionStart_40d150(void);
void Func_448100(s32 code, char *fmt, ...);
s32 GameMessageHandlerCallBack_437260(void);
extern s32 g_4950cc;
extern s32 g_47f618;
extern PTR32(void) g_496fc4;
extern PTR32(void) g_496fc0;
extern u8 g_46f920[];
extern u8 g_46f938[];
extern u8 g_478858[];
extern u8 g_47f350[];
extern u16 g_475f30[];
extern s32 g_Game_display_width_a_4951c8;
extern s32 g_Game_display_height_49512c;
extern s32 g_475940;
extern s32 g_475944;
extern s32 g_49509c;
extern s32 g_495098;
typedef struct VIEW_RECT {
    s16 x, y, w, h;
} VIEW_RECT;
extern VIEW_RECT g_view_4951a0;
extern u8 g_492d70[];
extern s32 g_48a99c;
extern s32 g_4984e4;
extern s32 g_49830c;
extern PTR32(void) g_497f10;

/* A 0x2d4-byte player. */
typedef struct PLAYER {
    u8 field_00[0x148];
    s32 score_148[2];
    u8 field_150[0x184];
} PLAYER;
extern PLAYER g_players_498650[4];

/* FUNCTION 0x004231e0 */
s32 __stdcall WinMain(void *inst, void *prev, char *cmd, s32 show)
{
    HKEY key;
    u32 size;
    s32 value;
    u32 type;
    u8 *app;

    Func_423a50();
    g_cd_drive_496f80 = 0;
    if (Func_423a10() == 0) {
        Func_423b00();
        return 0;
    }
    MCOpenCDAudio_4465a0(g_cd_drive_496f80);
    if (Func_457200(PORT_CAST(void *)Func_423970, inst, NULL) == 0) {
        Func_423b00();
        return 0;
    }
    Func_4485c0();
    if (MRInitMem_446b80(0x7b8900) == 0) {
        Func_423b00();
        if (g_cd_drive_496f80) {
            MCCloseCDAudio_4467c0();
        }
        return Func_457470();
    }
    if (MRInitialiseResources_458e40("FROGPSX.MWD", NULL, 0x68, "MWI", "L:\\FROGGER\\", 0x2ea) == 0) {
        Func_423b00();
        if (g_cd_drive_496f80) {
            MCCloseCDAudio_4467c0();
        }
        Func_446c40();
        return Func_457470();
    }
    MRSetFileProcess_459100(0, NULL);
    MRSetFileProcess_459100(1, PORT_CAST(void *)Func_437120);
    MRSetFileProcess_459100(3, PORT_CAST(void *)Func_437140);
    MRSetFileProcess_459100(4, PORT_CAST(void *)Func_437170);
    MRSetFileProcess_459100(2, NULL);
    MRSetFileProcess_459100(6, NULL);
    MRSetFileProcess_459100(7, PORT_CAST(void *)Func_4371e0);
    if (Func_457aa0() == 0) {
        Func_423b00();
        if (g_cd_drive_496f80) {
            MCCloseCDAudio_4467c0();
        }
        Func_4590e0();
        Func_446c40();
        return Func_457470();
    }
    if (MRInitialiseInput_44fd00() == 0) {
        Func_423b00();
        if (g_cd_drive_496f80) {
            MCCloseCDAudio_4467c0();
        }
        Func_4590e0();
        Func_457b20();
        Func_446c40();
        return Func_457470();
    }
    MRInitialiseCallbacks_44d000();
    if (RegOpenKeyExA((HKEY)0x80000002, "Software\\Hasbro Interactive\\Frogger", 0, 0xf003f, &key) == 0) {
        size = 4;
        if (RegQueryValueExA(key, "LPMAPS", NULL, &type, (u8 *)&value, &size) == 0 && value > 0) {
            g_49476c = 0;
        } else {
            g_49476c = 1;
        }
        size = 4;
        if (RegQueryValueExA(key, "FULLSCREEN", NULL, &type, (u8 *)&value, &size) == 0 && value <= 0) {
            g_4950cc = 1;
        } else {
            g_4950cc = 0;
        }
        size = 4;
        if (RegQueryValueExA(key, "VIDEO", NULL, &type, (u8 *)&value, &size) == 0) {
            g_47f618 = 0;
        } else {
            g_47f618 = 1;
        }
    } else {
        g_4950cc = 0;
        g_49476c = 1;
        g_47f618 = 1;
    }
    if (MRInitialise_447e90(PORT_CAST(void *)Func_4239c0, 0) != 0) {
        Func_423b00();
        if (g_cd_drive_496f80) {
            MCCloseCDAudio_4467c0();
        }
        Func_4590e0();
        Func_457b20();
        Func_44fdc0();
        Func_446c40();
        return Func_457470();
    }
    g_496fc4 = Func_457b50(0x14, PORT_CAST(void *)FrameRateTimerCallBack_4238c0);
    if (g_496fc4 == NULL) {
        Func_423b00();
        if (g_cd_drive_496f80) {
            MCCloseCDAudio_4467c0();
        }
        Func_4590e0();
        Func_457b20();
        Func_44fdc0();
        Func_446c40();
        Func_4480d0();
        return Func_457470();
    }
    g_496fc0 = Func_457b50(500, PORT_CAST(void *)Func_423900);
    if (g_496fc0 == NULL) {
        Func_423b00();
        if (g_cd_drive_496f80) {
            MCCloseCDAudio_4467c0();
        }
        Func_4590e0();
        Func_457b20();
        Func_44fdc0();
        Func_446c40();
        Func_4480d0();
        return Func_457470();
    }
    MRSNDInit_44bdc0(&g_46f890, g_46f920, g_46f938);
    MRSetTextureList_44ec40(g_478858);
    MRSetDefaultFont_459660(g_47f350);
    if (MRCreateDisplay_44d040() == 0) {
        Func_423b00();
        Func_44cd90();
        if (g_cd_drive_496f80) {
            MCCloseCDAudio_4467c0();
        }
        Func_4590e0();
        Func_457b20();
        Func_44fdc0();
        Func_446c40();
        Func_4480d0();
        return Func_457470();
    }
    app = (u8 *)g_MRDisplay_ptr_488980;
    g_495124 = 0;
    if (*(u32 *)(app + 0x34) & 0x1000) {
        g_495124 = 1;
    }
    if (*(u32 *)(app + 0x34) & 0x800) {
        g_495124 |= 2;
    }
    if (*(u32 *)(app + 0x34) & 1) {
        g_495124 |= 4;
    }
    if (g_49476c == 1 && (g_495124 & 1)) {
        g_49476c = 1;
    } else {
        g_49476c = 0;
    }
    if (g_49476c == 0) {
        g_475f30[14] >>= 1;
    }
    g_Game_display_width_a_4951c8 = **(PTR32(u16) *)(app + 0x10);
    g_Game_display_height_49512c = (*(PTR32(u16) *)(app + 0x10))[1];
    if (g_Game_display_width_a_4951c8 >= 0x280) {
        g_475940 = 0xa0;
        g_49509c = 1;
        g_495098 = 1;
        g_475944 = 2;
    } else {
        g_475940 = 0x55;
        g_475944 = 1;
        g_49509c = 0;
        g_495098 = 0;
    }
    if (g_4950cc == 1) {
        g_view_4951a0.w = g_Game_display_width_a_4951c8 * 2 / 3;
        g_view_4951a0.h = g_Game_display_height_49512c * 2 / 3;
        g_view_4951a0.x = (g_Game_display_width_a_4951c8 - g_view_4951a0.w) >> 1;
        g_view_4951a0.y = (g_Game_display_height_49512c - g_view_4951a0.h) >> 1;
    } else {
        g_view_4951a0.w = g_Game_display_width_a_4951c8;
        g_view_4951a0.h = g_Game_display_height_49512c;
        g_view_4951a0.x = 0;
        g_view_4951a0.y = 0;
    }
    Func_434f60();
    MRLoadResource_459120(0);
    MRProcessResource_4593a0(0);
    MRUnloadResource_459480(0);
    Func_45a870();
    MRSetGatsoImage_44d030(g_492d70);
    MRInitialiseGatso_44d540();
    g_Game_flags_494774 = 0x21f;
    GameColdInitialise_4301c0();
    g_48a99c = 0;
    SelectLevelInit_40e870();
    OptionsLoadSaveData_43d280();
    InitialiseEffects_401000();
    Func_43ad90();
    MRSNDSetVolumeLevel_44cd40(2, 0x7f);
    MRSNDSetVolumeLevel_44cd40(3, 0x7f);
    MRSetDefaultFont_459660(g_47f350);
    if (Func_41b020() == 0) {
        g_4984e4 = 2;
    } else {
        g_4984e4 = 0xf;
        g_497f10 = SelectGetLevelPointer_40ebb0(0x1d);
        g_49830c = 1;
        GameInitialise_430170();
        HighScoreInitialiseData_4160d0();
        *(s32 *)&g_Game_map_theme_g_495118 = 0;
        InitialiseVab_40e590();
        g_players_498650[0].score_148[0] = 0;
        g_players_498650[0].score_148[1] = 0;
        g_players_498650[1].score_148[0] = 0;
        g_players_498650[1].score_148[1] = 0;
        g_players_498650[2].score_148[0] = 0;
        g_players_498650[2].score_148[1] = 0;
        g_players_498650[3].score_148[0] = 0;
        g_players_498650[3].score_148[1] = 0;
        MNStopPoll_41b2e0();
        MNSetGameMessageHandlerCallback_41b1b0(PORT_CAST(void *)GameMessageHandlerCallBack_437260);
        MNIssuePlayerNumbers_41b1e0();
        SendGenericMessage_438a50(0x47c);
        Func_43ecd0(0);
    }
    OptionStart_40d150();
    Func_448100(0, NULL);
    return 0;
}

void __stdcall Func_450740(u32 a, u32 b, u32 c, u32 d, u32 e);
#ifndef FROGGER_PORT   /* the game never calls these two */
extern s32 g_475910;
extern u32 g_Game_map_494768;
int __cdecl toupper(int c);
s32 ParseNumber(char *s);

/* Sets the first level: "-M3,2" is world 3, level 2 (the "-" can also be a backslash or a slash). */
/* v3.0e (likely): a trace of toupper that fits here, and a 0 and a 1 in front of the tick counters (config/dropped.tsv). */
/* DROPPED, from the press build of July 21, 1997: 0x004011e0 */
void ParseCommandLine(char *s)
{
    char world_text[12];
    char level_text[12];
    char *p;
    s32 world;
    s32 level;
    u8 c;

    do {
        while (*s != ' ' && *s != '\t' && *s != 0 && *s != '-' && *s != '\\' && *s != '/') {
            s++;
        }
        while (*s == ' ' || *s == '\t') {
            s++;
        }
        if (*s == 0 || (*s != '-' && *s != '\\' && *s != '/')) {
            return;
        }
        s++;
        c = *s++;
        c = toupper(c);
        switch (c) {
        case 'M':
            p = world_text;
            while (*s != 0 && *s != ',') {
                *p++ = *s++;
            }
            s++;
            *p = 0;
            p = level_text;
            while (*s != 0 && *s != ' ') {
                *p++ = *s++;
            }
            *p = 0;
            world = ParseNumber(world_text) - 1;
            level = ParseNumber(level_text) - 1;
            g_Game_map_494768 = world * 6 + level;
            g_475910 = 1;
            break;
        }
    } while (*s != 0);
}

/* v3.0e (likely): only with the function above. */
/* DROPPED, from the press build of July 21, 1997: 0x004012d0 */
s32 ParseNumber(char *s)
{
    u8 digits[256];
    s32 n = 0;
    s32 value = 0;
    s32 unit = 1;
    u8 d;

    while (*s != 0 && *s != ' ' && *s != '\t') {
        digits[n++] = *s++;
    }
    for (n--; n >= 0; n--) {
        d = digits[n] - '0';
        if (d > 9) {
            d = 0;
        }
        value += d * unit;
        unit *= 10;
    }
    return value;
}
#endif

/* Tick counters bumped by the multimedia timer callback. */
extern volatile s32 g_timer_ticks_475918;
extern s32 g_timer_half_ticks_47591c;

/* FUNCTION 0x004238c0 */
void __stdcall FrameRateTimerCallBack_4238c0(u32 id, u32 msg, u32 user, u32 dw1, u32 dw2)
{
    u32 a, b, c, d, f;

    Func_450740(a, b, c, d, f);
    g_timer_ticks_475918++;
    if (g_timer_ticks_475918 & 1) {
        g_timer_half_ticks_47591c++;
    }
}

extern s32 g_47592c;
void Func_4395b0(void);

/* FUNCTION 0x00423900 */
void __stdcall Func_423900(u32 id, u32 msg, u32 user, u32 dw1, u32 dw2)
{
    if (g_47592c != 0) {
        Func_4395b0();
    }
}

/* Currently playing music track, -1 when none. */
extern s32 g_music_track_4750c8;

void Func_423950(void);

/* FUNCTION 0x00423920 */
void Func_423920(s32 track, const char *name)
{
    if (g_music_track_4750c8 != -1) {
        Func_423950();
    }
    MRLoadResource_459120(track);
    MRProcessResource_4593a0(track);
    g_music_track_4750c8 = track;
}

/* FUNCTION 0x00423950 */
void Func_423950(void)
{
    if (g_music_track_4750c8 != -1) {
        MRUnloadResource_459480(g_music_track_4750c8);
        g_music_track_4750c8 = -1;
    }
}
extern s32 g_478370;
extern s32 g_47f614;
void Func_43dbe0(void);

/* FUNCTION 0x00423970 */
s32 __stdcall Func_423970(void *hwnd, u32 msg, s32 wp, s32 lp)
{
    if ((g_Game_flags_494774 & 0x100) && msg == 0x100) {
        if ((wp >= 'A' && wp <= 'Z') || wp == ' ') {
            g_478370 = 1;
        }
    }
    if (g_47f614 != 0 && msg == 0x10) {
        Func_43dbe0();
    }
    return 1;
}

void *MRGetResourceAddr_459500(s32 id);
void MRSNDCloseVab_44c200(s32 index);
void OptionsSaveSaveData_43d0e0(void);
void Func_4300e0(void);

/* FUNCTION 0x004239c0 */
void Func_4239c0(void)
{
    if (MRGetResourceAddr_459500(0x2d7) != 0) {
        MRSNDCloseVab_44c200(0);
        MRUnloadResource_459480(g_46f890);
    }
    OptionsSaveSaveData_43d0e0();
    Func_4300e0();
    if (g_cd_drive_496f80 != 0) {
        MCCloseCDAudio_4467c0();
    }
    Func_423b00();
}
s32 Func_423b70(void);
s32 __stdcall Func_423c00(void *hwnd, u32 msg, u32 wp, s32 lp);
__declspec(dllimport) s32 __stdcall DialogBoxParamA(void *inst, const char *tmpl, void *parent, void *proc, s32 param);

/* FUNCTION 0x00423a10 */
s32 Func_423a10(void)
{
    if (Func_423b70() == 0) {
        if (DialogBoxParamA(g_MRDisplay_ptr_488980->instance, (const char *)0x78, g_MRDisplay_ptr_488980->hwnd, PORT_CAST(void *)Func_423c00, 0) == 0) {
            return 0;
        }
    }
    return 1;
}
__declspec(dllimport) s32 __stdcall RegSetValueExA(HKEY key, const char *name, u32 res, u32 type, const u8 *data, u32 size);
__declspec(dllimport) s32 __stdcall RegFlushKey(HKEY key);
__declspec(dllimport) s32 __stdcall RegCloseKey(HKEY key);

/* FUNCTION 0x00423a50 */
void Func_423a50(void)
{
    HKEY key;
    u32 old;
    u32 size;
    u32 value;

    old = 0x95;
    value = 0xff;
    size = 4;
    key = NULL;
    if (RegOpenKeyExA((HKEY)0x80000001, "Software\\Microsoft\\Windows\\CurrentVersion\\Policies\\Explorer", 0, 0xf003f, &key) == 0) {
        if (RegQueryValueExA(key, "NoDriveTypeAutoRun", NULL, NULL, (u8 *)&old, &size) == 0) {
            RegSetValueExA(key, "NoDriveTypeAutoRun", 0, 3, (u8 *)&value, 4);
        } else {
            old = 0x95;
        }
        RegFlushKey(key);
        RegCloseKey(key);
    }
}

/* FUNCTION 0x00423b00 */
void Func_423b00(void)
{
    HKEY key;
    u32 value;

    value = 0x95;
    key = NULL;
    if (RegOpenKeyExA((HKEY)0x80000001, "Software\\Microsoft\\Windows\\CurrentVersion\\Policies\\Explorer", 0, 0xf003f, &key) == 0) {
        RegSetValueExA(key, "NoDriveTypeAutoRun", 0, 3, (u8 *)&value, 4);
        RegFlushKey(key);
        RegCloseKey(key);
    }
}
s8 Func_4579c0(const char *volume);

/* FUNCTION 0x00423b70 */
s32 Func_423b70(void)
{
    char path[256];
    s32 fd;

    g_cd_drive_496f80 = 0;
    g_cd_drive_496f80 = Func_4579c0("FROGGER");
    if (g_cd_drive_496f80 == 0) {
        return 0;
    }
    if (g_cd_drive_496f80 != 0) {
        sprintf(path, "%c%s", g_cd_drive_496f80, ":\\video\\intro.rpl");
        fd = open(path, _O_BINARY);
        if (fd != -1) {
            close(fd);
            return 1;
        }
        g_cd_drive_496f80 = 0;
    }
    return 0;
}

__declspec(dllimport) u32 __stdcall GetUserDefaultLCID(void);
__declspec(dllimport) s32 __stdcall EndDialog(void *hwnd, s32 result);
__declspec(dllimport) s32 __stdcall LoadStringA(void *inst, u32 id, char *buf, s32 size);
__declspec(dllimport) s32 __stdcall SetDlgItemTextA(void *hwnd, s32 id, const char *text);

/* Dialog shown when the game CD is missing: retry or cancel. */
/* FUNCTION 0x00423c00 */
s32 __stdcall Func_423c00(void *hwnd, u32 msg, u32 wp, s32 lp)
{
    char text[256];
    u16 lang = (u16)GetUserDefaultLCID() & 0x3ff;
    u32 id;

    switch (msg) {
    case 0x111:
        switch (wp & 0xffff) {
        case 1:
            if (Func_423b70() == 1) {
                EndDialog(hwnd, 1);
            }
            return 1;
        case 2:
            EndDialog(hwnd, 0);
            return 0;
        }
    case 0x110:
        id = 0x29;
        switch (lang) {
        case 7:
            id = 0x2d;
            break;
        case 0xa:
            id = 0x2a;
            break;
        case 0xc:
            id = 0x2c;
            break;
        case 0x10:
            id = 0x2b;
            break;
        }
        LoadStringA(g_MRDisplay_ptr_488980->instance, id, text, 0x100);
        SetDlgItemTextA(hwnd, 0x409, text);
        return 1;
    }
    return 0;
}
/* ---- Variables ---- */
#ifndef FROGGER_PORT
char g_cd_drive_496f80;
s32 g_496f90[4];
s32 g_496fa0[4];
s32 g_496fb0[4];
PTR32(void) g_496fc0;
PTR32(void) g_496fc4;
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u4231e0.h"
u8 g_Null_vector_475768[16] = {
#include "475768.h"
};
u32 g_475778[2] = {
#include "475778.h"
};
u32 g_475780[100] = {
#include "475780.h"
};
s32 g_475910 = {
#include "475910.h"
};
u32 g_475914[1] = {
#include "475914.h"
};
volatile s32 g_timer_ticks_475918 = {
#include "475918.h"
};
s32 g_timer_half_ticks_47591c = {
#include "47591c.h"
};
u32 g_475920[2] = {
#include "475920.h"
};
s16 g_475928 = {
#include "475928.h"
};
s32 g_47592c = {
#include "47592c.h"
};
u32 g_475930 = {
#include "475930.h"
};
u32 g_475934 = {
#include "475934.h"
};
s32 g_475938 = {
#include "475938.h"
};
u32 g_47593c = {
#include "47593c.h"
};
s32 g_475940 = {
#include "475940.h"
};
s32 g_475944 = {
#include "475944.h"
};
#endif
