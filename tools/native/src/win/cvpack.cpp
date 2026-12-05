// Stand-ins that CVPACK.EXE needs besides those in crt.cpp and kernel.cpp. Types come only
// from the objects (/Z7): a program database (/Zi) is not supported, so PDBOpen fails.
#include "win/win.h"
#include <cctype>

bool fd_set_text(int fd, bool text);
static int icmp(const char* x, const char* y, size_t n) {
    for (; n; n--, x++, y++) {
        int c = tolower((u8)*x), d = tolower((u8)*y);
        if (c != d) return c < d ? -1 : 1;
        if (!c) break;
    }
    return 0;
}
WFN(v_strcmpi, "_strcmpi", 0) { return (u32)icmp(S(a[0]), S(a[1]), (size_t)-1); }
WFN(v_mbsicmp, "_mbsicmp", 0) { return (u32)icmp(S(a[0]), S(a[1]), (size_t)-1); }
WFN(v_mbsnbicmp, "_mbsnbicmp", 0) { return (u32)icmp(S(a[0]), S(a[1]), a[2]); }
WFN(v_mbsnbcpy, "_mbsnbcpy", 0) { strncpy(S(a[0]), S(a[1]), a[2]); return a[0]; }
WFN(v_memcmp, "memcmp", 0) { int r = memcmp(S(a[0]), S(a[1]), a[2]); return (u32)(r < 0 ? -1 : r > 0); }
WFN(v_setmode, "_setmode", 0) {  // 0x8000 binary, 0x4000 text; gives the old mode
    bool was = fd_set_text((int)a[0], a[1] == 0x4000);
    return was ? 0x4000 : 0x8000;
}
WFN(v_spawnlp, "_spawnlp", 0) { rt_fatal("CVPACK tried to start %s (not supported)", S(a[1])); }
WFN(v_pdbvalid, "PDBExportValidateInterface", 0) { return 1; }
WFN(v_pdbopen, "PDBOpen", 0) { rt_fatal("CVPACK needs a program database (%s): only /Z7 objects are supported", S(a[0])); }
