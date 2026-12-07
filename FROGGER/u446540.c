/* CL_FLAGS: /O2 */
/* FROGGER.EXE, functions 0x446540 to 0x446a80. */
#include "frogger.h"

__declspec(dllimport) s32 __stdcall PostMessageA(void *hwnd, u32 msg, u32 wp, s32 lp);
#ifdef FROGGER_PORT
extern volatile PTR32(void) g_4991c8;
#else
extern void *volatile g_4991c8;
#endif
extern s32 g_4991cc;
__declspec(dllimport) s32 __stdcall DefWindowProcA(void *hwnd, u32 msg, u32 wp, s32 lp);
extern u32 g_4991c4;

/* FUNCTION 0x00446540 */
void MCPlayTrack_446540(u32 wp)
{
    PostMessageA(g_4991c8, 0x400, wp, 0);
}

/* FUNCTION 0x00446560 */
void MCPlayLoopingTrack_446560(u32 wp)
{
    PostMessageA(g_4991c8, 0x401, wp, 0);
}

/* FUNCTION 0x00446580 */
void MCStop_446580(void)
{
    if (g_4991cc != 0)
        PostMessageA(g_4991c8, 0x402, 0, 0);
}

typedef struct MCISTATUS_4465A0 {
    u32 callback;
    u32 ret;
    u32 item;
    u32 track;
} MCISTATUS_4465A0;

__declspec(dllimport) s32 __stdcall DestroyWindow(void *hwnd);
__declspec(dllimport) u32 __stdcall mciSendStringA(const char *cmd, char *ret, u32 len, void *hwnd);
__declspec(dllimport) u32 __stdcall mciGetDeviceIDA(const char *name);
__declspec(dllimport) u32 __stdcall mciSendCommandA(u32 dev, u32 msg, u32 flags, void *parms);
__declspec(dllimport) void *__stdcall CreateThread(void *attr, u32 stack, void *start, void *param, u32 flags, u32 *id);
__declspec(dllimport) void *__stdcall GetCurrentThread(void);
__declspec(dllimport) s32 __stdcall SetThreadPriority(void *thread, s32 prio);
__declspec(dllimport) u32 __stdcall ResumeThread(void *thread);
int sprintf(char *d, const char *fmt, ...);
u32 MCControlThread_446a80(void);
extern u32 g_485970;
extern s32 g_4991d0;
extern s32 g_4991f0;
extern u32 g_4991c0;
extern PTR32(void) g_4991d4;
extern u32 g_4991d8;
extern s8 g_4991ec;

/* Opens CD drive `drive` for audio and starts the CD thread. */
/* FUNCTION 0x004465a0 */
s32 MCOpenCDAudio_4465a0(s8 drive)
{
    MCISTATUS_4465A0 st;
    char cmd[256];

    g_4991cc = 0;
    g_4991d0 = 0;
    g_4991f0 = 0;
    g_4991c8 = 0;
    g_485970 = 0;
    g_4991ec = drive;
    sprintf(cmd, "open %c: type cdaudio", drive);
    if (mciSendStringA(cmd, 0, 0, 0) != 0) {
        sprintf(cmd, "open %c: type cdaudio shareable", g_4991ec);
        if (mciSendStringA(cmd, 0, 0, 0) != 0)
            return 0;
    }
    sprintf(cmd, "%c:", g_4991ec);
    g_485970 = mciGetDeviceIDA(cmd);
    sprintf(cmd, "set %c: time format tmsf", g_4991ec);
    if (mciSendStringA(cmd, 0, 0, 0) != 0) {
        sprintf(cmd, "close %c:", g_4991ec);
        mciSendStringA(cmd, 0, 0, 0);
        return 0;
    }
    st.item = 3;
    if (mciSendCommandA(g_485970, 0x814, 0x100, &st) == 0)
        g_4991c0 = st.ret;
    else
        g_4991c0 = 0;
    g_4991d4 = CreateThread(0, 0, (void *)MCControlThread_446a80, 0, 4, &g_4991d8);
    if (g_4991d4 != 0) {
        SetThreadPriority(GetCurrentThread(), 2);
        SetThreadPriority(g_4991d4, -15);
        ResumeThread(g_4991d4);
        while (g_4991c8 == 0)
            ;
        g_4991cc = 1;
        return 1;
    }
    if (g_4991c8 != 0)
        DestroyWindow(g_4991c8);
    g_4991c8 = 0;
    g_4991d8 = 0;
    sprintf(cmd, "close %c:", g_4991ec);
    mciSendStringA(cmd, 0, 0, 0);
    return 0;
}

__declspec(dllimport) s32 __stdcall PostThreadMessageA(u32 thread, u32 msg, u32 wp, s32 lp);

/* Closes the CD device and stops the CD thread. */
/* FUNCTION 0x004467c0 */
s32 MCCloseCDAudio_4467c0(void)
{
    char cmd[128];

    if (g_4991cc == 0)
        return 1;
    MCStop_446580();
    PostThreadMessageA(g_4991d8, 0x12, 0, 0);
    if (g_4991c8 != 0)
        DestroyWindow(g_4991c8);
    g_4991c8 = 0;
    g_4991d8 = 0;
    g_4991cc = 0;
    sprintf(cmd, "close %c:", g_4991ec);
    return mciSendStringA(cmd, 0, 0, 0) == 0;
}

