/* FROGGER.EXE, functions 0x43e5c0 to 0x43f010. */
#include <stddef.h>
#include "frogger.h"
extern s32 g_49476c;

void InitialiseModels_43e5f0(s32 a);
void InitialiseModels_43e940(s32 a);

/* FUNCTION 0x0043E5C0 */
void Func_43e5c0(s32 a)
{
    if (g_49476c == 1)
        InitialiseModels_43e940(a);
    else
        InitialiseModels_43e5f0(a);
}

extern PTR32(void) g_48accc;

void *MRAllocMem_446c60(u32 size, const char *name);
void *MRGetResourceAddr_459500(s32 id);

/* Animation sets: a count at 0xc, then 0x2c-byte entries from 0x10. */
typedef struct ANIM_ENTRY {
    u8 pad_00[0xc];
    s32 field_0c;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1c;
    s32 field_20;
    s32 field_24;
    s32 field_28;
} ANIM_ENTRY;

typedef struct ANIM_SET {
    u8 pad_00[0xc];
    s32 count;
    ANIM_ENTRY entries[1];
} ANIM_SET;

typedef struct ANIM_HEADER {
    s32 field_00;
    s32 field_04;
    s32 field_08;
    s16 field_0c;
    s16 field_0e;
    s32 field_10;
    s32 field_14;
    PTR32(void) field_18;
    PTR32(void) field_1c;
} ANIM_HEADER;

void *MRGetResourceAddr_459500(s32 id);
void *MRAllocMem_446c60(u32 size, const char *name);
void *CreateMeshPolyPieces_403730(void *model);
typedef struct FROG_MODELS {
    u32 field_00[2];
    PTR32(ANIM_HEADER) header;  /* 0x08 */
    s32 field_0c;
    PTR32(void) parts[3];       /* 0x10 */
    PTR32(void) headers[4];     /* 0x1c */
    PTR32(ANIM_SET) sets_2c[4];
    PTR32(ANIM_SET) sets_3c[5];
    PTR32(ANIM_SET) sets_50[5];
    u32 field_64[7]; /* guess: not used; the size comes from the next variable */
} FROG_MODELS;
extern FROG_MODELS g_Model_MOF_ptrs_48acd0;
extern PTR32(void) g_48accc;
extern PTR32(ANIM_SET) g_Frog_model_pieces_mof_b_48acc4;
extern u32 g_Frog_model_pieces_polys_d_48acc8;

