/* time() for Visual C++ 5.0's tools (tools/vc5tools.py builds this DLL, MSVCR5.DLL, with VC 5.0 itself).
   In CVTRES.EXE time() gives the number in VC5_RESTIME, in every other program the number in VC5_TIME (decimal, or
   hex with 0x), so LINK's stamp and the resource stamp of the CVTRES that LINK starts can differ, as in a real build.
   When the variable is not set it calls time() in the real runtime. Every other export is forwarded to the real
   runtime by the .def file that vc5tools.py writes. */
#include <windows.h>

#define REAL_DLL "RT50REAL.DLL"

typedef long (__cdecl *TIMEFN)(long *);

static int fixed_time(const char *var, long *out)
{
    char s[40];
    DWORD n = GetEnvironmentVariableA(var, s, sizeof(s));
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

static const char *clock_var(void)
{
    char path[MAX_PATH];
    DWORD n = GetModuleFileNameA(NULL, path, sizeof(path));
    char *p = path + n;

    while (p > path && p[-1] != '\\' && p[-1] != '/')
        p--;
    return lstrcmpiA(p, "CVTRES.EXE") == 0 ? "VC5_RESTIME" : "VC5_TIME";
}

long __cdecl time(long *t)
{
    static TIMEFN real;
    long v;

    if (!fixed_time(clock_var(), &v)) {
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