typedef struct MCIPLAY_4991E0 {
    PTR32(void) callback;
    u32 from;
    u32 to;
} MCIPLAY_4991E0;

extern MCIPLAY_4991E0 g_4991e0;

/* Plays CD audio track n. */
/* FUNCTION 0x00446870 */
void MCThreadPlayTrack_446870(u32 track)
{
    g_4991e0.from = (u8)track;
    g_4991e0.to = (u8)(track + 1);
    g_4991e0.callback = g_4991c8;
    if (mciSendCommandA(g_485970, 0x806, 0xd, &g_4991e0) != 0) {
        g_4991f0 = 0;
        g_4991d0 = 0;
    } else {
        g_4991f0 = 0;
        g_4991d0 = 1;
    }
}

/* Window procedure of the CD thread window (MM_MCINOTIFY and the 0x400-0x402
 * play/stop requests). The bare returns match the original, which leaves EAX unset there. */
/* FUNCTION 0x004468e0 */
s32 __stdcall MCWndProc_4468e0(void *hwnd, u32 msg, u32 wp, s32 lp)
{
    char cmd[128];

    switch (msg) {
    case 0x3b9:
        if (wp == 1) {
            if (lp == (s32)g_485970 && g_4991d0)
                MCThreadPlayTrack_446870(g_4991c4);
            return PORT_ZERO;
        }
        g_4991c4 = g_4991d0 = g_4991f0 = 0;
        return PORT_ZERO;
    case 0x400:
        g_4991c4 = 0;
        MCThreadPlayTrack_446870(wp);
        return PORT_ZERO;
    case 0x401:
        g_4991c4 = wp;
        MCThreadPlayTrack_446870(wp);
        return PORT_ZERO;
    case 0x402:
        sprintf(cmd, "stop %c:", g_4991ec);
        mciSendStringA(cmd, 0, 0, g_4991c8);
        g_4991d0 = 0;
        g_4991f0 = 0;
    }
    return DefWindowProcA(hwnd, msg, wp, lp);
}

typedef struct WNDCLASSEX_446A80 {
    u32 cbSize;
    u32 style;
    PTR32(void) lpfnWndProc;
    s32 cbClsExtra;
    s32 cbWndExtra;
    PTR32(void) hInstance;
    PTR32(void) hIcon;
    PTR32(void) hCursor;
    PTR32(void) hbrBackground;
    PTR32(const char) lpszMenuName;
    PTR32(const char) lpszClassName;
    PTR32(void) hIconSm;
} WNDCLASSEX_446A80;

typedef struct MSG_446A80 {
    PTR32(void) hwnd;
    u32 message;
    u32 wparam;
    s32 lparam;
    u32 time;
    s32 pt_x;
    s32 pt_y;
} MSG_446A80;

__declspec(dllimport) u16 __stdcall RegisterClassExA(WNDCLASSEX_446A80 *wc);
__declspec(dllimport) void *__stdcall CreateWindowExA(u32 exstyle, const char *cls, const char *name, u32 style, s32 x, s32 y, s32 w, s32 h, void *parent, void *menu, void *inst, void *param);
__declspec(dllimport) s32 __stdcall GetMessageA(MSG_446A80 *msg, void *hwnd, u32 min, u32 max);
__declspec(dllimport) s32 __stdcall TranslateMessage(MSG_446A80 *msg);
__declspec(dllimport) s32 __stdcall DispatchMessageA(MSG_446A80 *msg);
extern PTR32(void) g_48596c;

/* CD thread: creates the hidden message window and runs its message loop. */
/* FUNCTION 0x00446a80 */
u32 MCControlThread_446a80(void)
{
    WNDCLASSEX_446A80 wc;
    MSG_446A80 msg;

    wc.cbSize = 0x30;
    wc.lpszClassName = "CD_THREAD_CLASS";
    wc.hIconSm = 0;
    wc.hIcon = 0;
    wc.hCursor = 0;
    wc.lpszMenuName = 0;
    wc.hbrBackground = 0;
    wc.hInstance = g_48596c;
    wc.cbWndExtra = 0;
    wc.style = 0x1000;
    wc.lpfnWndProc = MCWndProc_4468e0;
    wc.cbClsExtra = 0;
    if (RegisterClassExA(&wc) == 0)
        return 0;
    g_4991c8 = CreateWindowExA(0x300, "CD_THREAD_CLASS", "CD_THREAD_CLASS", 0xcf0000, 0, 0, 0, 0, 0, 0, g_48596c, 0);
    if (g_4991c8 == 0)
        return 0;
    while (GetMessageA(&msg, 0, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return msg.wparam != 0;
}
/* ---- Variables ---- */
#ifndef FROGGER_PORT
u32 g_4991c0;
u32 g_4991c4;
void *volatile g_4991c8;
s32 g_4991cc;
s32 g_4991d0;
PTR32(void) g_4991d4;
u32 g_4991d8;
MCIPLAY_4991E0 g_4991e0;
s8 g_4991ec;
s32 g_4991f0;
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u446540.h"
u32 g_485968[1] = {
#include "485968.h"
};
PTR32(void) g_48596c = {
#include "48596c.h"
};
u32 g_485970 = {
#include "485970.h"
};
#endif
