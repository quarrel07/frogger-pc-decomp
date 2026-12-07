/* FROGGER.EXE, functions 0x457200 to 0x457bc0. */
#include <stddef.h>
#include "frogger.h"
extern PTR32(u8) g_MRDisplay_ptr_488980;

typedef struct WNDCLASS_ {
    u32 style;
    PTR32(void) proc;
    s32 cls_extra;
    s32 wnd_extra;
    PTR32(void) inst;
    PTR32(void) icon;
    PTR32(void) cursor;
    PTR32(void) brush;
    PTR32(const char) menu;
    PTR32(const char) name;
} WNDCLASS_;

typedef struct OSVERSION_ {
    u32 size;
    u32 major;
    u32 minor;
    u32 build;
    u32 platform;
    char csd[128];
} OSVERSION_;

__declspec(dllimport) void *__stdcall GetModuleHandleA(const char *name);
__declspec(dllimport) s32 __stdcall GetVersionExA(OSVERSION_ *info);
__declspec(dllimport) void *__stdcall CreateSemaphoreA(void *attr, s32 initial, s32 max, const char *name);
__declspec(dllimport) u32 __stdcall GetLastError(void);
__declspec(dllimport) void __stdcall InitializeCriticalSection(void *section);
__declspec(dllimport) void *__stdcall GetStockObject(s32 kind);
__declspec(dllimport) u16 __stdcall RegisterClassA(WNDCLASS_ *wc);
__declspec(dllimport) s32 __stdcall GetSystemMetrics(s32 index);
__declspec(dllimport) void *__stdcall CreateWindowExA(u32 exstyle, const char *cls, const char *title, u32 style,
                                                     s32 x, s32 y, s32 w, s32 h, void *parent, void *menu,
                                                     void *inst, void *param);
__declspec(dllimport) void *__stdcall SetFocus(void *hwnd);
__declspec(dllimport) s32 __stdcall ShowWindow(void *hwnd, s32 cmd);
__declspec(dllimport) s32 __stdcall UpdateWindow(void *hwnd);
void MRPrintf_45b840(const char *fmt, ...);
#ifndef FROGGER_PORT   /* declared by the system headers */
void *memset(void *dst, int c, unsigned int n);
#endif
extern s32 g_499db8;
extern s32 g_499dbc;
extern s32 g_488548;
extern s32 g_499db0;
typedef struct APP_INFO {
    PTR32(void) instance;
    PTR32(void) window;
    s32 dc;
    u8 field_0c[0x464];
} APP_INFO;
extern APP_INFO g_49ab40;

extern u8 g_49aa80[];
extern u8 g_49ab10[];
extern PTR32(void) g_488cc4;
s32 __stdcall Func_457510(void *hwnd, u32 msg, u32 wparam, s32 lparam);

__declspec(dllimport) void __stdcall DeleteCriticalSection(void *section);
__declspec(dllimport) s32 __stdcall CloseHandle(void *handle);
__declspec(dllimport) void *__stdcall LoadCursorA(void *inst, const char *name);
__declspec(dllimport) void *__stdcall SetCursor(void *cursor);
__declspec(dllimport) s32 __stdcall ShowCursor(s32 show);
__declspec(dllimport) s32 __stdcall PostMessageA(void *hwnd, u32 msg, u32 wparam, s32 lparam);
s32 Func_457930(u32 *wparam);

/* Window message, as Win32 MSG. */
typedef struct WINMSG {
    PTR32(void) hwnd;
    u32 message;
    u32 wparam;
    s32 lparam;
    u32 time;
    s32 pt_x;
    s32 pt_y;
} WINMSG;
__declspec(dllimport) s32 __stdcall PeekMessageA(WINMSG *msg, void *hwnd, u32 min, u32 max, u32 remove);
extern s32 g_499dbc;
void MRPrintf_45b840(const char *fmt, ...);

__declspec(dllimport) s32 __stdcall DefWindowProcA(void *hwnd, u32 msg, u32 wparam, s32 lparam);
__declspec(dllimport) void __stdcall PostQuitMessage(s32 code);
__declspec(dllimport) void *__stdcall SetCapture(void *hwnd);
__declspec(dllimport) s32 __stdcall ReleaseCapture(void);
__declspec(dllimport) s32 __stdcall SendMessageA(void *hwnd, u32 msg, u32 wparam, s32 lparam);
__declspec(dllimport) s32 __stdcall SetForegroundWindow(void *hwnd);
__declspec(dllimport) s32 __stdcall SetWindowPos(void *hwnd, void *after, s32 x, s32 y, s32 cx, s32 cy, u32 flags);
__declspec(dllimport) s32 __stdcall SetWindowTextA(void *hwnd, const char *text);
typedef s32 (__stdcall *WNDHOOK)(void *hwnd, u32 msg, u32 wparam, s32 lparam);
extern u16 g_joy_message_499e70;
extern u32 g_499f90;
extern s32 g_488ccc;
extern s32 g_488cd0;
extern PTR32(u8) g_488984;
void Func_448100(s32 code, const char *fmt, ...);
void MRClearAllViewportOTs_44d380(void);
void Func_451370(void);