/* FUNCTION 0x0043E5F0 */
void InitialiseModels_43e5f0(s32 a)
{
    ANIM_ENTRY *to;
    s32 n;
    ANIM_ENTRY *from;
    PTR32(void) *slot;
    ANIM_HEADER *h;
    PTR32(ANIM_SET) *set;
    ANIM_HEADER *src;

    if (a == 0) {
        g_Model_MOF_ptrs_48acd0.header = MRGetResourceAddr_459500(0xc0);
        src = g_Model_MOF_ptrs_48acd0.header;
        g_Model_MOF_ptrs_48acd0.headers[0] = src;
        g_Model_MOF_ptrs_48acd0.field_0c = 0;
        if (MRGetResourceAddr_459500(100) != NULL) {
            g_Model_MOF_ptrs_48acd0.parts[0] = MRGetResourceAddr_459500(0x8a);
            g_Model_MOF_ptrs_48acd0.parts[1] = MRGetResourceAddr_459500(0x8b);
            g_Model_MOF_ptrs_48acd0.parts[2] = MRGetResourceAddr_459500(0x8c);
            for (slot = &g_Model_MOF_ptrs_48acd0.headers[1]; slot < &g_Model_MOF_ptrs_48acd0.headers[4]; slot++) {
                h = (ANIM_HEADER *)(*slot = MRAllocMem_446c60(0x20, "FROG ANIM HEADER CONSTRUCTION"));
                h->field_00 = src->field_00;
                h->field_04 = src->field_04;
                h->field_08 = src->field_08;
                h->field_0c = src->field_0c;
                h->field_0e = 1;
                h->field_10 = src->field_10;
                h->field_14 = src->field_14;
                h->field_18 = &h->field_1c;
                h->field_1c = slot[-4];  /* parts[same index] */
            }
        } else {
            g_Model_MOF_ptrs_48acd0.headers[1] = NULL;
            g_Model_MOF_ptrs_48acd0.headers[2] = NULL;
            g_Model_MOF_ptrs_48acd0.headers[3] = NULL;
        }
        g_Model_MOF_ptrs_48acd0.sets_3c[0] = MRGetResourceAddr_459500(0xb7);
        g_Model_MOF_ptrs_48acd0.sets_3c[1] = MRGetResourceAddr_459500(0xb8);
        g_Model_MOF_ptrs_48acd0.sets_3c[2] = MRGetResourceAddr_459500(0xb9);
        g_Model_MOF_ptrs_48acd0.sets_3c[3] = MRGetResourceAddr_459500(0xba);
        g_Model_MOF_ptrs_48acd0.sets_3c[4] = MRGetResourceAddr_459500(0xbb);
        for (set = &g_Model_MOF_ptrs_48acd0.sets_3c[1]; set < &g_Model_MOF_ptrs_48acd0.sets_3c[5]; set++) {
            from = g_Model_MOF_ptrs_48acd0.sets_3c[0]->entries;
            to = (ANIM_ENTRY *)((u8 *)from + ((u8 *)*set - (u8 *)g_Model_MOF_ptrs_48acd0.sets_3c[0]));
            n = g_Model_MOF_ptrs_48acd0.sets_3c[0]->count;
            while (n--) {
                to->field_0c = from->field_0c;
                to->field_14 = from->field_14;
                to->field_1c = from->field_1c;
                to->field_20 = from->field_20;
                to->field_24 = from->field_24;
                to->field_28 = from->field_28;
                from++;
                to++;
            }
        }
        return;
    }
    g_Model_MOF_ptrs_48acd0.sets_2c[0] = MRGetResourceAddr_459500(0xc9);
    g_Model_MOF_ptrs_48acd0.sets_2c[1] = MRGetResourceAddr_459500(0xca);
    g_Model_MOF_ptrs_48acd0.sets_2c[2] = MRGetResourceAddr_459500(0xcb);
    g_Model_MOF_ptrs_48acd0.sets_2c[3] = MRGetResourceAddr_459500(0xcc);
    for (set = &g_Model_MOF_ptrs_48acd0.sets_2c[1]; set < &g_Model_MOF_ptrs_48acd0.sets_2c[4]; set++) {
        from = g_Model_MOF_ptrs_48acd0.sets_2c[0]->entries;
        to = (ANIM_ENTRY *)((u8 *)from + ((u8 *)*set - (u8 *)g_Model_MOF_ptrs_48acd0.sets_2c[0]));
        n = g_Model_MOF_ptrs_48acd0.sets_2c[0]->count;
        while (n--) {
            to->field_0c = from->field_0c;
            to->field_14 = from->field_14;
            to->field_1c = from->field_1c;
            to->field_20 = from->field_20;
            to->field_24 = from->field_24;
            to->field_28 = from->field_28;
            from++;
            to++;
        }
    }
    g_Model_MOF_ptrs_48acd0.sets_50[0] = MRGetResourceAddr_459500(0xc2);
    g_Model_MOF_ptrs_48acd0.sets_50[1] = MRGetResourceAddr_459500(0xc3);
    g_Model_MOF_ptrs_48acd0.sets_50[2] = MRGetResourceAddr_459500(0xc4);
    g_Model_MOF_ptrs_48acd0.sets_50[3] = MRGetResourceAddr_459500(0xc5);
    g_Model_MOF_ptrs_48acd0.sets_50[4] = MRGetResourceAddr_459500(0xc6);
    for (set = &g_Model_MOF_ptrs_48acd0.sets_50[1]; set < &g_Model_MOF_ptrs_48acd0.sets_50[5]; set++) {
        from = g_Model_MOF_ptrs_48acd0.sets_50[0]->entries;
        to = (ANIM_ENTRY *)((u8 *)from + ((u8 *)*set - (u8 *)g_Model_MOF_ptrs_48acd0.sets_50[0]));
        n = g_Model_MOF_ptrs_48acd0.sets_50[0]->count;
        while (n--) {
            to->field_0c = from->field_0c;
            to->field_14 = from->field_14;
            to->field_1c = from->field_1c;
            to->field_20 = from->field_20;
            to->field_24 = from->field_24;
            to->field_28 = from->field_28;
            from++;
            to++;
        }
    }
    g_48accc = CreateMeshPolyPieces_403730(g_Model_MOF_ptrs_48acd0.sets_2c[0]);
    g_Frog_model_pieces_mof_b_48acc4 = g_Model_MOF_ptrs_48acd0.sets_2c[0];
    g_Frog_model_pieces_polys_d_48acc8 = *(u16 *)((u8 *)g_Model_MOF_ptrs_48acd0.sets_2c[0] + 0x18);
}

