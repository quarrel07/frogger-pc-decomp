/* FROGGER.EXE, functions 0x458e40 to 0x4595f0. */
#include <stddef.h>
#include "frogger.h"

/* Resource type table: in-use flag and load callback. */
typedef struct RESTYPE {
    s32 used;
    FPTR32(void, __cdecl, load, (s32 id, void *data, u32 size));
} RESTYPE;

typedef struct RESENTRY {
    s32 field_0;
    u32 flags;
    s32 field_8;
    s32 field_c;
    PTR32(void) data;
    PTR32(void) data2;
    u32 field_18;
    u32 field_1c;
} RESENTRY;

#ifdef FROGGER_PORT   /* the port's names for these */
#define open _open
#define close _close
#define read _read
#define lseek _lseek
#endif

/* One file inside a loaded pack: id, ?, size, ?, then the data. */
typedef struct PACKFILE {
    s32 id;
    s32 field_4;
    u32 size;
    s32 field_c;
} PACKFILE;

extern PTR32(u8) g_MRDisplay_ptr_488980;
extern s8 g_488cc8;
extern PTR32(void) g_499c20;
extern RESTYPE g_499c30[];
extern PTR32(RESENTRY) g_499908;
extern s32 g_499b10;
extern s32 g_499c24;
extern char g_499b20[];
extern char g_499910[2][255];     /* a folder, then a path: 0x499a0f is odd, so it cannot start a COMMON variable */
extern u8 g_499800[];
extern s32 g_499904;
extern s32 g_499900;
extern s32 g_4997fc;

void MRFreeMem_446e00(void *memory);
void *MRAllocMem_446c60(u32 size, const char *name);
void MRPrintf_45b840(const char *fmt, ...);
s8 Func_4579c0(char *label);
char *strcpy(char *dst, const char *src);
__declspec(dllimport) void *__stdcall FindResourceA(void *module, const char *name, const char *type);
__declspec(dllimport) u32 __stdcall SizeofResource(void *module, void *res);
__declspec(dllimport) void *__stdcall LoadResource(void *module, void *res);
__declspec(dllimport) void *__stdcall LockResource(void *data);
__declspec(dllimport) s32 __stdcall MessageBoxA(void *hwnd, const char *text, const char *caption, u32 type);
int sprintf(char *d, const char *fmt, ...);

#ifndef FROGGER_PORT   /* declared by the system headers */
void *memcpy(void *d, const void *s, unsigned int n);
#endif

s32 _access(const char *path, s32 mode);
void MRPrepareResource_459160(s32 id);
s32 MRReadResourceAsync_4591f0(s32 id);
int printf(const char *fmt, ...);
int open(const char *path, int flags, ...);

#ifndef FROGGER_PORT   /* declared by the system headers */
long lseek(int fd, long offset, int origin);
#endif

int read(int fd, void *buf, unsigned int n);
int close(int fd);
char *strcat(char *dst, const char *src);
s32 MRPPDecrunchBuffer_465cd0(void *src, void *dst, u32 size);

s32 MRInitialiseResources_458e40(char *file, char *volume, u32 res_id, const char *res_type, char *dir, s32 count);
void __stdcall Func_4590e0(void);
void MRSetFileProcess_459100(s32 i, void *load);
s32 MRLoadResource_459120(s32 id);
void MRProcessResource_4593a0(s32 id);
void MRUnloadResource_459480(s32 id);
void *MRGetResourceAddr_459500(s32 id);
void MRAllocPackedResource_459520(s32 id);
void MRFreePackedResource_4595f0(s32 id);

/* Unused names: they keep the next functions identical. */
typedef char pad_458e40_0[1], pad_458e40_1[1];

/* Loads the resource table (.MWI) from the exe's resources and opens the
 * merged data file, asking for the CD if needed. */