__declspec(dllimport) s32 __stdcall TranslateMessage(WINMSG *msg);
__declspec(dllimport) s32 __stdcall DispatchMessageA(WINMSG *msg);
__declspec(dllimport) s32 __stdcall GetMessageA(WINMSG *msg, void *hwnd, u32 min, u32 max);
__declspec(dllimport) s32 __stdcall WaitMessage(void);



__declspec(dllimport) u32 __stdcall GetLogicalDrives(void);
__declspec(dllimport) u32 __stdcall GetDriveTypeA(const char *root);
__declspec(dllimport) s32 __stdcall GetVolumeInformationA(const char *root, char *name, u32 name_size,
    u32 *serial, u32 *max_len, u32 *fs_flags, char *fs_name, u32 fs_size);
#ifdef FROGGER_PORT
#define strupr _strupr
#endif
char *strupr(char *s);
int _strcmpi(const char *a, const char *b);
extern s8 g_488cc8;

typedef struct TIMER {
    s32 active;
    u32 id;
    s32 field_8;
} TIMER;
extern TIMER g_499d80[4];
extern u16 g_499db4;

__declspec(dllimport) u32 __stdcall timeGetDevCaps(void *caps, u32 size);
__declspec(dllimport) u32 __stdcall timeBeginPeriod(u32 period);

typedef struct TIMECAPS_ {
    u32 period_min;
    u32 period_max;
} TIMECAPS_;
__declspec(dllimport) u32 __stdcall timeEndPeriod(u32 period);

void Func_457bc0(TIMER *t);

__declspec(dllimport) u32 __stdcall timeSetEvent(u32 delay, u32 res, void *cb, u32 user, u32 flags);

__declspec(dllimport) u32 __stdcall timeKillEvent(u32 id);

s32 Func_457200(void *a, s32 b, const char *module);
u32 __stdcall Func_457470(void);
s32 __stdcall Func_457aa0(void);
void __stdcall Func_457b20(void);

/* FUNCTION 0x00457200 */
s32 Func_457200(void *a, s32 b, const char *module)
{
    WNDCLASS_ wc;
    OSVERSION_ os;

    g_499db8 = 0;
    if (g_488548 == 1)
        return 0;
    if (b == 0)
        return 0;
    g_499dbc = 1;
    memset(g_MRDisplay_ptr_488980, 0, 0x464);
    g_499db0 = (s32)ADDR32(a);
    if (module)
        *(PTR32(void) *)(g_MRDisplay_ptr_488980 + 0xc) = GetModuleHandleA(module);
    else
        *(PTR32(void) *)(g_MRDisplay_ptr_488980 + 0xc) = 0;
    os.size = 0x94;
    GetVersionExA(&os);
    MRPrintf_45b840("OS: ");
    switch (os.platform) {
    case 1:
        MRPrintf_45b840("Win32 on Windows 95.\n");
        break;
    case 0:
        MRPrintf_45b840("Win32s on Windows 3.1.\n");
        return 0;
    case 2:
        MRPrintf_45b840("Win32 on Windows NT.\n");
        return 0;
    default:
        MRPrintf_45b840("Unknown\n");
        return 0;
    }
    g_488cc4 = CreateSemaphoreA(0, 1, 1, "SCEE_Cambridge_PC_Application");
    if (g_488cc4 == 0)
        return 0;
    if (GetLastError() == 0xb7) {
        MRPrintf_45b840("Another instance of a game is running.\n");
        return 0;
    }
    InitializeCriticalSection(g_49aa80);
    InitializeCriticalSection(g_49ab10);
    *(s32 *)g_MRDisplay_ptr_488980 = b;
    g_49ab40.dc = 0;
    wc.style = 0x1003;
    wc.proc = Func_457510;
    wc.cls_extra = 0;
    wc.wnd_extra = 0;
    wc.inst = g_49ab40.instance;
    wc.icon = 0;
    wc.cursor = 0;
    wc.brush = GetStockObject(4);
    wc.menu = 0;
    wc.name = "MRAPIWindow";
    if (RegisterClassA(&wc) == 0)
        return 0;
    g_49ab40.window = CreateWindowExA(0, "MRAPIWindow", "Frogger v3.0e", 0x90080000, 0, 0,
                               GetSystemMetrics(0), GetSystemMetrics(1), 0, 0, g_49ab40.instance, 0);
    if (g_49ab40.window == 0)
        return 0;
    SetFocus(g_49ab40.window);
    ShowWindow(g_49ab40.window, 1);
    UpdateWindow(g_49ab40.window);
    return 1;
}

