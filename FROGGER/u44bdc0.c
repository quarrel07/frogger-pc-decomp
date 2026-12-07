/* FROGGER.EXE, functions 0x44bdc0 to 0x44cd90. */
#include <stddef.h>
#include "frogger.h"

/* A COM interface pointer: methods are called through its table. */
typedef s32 (__stdcall *COMFN)(KR_ARGS);

typedef struct IFACE {
    PTR32(COMFN) vtbl;
} IFACE;

/* One sound buffer slot (0x28 bytes). */
typedef struct SND_NODE {
    PTR32(struct SND_NODE) next;
    PTR32(PTR32(struct SND_NODE)) prev;
    PTR32(u32) field_08;
    PTR32(void) field_0c;
    PTR32(void) field_10;
    u32 field_14[4];
    s32 ids[4];
    u16 field_34;
    u16 field_36;
    u16 field_38;
    u16 field_3a;
} SND_NODE;

typedef struct SND_SLOT {
    u32 field_00;
    PTR32(SND_NODE) field_04;
    u32 field_08;
    u32 field_0c[3];
    u16 field_18;
    s16 field_1a;
    s16 field_1c;
    s16 field_1e;
    s16 field_20;
    u16 field_22;
    PTR32(IFACE) field_24;
} SND_SLOT;

typedef struct TRACK_44C {
    s32 field_00;
    u32 field_04;
    s16 field_08;
} TRACK_44C;

typedef struct VOICE_44C {
    u32 field_00[6];
    PTR32(IFACE) field_18;
    u32 field_1c;
} VOICE_44C;

typedef struct APP_INFO {
    s32 instance;
    s32 window;
    s32 dc;
    u8 field_0c[0x464];
} APP_INFO;

typedef struct SNDCAPS_44B {
    u32 dwSize;
    u32 field_04[23];
} SNDCAPS_44B;

typedef struct SNDDESC_44B {
    u32 dwSize;
    u32 dwFlags;
    u32 dwBufferBytes;
    u32 dwReserved;
    PTR32(void) lpwfxFormat;
} SNDDESC_44B;

typedef struct BANK_ENTRY {
    u32 field_00;
    u32 field_04[6];
} BANK_ENTRY;

typedef struct BANK_44C {
    u32 count;
    BANK_ENTRY e[1];
} BANK_44C;

#pragma pack(1)
typedef struct WAVEFMT_44C {
    u16 wFormatTag;
    u16 nChannels;
    u32 nSamplesPerSec;
    u32 nAvgBytesPerSec;
    u16 nBlockAlign;
    u16 wBitsPerSample;
    u16 cbSize;
} WAVEFMT_44C;
#pragma pack()

typedef struct BUFDESC_44C {
    u32 dwSize;
    u32 dwFlags;
    u32 dwBufferBytes;
    u32 dwReserved;
    PTR32(WAVEFMT_44C) lpwfxFormat;
} BUFDESC_44C;

typedef struct SBUF_44C {
    PTR32(IFACE) buf;
    u32 rate;
} SBUF_44C;

typedef struct VOICE2_44C {
    u32 flags;
    u16 track;
    u16 group;
    u32 field_08;
    s16 pitch;
    u16 range;
    s16 field_10;
    s16 vol;
    u32 field_14;
    PTR32(IFACE) buf;
    s32 rate;
} VOICE2_44C;

typedef struct SLOT2_44C {
    PTR32(VOICE2_44C) owner;
    u32 field_04;
    u32 flags;
    s16 field_0c;
    s16 id;
    s16 field_10;
    s16 field_12;
    s16 pitch;
    s16 fine;
    u16 field_18;
    s16 field_1a;
    s16 field_1c;
    s16 field_1e;
    s16 field_20;
    u16 field_22;
    PTR32(IFACE) buf;
} SLOT2_44C;