/* Same as InitialiseModels_43e5f0 with the other resource ids. */
/* FUNCTION 0x0043E940 */
void InitialiseModels_43e940(s32 a)
{
    ANIM_ENTRY *to;
    s32 n;
    ANIM_ENTRY *from;
    PTR32(void) *slot;
    ANIM_HEADER *h;
    PTR32(ANIM_SET) *set;
    ANIM_HEADER *src;

    if (a == 0) {
        g_Model_MOF_ptrs_48acd0.header = MRGetResourceAddr_459500(0xd6);
        src = g_Model_MOF_ptrs_48acd0.header;
        g_Model_MOF_ptrs_48acd0.headers[0] = src;
        g_Model_MOF_ptrs_48acd0.field_0c = 0;
        if (MRGetResourceAddr_459500(0x8d) != NULL) {
            g_Model_MOF_ptrs_48acd0.parts[0] = MRGetResourceAddr_459500(0xb3);
            g_Model_MOF_ptrs_48acd0.parts[1] = MRGetResourceAddr_459500(0xb4);
            g_Model_MOF_ptrs_48acd0.parts[2] = MRGetResourceAddr_459500(0xb5);
            for (slot = &g_Model_MOF_ptrs_48acd0.headers[1]; slot < &g_Model_MOF_ptrs_48acd0.headers[4]; slot++) {
                h = (ANIM_HEADER *)(*slot = MRAllocMem_446c60(0x20, "FROG ANIM HEADER CONSTRUCTION"));
                h->field_00 = src->field_00;
                h->field_04 = src->field_04;
                h->field_08 = src->field_08;
                h->field_0c = src->field_0c;
                h->field_0e = 1;
                h->field_10 = src->field_10;
                h->field_14 = src->field_14;
                h->field_18 = &h->field_1c;
                h->field_1c = slot[-4];  /* parts[same index] */
            }
        } else {
            g_Model_MOF_ptrs_48acd0.headers[1] = NULL;
            g_Model_MOF_ptrs_48acd0.headers[2] = NULL;
            g_Model_MOF_ptrs_48acd0.headers[3] = NULL;
        }
        g_Model_MOF_ptrs_48acd0.sets_3c[0] = MRGetResourceAddr_459500(0xce);
        g_Model_MOF_ptrs_48acd0.sets_3c[1] = MRGetResourceAddr_459500(0xcf);
        g_Model_MOF_ptrs_48acd0.sets_3c[2] = MRGetResourceAddr_459500(0xd0);
        g_Model_MOF_ptrs_48acd0.sets_3c[3] = MRGetResourceAddr_459500(0xd1);
        g_Model_MOF_ptrs_48acd0.sets_3c[4] = MRGetResourceAddr_459500(0xd2);
        for (set = &g_Model_MOF_ptrs_48acd0.sets_3c[1]; set < &g_Model_MOF_ptrs_48acd0.sets_3c[5]; set++) {
            from = g_Model_MOF_ptrs_48acd0.sets_3c[0]->entries;
            to = (ANIM_ENTRY *)((u8 *)from + ((u8 *)*set - (u8 *)g_Model_MOF_ptrs_48acd0.sets_3c[0]));
            n = g_Model_MOF_ptrs_48acd0.sets_3c[0]->count;
            while (n--) {
                to->field_0c = from->field_0c;
                to->field_14 = from->field_14;
                to->field_1c = from->field_1c;
                to->field_20 = from->field_20;
                to->field_24 = from->field_24;
                to->field_28 = from->field_28;
                from++;
                to++;
            }
        }
        return;
    }
    g_Model_MOF_ptrs_48acd0.sets_2c[0] = MRGetResourceAddr_459500(0xdf);
    g_Model_MOF_ptrs_48acd0.sets_2c[1] = MRGetResourceAddr_459500(0xe0);
    g_Model_MOF_ptrs_48acd0.sets_2c[2] = MRGetResourceAddr_459500(0xe1);
    g_Model_MOF_ptrs_48acd0.sets_2c[3] = MRGetResourceAddr_459500(0xe2);
    for (set = &g_Model_MOF_ptrs_48acd0.sets_2c[1]; set < &g_Model_MOF_ptrs_48acd0.sets_2c[4]; set++) {
        from = g_Model_MOF_ptrs_48acd0.sets_2c[0]->entries;
        to = (ANIM_ENTRY *)((u8 *)from + ((u8 *)*set - (u8 *)g_Model_MOF_ptrs_48acd0.sets_2c[0]));
        n = g_Model_MOF_ptrs_48acd0.sets_2c[0]->count;
        while (n--) {
            to->field_0c = from->field_0c;
            to->field_14 = from->field_14;
            to->field_1c = from->field_1c;
            to->field_20 = from->field_20;
            to->field_24 = from->field_24;
            to->field_28 = from->field_28;
            from++;
            to++;
        }
    }
    g_Model_MOF_ptrs_48acd0.sets_50[0] = MRGetResourceAddr_459500(0xd8);
    g_Model_MOF_ptrs_48acd0.sets_50[1] = MRGetResourceAddr_459500(0xd9);
    g_Model_MOF_ptrs_48acd0.sets_50[2] = MRGetResourceAddr_459500(0xda);
    g_Model_MOF_ptrs_48acd0.sets_50[3] = MRGetResourceAddr_459500(0xdb);
    g_Model_MOF_ptrs_48acd0.sets_50[4] = MRGetResourceAddr_459500(0xdc);
    for (set = &g_Model_MOF_ptrs_48acd0.sets_50[1]; set < &g_Model_MOF_ptrs_48acd0.sets_50[5]; set++) {
        from = g_Model_MOF_ptrs_48acd0.sets_50[0]->entries;
        to = (ANIM_ENTRY *)((u8 *)from + ((u8 *)*set - (u8 *)g_Model_MOF_ptrs_48acd0.sets_50[0]));
        n = g_Model_MOF_ptrs_48acd0.sets_50[0]->count;
        while (n--) {
            to->field_0c = from->field_0c;
            to->field_14 = from->field_14;
            to->field_1c = from->field_1c;
            to->field_20 = from->field_20;
            to->field_24 = from->field_24;
            to->field_28 = from->field_28;
            from++;
            to++;
        }
    }
    g_48accc = CreateMeshPolyPieces_403730(g_Model_MOF_ptrs_48acd0.sets_2c[0]);
    g_Frog_model_pieces_mof_b_48acc4 = g_Model_MOF_ptrs_48acd0.sets_2c[0];
    g_Frog_model_pieces_polys_d_48acc8 = *(u16 *)((u8 *)g_Model_MOF_ptrs_48acd0.sets_2c[0] + 0x18);
}
void MRFreeMem_446e00(void *memory);