/* FUNCTION 0x00458e40 */
s32 MRInitialiseResources_458e40(char *file, char *volume, u32 res_id, const char *res_type, char *dir, s32 count)
{
    s32 i = 0;
    void *res;
    u32 size;
    void *h;
    void *src;
    RESTYPE *t;
    s32 v;
    s32 j;
    u32 b;

    g_499c20 = 0;
    if ((res = FindResourceA(*(PTR32(void) *)(g_MRDisplay_ptr_488980 + 0xc), PTR_OF(const char *, (res_id & 0xffff)), res_type)) != 0
        && (size = SizeofResource(*(PTR32(void) *)(g_MRDisplay_ptr_488980 + 0xc), res)) != 0
        && (g_499c20 = MRAllocMem_446c60(size, "MWIRESRC")) != 0
        && (h = LoadResource(*(PTR32(void) *)(g_MRDisplay_ptr_488980 + 0xc), res)) != 0
        && (src = LockResource(h)) != 0) {
    memcpy(g_499c20, src, size);
    g_499b10 = 0;
    do {
        v = i;
        b = 0;
        j = 8;
        do {
            b <<= 1;
            if (v & 1)
                b |= 1;
            v >>= 1;
        } while (--j);
        g_499800[i] = b;
        i++;
    } while (i < 0x100);
    strcpy(g_499910[0], dir);
    g_499908 = g_499c20;
    g_499904 = count;
    for (t = g_499c30; t < &g_499c30[16]; t++) {
        t->used = 0;
        t->load = 0;
    }
    if (file)
        g_499c24 = 1;
    else
        g_499c24 = 0;
    if (g_499c24 == 1) {
        if (volume) {
            Func_4579c0(volume);
            while (!g_488cc8) {
                if (MessageBoxA(*(PTR32(void) *)(g_MRDisplay_ptr_488980 + 4), "Please insert the CD", volume, 1) == 2)
                    goto fail;
                Func_4579c0(volume);
            }
            sprintf(g_499b20, "%c:\\%s", g_488cc8, file);
        } else {
            strcpy(g_499b20, file);
        }
        if (_access(g_499b20, 0)) {
            sprintf(g_499b20, "\\%s", file);
            if (_access(g_499b20, 0))
                goto fail;
        }
        MRPrintf_45b840("merged file: %s\n", g_499b20);
    } else {
        g_499900 = 0;
    }
    if (g_499908->field_0 != -1) {
        for (i = 0; i < count; i++)
            g_499908[i].field_0 += (s32)g_499c20;
    } else {
        MRPrintf_45b840("MRInitialiseResources: No filename information available in .MWI\n");
    }
    return 1;
    }
fail:
    if (g_499c20)
        MRFreeMem_446e00(g_499c20);
    return 0;
}

/* FUNCTION 0x004590e0 */
void __stdcall Func_4590e0(void)
{
    if (g_499c20)
        MRFreeMem_446e00(g_499c20);
}

/* FUNCTION 0x00459100 */
void MRSetFileProcess_459100(s32 i, void *load)
{
    g_499c30[i].used = 1;
    g_499c30[i].load = load;
}

/* FUNCTION 0x00459120 */
s32 MRLoadResource_459120(s32 id)
{
    s32 n;

    g_499b10 = 1;
    MRPrepareResource_459160(id);
    for (n = 6; n; n--) {
        MRReadResourceAsync_4591f0(id);
        if (g_4997fc != 1)
            break;
    }
    return g_4997fc != 0;
}

/* FUNCTION 0x00459160 */
void MRPrepareResource_459160(s32 id)
{
    RESENTRY *e = &g_499908[id];
    u32 b;
    u32 safety;
    u32 size;
    u32 a;

    if (e->flags & 0x10) {
        safety = (e->field_1c & 0xff3fffff) >> 22;
        printf("Safety: %ld\n", safety);
        size = e->field_1c & 0xffffff;
        a = ((size + 0x7ff) & ~0x7ff) + safety;
        b = (size + safety + 0x7ff) & ~0x7ff;
        if (a >= b)
            a = b;
        e->data = MRAllocMem_446c60(a, "RESOURCE");
        return;
    }
    e->data = MRAllocMem_446c60((e->field_18 + 0x7ff) & ~0x7ff, "RESOURCE");
}

/* FUNCTION 0x004591f0 */
s32 MRReadResourceAsync_4591f0(s32 id)
{
    RESENTRY *e;
    s32 fd;

    g_499b10 = 0;
    e = &g_499908[id];
    g_4997fc = 0;
    *(u32 *)e->data = 0xdeadbeef;
    if (g_499c24 == 1) {
        fd = open(g_499b20, 0x8000);
        if (fd == -1) {
            g_4997fc = 1;
            return 0;
        }
        lseek(fd, 0, 0);
        if (lseek(fd, e->field_c << 11, 0) == -1) {
            g_4997fc = 1;
            close(fd);
            return 0;
        }
        if (read(fd, e->data, e->field_18) == -1) {
            g_4997fc = 1;
            close(fd);
            return 0;
        }
    } else {
        if (e->flags & 8) {
            strcpy(g_499910[1], PTR_OF(char *, e->field_0));
        } else {
            strcpy(g_499910[1], g_499910[0]);
            strcat(g_499910[1], PTR_OF(char *, e->field_0));
        }
        fd = open(g_499910[1], 0x8000);
        if (fd == -1) {
            MRPrintf_45b840("Failure to load PC file: %s\n", g_499910[1]);
            g_4997fc = 1;
            return 0;
        }
        read(fd, e->data, e->field_18);
        close(fd);
    }
    return 1;
}