/* FUNCTION 0x00457470 */
u32 __stdcall Func_457470(void)
{
    u32 wparam;

    g_499db8 = 1;
    DeleteCriticalSection(g_49aa80);
    DeleteCriticalSection(g_49ab10);
    if (g_488cc4)
        CloseHandle(g_488cc4);
    g_488cc4 = 0;
    SetCursor(LoadCursorA(0, (const char *)0x7f00));
    while (ShowCursor(1) < 0)
        ;
    PostMessageA(*(PTR32(void) *)(g_MRDisplay_ptr_488980 + 4), 0x10, 0, 0);
    while (Func_457930(&wparam))
        ;
    *(PTR32(void) *)(g_MRDisplay_ptr_488980 + 4) = 0;
    return wparam;
}

/* Main window procedure. */
/* FUNCTION 0x00457510 */
s32 __stdcall Func_457510(void *hwnd, u32 msg, u32 wparam, s32 lparam)
{
    u32 active;
    WINMSG m;

    if (g_499db0 && !PTR_OF(WNDHOOK, g_499db0)(hwnd, msg, wparam, lparam))
        return 0;
    if (g_joy_message_499e70 == msg) {
        g_499f90 |= 0x10000;
        return 0;
    }
    switch (msg) {
    case 2:
        PostQuitMessage(0);
        return 0;
    case 6:
        active = wparam & 0xffff;
        if (g_488cd0)
            break;
        PeekMessageA(&m, hwnd, 0x105, 0x105, 1);
        if (*(u32 *)(g_MRDisplay_ptr_488980 + 0x48) & 1) {
            if (active == 0) {
                SetCursor(LoadCursorA(0, (const char *)0x7f00));
                while (ShowCursor(1) < 0)
                    ;
                SetCapture(*(PTR32(void) *)(g_MRDisplay_ptr_488980 + 4));
            } else {
                SetCursor(0);
                while (ShowCursor(0) > 0)
                    ;
                ReleaseCapture();
            }
            if (lparam) {
                if (active == 0 && g_499dbc) {
                        SendMessageA(hwnd, 0x1c, 0, 0);
                        SetForegroundWindow(PTR_OF(void *, lparam));
                        SetWindowPos(PTR_OF(void *, lparam), (void *)-1, 0, 0, 0, 0, 0x13);
                        return 0;
                }
                if (active) {
                    SendMessageA(hwnd, 0x112, 0xf030, 0);
                    SendMessageA(hwnd, 0x1c, 1, 0);
                }
            }
        }
        return 0;
    case 8:
        if (!g_488ccc && !g_488cd0) {
            SendMessageA(hwnd, 6, 0, (s32)ADDR32(hwnd));
            if (*(u32 *)(g_MRDisplay_ptr_488980 + 0x48) & 1) {
                SetCursor(LoadCursorA(0, (const char *)0x7f00));
                while (ShowCursor(1) < 0)
                    ;
            }
        }
        return 0;
    case 0x10:
        if (!g_499db8)
            Func_448100(0, 0);
        break;
    /* 0x401 is before 0x1c: the order of their texts shows it (which case is in front of it is not known) */
    case 0x401:
        Func_448100(1, "Abnormal Program Termination\nAt line %d, in file %s.", wparam, lparam);
        return 0;
    case 0x1c:
        MRPrintf_45b840("WM_ACTIVATEAPP: %d\n", wparam);
        if (g_488cd0)
            break;
        if (g_499dbc == wparam)
            return 0;
        g_499dbc = wparam;
        if (*(u32 *)(g_MRDisplay_ptr_488980 + 0x48) & 1) {
            g_488cd0 = 1;
            (*(void (**)(void *, u32, u32, s32))(g_488984 + 0x38))(hwnd, msg, wparam, lparam);
            PostMessageA(hwnd, 0x402, 0, 0);
            MRClearAllViewportOTs_44d380();
        }
        Func_451370();
        if (g_499dbc) {
            SetWindowPos(hwnd, (void *)-1, 0, 0, 0, 0, 0x13);
            SetWindowTextA(hwnd, "Frogger v3.0e");
            return 0;
        }
        if (*(u32 *)(g_MRDisplay_ptr_488980 + 0x48) & 1) {
            SendMessageA(hwnd, 0x112, 0xf020, 0);
            SetWindowTextA(hwnd, "Frogger v3.0e - Paused");
        }
        return 0;
    case 0x105:
        if (wparam == 9) {
            g_488ccc = 1;
            SendMessageA(hwnd, 0x112, 0xf020, 0);
            g_488ccc = 0;
        }
        break;
    case 0x112:
        switch (wparam & 0xfff0) {
        case 0xf100:
            return 0;
        case 0xf140:
        case 0xf170:
            if (g_499dbc)
                return 0;
        }
        break;
    case 0x402:
        g_488cd0 = 0;
        return 0;
    }
    return DefWindowProcA(hwnd, msg, wparam, lparam);
}