/* FUNCTION 0x0043EC90 */
void DeinitialiseModels_43ec90(s32 a)
{
    s32 i;

    if (a == 0) {
        for (i = 0; i < 3; i++) {
            if (g_Model_MOF_ptrs_48acd0.headers[i + 1] != NULL) {
                MRFreeMem_446e00(g_Model_MOF_ptrs_48acd0.headers[i + 1]);
                g_Model_MOF_ptrs_48acd0.headers[i + 1] = NULL;
            }
        }
    } else {
        MRFreeMem_446e00(g_48accc);
    }
}

void LoadGenericWad_43ed00(s32 a);
void LoadGenericWad_43ee20(s32 a);

/* FUNCTION 0x0043ECD0 */
void Func_43ecd0(s32 a)
{
    if (g_49476c == 1)
        LoadGenericWad_43ee20(a);
    else
        LoadGenericWad_43ed00(a);
}
s32 MRLoadResource_459120(s32 a);
void MRProcessResource_4593a0(s32 a);
void MRUnloadResource_459480(s32 a);
void Func_45a870(void);

extern u32 g_Game_flags_494774;
extern s32 g_Map_mof_index_48d330;
extern s32 g_471988;
extern s32 g_471990;
void Func_43ef40(s32 a);

/* FUNCTION 0x0043ED00 */
void LoadGenericWad_43ed00(s32 a)
{
    g_Map_mof_index_48d330 = 0x80;
    if (a != 0) {
        if (g_Game_flags_494774 & 0x2000) {
            MRUnloadResource_459480(g_471988);
            DeinitialiseModels_43ec90(0);
            g_Game_flags_494774 &= ~0x2000;
        }
        if (!(g_Game_flags_494774 & 0x4000)) {
            Func_43ef40(a);
            MRLoadResource_459120(g_471990);
            MRProcessResource_4593a0(g_471990);
            Func_43e5c0(1);
            g_Game_flags_494774 |= 0x4000;
        }
    } else {
        if (g_Game_flags_494774 & 0x4000) {
            MRUnloadResource_459480(g_471990);
            DeinitialiseModels_43ec90(1);
            g_Game_flags_494774 &= ~0x4000;
        }
        if (!(g_Game_flags_494774 & 0x2000)) {
            Func_43ef40(a);
            MRLoadResource_459120(g_471988);
            MRProcessResource_4593a0(g_471988);
        }
        DeinitialiseModels_43ec90(0);
        Func_43e5c0(0);
        g_Game_flags_494774 |= 0x2000;
    }
    Func_45a870();
}
extern s32 g_471970;
extern s32 g_471980;