typedef struct VEC4_44B {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VEC4_44B;

extern s32 g_488960;
extern SND_SLOT g_49b0b0[];
extern PTR32(TRACK_44C) g_49afe8;
extern PTR32(VOICE_44C) g_49b028;
extern s32 g_49b4a0;
extern u16 g_49b484;
extern PTR32(PTR32(SND_NODE)) g_49b020;
extern u32 g_49b010[];
extern u32 g_49b470[];
extern u32 g_49b490[];
extern s32 g_49afe4;
extern s32 g_49b094;
extern PTR32(IFACE) g_49b488;
extern PTR32(IFACE) g_49b480;
extern s32 g_49b098;
extern APP_INFO g_49ab40;
extern s32 g_4887e0;
extern SND_NODE g_49b4b0;
extern s32 g_49b4a4;
extern u32 g_49aff0[];
extern s32 g_49b000;
extern PTR32(s16) g_49b024;
extern s32 g_49b09c;
extern s32 g_49b0a0;
extern s32 g_49b0a4;
extern s32 g_488760[];
extern u32 g_49b030[];
extern s32 g_49b090;

s32 __stdcall DirectSoundCreate(void *guid, PTR32(IFACE) *out, void *outer);
#ifndef FROGGER_PORT   /* declared by the system headers */
void *memset(void *dst, int value, unsigned int size);
#endif
BANK_44C *MRGetResourceAddr_459500(s32 id);
#ifndef FROGGER_PORT   /* declared by the system headers */
void *memcpy(void *, const void *, unsigned int);
#endif
void MRSNDUpdateSound_44c4d0(void);
void MRSNDKillAllMovingSounds_44cd10(void);
void MRSNDKillAllSounds_44c720(void);
int rand(void);
void MRSNDKillMovingSound_44c860(SND_NODE *node);
void MRSNDUpdateMovingSounds_44c8f0(void);
void *MRAllocMem_446c60(u32, const char *);
void MRFreeMem_446e00(void *memory);
void Func_447000(VEC4_44B *, s32 *);
s32 Func_446f60(u32 value);
s32 Func_446ee0(s32 angle);
void Func_447700(void *, VEC4_44B *, VEC4_44B *);

/* FUNCTION 0x0044bdc0 */
s32 MRSNDInit_44bdc0(TRACK_44C *tracks, s16 *ids, VOICE_44C *voices)
{
    SNDDESC_44B desc;
    SNDCAPS_44B caps;
    s16 i;

    if (DirectSoundCreate(0, &g_49b480, 0) != 0 || g_49b480 == 0)
        return 0;
    caps.dwSize = sizeof(caps);
    g_49b480->vtbl[4](g_49b480, &caps);
    if (g_49b480->vtbl[6](g_49b480, g_49ab40.window, 3) != 0)
        return 0;
    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(desc);
    desc.dwFlags = 0x81;
    desc.dwBufferBytes = 0;
    desc.lpwfxFormat = 0;
    g_49b480->vtbl[3](g_49b480, &desc, &g_49b488, 0);
    for (i = 0; i < 24; i++) {
        g_49b0b0[i].field_00 = 0;
        g_49b0b0[i].field_04 = 0;
        g_49b0b0[i].field_08 = 0;
        ((u16 *)g_49b0b0[i].field_0c)[0] = 0;
        ((u16 *)g_49b0b0[i].field_0c)[1] = 0;
        ((u16 *)g_49b0b0[i].field_0c)[2] = 0;
        ((u16 *)g_49b0b0[i].field_0c)[3] = 0;
        ((u16 *)g_49b0b0[i].field_0c)[4] = 0;
        ((u16 *)g_49b0b0[i].field_0c)[5] = 0;
        g_49b0b0[i].field_18 = 0;
        g_49b0b0[i].field_1a = 0;
        g_49b0b0[i].field_1c = 0;
        g_49b0b0[i].field_1e = 0;
        g_49b0b0[i].field_20 = 0;
    }
    g_49afe4 = 0x7f;
    g_49b4a0 = 0x7f;
    g_49b094 = 100;
    g_49b488->vtbl[6](g_49b488, &g_49b098);
    g_49b488->vtbl[15](g_49b488, g_4887e0);
    g_49b4a4 = 1;
    g_49b020 = &g_49b4b0.next;
    g_49b4b0.next = 0;
    for (i = 0; i < 4; i++) {
        g_49b010[i] = 0;
        g_49b490[i] = 0;
        g_49b470[i] = 0;
        g_49aff0[i] = 0;
    }
    g_49b000 = 0;
    g_49afe8 = tracks;
    g_49b024 = ids;
    g_49b028 = voices;
    g_49b484 = 1;
    g_49b09c = 0;
    while (tracks->field_00 != -1) {
        tracks->field_08 = -1;
        tracks++;
        g_49b09c++;
    }
    g_49b0a0 = 0;
    while (*ids != -1) {
        g_49b0a0++;
        ids += 2;
    }
    g_49b0a4 = 0;
    while (voices->field_00[0] != 0) {
        voices->field_18 = 0;
        voices++;
        g_49b0a4++;
    }
    g_488960 = 1;
    return 1;
}

/* FUNCTION 0x0044c010 */
void MRSNDOpenVab_44c010(s32 index, s32 b)
{
    TRACK_44C *t;
    BANK_44C *bank;
    u8 *data;
    u8 *src;
    u16 i;
    VOICE_44C *v;
    WAVEFMT_44C wfx;
    BUFDESC_44C desc;
    void *p1;
    u32 n1;
    void *p2;
    u32 n2;

    t = &g_49afe8[index];
    if (g_488960 == 1) {
        bank = MRGetResourceAddr_459500(t->field_00);
        data = (u8 *)MRGetResourceAddr_459500(t->field_04);
        for (i = 0; i < bank->count; i++) {
            if (bank->e[i].field_00 == 1) {
                v = &g_49b028[i];
                v->field_1c = bank->e[i].field_04[4];
                memset(&wfx, 0, sizeof(wfx));
                wfx.wFormatTag = (u16)bank->e[i].field_04[2];
                wfx.nChannels = (u16)bank->e[i].field_04[3];
                wfx.nSamplesPerSec = bank->e[i].field_04[4];
                wfx.wBitsPerSample = (u16)bank->e[i].field_04[5];
                wfx.nBlockAlign = wfx.wBitsPerSample >> 3;
                wfx.cbSize = 0;
                wfx.nAvgBytesPerSec = wfx.nBlockAlign * wfx.nSamplesPerSec;
                memset(&desc, 0, sizeof(desc));
                desc.dwSize = sizeof(desc);
                desc.dwFlags = 0xe8;
                desc.dwBufferBytes = bank->e[i].field_04[1];
                desc.lpwfxFormat = &wfx;
                g_49b480->vtbl[3](g_49b480, &desc, &v->field_18, 0);
                v->field_18->vtbl[11](v->field_18, 0, bank->e[i].field_04[1], &p1, &n1, &p2, &n2, 0);
                src = data + bank->e[i].field_04[0];
                if (n1)
                    memcpy(p1, src, n1);
                src += n1;
                if (n2)
                    memcpy(p2, src, n2);
                v->field_18->vtbl[19](v->field_18, p1, n1, p2, n2);
            }
        }
        t->field_08 = 1;
    }
}

/* FUNCTION 0x0044c200 */
void MRSNDCloseVab_44c200(s32 index)
{
    TRACK_44C *t;
    BANK_44C *bank;
    u16 i;
    VOICE_44C *v;

    if (g_488960 == 1) {
        t = &g_49afe8[index];
        MRSNDKillAllMovingSounds_44cd10();
        MRSNDKillAllSounds_44c720();
        MRSNDUpdateSound_44c4d0();
        bank = MRGetResourceAddr_459500(t->field_00);
        for (i = 0; i < bank->count; i++) {
            if (bank->e[i].field_00 == 1) {
                v = &g_49b028[i];
                v->field_18->vtbl[2](v->field_18);
                v->field_18 = 0;
            }
        }
        t->field_08 = -1;
    }
}

/* FUNCTION 0x0044c290 */
s32 MRSNDPlaySound_44c290(u16 id, s16 *vol, u16 flags, s32 pitch)
{
    s16 rnd;
    VOICE2_44C *v;
    s32 i;
    SLOT2_44C *slot;
    s16 right;
    TRACK_44C *t;
    s16 b;
    s32 freq;
    s16 left;
    s32 pan;
    s16 a;
    s32 dsvol;
    SLOT2_44C *s;

    if (g_488960 != 1)
        return -1;
    v = (VOICE2_44C *)&g_49b028[(u16)id];
    i = g_49b024[v->group * 2];
    t = &g_49afe8[v->track];
    slot = 0;
    for (;;) {
        if (i > g_49b024[v->group * 2 + 1]) {
            s = 0;
            break;
        }
        if (((SLOT2_44C *)&g_49b0b0[i])->owner == 0) {
            slot = (SLOT2_44C *)&g_49b0b0[i];
            break;
        }
        i++;
    }
    if (slot == 0)
        return -1;
    slot->owner = v;
    slot->field_04 = 0;
    slot->flags = v->flags | 1;
    slot->field_0c = t->field_08;
    slot->id = (s16)g_49b4a4;
    slot->field_10 = 0;
    slot->field_12 = 0;
    slot->field_18 = 0x40;
    if (pitch != 0) {
        slot->pitch = v->pitch + (pitch >> 7);
        slot->fine = pitch & 0x7f;
    } else if (v->range != 0) {
        u16 range;

        range = v->range >> 8;
        rnd = rand() & (v->range - 1);
        slot->pitch = v->pitch + (rnd >> 7) - range;
        slot->fine = rnd & 0x7f;
    } else {
        slot->pitch = v->pitch;
        slot->fine = 0;
    }
    if (++g_49b4a4 == 0x7fff)
        g_49b4a4 = 1;
    if (vol == 0) {
        right = v->vol;
        left = right;
    } else {
        left = vol[0];
        right = vol[1];
    }
    if (g_49b000 == 1) {
        if (flags & 1)
            right = 0;
        else if (flags & 2)
            left = 0;
    }
    slot->field_1e = left;
    slot->field_20 = right;
    slot->field_1a = left * g_49b4a0 >> 7;
    slot->field_1c = right * g_49b4a0 >> 7;
    b = slot->field_1c;
    a = slot->field_1a;
    dsvol = a + b >> 1;
    if (a == b)
        pan = 0;
    else if (a > b)
        pan = -1;
    else
        pan = 1;
    dsvol = g_488760[dsvol * g_49b4a0 >> 7];
    g_49b480->vtbl[5](g_49b480, v->buf, &slot->buf);
    if (v->flags & 8)
        slot->buf->vtbl[12](slot->buf, 0, 0, 1);
    else
        slot->buf->vtbl[12](slot->buf, 0, 0, 0);
    slot->buf->vtbl[15](slot->buf, dsvol);
    freq = ((slot->pitch - 64) << 7) + slot->owner->rate + slot->fine - 64;
    slot->buf->vtbl[17](slot->buf, freq);
    return (slot->id << 16) | i;
    /* needs a readable rewrite: s and pan are set but never used (the arm of s keeps the search loop in shape,
     * the branches of pan keep a and b in registers) */
}
/* FUNCTION 0x0044c4d0 */
void MRSNDUpdateSound_44c4d0(void)
{
    s32 vol;
    s32 pan;
    s16 r;
    s32 i;

    if (g_488960 == 1) {
        MRSNDUpdateMovingSounds_44c8f0();
        for (i = 0; i < 24; i++) {
            s16 l;

            if (g_49b0b0[i].field_00 != 0) {
                if (g_49b0b0[i].field_08 & 1) {
                    g_49b0b0[i].field_08 &= ~1;
                } else {
                    g_49b0b0[i].field_24->vtbl[0x24 / 4](g_49b0b0[i].field_24, &g_49b030[i]);
                    if (!(*(u8 *)&g_49b030[i] & 1)) {
                        if (g_49b0b0[i].field_08 & 4) {
                            g_49b0b0[i].field_08 |= 1;
                            g_49b0b0[i].field_1a = g_49b0b0[i].field_1e * g_49b4a0 >> 7;
                            r = g_49b0b0[i].field_1c = g_49b0b0[i].field_20 * g_49b4a0 >> 7;
                            l = g_49b0b0[i].field_1a;
                            vol = l + r >> 1;
                            if (l == r)
                                pan = 0;
                            else if (l > r)
                                pan = -1;
                            else
                                pan = 1;
                            vol = g_488760[vol * g_49b4a0 >> 7];
                            g_49b0b0[i].field_24->vtbl[0x30 / 4](g_49b0b0[i].field_24, 0, 0, 0);
                            g_49b0b0[i].field_24->vtbl[0x3c / 4](g_49b0b0[i].field_24, vol);
                        } else {
                            g_49b0b0[i].field_00 = 0;
                            if (g_49b0b0[i].field_04 != 0)
                                MRSNDKillMovingSound_44c860(g_49b0b0[i].field_04);
                            if (g_49b0b0[i].field_24 != 0) {
                                g_49b0b0[i].field_24->vtbl[2](g_49b0b0[i].field_24);
                                g_49b0b0[i].field_24 = 0;
                            }
                        }
                    }
                }
            }
        }
    }
    /* needs a readable rewrite: pan is never used; its branches keep l and r in registers */
}

/* FUNCTION 0x0044c5d0 */
void MRSNDPitchBend_44c5d0(u32 id, u16 value)
{
    if (g_488960 == 1)
        g_49b0b0[id & 0x7fff].field_18 = value;
}

/* FUNCTION 0x0044c600 */
void MRSNDChangeVolume_44c600(u32 id, s16 *pan)
{
    s16 l;
    s16 r;
    s32 diff;
    s16 a;
    s16 b;
    SND_SLOT *slot;
    s32 vol;

    if (g_488960 == 1) {
        slot = &g_49b0b0[id & 0x7fff];
        if (pan == 0) {
            l = slot->field_1e;
            r = slot->field_20;
        } else {
            l = pan[0];
            r = pan[1];
        }
        slot->field_1e = l;
        slot->field_20 = r;
        slot->field_1a = l * g_49b4a0 >> 7;
        slot->field_1c = r * g_49b4a0 >> 7;
        a = slot->field_1a;
        b = slot->field_1c;
        diff = g_488760[b] - g_488760[a];
        if (a <= b)
            a = b;
        vol = g_488760[a * g_49b4a0 >> 7];
        if (slot->field_24 != 0) {
            slot->field_24->vtbl[0x3c / 4](slot->field_24, vol);
            slot->field_24->vtbl[0x40 / 4](slot->field_24, diff);
        }
    }
}

/* FUNCTION 0x0044c6c0 */
void MRSNDKillSound_44c6c0(u32 id)
{
    SND_SLOT *slot;

    if (g_488960 == 1) {
        slot = &g_49b0b0[id & 0x7fff];
        slot->field_08 &= 1;
        if (slot->field_24 != 0) {
            slot->field_24->vtbl[0x48 / 4](slot->field_24);
            slot->field_24->vtbl[2](slot->field_24);
            slot->field_24 = 0;
        }
        slot->field_00 = 0;
        slot->field_04 = 0;
    }
}

/* FUNCTION 0x0044c720 */
void MRSNDKillAllSounds_44c720(void)
{
    s16 i;

    if (g_488960 == 1) {
        i = 0;
        do {
            if (g_49b0b0[i].field_00 != 0) {
                g_49b0b0[i].field_24->vtbl[0x48 / 4](g_49b0b0[i].field_24);
                g_49b0b0[i].field_24->vtbl[2](g_49b0b0[i].field_24);
                g_49b0b0[i].field_24 = 0;
                g_49b0b0[i].field_00 = 0;
                if (g_49b0b0[i].field_04 != 0) {
                    g_49b0b0[i].field_04->ids[0] = -1;
                    g_49b0b0[i].field_04 = 0;
                }
            }
            i++;
        } while (i < 0x18);
    }
}

/* FUNCTION 0x0044c7a0 */
SND_NODE *MRSNDCreateMovingSound_44c7a0(void *a, void *b, u16 c, u32 *owner)
{
    SND_NODE *node;
    s32 i;

    if (g_488960 != 1)
        return 0;
    node = (SND_NODE *)MRAllocMem_446c60(0x3c, "MOV_SND");
    node->next = *g_49b020;
    if (node->next != 0)
        (*g_49b020)->prev = &node->next;
    *g_49b020 = node;
    node->prev = g_49b020;
    node->field_08 = owner;
    if (a == 0) {
        node->field_0c = node->field_14;
        node->field_10 = node->field_14;
    } else if (b == 0) {
        node->field_0c = a;
        node->field_10 = a;
    } else {
        node->field_0c = a;
        node->field_10 = b;
    }
    for (i = 0; i < g_49b484; i++)
        node->ids[i] = -1;
    node->field_36 = c;
    node->field_34 = 7;
    node->field_3a = 0x700;
    node->field_38 = 0x1c00;
    g_49b090++;
    return node;
}

/* FUNCTION 0x0044c860 */
void MRSNDKillMovingSound_44c860(SND_NODE *node)
{
    s32 i;

    if (g_488960 == 1) {
        for (i = 0; i < g_49b484; i++) {
            if (node->ids[i] >= 0) {
                g_49b0b0[node->ids[i] & 0x7fff].field_04 = 0;
                MRSNDKillSound_44c6c0(node->ids[i]);
            }
        }
        *node->prev = node->next;
        if (node->next != 0)
            node->next->prev = node->prev;
        if (node->field_08 != 0)
            *node->field_08 = 0;
        MRFreeMem_446e00(node);
        g_49b090--;
    }
}

/* Volume at a distance (12-bit fixed point): low beyond the outer radius, high inside the inner one, and a sine curve between them. */
static __inline s32 FadeVolume(u32 dist, u32 outer, u32 inner, s32 high, s32 low)
{
    dist = dist > inner ? dist : inner;
    dist = dist < outer ? dist : outer;
    return (low << 5) + ((0x1000 - Func_446ee0(((dist - inner) << 10) / (u32)(outer - inner))) * (high - low) >> 7);
}

/* Update volume, pan and pitch of every playing positioned sound. */
/* FUNCTION 0x0044c8f0 */
void MRSNDUpdateMovingSounds_44c8f0(void)
{
    u16 hi;
    u32 t;
    SND_NODE *node;
    VEC4_44B d;
    s16 p;
    s32 y;
    u32 i;
    s16 pan[2];
    u32 level;
    u32 dist;
    u32 dist2;
    s32 z;
    u16 lo;
    u8 *voice;
    s32 n;
    s32 x;
    VEC4_44B r;
    s32 *lp;
    s32 c;

    if (g_488960 != 1)
        return;
    for (node = *g_49b020; node != 0; node = node->next) {
        for (i = 0; i < g_49b484; i++) {
            lp = PTR_OF(s32 *, g_49b010[i]);
            if (lp == 0)
                continue;
            d.vx = ((s32 *)node->field_0c)[0] - lp[0];
            d.vy = ((s32 *)node->field_0c)[1] - lp[1];
            d.vz = ((s32 *)node->field_0c)[2] - lp[2];
            dist = Func_446f60(d.vy * d.vy + d.vz * d.vz + d.vx * d.vx);
            if (node->ids[i] >= 0) {
                if ((g_49b0b0[node->ids[i] & 0xffff].field_08 & 2) && g_49b0b0[node->ids[i] & 0xffff].field_00 == 0) {
                    PTR32(SND_NODE) *prev = node->prev;
                    MRSNDKillMovingSound_44c860(node);
                    node = (SND_NODE *)prev;
                    break;
                }
                if (node->field_38 < dist) {
                    MRSNDKillSound_44c6c0(node->ids[i]);
                    node->ids[i] = -1;
                }
            } else if (node->field_38 >= dist) {
                node->ids[i] = MRSNDPlaySound_44c290(node->field_36, 0, (u16)(1 << i), 0);
                if (node->ids[i] >= 0)
                    g_49b0b0[node->ids[i] & 0x7fff].field_04 = node;
            }
            if (node->ids[i] < 0)
                continue;
            voice = (u8 *)&g_49b028[node->field_36];
            hi = *(u16 *)(voice + 0x12);
            lo = *(u16 *)(voice + 0x10);
            if (node->field_34 & 1) {
                level = FadeVolume(dist, node->field_38, node->field_3a, hi, lo);
            } else {
                level = hi << 5;
            }
            if (g_49b000 == 1) {
                if (g_49aff0[i] & 2) {
                    pan[1] = level >> 5;
                    pan[0] = 0;
                } else {
                    pan[0] = level >> 5;
                    pan[1] = 0;
                }
            } else if (node->field_34 & 2) {
                Func_447000(&d, &r.vx);
                Func_447700(PTR_OF(void *, g_49b470[i]), &r, &r);
                n = r.vx + 0x1000;
                n = (n) < (0x1fff) ? (n) : (0x1fff);
                n = (n) > (0) ? (n) : (0);
                r.vx = n;
                c = r.vx;
                t = level * c >> 17;
                pan[1] = (t) < (0x7f) ? (t) : (0x7f);
                t = (0x1fff - c) * level >> 17;
                pan[0] = (t) < (0x7f) ? (t) : (0x7f);
            } else {
                pan[1] = level >> 5;
                pan[0] = level >> 5;
            }
            if (node->field_34 & 3)
                MRSNDChangeVolume_44c600(node->ids[i], pan);
            if (node->field_34 & 4) {
                lp = PTR_OF(s32 *, g_49b490[i]);
                d.vx = ((s32 *)node->field_10)[0] - lp[0];
                d.vy = ((s32 *)node->field_10)[1] - lp[1];
                d.vz = ((s32 *)node->field_10)[2] - lp[2];
                z = d.vz >> 4;
                y = d.vy >> 4;
                x = d.vx >> 4;
                dist2 = Func_446f60(z * z + y * y + x * x) << 4;
                p = dist - dist2;
                p = (p) > (-0x200) ? (p) : (-0x200);
                p = (p) < (0x1ff) ? (p) : (0x1ff);
                MRSNDPitchBend_44c5d0(node->ids[i], -(p * 127) / 512);
            }
        }
    }
}


/* FUNCTION 0x0044ccd0 */
void MRSNDSetMovingSoundTarget_44ccd0(u32 id, void *a, void *b, void *c)
{
    if (g_488960 == 1) {
        g_49b010[id & 0xffff] = ADDR32(a);
        g_49b490[id & 0xffff] = ADDR32(b);
        g_49b470[id & 0xffff] = ADDR32(c);
    }
}

/* FUNCTION 0x0044cd10 */
void MRSNDKillAllMovingSounds_44cd10(void)
{
    if (g_488960 == 1) {
        while (*g_49b020 != 0)
            MRSNDKillMovingSound_44c860(*g_49b020);
    }
}

/* FUNCTION 0x0044cd40 */
void MRSNDSetVolumeLevel_44cd40(s32 kind, s32 value)
{
    if (g_488960 == 1) {
        if (kind == 1) {
            g_49afe4 = value;
            g_49b488->vtbl[0x3c / 4](g_49b488, g_488760[value]);
            return;
        }
        if (kind == 2) {
            g_49b4a0 = value;
            return;
        }
        if (kind == 3)
            g_49b094 = value;
    }
}

/* FUNCTION 0x0044cd90 */
void Func_44cd90(void)
{
    if (g_488960 == 1) {
        g_49b488->vtbl[0x3c / 4](g_49b488, g_49b098);
        if (g_49b488 != 0)
            g_49b488->vtbl[2](g_49b488);
        g_49b488 = 0;
        if (g_49b480 != 0)
            g_49b480->vtbl[2](g_49b480);
        g_49b480 = 0;
        g_488960 = 0;
    }
}
/* ---- Variables ---- */
#ifndef FROGGER_PORT
s32 g_49afe4;
PTR32(TRACK_44C) g_49afe8;
u32 g_49aff0[4];
s32 g_49b000;
u32 g_49b010[4];
PTR32(PTR32(SND_NODE)) g_49b020;
PTR32(s16) g_49b024;
PTR32(VOICE_44C) g_49b028;
u32 g_49b030[24];
s32 g_49b090;
s32 g_49b094;
s32 g_49b098;
s32 g_49b09c;
s32 g_49b0a0;
s32 g_49b0a4;
SND_SLOT g_49b0b0[24];
u32 g_49b470[4];
PTR32(IFACE) g_49b480;
u16 g_49b484;
PTR32(IFACE) g_49b488;
u32 g_49b490[4];
s32 g_49b4a0;
s32 g_49b4a4;
SND_NODE g_49b4b0;
u8 g_49b4f0[128];
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u44bdc0.h"
s32 g_488760[32] = {
#include "488760.h"
};
s32 g_4887e0 = {
#include "4887e0.h"
};
u32 g_4887e4[1] = {
#include "4887e4.h"
};
u32 g_4887e8[94] = {
#include "4887e8.h"
};
s32 g_488960 = {
#include "488960.h"
};
#endif
