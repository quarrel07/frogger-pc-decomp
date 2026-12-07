/* FROGGER.EXE, functions 0x447e90 to 0x448580. */
#include <stddef.h>
#include "frogger.h"

typedef struct MATRIX {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
extern MATRIX g_4ab6e0;

void MRPrintf_45b840(const char *fmt, s32 arg, ...);

typedef struct CONFIG_448 {
    u8 pad_00[4];
    PTR32(void) field_4;
    u8 pad_08[4];
    PTR32(void) field_c;
    PTR32(u8) field_10;
} CONFIG_448;

__declspec(dllimport) void *__stdcall FindResourceA(void *mod, char *name, char *type);
__declspec(dllimport) void *__stdcall LoadResource(void *mod, void *res);
__declspec(dllimport) void *__stdcall LockResource(void *data);
__declspec(dllimport) void *__stdcall SetActiveWindow(void *hwnd);
__declspec(dllimport) s32 __stdcall ShowCursor(s32 show);
__declspec(dllimport) void *__stdcall SetCursor(void *cursor);
extern PTR32(CONFIG_448) g_MRDisplay_ptr_488980;
extern s32 g_488548;
#ifdef FROGGER_PORT   /* 4-byte addresses in the exe's data */
extern FP<void (void)> g_4ab624;
#else
extern void (*g_4ab624)(void);
#endif
#ifdef FROGGER_PORT   /* the definition's parameter types */
struct MODE_448;
s32 Func_448200(struct MODE_448 *mode);
#else
s32 Func_448200(s32 a);
#endif
extern PTR32(void) g_499280;
/* List heads and nodes: the original reloads each head after the node store. */
#ifdef FROGGER_PORT
extern volatile PTR32(volatile u32) g_499cb0;
#else
extern volatile u32 *volatile g_499cb0;
#endif
extern u16 g_499cb4;
extern volatile u32 g_499cc0[2];
#ifdef FROGGER_PORT
extern volatile PTR32(volatile u32) g_MRObject_root_ptr_499d40;
#else
extern volatile u32 *volatile g_MRObject_root_ptr_499d40;
#endif
extern u16 g_499d44;
extern volatile u32 g_499d50[2];
#ifdef FROGGER_PORT
extern volatile PTR32(volatile u32) g_MROT_root_ptr_e_49afdc;
#else
extern volatile u32 *volatile g_MROT_root_ptr_e_49afdc;
#endif
extern u16 g_MRNumber_of_OTs_b_49afe0;
extern volatile u32 g_49afb0[2];
#ifdef FROGGER_PORT
extern volatile PTR32(volatile u32) g_MRViewport_root_ptr_49a848;
#else
extern volatile u32 *volatile g_MRViewport_root_ptr_49a848;
#endif
extern volatile u32 g_49a860[2];
#ifdef FROGGER_PORT
extern volatile PTR32(volatile u32) g_MRAnim_env_root_ptr_499e54;
#else
extern volatile u32 *volatile g_MRAnim_env_root_ptr_499e54;
#endif
extern volatile u32 g_499e30[2];
extern u16 g_MRNumber_of_anim_envs_499dfc;
extern s32 g_events_499e20;
extern MATRIX g_4ab630;
extern MATRIX g_MRRot_matrix_X_e_4ab6a0;
extern MATRIX g_4ab6e0;
extern MATRIX g_4ab6c0;
extern MATRIX g_4ab710;
extern s32 g_49aa68;
extern s32 g_49a854;
extern s32 g_49a850;
extern s32 g_MRWorldtrans_ptr_4ab620;
extern s32 g_499dc0;
extern s32 g_499df8;
extern s32 g_MREnv_strip_d_49a840;
extern PTR32(MATRIX) g_4ab700;
extern MATRIX g_4ab680;
extern PTR32(MATRIX) g_4ab670;
extern MATRIX g_4ab650;

/* Starts the renderer, loads the arc cosine table and resets the
 * matrices and lists. Returns 1 on failure. */
/* FUNCTION 0x00447e90 */
s32 MRInitialise_447e90(void (*shutdown)(void), s32 arg)
{
    void *res;
    void *data;

    g_488548 = 1;
    MRPrintf_45b840("\n%s\n\n", ADDR32("Internal PC API Version 1.43 (c)1997 SCEE"));
    g_4ab624 = shutdown;
    g_MRDisplay_ptr_488980->field_10 = (u8 *)g_MRDisplay_ptr_488980 + 0x14;
    if (Func_448200(PORT_PTR_OF(struct MODE_448 *, arg)) == 0)
        return 1;
    res = FindResourceA(g_MRDisplay_ptr_488980->field_c, (char *)0x6a, "ACOSTABLE");
    data = LoadResource(g_MRDisplay_ptr_488980->field_c, res);
    g_499280 = LockResource(data);
    g_499cb0 = g_499cc0;
    g_499cc0[0] = 0;
    g_499cb0[1] = 0;
    g_499cb4 = 0;
    g_MRObject_root_ptr_499d40 = g_499d50;
    g_499d50[0] = 0;
    g_MRObject_root_ptr_499d40[1] = 0;
    g_499d44 = 0;
    g_MROT_root_ptr_e_49afdc = g_49afb0;
    g_49afb0[1] = 0;
    g_MROT_root_ptr_e_49afdc[0] = 0;
    g_MRNumber_of_OTs_b_49afe0 = 0;
    g_MRViewport_root_ptr_49a848 = g_49a860;
    g_49a860[0] = 0;
    g_MRViewport_root_ptr_49a848[1] = 0;
    g_MRAnim_env_root_ptr_499e54 = g_499e30;
    g_499e30[1] = 0;
    g_MRAnim_env_root_ptr_499e54[0] = 0;
    g_MRNumber_of_anim_envs_499dfc = 0;
    g_events_499e20 = 0;
    *(u32 *)&g_4ab630.m[0][0] = 0x1000;
    *(u32 *)&g_4ab630.m[0][2] = 0;
    *(u32 *)&g_4ab630.m[1][1] = 0x1000;
    *(u32 *)&g_4ab630.m[2][0] = 0;
    g_4ab630.m[2][2] = 0x1000;
    g_4ab630.t[0] = 0;
    g_4ab630.t[1] = 0;
    g_4ab630.t[2] = 0;
    *(u32 *)&g_MRRot_matrix_X_e_4ab6a0.m[0][0] = 0x1000;
    *(u32 *)&g_MRRot_matrix_X_e_4ab6a0.m[0][2] = 0;
    *(u32 *)&g_MRRot_matrix_X_e_4ab6a0.m[1][1] = 0x1000;
    *(u32 *)&g_MRRot_matrix_X_e_4ab6a0.m[2][0] = 0;
    g_MRRot_matrix_X_e_4ab6a0.m[2][2] = 0x1000;
    *(u32 *)&g_4ab6e0.m[0][0] = 0x1000;
    *(u32 *)&g_4ab6e0.m[0][2] = 0;
    *(u32 *)&g_4ab6e0.m[1][1] = 0x1000;
    *(u32 *)&g_4ab6e0.m[2][0] = 0;
    g_4ab6e0.m[2][2] = 0x1000;
    *(u32 *)&g_4ab6c0.m[0][0] = 0x1000;
    *(u32 *)&g_4ab6c0.m[0][2] = 0;
    *(u32 *)&g_4ab6c0.m[1][1] = 0x1000;
    *(u32 *)&g_4ab6c0.m[2][0] = 0;
    g_4ab6c0.m[2][2] = 0x1000;
    *(u32 *)&g_4ab710.m[0][0] = 0x1000;
    *(u32 *)&g_4ab710.m[0][2] = 0;
    *(u32 *)&g_4ab710.m[1][1] = 0x1000;
    *(u32 *)&g_4ab710.m[2][0] = 0;
    g_4ab710.m[2][2] = 0x1000;
    g_4ab710.t[0] = 0;
    g_4ab710.t[1] = 0;
    g_4ab710.t[2] = 0;
    g_49aa68 = 0;
    g_49a854 = 0;
    g_49a850 = 0;
    g_MRWorldtrans_ptr_4ab620 = 0;
    g_499dc0 = 0;
    g_499df8 = 0;
    g_MREnv_strip_d_49a840 = 0;
    g_4ab700 = &g_4ab680;
    g_4ab670 = &g_4ab650;
    SetActiveWindow(g_MRDisplay_ptr_488980->field_4);
    ShowCursor(0);
    SetCursor(0);
    return 0;
}

void Func_45b830(void);
void Func_448580(void);

/* FUNCTION 0x004480d0 */
void Func_4480d0(void)
{
    Func_45b830();
    Func_448580();
    g_488548 = 0;
    if (g_4ab624 != NULL)
        g_4ab624();
    g_4ab624 = NULL;
}
void Func_446c40(void);
s32 MRCheckMem_446ec0(void);
void MRShowMem_446ed0(void);

void __stdcall Func_457b20(void);
void MRKillDisplay_44d1b0(void);
void __stdcall Func_4590e0(void);
void Func_44fdc0(void);
void Func_44cd90(void);
u32 __stdcall Func_457470(void);
int vsprintf(char *d, const char *fmt, char *args);
void exit(int code);
__declspec(dllimport) void __stdcall OutputDebugStringA(char *text);
__declspec(dllimport) void *__stdcall LoadCursorA(void *inst, char *name);
__declspec(dllimport) s32 __stdcall MessageBoxA(void *hwnd, char *text, char *caption, u32 type);
extern s32 g_48855c;

/* Fatal exit: shuts every system down once, shows the formatted
 * message when code is 1, then exits with code. */
/* FUNCTION 0x00448100 */
void Func_448100(s32 code, char *fmt, ...)
{
    char msg[256];

    if (g_48855c != 0)
        return;
    g_48855c = 1;
    if (fmt != NULL)
        vsprintf(msg, fmt, (char *)(&fmt + 1));
    if (g_4ab624 != NULL)
        g_4ab624();
    g_4ab624 = NULL;
    Func_457b20();
    MRKillDisplay_44d1b0();
    Func_4590e0();
    Func_44fdc0();
    Func_44cd90();
    Func_4480d0();
    MRCheckMem_446ec0();
    /* The original passes 0 to this empty function. */
    ((void (*)(s32))MRShowMem_446ed0)(0);
    Func_446c40();
    if (code == 1 && fmt != NULL) {
        SetCursor(LoadCursorA(NULL, (char *)0x7f00));
        ShowCursor(1);
        OutputDebugStringA(msg);
        MessageBoxA(g_MRDisplay_ptr_488980->field_4, msg, "Frogger v3.0e", 0x30);
    }
    Func_457470();
    exit(code);
}

typedef struct DRIVER_48 {
    u8 pad_00[0x48];
    FPTR32(s32, __cdecl, field_48, (void *cfg));
    FPTR32(void, __cdecl, field_4c, (void));
} DRIVER_48;

/* Renderer settings read from the registry value MR_RENDERER_CORE. */
typedef struct RENDER_CFG_448 {
    u8 pad_00[0x1c];
    s32 width;
    s32 height;
    u8 pad_24[8];
    char dll[0x10];
    char setup[0x60];
    PTR32(char) field_9c;
    char field_a0[0x20];
} RENDER_CFG_448;

typedef struct MODE_448 {
    u8 pad_00[4];
    s16 width;
    s16 height;
} MODE_448;

__declspec(dllimport) s32 __stdcall RegCreateKeyExA(void *key, char *sub, u32 res, char *cls, u32 opt, u32 sam, void *sa, void **out, u32 *disp);
__declspec(dllimport) s32 __stdcall RegCloseKey(void *key);
__declspec(dllimport) s32 __stdcall RegQueryValueExA(void *key, char *name, u32 *res, u32 *type, void *data, u32 *size);
__declspec(dllimport) void *__stdcall LoadLibraryA(char *name);
__declspec(dllimport) u32 __stdcall GetModuleFileNameA(void *mod, char *buf, u32 size);
__declspec(dllimport) void *__stdcall GetProcAddress(void *mod, char *name);
__declspec(dllimport) s32 __stdcall FreeLibrary(void *mod);
int sprintf(char *d, const char *fmt, ...);
void Func_448480(void);
extern PTR32(DRIVER_48) g_488984;
extern PTR32(void) g_48854c;
extern PTR32(void) g_488550[];

/* Unused names: they keep the next functions identical. */
typedef char pad_448200_0[1], pad_448200_1[1], pad_448200_2[1], pad_448200_3[1], pad_448200_4[1], pad_448200_5[1], pad_448200_6[1];

/* Loads the renderer DLL named in the registry and starts it. Returns
 * 1 on success; on failure shows a message and may run the video setup.
 * The failure tail sits inside the if so it comes before the success
 * return, as in the original. */
/* FUNCTION 0x00448200 */
s32 Func_448200(MODE_448 *mode)
{
    void *key;
    u32 size;
    RENDER_CFG_448 cfg;
    char msg[0x200];
    s32 failed = 0;
    s32 (__stdcall *setup)(void *, void *, void *);
    s32 w;
    s32 h;

    g_48854c = NULL;
    key = NULL;
    if (RegCreateKeyExA((void *)0x80000002, "Software\\Hasbro Interactive\\Frogger", 0, NULL, 0, 0x20019, NULL, &key, &size) != 0) {
        failed = 1;
        msg[0] = 0;
        goto done;
    }
    size = 0xc0;
    if (RegQueryValueExA(key, "MR_RENDERER_CORE", NULL, NULL, &cfg, &size) != 0) {
        failed = 1;
        sprintf(msg, "Could not read value from Registry.\nRunning the Video Setup Utility.");
        goto done;
    }
    if (cfg.field_9c != NULL)
        cfg.field_9c = cfg.field_a0;
    g_48854c = LoadLibraryA(cfg.dll);
    if (g_48854c == NULL) {
        sprintf(msg, "Could not find rendering DLL %s.", cfg.dll);
        goto done;
    }
    GetModuleFileNameA(g_48854c, msg, 0x200);
    MRPrintf_45b840("MRInitialiseRendererFromRegistry() Attached to DLL: %s\n", ADDR32(msg));
    setup = PORT_CAST(s32 (__stdcall *)(void *, void *, void *))GetProcAddress(g_48854c, cfg.setup);
    if (setup == NULL) {
        sprintf(msg, "Could not find the DLL setup function in %s.", cfg.dll);
        goto done;
    }
    if (setup(g_MRDisplay_ptr_488980, g_488984, g_488550) == 0) {
        sprintf(msg, "DLL setup function failed in %s.", cfg.dll);
        goto done;
    }
    if (mode != NULL) {
        w = cfg.width;
        h = cfg.height;
        cfg.width = mode->width;
        cfg.height = mode->height;
    } else {
        w = *(volatile s32 *)msg;
        h = *(volatile s32 *)msg;
    }
    if (g_488984->field_48(&cfg) == 0) {
        failed = 1;
        sprintf(msg, "Renderer failed to initialise.\nRunning the Video Setup Utility.");
done:
        if (key != NULL)
            RegCloseKey(key);
        if (g_48854c != NULL) {
            FreeLibrary(g_48854c);
            g_48854c = NULL;
        }
        SetCursor(LoadCursorA(NULL, (char *)0x7f00));
        ShowCursor(1);
        if (msg[0] != 0)
            MessageBoxA(g_MRDisplay_ptr_488980->field_4, msg, "Frogger v3.0e", 0x30);
        if (failed)
            Func_448480();
        return 0;
    }
    if (mode != NULL) {
        mode->width = w;
        mode->height = h;
    }
    return 1;
}
__declspec(dllimport) s32 __stdcall CloseHandle(void *h);
__declspec(dllimport) u32 __stdcall GetWindowsDirectoryA(char *buf, u32 size);

typedef struct STARTUP_448 {
    u32 cb;
    PTR32(char) lpReserved;
    PTR32(char) lpDesktop;
    PTR32(char) lpTitle;
    u32 dwX;
    u32 dwY;
    u32 dwXSize;
    u32 dwYSize;
    u32 dwXCountChars;
    u32 dwYCountChars;
    u32 dwFillAttribute;
    u32 dwFlags;
    u16 wShowWindow;
    u16 cbReserved2;
    PTR32(u8) lpReserved2;
    PTR32(void) hStdInput;
    PTR32(void) hStdOutput;
    PTR32(void) hStdError;
} STARTUP_448;

typedef struct PROCINFO_448 {
    PTR32(void) hProcess;
    PTR32(void) hThread;
    u32 dwProcessId;
    u32 dwThreadId;
} PROCINFO_448;


__declspec(dllimport) u32 __stdcall GetCurrentDirectoryA(u32 size, char *buf);
__declspec(dllimport) s32 __stdcall CreateProcessA(char *app, char *cmd, void *pa, void *ta,
    s32 inherit, u32 flags, void *env, char *dir, STARTUP_448 *si, PROCINFO_448 *pi);
char *strcat(char *dst, const char *src);
extern PTR32(void) g_488cc4;

/* Starts the video setup program from the Windows folder. */
/* FUNCTION 0x00448480 */
void Func_448480(void)
{
    STARTUP_448 si;
    PROCINFO_448 pi;
    char path[260];
    char cwd[260];

    if (g_MRDisplay_ptr_488980->field_c == 0) {
        if (g_488cc4 != NULL)
            CloseHandle(g_488cc4);
        g_488cc4 = NULL;
        si.cb = 0x44;
        si.lpReserved = NULL;
        si.lpDesktop = NULL;
        si.lpTitle = NULL;
        si.dwFlags = 1;
        si.wShowWindow = 1;
        si.cbReserved2 = 0;
        si.lpReserved2 = NULL;
        GetWindowsDirectoryA(path, 0x104);
        strcat(path, "\\VideoSetup.exe");
        GetCurrentDirectoryA(0x104, cwd);
        if (!CreateProcessA(path, NULL, NULL, NULL, 0, 0, NULL, cwd, &si, &pi))
            MRPrintf_45b840("EXE: %s failed\n", ADDR32(path));
    }
}


/* FUNCTION 0x00448580 */
void Func_448580(void)
{
    if (g_488984->field_4c != NULL) {
        g_488984->field_4c();
        g_488984 = NULL;
    }
    if (g_48854c != NULL) {
        FreeLibrary(g_48854c);
        g_48854c = NULL;
    }
}
/* ---- Variables ---- */
#ifndef FROGGER_PORT
u8 g_4ab600[32];
s32 g_MRWorldtrans_ptr_4ab620;
void (*g_4ab624)(void);
MATRIX g_4ab630;
MATRIX g_4ab650;
PTR32(MATRIX) g_4ab670;
s16 g_MRTemp_svec_h_4ab678[3];
MATRIX g_4ab680;
MATRIX g_MRRot_matrix_X_e_4ab6a0;
MATRIX g_4ab6c0;
MATRIX g_4ab6e0;
PTR32(MATRIX) g_4ab700;
MATRIX g_4ab710;
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u447e90.h"
s32 g_488548 = {
#include "488548.h"
};
PTR32(void) g_48854c = {
#include "48854c.h"
};
PTR32(void) g_488550[3] = {
#include "488550.h"
};
s32 g_48855c = {
#include "48855c.h"
};
#endif