/* FUNCTION 0x004593a0 */
void MRProcessResource_4593a0(s32 id)
{
    RESENTRY *e = &g_499908[id];
    RESTYPE *rt;
    PACKFILE *f;
    PACKFILE *h;

    if (e->flags & 0x10) {
        e->data2 = (u8 *)e->data + ((e->field_1c & 0xff3fffff) >> 22);
        MRPPDecrunchBuffer_465cd0(e->data, e->data2, e->field_18);
        f = e->data2;
    } else {
        f = e->data;
    }
    if (!(e->flags & 0x20)) {
        if (e->flags & 4) {
            h = f;
            while (h->id != -1) {
                RESENTRY *t;

                f++;
                rt = &g_499c30[h->field_4];
                g_499908[h->id].data = f;
                t = &g_499908[h->id];
                if (!(t->flags & 0x20) && rt->load)
                    rt->load(h->id, f, t->field_18);
                f = (PACKFILE *)((u8 *)f + ((h->size + 3) & ~3));
                h = f;
            }
        } else if (g_499c30[e->field_8].load) {
            g_499c30[e->field_8].load(id, f, e->field_18);
        }
    }
}

/* FUNCTION 0x00459480 */
void MRUnloadResource_459480(s32 id)
{
    RESENTRY *e = &g_499908[id];
    PACKFILE *f;
    PACKFILE *h;

    if (e->flags & 0x10) {
        f = e->data2;
        e->data2 = 0;
    } else {
        f = e->data;
    }
    if ((e->flags & 4) && !(e->flags & 0x20)) {
        h = f;
        while (h->id != -1) {
            f++;
            g_499908[h->id].data = 0;
            f = (PACKFILE *)((u8 *)f + ((h->size + 3) & ~3));
            h = f;
        }
    }
    MRFreeMem_446e00(e->data);
    e->data = 0;
}

/* FUNCTION 0x00459500 */
void *MRGetResourceAddr_459500(s32 id)
{
    RESENTRY *e = &g_499908[id];

    if (!(e->flags & 0x10) && !(e->flags & 0x20))
        return e->data;
    return e->data2;
}

/* FUNCTION 0x00459520 */
void MRAllocPackedResource_459520(s32 id)
{
    RESENTRY *e = &g_499908[id];
    PACKFILE *f;
    PACKFILE *h;
    RESENTRY *t;
    RESTYPE *rt;

    e->data2 = MRAllocMem_446c60(e->field_1c & 0xffffff, "PACKEDRESOURCE");
    MRPPDecrunchBuffer_465cd0(e->data, e->data2, e->field_18);
    f = e->data2;
    if (e->flags & 4) {
        h = f;
        while (h->id != -1) {
            f++;
            rt = &g_499c30[h->field_4];
            g_499908[h->id].data = f;
            t = &g_499908[h->id];
            if (!(t->flags & 0x20) && rt->load)
                rt->load(h->id, f, t->field_18);
            f = (PACKFILE *)((u8 *)f + ((h->size + 3) & ~3));
            h = f;
        }
    } else if (g_499c30[e->field_8].load) {
        g_499c30[e->field_8].load(id, f, e->field_18);
    }
}

/* FUNCTION 0x004595f0 */
void MRFreePackedResource_4595f0(s32 id)
{
    RESENTRY *e = &g_499908[id];
    PACKFILE *f = e->data2;
    PACKFILE *h;

    if (e->flags & 4) {
        h = f;
        while (h->id != -1) {
            f++;
            g_499908[h->id].data = 0;
            f = (PACKFILE *)((u8 *)f + ((h->size + 3) & ~3));
            h = f;
        }
    }
    MRFreeMem_446e00(e->data2);
    e->data2 = 0;
}

/* ---- Variables ---- */
#ifndef FROGGER_PORT
s32 g_4997fc;
u8 g_499800[256];
s32 g_499900;
s32 g_499904;
PTR32(RESENTRY) g_499908;
char g_499910[2][255];
s32 g_499b10;
char g_499b20[256];
PTR32(void) g_499c20;
s32 g_499c24;
RESTYPE g_499c30[16];
#endif