/* FUNCTION 0x00457930 */
s32 Func_457930(u32 *wparam)
{
    WINMSG msg;

    for (;;) {
        if (PeekMessageA(&msg, 0, 0, 0, 0)) {
            if (wparam)
                *wparam = msg.wparam;
            if (GetMessageA(&msg, 0, 0, 0) <= 0)
                return 0;
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        } else {
            if (g_499dbc)
                break;
            WaitMessage();
        }
        if (g_499dbc)
            break;
    }
    return 1;
}

/* Finds the CD drive whose volume label is label; returns its letter or 0. */
/* FUNCTION 0x004579c0 */
s8 Func_4579c0(char *label)
{
    char root[] = "A:\\";
    s32 i = 0;
    u32 drives;
    u32 max_len;
    u32 fs_flags;
    char fs_name[80];
    char name[256];

    g_488cc8 = 0;
    strupr(label);
    drives = GetLogicalDrives();
    do {
        if ((drives & (1 << i)) && (s16)GetDriveTypeA(root) == 5
            && GetVolumeInformationA(root, name, 0x50, 0, &max_len, &fs_flags, fs_name, 0x50)
            && _strcmpi(name, label) == 0) {
            g_488cc8 = root[0];
            MRPrintf_45b840("Found CD %s, drive %c:\n", label, root[0]);
            return g_488cc8;
        }
        i++;
        root[0]++;
    } while (i < 26);
    return 0;
}

/* FUNCTION 0x00457aa0 */
s32 __stdcall Func_457aa0(void)
{
    TIMER *t = g_499d80;
    TIMECAPS_ caps;
    u32 p;

    do {
        t->active = 0;
        t->id = 0;
        t->field_8 = 0;
        t++;
    } while (t < &g_499d80[4]);
    if (timeGetDevCaps(&caps, 8))
        return 0;
    p = caps.period_max;
    if (p >= caps.period_min)
        p = caps.period_min;
    g_499db4 = (u16)p;
    if ((u16)p > 5)
        return 0;
    g_499db4 = (u16)p;
    return timeBeginPeriod((u16)p) == 0;
}

/* FUNCTION 0x00457b20 */
void __stdcall Func_457b20(void)
{
    s32 n = 4;
    TIMER *t = g_499d80;

    do {
        Func_457bc0(t);
        t++;
    } while (--n);
    timeEndPeriod(g_499db4);
}

/* FUNCTION 0x00457b50 */
TIMER *Func_457b50(u32 delay, void *cb)
{
    TIMER *t = g_499d80;
    u32 id;

    while (t->active)
        t++;
    if (t == &g_499d80[4])
        return 0;
    id = timeSetEvent(delay, g_499db4, cb, ADDR32(t), 1);
    if (!id)
        return 0;
    t->active = 1;
    t->id = id;
    t->field_8 = 0;
    return t;
}

/* FUNCTION 0x00457bc0 */
void Func_457bc0(TIMER *t)
{
    if (t->active)
        timeKillEvent(t->id);
    t->active = 0;
}

/* ---- Variables ---- */
#ifndef FROGGER_PORT
u8 g_499d50[48];
TIMER g_499d80[4];
s32 g_499db0;
u16 g_499db4;
s32 g_499db8;
s32 g_499dbc;
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u457200.h"
PTR32(void) g_488cc4 = {
#include "488cc4.h"
};
s8 g_488cc8 = {
#include "488cc8.h"
};
s32 g_488ccc = {
#include "488ccc.h"
};
s32 g_488cd0 = {
#include "488cd0.h"
};
u32 g_488cd4[1] = {
#include "488cd4.h"
};
#endif