/* FUNCTION 0x0043EE20 */
void LoadGenericWad_43ee20(s32 a)
{
    g_Map_mof_index_48d330 = 0x80;
    if (a != 0) {
        if (g_Game_flags_494774 & 0x2000) {
            MRUnloadResource_459480(g_471970);
            DeinitialiseModels_43ec90(0);
            g_Game_flags_494774 &= ~0x2000;
        }
        if (!(g_Game_flags_494774 & 0x4000)) {
            Func_43ef40(a);
            MRLoadResource_459120(g_471980);
            MRProcessResource_4593a0(g_471980);
            Func_43e5c0(1);
            g_Game_flags_494774 |= 0x4000;
        }
    } else {
        if (g_Game_flags_494774 & 0x4000) {
            MRUnloadResource_459480(g_471980);
            DeinitialiseModels_43ec90(1);
            g_Game_flags_494774 &= ~0x4000;
        }
        if (!(g_Game_flags_494774 & 0x2000)) {
            Func_43ef40(a);
            MRLoadResource_459120(g_471970);
            MRProcessResource_4593a0(g_471970);
        }
        DeinitialiseModels_43ec90(0);
        Func_43e5c0(0);
        g_Game_flags_494774 |= 0x2000;
    }
    Func_45a870();
}

extern s32 g_49509c;
extern s32 g_471984;
extern s32 g_471994;
extern s32 g_471978;
extern s32 g_47198c;

/* FUNCTION 0x0043EF40 */
void Func_43ef40(s32 a)
{
    if (a != 0) {
        if (g_49509c == 1) {
            MRLoadResource_459120(g_471984);
            MRProcessResource_4593a0(g_471984);
            MRUnloadResource_459480(g_471984);
        } else {
            MRLoadResource_459120(g_471994);
            MRProcessResource_4593a0(g_471994);
            MRUnloadResource_459480(g_471994);
        }
    } else {
        if (g_49509c == 1) {
            MRLoadResource_459120(g_471978);
            MRProcessResource_4593a0(g_471978);
            MRUnloadResource_459480(g_471978);
        } else {
            MRLoadResource_459120(g_47198c);
            MRProcessResource_4593a0(g_47198c);
            MRUnloadResource_459480(g_47198c);
        }
    }
}

extern s32 g_484768[];
extern s32 g_48a99c;
extern s32 g_48a99c;

/* FUNCTION 0x0043F010 */
void Func_43f010(void)
{
    MRLoadResource_459120(5);
    MRProcessResource_4593a0(5);
    MRUnloadResource_459480(5);
    MRLoadResource_459120(g_484768[g_48a99c]);
    MRProcessResource_4593a0(g_484768[g_48a99c]);
    MRUnloadResource_459480(g_484768[g_48a99c]);
}
/* ---- Variables ---- */
#ifndef FROGGER_PORT
PTR32(ANIM_SET) g_Frog_model_pieces_mof_b_48acc4;
u32 g_Frog_model_pieces_polys_d_48acc8;
PTR32(void) g_48accc;
FROG_MODELS g_Model_MOF_ptrs_48acd0;
#endif
