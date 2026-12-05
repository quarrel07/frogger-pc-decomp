/* time() for Visual C++ 4.2's tools (tools/vctools.py builds this DLL with your own VC 4.2).
   If the environment variable CLOCK_VAR holds a number (decimal, or hex with 0x), time() gives that number.
   Otherwise it calls time() in the real runtime. Every other export of the DLL is forwarded to the real
   runtime by the .def file that vctools.py writes, so nothing else changes. */
#include <windows.h>
#include "clock_cfg.h"      /* CLOCK_VAR and REAL_DLL, written by vctools.py */

typedef long (__cdecl *TIMEFN)(long *);

static int fixed_time(long *out)
{
    char s[40];
    DWORD n = GetEnvironmentVariableA(CLOCK_VAR, s, sizeof(s));
    unsigned long v = 0;
    DWORD i = 0;
    int base = 10, digits = 0, d;

    if (n == 0 || n >= sizeof(s))
        return 0;
    if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) {
        base = 16;
        i = 2;
    }
    for (; i < n; i++) {
        char c = s[i];
        if (c >= '0' && c <= '9')
            d = c - '0';
        else if (base == 16 && c >= 'a' && c <= 'f')
            d = c - 'a' + 10;
        else if (base == 16 && c >= 'A' && c <= 'F')
            d = c - 'A' + 10;
        else
            return 0;
        v = v * base + d;
        digits++;
    }
    if (!digits)
        return 0;
    *out = (long)v;
    return 1;
}

long __cdecl time(long *t)
{
    static TIMEFN real;
    long v;

    if (!fixed_time(&v)) {
        if (!real)
            real = (TIMEFN)GetProcAddress(LoadLibraryA(REAL_DLL), "time");
        v = real ? real(NULL) : -1;
    }
    if (t)
        *t = v;
    return v;
}

BOOL WINAPI DllMain(HINSTANCE dll, DWORD reason, LPVOID reserved)
{
    return TRUE;
}
