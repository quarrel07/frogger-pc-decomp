/* FROGGER.EXE, functions 0x437210 to 0x43a360. */
#include <stddef.h>
#include <string.h>
#include "frogger.h"

typedef struct APP_437210 {
    PTR32(void) inst;
    PTR32(void) hwnd;
} APP_437210;

/* Map form data the entity points at. */
typedef struct FORM {
    u32 field_00[2];
    u32 flags;
    u32 field_0c[10];
    s32 field_34;
    u32 field_38[6];
} FORM;

/* Entity record from the map file. */
typedef struct MAPENT {
    u16 field_00[3];
    u16 flags;
    u32 field_08;
    PTR32(FORM) form;
    u32 field_10[10];
    s32 field_38;
} MAPENT;

typedef struct PLAYER_436AD0 {
    u32 field_00[59];
    PTR32(MAPENT) field_ec;
    u8 field_f0[0x2d4 - 0xf0];
} PLAYER_436AD0;

typedef struct ENTRY_436F50 {
    u32 flags;
    PTR32(void) field_04;
} ENTRY_436F50;

/* Player record as the team setup writes it. */
typedef struct PLAYER_435590 {
    u32 field_00;
    s32 field_04;
    u32 field_08[24];
    s32 field_68;
    u32 field_6c[70];
    PTR32(void) field_184;
    u8 field_188[0x2d4 - 0x188];
} PLAYER_435590;

/* Network player as seen by the message handler. */
typedef struct NP_437260 NP_437260;

typedef struct POS_437260 {
    u8 pad_00[0x14];
    s32 x, y, z;
} POS_437260;

struct NP_437260 {
    u32 flags;
    s32 field_04;
    s32 field_08;
    u32 field_0c[5];
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2c;
    s32 field_30, field_34, field_38;
    u32 field_3c;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    u32 field_4c[15];
    PTR32(POS_437260) field_88;
    u32 field_8c[8];
    PTR32(void) field_ac;
    u32 field_b0[15];
    PTR32(s32) field_ec;
    s32 field_f0, field_f4, field_f8;
    u32 field_fc[99];
    PTR32(NP_437260) field_288;
    PTR32(NP_437260) field_28c;
    u32 field_290[11];
    s32 field_2bc;
    u32 field_2c0[5];
};

typedef struct LEVEL_437260 {
    s32 id;
    u32 field_04[22];
} LEVEL_437260;

typedef struct TASK_437260 {
    s32 state;
    s32 a;
    s32 b;
    s32 field_0c;
    u32 owner;
} TASK_437260;

/* Player slot records, 0x5c bytes each. */
typedef struct SLOT {
    u32 flags;
    u8 field_04;
    u8 pad_05[3];
    s32 field_08;
    s32 field_0c[15];
    s32 field_48[5];
} SLOT;

typedef struct MATRIX {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct BLOB19_437260 { u8 b[19]; } BLOB19_437260;
typedef struct BLOB15_437260 { u8 b[15]; } BLOB15_437260;
struct OBJ_43A190;
struct SRC_43A190;

/* Network message with a player's state (36 bytes, size byte 0x22). */
#pragma pack(1)
typedef struct MS_LAYOUT MSG_438480 {
    u8 kind;
    u32 id;
    u8 from;
    u8 size;
    u32 field_07;
    u16 field_0b;
    u8 flags;
    u8 player;
    u32 a0 : 2, a1 : 2, a2 : 2, a3 : 2, b0 : 2, b1 : 2, b2 : 2, b3 : 2;
    u8 mask;
    u8 field_14;
    u8 field_15;
    u16 field_16;
    s16 pos[3];
    u8 field_1e[6];
} MSG_438480;
#pragma pack()

typedef struct STATE_438480 {
    u32 field_00[2];
    s32 field_08;
} STATE_438480;

typedef struct NODE_438480 {
    u16 field_00;
    u16 field_02;
    u32 field_04[2];
    s32 field_0c;
} NODE_438480;

typedef struct MODEL_438480 {
    u32 field_00[3];
    u8 field_0c;
    u8 field_0d;
    u8 field_0e;
} MODEL_438480;

typedef struct HOLDER_438480 {
    u32 field_00[8];
    PTR32(MODEL_438480) field_20;
} HOLDER_438480;

/* Player record (0x2d4 bytes) as the state message reads it. */
typedef struct PLAYER_438480 {
    u32 field_00;
    s32 field_04;
    s32 field_08;
    u32 field_0c[9];
    s32 pos[3];
    u32 field_3c[19];
    PTR32(void) field_88;
    u32 field_8c[8];
    PTR32(HOLDER_438480) field_ac;
    u32 field_b0[15];
    PTR32(NODE_438480) field_ec;
    s32 field_f0[3];
    u32 field_fc[99];
    PTR32(STATE_438480) field_288;
    PTR32(STATE_438480) field_28c;
    u32 field_290[11];
    s32 field_2bc;
    u32 field_2c0[5];
} PLAYER_438480;

typedef struct NAME_ITEM {
    u32 field_00[4];
    s32 name;
} NAME_ITEM;

typedef struct NAME_LIST {
    u32 count;
    PTR32(NAME_ITEM) items[1];
} NAME_LIST;

/* List returned by MNGetServiceProviderList_41b490: count then 12-byte entries. */
typedef struct ENTRY12 {
    s32 field_00;
    s32 field_04;
    s32 field_08;
} ENTRY12;

typedef struct LIST12 {
    s32 count;
    ENTRY12 e[1];
} LIST12;

#pragma pack(1)
/* Network message with two byte arguments, 11 bytes. */
typedef struct MSG11 {
    u8 type;
    u32 id;
    u8 from;
    u8 size;
    u16 seq;
    u8 a;
    u8 b;
} MSG11;
#pragma pack()

#pragma pack(1)
/* Pending host message slot, 17 bytes. */
typedef struct SENDSLOT {
    s32 state;
    u8 field_04[11];
    s8 field_0f;
    s8 field_10;
} SENDSLOT;
#pragma pack()

#pragma pack(1)
/* Network chat text message, 136 bytes. */
typedef struct MSGTEXT {
    u8 type;
    u32 id;
    u8 from;
    u8 size;
    char text[0x81];
} MSGTEXT;
#pragma pack()

/* Player record, 0x2d4 bytes: links to the players before and after it. */
typedef struct PLAYER_439EE0 {
    u8 pad_00[8];
    s32 id;
    u8 pad_0c[0x7c];
    PTR32(void) field_88;
    u8 pad_8c[0x1fc];
    PTR32(struct PLAYER_439EE0) prev;
    PTR32(struct PLAYER_439EE0) next;
    u8 pad_290[0x44];
} PLAYER_439EE0;

typedef struct SVEC_43A190 {
    s16 vx, vy, vz, pad;
} SVEC_43A190;

typedef struct VEC_43A190 {
    s32 vx, vy, vz, pad;
} VEC_43A190;

typedef struct HOLDER_43A190 {
    u8 pad_00[0x10];
    PTR32(void) field_10;
} HOLDER_43A190;

typedef struct MAPENT_43A190 {
    u16 index;
    u16 id;
    u32 field_04;
    PTR32(HOLDER_43A190) field_08;
} MAPENT_43A190;

/* Height data: one value, or a width x depth table. */
typedef struct HEIGHTS_43A190 {
    u16 type;
    s16 value;
    u32 field_04;
    PTR32(s16) cells;
} HEIGHTS_43A190;

typedef struct GRID_43A190 {
    s16 field_00;
    s16 field_02;
    s16 width;
    s16 depth;
    s16 x0;
    s16 z0;
    PTR32(HEIGHTS_43A190) heights;
} GRID_43A190;

typedef struct OBJ_43A190 {
    u32 flags;
    u8 pad_04[0xe8];
    PTR32(MAPENT_43A190) ent;
    s32 field_f0;
    s32 field_f4;
    s32 field_f8;
    u8 pad_fc[8];
    s32 field_104;
    s32 field_108;
} OBJ_43A190;

typedef struct SRC_43A190 {
    u8 pad_00[0x16];
    u16 id;
    s16 field_18;
    s16 field_1a;
    s16 field_1c;
} SRC_43A190;

extern s32 g_48cfa0[4];
extern s32 g_478694;
extern s32 g_multiplayer_494760;
extern PLAYER_436AD0 g_players_498650[4];
extern PTR32(APP_437210) g_MRDisplay_ptr_488980;
extern s32 g_48cf9c;
extern PTR32(PLAYER_435590) g_current_object_4991a0;
extern volatile u16 g_475928;
extern u32 g_Game_flags_494774;
extern s32 g_Option_page_request_g_498500;
extern volatile u32 g_475920;
extern u32 g_player_count_495180;
extern PTR32(TASK_437260) g_47cef8;
extern s32 g_474dc4;
extern s32 g_47ceec;
extern u32 g_48a5c0;
extern s32 g_496f90[];
extern LEVEL_437260 g_Sel_race_levels_4728f0[];
extern s32 g_47cf00;
extern u8 g_485478[], g_485488[], g_485498[], g_4854a8[];
extern PTR32(void) g_48cfc0;
extern s32 g_49709c;
extern char g_48aae0[], g_48aa60[], g_48aaa0[], g_48aa20[];
extern s32 g_47cef0;
extern PTR32(LEVEL_437260) g_497f10;
extern u32 g_Checkpoints_496d64;
extern BLOB15_437260 g_48cfb0;
extern volatile s32 g_timer_ticks_475918;
extern u32 g_498610;
extern SLOT g_Checkpoint_data_496d70[5];
extern PTR32(SENDSLOT) g_47cefc;
extern s32 g_48d000[4];
extern void *g_48ac30, *g_48ac24, *g_48ac28, *g_48ac2c;
extern s32 g_48cfe0;
extern u32 g_Checkpoint_last_collected_496d38;
extern PTR32(u8) g_497f24;
extern s32 g_48cfd0[4];
extern s32 g_496fa0[];
extern s32 g_4950c8;
extern PTR32(PTR32(GRID_43A190)) g_497028;
extern s32 g_495130;
extern s32 g_47592c;
extern u32 g_4984e4;
extern BLOB19_437260 g_48d010;
extern s32 g_48cfc4;
extern s32 g_48ab28;
extern u8 g_48cdf0[0x100];
extern char g_46e590[];

void GameEnd_430560(s32 a);
void Func_40d2f0(void);
__declspec(dllimport) int __stdcall MessageBoxA(void *hwnd, const char *text, const char *caption, unsigned type);
void OptionsCameraMoveToMain_445cc0(void);
s32 MNHost_41b300(void);
s32 MRSNDPlaySound_44c290(s32 id, s16 *pos, s32 a, s32 b);
void MRAnimEnvFlipbookSetAction_451510(void *a, s32 b);
#ifdef FROGGER_PORT   /* the definition's parameter types */
s32 __fastcall GetGridSquareHeight_43f1c0(void *p);
#else
s32 __fastcall GetGridSquareHeight_43f1c0(ENTRY_436F50 *p);
#endif
s32 MNGetPlayerNumber_41b2f0(void);
void MNStopPoll_41b2e0(void);
void MNSetGameMessageHandlerCallback_41b1b0(void (*f)(void));
void MNIssuePlayerNumbers_41b1e0(void);
#ifdef FROGGER_PORT   /* () declares no parameters in C++ */
s32 GameMessageHandlerCallBack_437260(u8 *m);
#else
s32 GameMessageHandlerCallBack_437260();
#endif
s32 MNClose_41b5c0(void);
void SendSync_438940(void);
void InitialiseSync_438970(void);
void Func_434ad0(void);
void MNSignalGameStart_41b190(void);
void Func_43a190(struct OBJ_43A190 *o, struct SRC_43A190 *src);
void __fastcall UpdateFrogPositionalInfo_4058d0(NP_437260 *p);
void __fastcall UpdateFrogOldPositionalInfo_405930(NP_437260 *p);
void MRQuaternionBToMatrix_45b5d0(void *key, POS_437260 *out);
void Func_439ee0(u8 *msg);
void MRAnimEnvFlipbookSetCel_451560(void *a, u16 b);
void __fastcall Func_409a00(NP_437260 *p, u32 reason);
void __fastcall Func_409c90(NP_437260 *p);
void Func_4391f0(u8 a, u8 b);
void Func_439390(u8 a, u8 b);
void Func_439300(u8 a, u8 b);
#ifdef FROGGER_PORT   /* the definition's parameter types */
s32 __fastcall GetGridSquareHeight_43f1c0(void *p);
void __fastcall GetGridSquareCentre_43f0a0(void *p, s16 *out);
#else
s32 __fastcall GetGridSquareHeight_43f1c0(s32 p);
void __fastcall GetGridSquareCentre_43f0a0(s32 p, s16 *out);
#endif
void Func_447860(void *in, MATRIX *out);
void SnapFrogToOtherFrog_40c850(u8 *a, u8 *b, MATRIX *m);
void Func_439770(u8 *a, u8 *b);
void Func_43a360(s8 id);
void Func_439930(u8 *a, u8 *b);
void Func_4328b0(u8 a, u8 b, u8 c);
void Func_432660(void);
void MNSendHostGuaranteed_41bab0(u8 *buf, s32 len);
void __fastcall JumpFrogOnSpot_4095d0(NP_437260 *p, s32 reason);
void __fastcall Func_41d600(s32 a, s32 b);
void __fastcall Func_41da00(s32 a, s32 b, u32 c, u8 d, u8 e);
void MRBuildText_4599e0(void *a, void *b, s32 c);
void SetGameMainloopMode_434c40(s32 mode);
void Func_435590(u8 team, u8 player);
void SendGenericMessage_438a50(u32 a);
void MNBroadcastGuaranteed_41bae0(u8 *buf, s32 len);
void MNBroadcast_41bb00(u8 *buf, s32 len);
void MRMatrixToQuaternionB_45b6d0(void *a, u8 *out);
__declspec(dllimport) u32 __stdcall GetUserDefaultLCID(void);
__declspec(dllimport) int __stdcall LoadStringA(void *inst, unsigned id, char *buf, int len);
__declspec(dllimport) int __stdcall SetDlgItemTextA(void *dlg, int id, const char *text);
__declspec(dllimport) int __stdcall SetWindowTextA(void *wnd, const char *text);
s32 MNIsNetGameRunning_41b2d0(void);
s32 *MNGetPlayerList_41b4a0(void);
void Func_439c10(s32);
s32 Func_439c50(void);
void MNReceiveMessages_41c9a0(void);
void Func_457930(s32 a);
s32 MNInitialise_41b520(char *name);
void MNRegisterWindow_41b310(void *wnd);
void MNFindServiceProviders_41b790(void);
s32 __stdcall SessionDialogProc_438bc0(void *dlg, unsigned msg, unsigned wparam, s32 lparam);
__declspec(dllimport) int __stdcall DialogBoxParamA(void *inst, const char *name, void *parent, void *proc, s32 param);
__declspec(dllimport) s32 __stdcall SendMessageA(void *wnd, unsigned msg, unsigned wparam, s32 lparam);
__declspec(dllimport) void *__stdcall GetDlgItem(void *dlg, int id);
s32 *MNFindCurrentGamePlayers_41bc10(void);
__declspec(dllimport) int __stdcall PostMessageA(void *wnd, unsigned msg, unsigned wparam, s32 lparam);
__declspec(dllimport) s32 __stdcall SendDlgItemMessageA(void *dlg, int id, unsigned msg, unsigned wparam, s32 lparam);
__declspec(dllimport) s32 __stdcall EndDialog(void *dlg, s32 result);
__declspec(dllimport) u32 __stdcall timeKillEvent(u32 id);
__declspec(dllimport) u32 __stdcall timeSetEvent(u32 delay, u32 resolution, void *proc, u32 user, u32 flags);
__declspec(dllimport) int __stdcall GetDlgItemTextA(void *dlg, int id, char *buf, int len);
void Func_439050(void *dlg);
void GetSessions_4390a0(void *dlg);
void MNCreateConnection_41b8c0(s32 i);
void MNSetLocalPlayerName_41b400(char *name);
void MNRemoveAllRemotePlayers_41bb50(void);
s32 MNJoinGame_41c350(s32 i);
s32 MNCreatePlayer_41c400(void);
void MNGetSessionDescription_41c290(void);
void MNCloseSession_41c300(void);
void MNNewGame_41c380(char *name, s32 len);
void Func_439e20(void *dlg, s32 err);
LIST12 *MNGetServiceProviderList_41b490(void);
s32 *MNFindActiveSessions_41c200(void);
s32 Func_41bd90(void);
void MNSendHost_41ba80(u8 *buf, s32 len);
void Func_41cc50(u8 *buf, s32 to, s32 len);
void *MRAllocMem_446c60(u32 size, const char *name);
void Func_439ac0(void);
void MRFreeMem_446e00(void *memory);
MAPENT_43A190 *__fastcall GetNextEntityWithUniqueId_42ae50(s16 id);
void Func_447400(MATRIX *m, SVEC_43A190 *in, VEC_43A190 *out);

void Func_438380(u16 a);
void Func_438430(u32 a, u32 b, u32 c);
void Func_438480(PLAYER_438480 *pl, u16 flags, s32 c, s32 d);
void SendOptionsStartGame_4388e0(u32 a, u32 b, u32 c);
s32 __stdcall Func_438ba0(s32 a, s32 b, s32 c, s32 d, s32 e);
void Func_4395b0(void);
void Func_439b00(void);
void Func_439b70(u8 a, u8 b, u8 c);
void Func_439bd0(void);
void Func_439cd0(u8 a);
void Func_439d10(void);
void Func_439d30(u8 a, u8 b);

/* Unused names: they keep the next functions identical. */
typedef char pad_437210_0[1], pad_437210_1[1], pad_437210_2[1], pad_437210_3[1], pad_437210_4[1], pad_437210_5[1], pad_437210_6[1], pad_437210_7[1], pad_437210_8[1], pad_437210_9[1], pad_437210_10[1], pad_437210_11[1];

/* FUNCTION 0x00437210 */
void Func_437210(void)
{
    MessageBoxA(g_MRDisplay_ptr_488980->hwnd, "FATAL ERROR: Lost contact with the network and other players", "Frogger", 0);
    Func_40d2f0();
    g_478694 = 0;
    GameEnd_430560(0);
    g_Option_page_request_g_498500 = 8;
    OptionsCameraMoveToMain_445cc0();
}
/* Takes a player out of its chain (the players before and after it). */
static __inline void UnlinkPlayer(NP_437260 *p)
{
    if (p->field_288 != NULL) {
        p->field_288->field_28c = NULL;
        p->field_288 = NULL;
    }
    if (p->field_28c != NULL) {
        p->field_28c->field_288 = NULL;
        p->field_28c = NULL;
    }
}

/* Handles one received network message. */
/* FUNCTION 0x00437260 */
s32 GameMessageHandlerCallBack_437260(u8 *m)
{
    switch (*(s32 *)(m + 1)) {
    case 0x47c:
        if (MNHost_41b300())
            MNIssuePlayerNumbers_41b1e0();
        break;
    case 0x47d:
        if (MNHost_41b300())
            MNIssuePlayerNumbers_41b1e0();
        break;
    case 0x47e:
        if (MNHost_41b300()) {
            g_Option_page_request_g_498500 = 8;
            OptionsCameraMoveToMain_445cc0();
        }
        break;
    case 0x486:
        if (g_48cf9c == 1) {
            if (MNGetPlayerNumber_41b2f0() != m[5]) {
                s32 *f = &g_48cfd0[m[5]];
                if (*f == 0) {
                    *f = 1;
                    g_48cfe0++;
                    SendSync_438940();
                }
            }
        }
        break;
    case 0x487:
        if (*(u32 *)(m + 7) == g_475920)
            g_48cf9c = 2;
        break;
    case 0x488:
        if (MNGetPlayerNumber_41b2f0() != m[5]) {
            if (g_4950c8 == 0xd) {
                Func_434ad0();
                Func_40d2f0();
                g_478694 = 1;
                GameEnd_430560(0);
            }
            g_Option_page_request_g_498500 = 0x10;
        }
        break;
    case 0x489:
        if (MNHost_41b300() == 0) {
            LEVEL_437260 *lv;
            for (lv = g_Sel_race_levels_4728f0; lv->id != -1; lv++) {
                if (lv->id == *(s32 *)(m + 7)) {
                    g_497f10 = lv;
                    g_Option_page_request_g_498500 = 0x1a;
                    g_475928 = *(u16 *)(m + 0xf);
                    return PORT_ZERO;
                }
            }
        }
        break;
    case 0x48b:
        if (MNGetPlayerNumber_41b2f0() != m[5]) {
            while (MNGetPlayerNumber_41b2f0() == -1)
                ;
            MNStopPoll_41b2e0();
            MNSetGameMessageHandlerCallback_41b1b0((void (*)())GameMessageHandlerCallBack_437260);
            MNSignalGameStart_41b190();
            g_Option_page_request_g_498500 = 0xf;
        }
        break;
    case 0x48c:
        if (MNHost_41b300() == 0) {
            g_Option_page_request_g_498500 = 0x1a;
            g_475928 = *(u16 *)(m + 0xf);
            if (g_4950c8 == 0xd) {
                Func_434ad0();
                Func_40d2f0();
                g_478694 = 1;
                GameEnd_430560(0);
            }
        }
        break;
    case 0x48d:
        if (MNHost_41b300() == 0) {
            g_Option_page_request_g_498500 = 8;
            MNClose_41b5c0();
            g_478694 = 0;
            g_multiplayer_494760 = 0;
            OptionsCameraMoveToMain_445cc0();
        }
        break;
    case 0x48e:
        if (MNHost_41b300() == 0) {
            if (g_4950c8 == 0xd) {
                Func_434ad0();
                Func_40d2f0();
                g_478694 = 0;
                GameEnd_430560(0);
                if (g_474dc4 != 0)
                    g_Option_page_request_g_498500 = -1;
                else
                    g_Option_page_request_g_498500 = 8;
            } else {
                g_478694 = 0;
                if (g_474dc4 != 0) {
                    g_Option_page_request_g_498500 = -1;
                } else {
                    g_Option_page_request_g_498500 = 0x12;
                    g_48ab28 = 2;
                }
            }
            OptionsCameraMoveToMain_445cc0();
        }
        break;
    case 0x490: {
        s32 n = m[5];
        NP_437260 *p = &((NP_437260 *)g_players_498650)[n];
        if (MNGetPlayerNumber_41b2f0() != n) {
            Func_43a190((struct OBJ_43A190 *)p, (struct SRC_43A190 *)m);
            if (m[0xd] & 1) {
                if (p->field_ec == NULL || p->field_ec[3] == 0) {
                    p->field_30 = *(s16 *)(m + 0x18) << 16;
                    p->field_34 = *(s16 *)(m + 0x1a) << 16;
                    p->field_38 = *(s16 *)(m + 0x1c) << 16;
                } else {
                    p->field_f0 = *(s16 *)(m + 0x18) << 16;
                    p->field_f4 = *(s16 *)(m + 0x1a) << 16;
                    p->field_f8 = *(s16 *)(m + 0x1c) << 16;
                }
                UpdateFrogPositionalInfo_4058d0(p);
                p->field_2c = p->field_88->y;
                UpdateFrogOldPositionalInfo_405930(p);
                MRQuaternionBToMatrix_45b5d0(m + 0x1e, p->field_88);
            }
            if (*(u16 *)(m + 0xb) == g_475928 && g_496f90[m[5]] < *(s32 *)(m + 7)) {
                g_496fa0[m[5]] = *(s32 *)(m + 7);
                g_496f90[m[5]] = *(s32 *)(m + 7);
            }
            if (MNHost_41b300() == 0 && (m[0xd] & 8))
                Func_439ee0(m);
            if (p->field_ac != NULL) {
                ((void (*)(void *, u16))MRAnimEnvFlipbookSetAction_451510)(p->field_ac, m[0x14]);
                if (m[0x15] != 0xff)
                    MRAnimEnvFlipbookSetCel_451560(p->field_ac, m[0x15]);
            }
            p->field_2bc = m[0xe];
        }
        if (m[0xe] == 0)
            g_48cfa0[p->field_08] = *(u32 *)(m + 7);
        break;
    }
    case 0x491: {
        s32 n = m[5];
        NP_437260 *p = &((NP_437260 *)g_players_498650)[n];
        if (MNGetPlayerNumber_41b2f0() != n) {
            if (m[7] & 2)
                Func_409a00(p, m[8]);
            if (m[7] & 4)
                Func_409c90(p);
        }
        break;
    }
    case 0x492:
        if (MNGetPlayerNumber_41b2f0() != m[5]) {
            InitialiseSync_438970();
            g_Game_flags_494774 |= 0x1000;
            SendSync_438940();
        }
        break;
    case 0x494:
        if (MNHost_41b300() == 0 && *(u16 *)(m + 7) == g_475928) {
            if (g_4950c8 != 9) {
                if (((s8 *)m)[9] < 5) {
                    if (g_Checkpoint_data_496d70[((s8 *)m)[9]].field_08 == -1) {
                        Func_435590(((s8 *)m)[9], ((s8 *)m)[10]);
                        Func_4391f0(((s8 *)m)[9], ((s8 *)m)[10]);
                    } else if (((NP_437260 *)g_current_object_4991a0)->field_08 == ((s8 *)m)[10]) {
                        Func_4391f0(((s8 *)m)[9], ((s8 *)m)[10]);
                    }
                }
            } else {
                Func_4391f0(((s8 *)m)[9], ((s8 *)m)[10]);
            }
        }
        break;
    case 0x495:
        if (MNHost_41b300() && *(u16 *)(m + 7) == g_475928)
            Func_439390(((s8 *)m)[9], ((s8 *)m)[10]);
        break;
    case 0x496:
        if (MNHost_41b300() && *(u16 *)(m + 7) == g_475928)
            g_Checkpoint_data_496d70[((s8 *)m)[9]].field_48[((s8 *)m)[10]] = 4;
        break;
    case 0x497:
        if (*(u16 *)(m + 7) == g_475928) {
            Func_439300(((s8 *)m)[9], ((s8 *)m)[10]);
            ((NP_437260 *)g_players_498650)[((s8 *)m)[10]].flags |= 0x800;
        }
        break;
    case 0x498:
        if (MNHost_41b300() && *(u16 *)(m + 7) == g_475928)
            g_Checkpoint_data_496d70[((s8 *)m)[9]].field_48[((s8 *)m)[10]] = 4;
        break;
    case 0x499:
        if (MNHost_41b300() == 0 && *(u16 *)(m + 7) == g_475928) {
            if (((s8 *)m)[9] >= 0 && ((s8 *)m)[9] < 4 && ((s8 *)m)[10] >= 0 && ((s8 *)m)[10] < 4) {
                NP_437260 *pa = &((NP_437260 *)g_players_498650)[((s8 *)m)[9]];
                NP_437260 *pb = &((NP_437260 *)g_players_498650)[((s8 *)m)[10]];
                NP_437260 *q;
                s32 s;
                s16 pos[3];
                MATRIX mat;
                for (q = pb; q->field_288 != NULL; q = q->field_288) {
                    if (pa == q->field_288)
                        return PORT_ZERO;
                }
                for (q = pa; q->field_288 != NULL; q = q->field_288) {
                    if (pb == q->field_288)
                        return PORT_ZERO;
                }
                s = (NP_437260 *)g_current_object_4991a0 == pb ? pb->field_04 : pb->field_2bc;
                if (s == 2 || s == 8)
                    break;
                s = (NP_437260 *)g_current_object_4991a0 == pa ? pa->field_04 : pa->field_2bc;
                if (s == 2 || s == 8)
                    break;
                if ((NP_437260 *)g_current_object_4991a0 == pb && pb->field_04 != 0) {
                    if (!(pb->flags & 0x10)) {
                        pb->field_20 = pb->field_40;
                        pb->field_20 = pb->field_40;
                        pb->field_28 = pb->field_48;
                        GetGridSquareHeight_43f1c0(PORT_PTR_OF(void *, pb->field_28));
                        GetGridSquareCentre_43f0a0(PORT_PTR_OF(void *, pb->field_28), pos);
                        pb->field_30 = pos[0] << 16;
                        pb->field_34 = pos[1] << 16;
                        pb->field_38 = pos[2] << 16;
                        pb->field_88->x = pos[0];
                        pb->field_88->y = pos[1];
                        pb->field_88->z = pos[2];
                    }
                    if (pb->field_ec != NULL)
                        pb->flags |= 4;
                    pb->field_04 = 0;
                }
                Func_447860(pb->field_88, &mat);
                SnapFrogToOtherFrog_40c850((u8 *)pa, (u8 *)pb, &mat);
            }
        }
        break;
    case 0x49a:
        if (MNHost_41b300() && *(u16 *)(m + 7) == g_475928) {
            if (((s8 *)m)[9] >= 0 && ((s8 *)m)[9] < 4 && ((s8 *)m)[10] >= 0 && ((s8 *)m)[10] < 4) {
                NP_437260 *pa = &((NP_437260 *)g_players_498650)[((s8 *)m)[9]];
                NP_437260 *pb = &((NP_437260 *)g_players_498650)[((s8 *)m)[10]];
                s32 s;
                s = (NP_437260 *)g_current_object_4991a0 == pb ? pb->field_04 : pb->field_2bc;
                if (s == 2 || s == 8)
                    break;
                s = (NP_437260 *)g_current_object_4991a0 == pa ? pa->field_04 : pa->field_2bc;
                if (s == 2 || s == 8)
                    break;
                if (pb->field_2bc == 0) {
                    if (pa->field_2bc == 1)
                        Func_439770((u8 *)pa, (u8 *)pb);
                    else if (g_48cfa0[pb->field_08] < g_48cfa0[pa->field_08])
                        Func_439770((u8 *)pa, (u8 *)pb);
                }
            }
        }
        break;
    case 0x49b:
        if (MNHost_41b300() && *(u16 *)(m + 7) == g_475928) {
            s32 i;
            TASK_437260 *t;
            t = g_47cef8;
            i = 0x13;
            while (t->owner != m[5] || ((s8 *)m)[9] != t->a || ((s8 *)m)[10] != t->b || t->state != 2) {
                t++;
                if (i-- == 0)
                    return PORT_ZERO;
            }
            t->state = 4;
        }
        break;
    case 0x49c:
        if (MNHost_41b300() == 0 && *(u16 *)(m + 7) == g_475928) {
            if (((s8 *)m)[9] >= 0 && ((s8 *)m)[9] < 4 && ((s8 *)m)[10] >= 0 && ((s8 *)m)[10] < 4) {
                NP_437260 *pa = &((NP_437260 *)g_players_498650)[((s8 *)m)[9]];
                UnlinkPlayer(pa);
                Func_43a360(pa->field_08);
            }
        }
        break;
    case 0x49d:
        if (MNHost_41b300() && *(u16 *)(m + 7) == g_475928) {
            s8 a = ((s8 *)m)[9];
            if (a >= 0 && a < 4 && ((s8 *)m)[10] >= 0 && ((s8 *)m)[10] < 4) {
                NP_437260 *pa = &((NP_437260 *)g_players_498650)[a];
                NP_437260 *pb = &((NP_437260 *)g_players_498650)[((s8 *)m)[10]];
                UnlinkPlayer(pa);
                Func_439930((u8 *)pa, (u8 *)pb);
            }
        }
        break;
    case 0x49e:
        if (MNHost_41b300() && *(u16 *)(m + 7) == g_475928) {
            TASK_437260 *t = g_47cef8;
            s32 i = 0x13;
            while (t->owner != m[5] || ((s8 *)m)[9] != t->a || ((s8 *)m)[10] != t->b || t->state != 3) {
                t++;
                if (i-- == 0)
                    return PORT_ZERO;
            }
            t->state = 4;
        }
        break;
    case 0x49f:
        if (MNHost_41b300() == 0 && *(u16 *)(m + 7) == g_475928) {
            g_48d010 = *(BLOB19_437260 *)m;
            SetGameMainloopMode_434c40(9);
        }
        break;
    case 0x4a0:
        if (MNHost_41b300() == 0 && *(u16 *)(m + 7) == g_475928) {
            Func_4328b0(m[9], m[10], m[0xb]);
            Func_432660();
        }
        break;
    case 0x4a1:
        if (MNHost_41b300() == 0) {
            g_48cfb0 = *(BLOB15_437260 *)m;
            SetGameMainloopMode_434c40(0xd);
            Func_432660();
        }
        break;
    case 0x4a2:
        if (MNHost_41b300()) {
            SendGenericMessage_438a50(0x48e);
            Func_40d2f0();
            g_478694 = 0;
            GameEnd_430560(0);
            g_Option_page_request_g_498500 = 8;
            OptionsCameraMoveToMain_445cc0();
        }
        break;
    case 0x4a3:
        if (MNHost_41b300() && m[7] == g_48cfc4)
            g_48d000[m[5]] = 4;
        break;
    case 0x4a4:
        if (MNHost_41b300() == 0 && m[7] == g_4984e4) {
            u8 buf[8];
            if (m[7] == 0x1a) {
                if (g_47cef0 == 1) {
                    buf[0] = 0xb;
                    *(s32 *)(buf + 1) = 0x4a3;
                    buf[5] = (u8)MNGetPlayerNumber_41b2f0();
                    buf[6] = 8;
                    buf[7] = (u8)g_4984e4;
                    MNSendHostGuaranteed_41bab0(buf, 8);
                }
            } else {
                buf[0] = 0xb;
                *(s32 *)(buf + 1) = 0x4a3;
                buf[5] = (u8)MNGetPlayerNumber_41b2f0();
                buf[6] = 8;
                buf[7] = (u8)g_4984e4;
                MNSendHostGuaranteed_41bab0(buf, 8);
            }
        }
        break;
    case 0x4a5:
        if (MNHost_41b300() == 0)
            g_47ceec = 1;
        break;
    case 0x4a6:
        if (MNGetPlayerNumber_41b2f0() == (s8)m[0xc] && ((NP_437260 *)g_current_object_4991a0)->field_04 == 0) {
            JumpFrogOnSpot_4095d0((NP_437260 *)g_current_object_4991a0, 0xc);
            MRSNDPlaySound_44c290(0x1f, 0, 0, 0);
        }
        break;
    case 0x4a7:
        if (MNGetPlayerNumber_41b2f0() != m[5] && g_4984e4 == 0x10)
        {
            *(u32 *)(g_497f24 + 0x24) = *(u32 *)(m + 7);
            return *(s32 *)(m + 0xb);
        }
        break;
    case 0x4a8:
        if (MNGetPlayerNumber_41b2f0() != m[5] && *(u16 *)(m + 7) == g_475928)
            Func_41d600(*(u16 *)(m + 9), m[5]);
        break;
    case 0x4a9:
        if (MNGetPlayerNumber_41b2f0() != m[5] && *(u16 *)(m + 7) == g_475928)
            Func_41da00(*(u16 *)(m + 9), m[5], *(u32 *)(m + 0xb), m[0xf], m[0x10]);
        break;
    case 0x4aa:
        if (MNGetPlayerNumber_41b2f0() != m[5]) {
            switch (m[5]) {
            case 0:
                strcpy(g_48aae0, (char *)m + 7);
                MRBuildText_4599e0(g_48ac30, g_485478, 1);
                break;
            case 1:
                strcpy(g_48aa60, (char *)m + 7);
                MRBuildText_4599e0(g_48ac24, g_485488, 1);
                break;
            case 2:
                strcpy(g_48aaa0, (char *)m + 7);
                MRBuildText_4599e0(g_48ac28, g_485498, 1);
                break;
            case 3:
                strcpy(g_48aa20, (char *)m + 7);
                MRBuildText_4599e0(g_48ac2c, g_4854a8, 1);
                break;
            }
        }
        break;
    }
}

/* FUNCTION 0x00438380 */
void Func_438380(u16 a)
{
    u8 buf[17];

    buf[0] = 0xb;
    *(u32 *)&buf[1] = 0x4a8;
    buf[5] = MNGetPlayerNumber_41b2f0();
    buf[6] = 0x11;
    *(u16 *)&buf[7] = g_475928;
    *(u16 *)&buf[9] = a;
    MNBroadcastGuaranteed_41bae0(buf, 0x11);
}

/* FUNCTION 0x004383d0 */
void Func_4383d0(u16 a, u32 b, u8 c, u8 d)
{
    u8 buf[17];

    buf[0] = 0xb;
    *(u32 *)&buf[1] = 0x4a9;
    buf[5] = MNGetPlayerNumber_41b2f0();
    buf[6] = 0x11;
    *(u16 *)&buf[7] = g_475928;
    *(u16 *)&buf[9] = a;
    *(u32 *)&buf[11] = b;
    buf[15] = c;
    buf[16] = d;
    MNBroadcast_41bb00(buf, 0x11);
}

/* FUNCTION 0x00438430 */
void Func_438430(u32 a, u32 b, u32 c)
{
    u8 buf[19];

    buf[0] = 0xb;
    *(u32 *)&buf[1] = 0x4a7;
    buf[5] = MNGetPlayerNumber_41b2f0();
    buf[6] = 0x13;
    *(u32 *)&buf[7] = a;
    *(u32 *)&buf[11] = b;
    *(u32 *)&buf[15] = c;
    MNBroadcast_41bb00(buf, 0x13);
}
/* Builds and sends a player state message (0x490). */
/* FUNCTION 0x00438480 */
void Func_438480(PLAYER_438480 *pl, u16 flags, s32 c, s32 d)
{
    MSG_438480 m;
    MSG_438480 *mp = &m;
    PLAYER_438480 *p;
    MODEL_438480 *o;
    s32 n;
    s32 i;

    mp->kind = 0xb;
    mp->id = 0x490;
    mp->from = MNGetPlayerNumber_41b2f0();
    m.field_07 = g_475920;
    mp->field_0b = g_475928;
    mp->flags = flags;
    mp->size = 0x22;
    mp->player = pl->field_04;
    if (pl->field_ec != NULL)
        mp->field_16 = pl->field_ec->field_02;
    else
        mp->field_16 = 60000;
    if (flags & 1) {
        if (pl->field_ec != NULL && pl->field_ec->field_0c != 0) {
            mp->pos[0] = pl->field_f0[0] >> 16;
            mp->pos[1] = pl->field_f0[1] >> 16;
            mp->pos[2] = pl->field_f0[2] >> 16;
        } else {
            mp->pos[0] = pl->pos[0] >> 16;
            mp->pos[1] = pl->pos[1] >> 16;
            mp->pos[2] = pl->pos[2] >> 16;
        }
        MRMatrixToQuaternionB_45b6d0(pl->field_88, mp->field_1e);
        o = pl->field_ac->field_20;
        mp->field_14 = o->field_0e;
        mp->field_15 = o->field_0c;
    }
    i = 0;
    mp->mask = 0;
    if (flags & 8) {
        p = (PLAYER_438480 *)g_players_498650;
        for (n = g_player_count_495180; i < n; p++, i++) {
            switch (i) {
            case 0:
                if (p->field_288 != NULL) {
                    mp->a0 = p->field_288->field_08;
                    mp->mask |= 1 << i;
                }
                if (p->field_28c != NULL) {
                    mp->b0 = p->field_28c->field_08;
                    mp->mask |= 1 << (i + 4);
                }
                break;
            case 1:
                if (p->field_288 != NULL) {
                    mp->a1 = p->field_288->field_08;
                    mp->mask |= 1 << i;
                }
                if (p->field_28c != NULL) {
                    mp->b1 = p->field_28c->field_08;
                    mp->mask |= 1 << (i + 4);
                }
                break;
            case 2:
                if (p->field_288 != NULL) {
                    mp->a2 = p->field_288->field_08;
                    mp->mask |= 1 << i;
                }
                if (p->field_28c != NULL) {
                    mp->b2 = p->field_28c->field_08;
                    mp->mask |= 1 << (i + 4);
                }
                break;
            case 3:
                if (p->field_288 != NULL) {
                    mp->a3 = p->field_288->field_08;
                    mp->mask |= 1 << i;
                }
                if (p->field_28c != NULL) {
                    mp->b3 = p->field_28c->field_08;
                    mp->mask |= 1 << (i + 4);
                }
                break;
            }
        }
    }
    MNBroadcast_41bb00((u8 *)mp, mp->size);
    if (MNHost_41b300()) {
        if (pl->field_04 == 0)
            g_48cfa0[pl->field_08] = g_475920;
        pl->field_2bc = pl->field_04;
    }
}

/* FUNCTION 0x00438740 */
void Func_438740(u32 a, u8 b, u8 c)
{
    u8 buf[9];

    buf[0] = 0xb;
    *(u32 *)&buf[1] = 0x491;
    buf[5] = MNGetPlayerNumber_41b2f0();
    buf[6] = 9;
    buf[7] = b;
    buf[8] = c;
    MNBroadcast_41bb00(buf, 9);
}

/* FUNCTION 0x00438780 */
void Func_438780(void *dlg, s32 item, unsigned id)
{
    char buf[256];

    switch (GetUserDefaultLCID() & 0x3ff) {
    case 7:
        id += 4;
        break;
    case 10:
        id += 1;
        break;
    case 12:
        id += 3;
        break;
    case 16:
        id += 2;
        break;
    }
    LoadStringA(g_MRDisplay_ptr_488980->inst, id, buf, 0x100);
    SetDlgItemTextA(dlg, item, buf);
}

/* FUNCTION 0x00438840 */
void Func_438840(void *wnd)
{
    char buf[256];
    unsigned id;
    u32 lcid = GetUserDefaultLCID();

    id = 1;
    switch (lcid & 0x3ff) {
    case 7:
        id = 5;
        break;
    case 10:
        id = 2;
        break;
    case 12:
        id = 4;
        break;
    case 16:
        id = 3;
        break;
    }
    LoadStringA(g_MRDisplay_ptr_488980->inst, id, buf, 0x100);
    SetWindowTextA(wnd, buf);
}

/* FUNCTION 0x004388e0 */
void SendOptionsStartGame_4388e0(u32 a, u32 b, u32 c)
{
    u8 buf[17];

    g_475928++;
    if (MNIsNetGameRunning_41b2d0()) {
        buf[0] = 0xb;
        *(u32 *)&buf[1] = a;
        buf[5] = MNGetPlayerNumber_41b2f0();
        buf[6] = 0x11;
        *(u32 *)&buf[7] = b;
        *(u32 *)&buf[11] = c;
        *(u16 *)&buf[15] = g_475928;
        MNBroadcastGuaranteed_41bae0(buf, 0x11);
    }
}

/* FUNCTION 0x00438940 */
void SendSync_438940(void)
{
    u8 buf[11];

    buf[0] = 0xb;
    *(u32 *)&buf[1] = 0x486;
    buf[5] = MNGetPlayerNumber_41b2f0();
    buf[6] = 0xb;
    MNBroadcastGuaranteed_41bae0(buf, 0xb);
}

/* FUNCTION 0x00438970 */
void InitialiseSync_438970(void)
{
    g_48cf9c = 1;
    g_48cfe0 = 1;
    memset(g_48cfd0, 0, sizeof(g_48cfd0));
    g_48cfd0[MNGetPlayerNumber_41b2f0()] = 1;
}

/* FUNCTION 0x004389b0 */
s32 CheckForNetworkSync_4389b0(void)
{
    if ((g_48cdf0[0x38] & 1) && (g_48cdf0[0x3e] & 2))
        g_Option_page_request_g_498500 = -1;
    return *MNGetPlayerList_41b4a0() == g_48cfe0;
}

/* FUNCTION 0x004389f0 */
void Func_4389f0(s32 a)
{
    s32 t;

    Func_439c10(a);
    t = g_timer_ticks_475918;
    while (!Func_439c50()) {
        t += 0x78;
        while (t > g_timer_ticks_475918) {
            MNReceiveMessages_41c9a0();
            Func_457930(0);
        }
        t = g_timer_ticks_475918;
    }
}

/* FUNCTION 0x00438a50 */
void SendGenericMessage_438a50(u32 a)
{
    u8 buf[7];

    if (MNIsNetGameRunning_41b2d0()) {
        buf[0] = 0xb;
        *(u32 *)&buf[1] = a;
        buf[5] = MNGetPlayerNumber_41b2f0();
        buf[6] = 7;
        MNBroadcastGuaranteed_41bae0(buf, 7);
    }
}

/* FUNCTION 0x00438a90 */
s32 Func_438a90(void)
{
    if (MNInitialise_41b520(g_46e590)) {
        g_Option_page_request_g_498500 = 8;
        OptionsCameraMoveToMain_445cc0();
        return 0;
    }
    MNRegisterWindow_41b310(g_MRDisplay_ptr_488980->hwnd);
    MNFindServiceProviders_41b790();
    if (!DialogBoxParamA(g_MRDisplay_ptr_488980->inst, (const char *)0x76, g_MRDisplay_ptr_488980->hwnd, (void *)SessionDialogProc_438bc0, 0))
        return 0;
    MNStopPoll_41b2e0();
    MNSetGameMessageHandlerCallback_41b1b0((void (*)())GameMessageHandlerCallBack_437260);
    MNIssuePlayerNumbers_41b1e0();
    SendGenericMessage_438a50(0x47c);
    g_Option_page_request_g_498500 = 0xf;
    return 1;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_438b30_0[1];

/* FUNCTION 0x00438b30 */
void GetPlayers_438b30(void *dlg)
{
    NAME_LIST *list = (NAME_LIST *)MNFindCurrentGamePlayers_41bc10();
    u32 n;

    if (list != NULL) {
        n = list->count;
        SendMessageA(GetDlgItem(dlg, 1000), 0x184, 0, 0);
        while (n) {
            n--;
            SendMessageA(GetDlgItem(dlg, 1000), 0x181, 0, list->items[n]->name);
        }
    }
}

/* FUNCTION 0x00438ba0 */
s32 __stdcall Func_438ba0(s32 a, s32 b, s32 c, s32 d, s32 e)
{
    return PostMessageA(g_48cfc0, 0x111, 0x3ee, 0);
}

/* Launcher dialog procedure: player list, name field and start buttons. */
/* FUNCTION 0x00438bc0 */
s32 __stdcall SessionDialogProc_438bc0(void *dlg, unsigned msg, unsigned wparam, s32 lparam)
{
    char name[256];
    s32 sel;

    switch (msg) {
    case 2:
        timeKillEvent(g_48a5c0);
        EndDialog(dlg, 0);
        return 1;
    case 0x110:
        Func_439050(dlg);
        if (SendDlgItemMessageA(dlg, 0x400, 0x146, 0, 0) > 0) {
            SendDlgItemMessageA(dlg, 0x400, 0x14e, 0, 0);
            MNCreateConnection_41b8c0(0);
        }
        SetDlgItemTextA(dlg, 0x3ff, "Frogger");
        g_48cfc0 = dlg;
        MNRegisterWindow_41b310(dlg);
        GetSessions_4390a0(dlg);
        g_48a5c0 = timeSetEvent(1000, 1, (void *)Func_438ba0, 0, 1);
        Func_438780(dlg, 0x407, 6);
        Func_438780(dlg, 0x405, 0xb);
        Func_438780(dlg, 0x404, 0x10);
        Func_438780(dlg, 0x3ed, 0x1a);
        Func_438780(dlg, 0x3ee, 0x1f);
        Func_438780(dlg, 0x3fe, 0x24);
        Func_438780(dlg, 0x406, 0x15);
        Func_438780(dlg, 2, 0x2e);
        Func_438840(dlg);
        MNRegisterWindow_41b310(dlg);
        return 1;
    case 0x111:
        switch ((s32)(wparam & 0xffff)) {
        case 1:
            return 1;
        case 2:
            MNRemoveAllRemotePlayers_41bb50();
            MNCloseSession_41c300();
            timeKillEvent(g_48a5c0);
            EndDialog(dlg, 0);
            return 1;
        case 0x3ed:
            sel = SendDlgItemMessageA(dlg, 0x402, 0x147, 0, 0);
            if (sel != -1) {
                if (MNJoinGame_41c350(sel) == 1) {
                    if (MNCreatePlayer_41c400() == 1) {
                        MNGetSessionDescription_41c290();
                        GetDlgItemTextA(dlg, 0x3ff, name, 0x100);
                        MNSetLocalPlayerName_41b400(name);
                        timeKillEvent(g_48a5c0);
                        EndDialog(dlg, 1);
                        return 1;
                    }
                    MNCloseSession_41c300();
                    Func_439e20(dlg, g_49709c);
                    return 1;
                }
                Func_439e20(dlg, g_49709c);
            }
            return 1;
        case 0x3ee:
            if (g_47cf00 == 1) {
                g_47cf00 = 0;
                GetSessions_4390a0(dlg);
                g_47cf00 = 1;
            }
            return 1;
        case 0x3fe:
            sel = SendDlgItemMessageA(dlg, 0x400, 0x147, 0, 0);
            if (sel != -1) {
                MNCreateConnection_41b8c0(sel);
                GetDlgItemTextA(dlg, 0x3ff, name, 0x100);
                MNNewGame_41c380(name, 0x32);
                MNCreatePlayer_41c400();
                MNGetSessionDescription_41c290();
                timeKillEvent(g_48a5c0);
                EndDialog(dlg, 1);
            }
            return 1;
        case 0x400:
            if ((s16)(wparam >> 16) == 1) {
                MNClose_41b5c0();
                g_47cf00 = 0;
                if (MNInitialise_41b520(g_46e590)) {
                    g_Option_page_request_g_498500 = 8;
                    OptionsCameraMoveToMain_445cc0();
                    g_47cf00 = 1;
                    EndDialog(dlg, 0);
                    return 1;
                }
                MNRegisterWindow_41b310(g_MRDisplay_ptr_488980->hwnd);
                MNFindServiceProviders_41b790();
                sel = SendDlgItemMessageA(dlg, 0x400, 0x147, 0, 0);
                if (sel != -1)
                    MNCreateConnection_41b8c0(sel);
                GetSessions_4390a0(dlg);
                if (g_49709c == 0x88770118) {
                    g_47cf00 = 0;
                    return 1;
                }
                g_47cf00 = 1;
            }
            return 1;
        }
        break;
    case 0x47c:
    case 0x47d:
        GetPlayers_438b30(dlg);
        return 1;
    }
    return 0;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_439050_0[1], pad_439050_1[1], pad_439050_2[1], pad_439050_3[1], pad_439050_4[1], pad_439050_5[1], pad_439050_6[1], pad_439050_7[1], pad_439050_8[1], pad_439050_9[1];

/* FUNCTION 0x00439050 */
void Func_439050(void *hwnd)
{
    LIST12 *l = MNGetServiceProviderList_41b490();
    u32 n;

    if (l != NULL && (n = l->count) != 0) {
        while (n) {
            n--;
            SendMessageA(GetDlgItem(hwnd, 0x400), 0x14a, 0, l->e[n].field_08);
        }
    }
}

/* FUNCTION 0x004390a0 */
void GetSessions_4390a0(void *hwnd)
{
    s32 n;
    s32 i;
    s32 *l = MNFindActiveSessions_41c200();
    void *box = GetDlgItem(hwnd, 0x402);

    if (l != NULL && Func_41bd90() == 0) {
        i = *l;
        n = i;
        SendMessageA(GetDlgItem(hwnd, 0x402), 0x14b, 0, 0);
        while (i) {
            i--;
            SendMessageA(box, 0x14a, 0, *PTR_OF(s32 *, (l[i + 1] + 0x30)));
        }
        if (n >= 1 && SendMessageA(box, 0x147, 0, 0) == -1)
            SendMessageA(box, 0x14e, 0, 0);
    }
}

/* FUNCTION 0x00439150 */
void Func_439150(u8 a, u8 b)
{
    MSG11 m;
    u32 i;

    if (MNHost_41b300() != 0) {
        m.type = 0xb;
        m.id = 0x494;
        m.from = MNGetPlayerNumber_41b2f0();
        m.seq = g_475928;
        m.a = a;
        m.b = b;
        m.size = 0xb;
        MNBroadcast_41bb00((u8 *)&m, 0xb);
        for (i = 0; i < g_player_count_495180; i++)
            g_Checkpoint_data_496d70[a].field_48[i] = 0;
        g_Checkpoint_data_496d70[a].field_48[g_498610] = 4;
    }
}

/* FUNCTION 0x004391f0 */
void Func_4391f0(u8 a, u8 b)
{
    MSG11 m;
    SENDSLOT *s;
    s32 n;

    m.type = 0xb;
    m.id = 0x496;
    m.from = MNGetPlayerNumber_41b2f0();
    m.seq = g_475928;
    m.a = a;
    m.b = b;
    m.size = 0xb;
    MNSendHost_41ba80((u8 *)&m, 0xb);
    s = g_47cefc;
    n = 10;
    while (n--) {
        if (s->state == 1 && s->field_0f == a && s->field_10 == b)
            s->state = 0;
        s++;
    }
}

/* FUNCTION 0x00439280 */
void Func_439280(u8 a, u8 b)
{
    u32 *l = (u32 *)MNGetPlayerList_41b4a0();
    u8 buf[11];

    buf[0] = 0xb;
    *(u32 *)&buf[1] = 0x497;
    buf[5] = MNGetPlayerNumber_41b2f0();
    *(u16 *)&buf[7] = g_475928;
    buf[9] = a;
    buf[6] = 0xb;
    buf[10] = b;
    Func_41cc50(buf, **(PTR32(s32) *)&l[b + 1], 0xb);
    g_Checkpoint_data_496d70[a].field_48[b] = 1;
}

/* FUNCTION 0x00439300 */
void Func_439300(u8 a, u8 b)
{
    MSG11 m;
    SENDSLOT *s;
    s32 n;

    m.type = 0xb;
    m.id = 0x498;
    m.from = MNGetPlayerNumber_41b2f0();
    m.seq = g_475928;
    m.a = a;
    m.b = b;
    m.size = 0xb;
    MNSendHost_41ba80((u8 *)&m, 0xb);
    s = g_47cefc;
    n = 10;
    while (n--) {
        if (s->state == 1 && s->field_0f == a && s->field_10 == b)
            s->state = 0;
        s++;
    }
}

/* FUNCTION 0x00439390 */
void Func_439390(u8 a, u8 b)
{
    if (a < 5) {
        if (g_Checkpoint_data_496d70[a].field_08 == -1) {
            g_Checkpoint_data_496d70[a].field_08 = b;
            g_Checkpoints_496d64 |= 1 << a;
            g_Checkpoint_last_collected_496d38 = a;
            Func_439150(a, b);
            Func_435590(a, b);
            return;
        }
        if (b != g_Checkpoint_data_496d70[a].field_08)
            Func_439280(a, b);
    }
}

/* FUNCTION 0x00439420 */
s32 Func_439420(u8 a, u8 b)
{
    MSG11 m;
    s8 c;
    SENDSLOT *s;
    s32 n;

    if (a < 5) {
        if (g_Checkpoint_data_496d70[a].field_08 != -1)
            return 0;
        if (MNHost_41b300() != 0) {
            g_Checkpoint_data_496d70[a].field_08 = b;
            g_Checkpoints_496d64 |= 1 << a;
            c = a;
            if (c < 0)
                c = 0;
            g_Checkpoint_last_collected_496d38 = a;
            Func_439150(a, b);
            Func_435590(a, b);
            return 1;
        }
        s = g_47cefc;
        n = 10;
        while (n--) {
            if (s->state == 1 && s->field_0f == a && s->field_10 == b) {
                *(u32 *)&s->field_04[7] = 2;
                return 0;
            }
            s++;
        }
        s = g_47cefc;
        n = 10;
        while (n--) {
            if (s->state == 0) {
                s->state = 1;
                s->field_04[0] = 0xb;
                *(u32 *)&s->field_04[1] = 0x495;
                s->field_0f = a;
                c = b;
                s->field_10 = c;
                *(u32 *)&s->field_04[7] = 2;
                m.type = 0xb;
                m.id = 0x495;
                m.from = MNGetPlayerNumber_41b2f0();
                m.seq = g_475928;
                m.a = a;
                m.size = 0xb;
                m.b = c;
                MNSendHost_41ba80((u8 *)&m, 0xb);
                break;
            }
            s++;
        }
        g_players_498650[b].field_00[0] &= ~0x800;
        return 0;
    }
    return 0;
    /* needs a readable rewrite: the clamp of c in the host branch is never read; it only keeps a in its own register */
}

/* FUNCTION 0x004395b0 */
void Func_4395b0(void)
{
    u32 *l = (u32 *)MNGetPlayerList_41b4a0();
    MSG11 m;
    MSG11 m2;
    SLOT *s;
    s32 n;
    SENDSLOT *t;
    s32 i;

    if (MNHost_41b300() != 0) {
        s = g_Checkpoint_data_496d70;
        n = 5;
        while (n--) {
            if (s->field_08 != -1) {
                for (i = 0; i < (s32)g_player_count_495180; i++) {
                    if (s->field_48[i] == 0) {
                        m.type = 0xb;
                        m.id = 0x494;
                    } else if (s->field_48[i] == 1) {
                        m.type = 0xb;
                        m.id = 0x497;
                    } else
                        continue;
                    m.from = MNGetPlayerNumber_41b2f0();
                    m.size = 0xb;
                    m.seq = g_475928;
                    m.a = s->field_04;
                    m.b = s->field_08;
                    Func_41cc50((u8 *)&m, **(PTR32(s32) *)&l[i + 1], 0xb);
                }
            }
            s++;
        }
    }
    if (MNHost_41b300() == 0) {
        t = g_47cefc;
        n = 10;
        while (n--) {
            if (t->state == 1) {
                if ((*(s32 *)&t->field_04[7])-- > 0) {
                    switch (*(u32 *)&t->field_04[1]) {
                    case 0x495:
                        m.type = 0xb;
                        m.id = 0x495;
                        m.from = MNGetPlayerNumber_41b2f0();
                        m.size = 0xb;
                        m.seq = g_475928;
                        m.a = t->field_0f;
                        m.b = t->field_10;
                        MNSendHost_41ba80((u8 *)&m, 0xb);
                        break;
                    case 0x49a:
                        m2.id = 0x49a;
                        m2.type = 0xb;
                        m2.from = MNGetPlayerNumber_41b2f0();
                        m2.size = 0xb;
                        m2.seq = g_475928;
                        m2.a = t->field_0f;
                        m2.b = t->field_10;
                        MNSendHost_41ba80((u8 *)&m2, 0xb);
                        break;
                    }
                } else
                    t->state = 0;
            }
            t++;
        }
    }
}

/* Unused names: they keep the next functions identical. */
typedef char pad_439770_0[1], pad_439770_1[1], pad_439770_2[1], pad_439770_3[1], pad_439770_4[1], pad_439770_5[1], pad_439770_6[1], pad_439770_7[1], pad_439770_8[1], pad_439770_9[1], pad_439770_10[1];

/* FUNCTION 0x00439770 */
void Func_439770(u8 *a, u8 *b)
{
    s32 n;
    MSG11 m;
    MSG11 *mp;
    MATRIX mat;
    SENDSLOT *s;
    u8 *p;
    s32 i;      /* nothing reads it, but the exe sets it to 0 too */

    p = b;
    for (i = 0; *(PTR32(u8) *)(p + 0x288) != NULL; i++) {
        p = *(PTR32(u8) *)(p + 0x288);
        if (p == a)
            return;
    }
    p = b;
    for (i = 0; *(PTR32(u8) *)(p + 0x28c) != NULL; i++) {
        p = *(PTR32(u8) *)(p + 0x28c);
        if (p == a)
            return;
    }
    if (MNHost_41b300() != 0) {
        if (*(PTR32(u8) *)(b + 0x288) != NULL)
            return;
        if (*(PTR32(u8) *)(a + 0x28c) != NULL)
            Func_439930(a, *(PTR32(u8) *)(a + 0x28c));
        Func_447860(*(PTR32(void) *)(b + 0x88), &mat);
        SnapFrogToOtherFrog_40c850(a, b, &mat);
        mp = &m;
        m.type = 0xb;
        m.id = 0x499;
        m.from = MNGetPlayerNumber_41b2f0();
        m.seq = g_475928;
        mp->size = 0xb;
        mp->a = a[8];
        m.b = b[8];
        MNBroadcast_41bb00((u8 *)&m, 0xb);
        return;
    }
    s = g_47cefc;
    n = 10;
    while (n--) {
        if (s->state == 1 && (u8)s->field_0f == a[8] && (u8)s->field_10 == b[8]) {
            *(u32 *)&s->field_04[7] = 2;
            return;
        }
        s++;
    }
    s = g_47cefc;
    n = 10;
    while (n--) {
        if (s->state == 0) {
            s->state = 1;
            s->field_04[0] = 0xb;
            *(u32 *)&s->field_04[1] = 0x49a;
            s->field_0f = a[8];
            s->field_10 = b[8];
            *(u32 *)&s->field_04[7] = 2;
            break;
        }
        s++;
    }
    mp = &m;
    m.type = 0xb;
    m.id = 0x49a;
    m.from = MNGetPlayerNumber_41b2f0();
    m.size = 0xb;
    mp->seq = g_475928;
    mp->a = a[8];
    m.b = b[8];
    MNSendHost_41ba80((u8 *)&m, 0xb);
}

/* FUNCTION 0x00439930 */
void Func_439930(u8 *a, u8 *b)
{
    MSG11 m;
    MSG11 *mp = &m;

    if (MNHost_41b300() != 0) {
        if (*(PTR32(u8) *)(a + 0x288) != NULL) {
            *(u32 *)(*(PTR32(u8) *)(a + 0x288) + 0x28c) = 0;
            *(u32 *)(a + 0x288) = 0;
        }
        if (*(PTR32(u8) *)(a + 0x28c) != NULL) {
            *(u32 *)(*(PTR32(u8) *)(a + 0x28c) + 0x288) = 0;
            *(u32 *)(a + 0x28c) = 0;
        }
        mp->type = 0xb;
        mp->id = 0x49c;
        mp->from = MNGetPlayerNumber_41b2f0();
        mp->size = 0xb;
        mp->seq = g_475928;
        mp->a = a[8];
        mp->b = b[8];
        MNBroadcast_41bb00((u8 *)mp, 0xb);
        return;
    }
    mp->type = 0xb;
    mp->id = 0x49d;
    mp->from = MNGetPlayerNumber_41b2f0();
    mp->size = 0xb;
    mp->seq = g_475928;
    mp->a = a[8];
    mp->b = b[8];
    MNSendHost_41ba80((u8 *)mp, 0xb);
    Func_43a360((s8)*(s32 *)(a + 8));
}

/* FUNCTION 0x00439a30 */
void Func_439a30(void)
{
    SENDSLOT *s;
    TASK_437260 *c;
    s32 n;

    if (g_47cefc != NULL || g_47cef8 != NULL)
        Func_439ac0();
    g_47cefc = MRAllocMem_446c60(0xaa, "sendhost data");
    s = g_47cefc;
    n = 10;
    while (n--) {
        s->state = 0;
        s++;
    }
    g_47cef8 = MRAllocMem_446c60(400, "Net confirmation data");
    c = g_47cef8;
    n = 20;
    while (n--) {
        c->state = 4;
        c++;
    }
    for (n = 0; n < 4; n++)
        g_48cfa0[n] = 0;
}

/* FUNCTION 0x00439ac0 */
void Func_439ac0(void)
{
    if (g_47cef8 != NULL) {
        MRFreeMem_446e00(g_47cef8);
        g_47cef8 = NULL;
    }
    if (g_47cefc != NULL) {
        MRFreeMem_446e00(g_47cefc);
        g_47cefc = NULL;
    }
}

/* FUNCTION 0x00439b00 */
void Func_439b00(void)
{
    u8 buf[15];
    u32 i;

    buf[0] = 0xb;
    *(u32 *)&buf[1] = 0x4a1;
    buf[5] = MNGetPlayerNumber_41b2f0();
    buf[6] = 0xf;
    for (i = 0; i < g_player_count_495180; i++) {
        buf[7 + i] = ((u8 *)&g_players_498650[i])[0x148];
        buf[11 + i] = ((u8 *)&g_players_498650[i])[0x14c];
    }
    MNBroadcastGuaranteed_41bae0(buf, buf[6]);
}

/* FUNCTION 0x00439b70 */
void Func_439b70(u8 a, u8 b, u8 c)
{
    u8 buf[12];

    buf[0] = 0xb;
    *(u32 *)&buf[1] = 0x4a0;
    buf[5] = MNGetPlayerNumber_41b2f0();
    *(u16 *)&buf[7] = g_475928;
    buf[9] = a;
    buf[10] = b;
    buf[11] = c;
    buf[6] = 0xc;
    MNBroadcastGuaranteed_41bae0(buf, 0xc);
}

/* FUNCTION 0x00439bd0 */
void Func_439bd0(void)
{
    g_48d010.b[0] = 0xb;
    *(u32 *)&g_48d010.b[1] = 0x49f;
    g_48d010.b[5] = MNGetPlayerNumber_41b2f0();
    g_48d010.b[6] = 0x13;
    *(u16 *)&g_48d010.b[7] = g_475928;
    MNBroadcastGuaranteed_41bae0(g_48d010.b, 0x13);
}

/* FUNCTION 0x00439c10 */
void Func_439c10(s32 a)
{
    s32 i;

    if (MNHost_41b300() != 0) {
        g_48cfc4 = a;
        for (i = 0; i < 4; i++)
            g_48d000[i] = 5;
        g_48d000[MNGetPlayerNumber_41b2f0()] = 4;
    }
}

/* FUNCTION 0x00439c50 */
s32 Func_439c50(void)
{
    s32 r = 1;
    u32 i;
    u32 *l;
    u8 buf[8];

    if (MNHost_41b300() != 0) {
        MNFindCurrentGamePlayers_41bc10();
        l = (u32 *)MNGetPlayerList_41b4a0();
        if (l != NULL) {
            for (i = 0; i < *l; i++) {
                if (g_48d000[i] == 5) {
                    buf[0] = 0xb;
                    *(u32 *)&buf[1] = 0x4a4;
                    r = 0;
                    buf[5] = MNGetPlayerNumber_41b2f0();
                    buf[6] = 8;
                    buf[7] = g_48cfc4;
                    MNBroadcastGuaranteed_41bae0(buf, 8);
                }
            }
        }
    }
    return r;
}

/* FUNCTION 0x00439cd0 */
void Func_439cd0(u8 a)
{
    u8 buf[8];

    buf[0] = 0xb;
    *(u32 *)&buf[1] = 0x4a3;
    buf[5] = MNGetPlayerNumber_41b2f0();
    buf[6] = 8;
    buf[7] = a;
    MNSendHostGuaranteed_41bab0(buf, 8);
}

/* FUNCTION 0x00439d10 */
void Func_439d10(void)
{
    g_47592c = 0;
    g_multiplayer_494760 = 0;
    Func_439ac0();
    if (MNIsNetGameRunning_41b2d0() != 0)
        MNClose_41b5c0();
}

/* FUNCTION 0x00439d30 */
void Func_439d30(u8 a, u8 b)
{
    u8 buf[13];

    buf[0] = 0xb;
    *(u32 *)&buf[1] = 0x4a6;
    buf[5] = MNGetPlayerNumber_41b2f0();
    buf[11] = a;
    buf[12] = b;
    buf[6] = 0xd;
    MNBroadcast_41bb00(buf, 0xd);
}

/* Send a chat line. */
/* FUNCTION 0x00439d70 */
void Func_439d70(char *s)
{
    MSGTEXT m;
    char *q;
    s32 n;
    char *p;

    m.type = 0xb;
    m.id = 0x4aa;
    m.from = MNGetPlayerNumber_41b2f0();
    p = s;
    n = 0;
    m.size = 0x87;
    for (; *p; p++) {
        if (*p == ' ') {
            n = 0;
        } else if (++n > 0x12) {
            /* break words longer than 18 characters */
            for (q = p; *q; q++)
                ;
            for (q--; p != q; q--)
                *q = q[-1];
            *p = ' ';
            n = 0;
        }
    }
    strcpy(m.text, s);
    MNBroadcast_41bb00((u8 *)&m, m.size);
}

/* FUNCTION 0x00439e20 */
void Func_439e20(void *hwnd, s32 err)
{
    switch (err) {
    case 0x88770014:
    case 0x88770005:
        MessageBoxA(hwnd, "Selected network game is already in progress", "Frogger", 0);
        return;
    case 0x8877014a:
        MessageBoxA(hwnd, "Selected network game already has the maximum number of players", "Frogger", 0);
        return;
    case 0x8877003c:
    case 0x88770028:
        MessageBoxA(hwnd, "Error while creating new player", "Frogger", 0);
        return;
    case 0x887700aa:
        MessageBoxA(hwnd, "Lost connection whilst joining game", "Frogger", 0);
        return;
    }
    MessageBoxA(hwnd, "Unknown error while attempting to join network game", "Frogger", 0);
}

/* Rebuilds the player links from a network message. */

/* FUNCTION 0x00439ee0 */
void Func_439ee0(u8 *msg)
{
    MSG11 m;
    s32 b[4];
    MATRIX mat;
    PLAYER_439EE0 *p;
    PLAYER_439EE0 *q;
    s32 a[4];
    s32 c;
    s32 i;
    u32 v;

    v = *(u32 *)(msg + 0xf);
    a[0] = v & 3;
    a[1] = (v & 0xc) >> 2;
    a[2] = (v & 0x30) >> 4;
    a[3] = (v & 0xc0) >> 6;
    b[0] = (v & 0x300) >> 8;
    b[1] = (v & 0xc00) >> 10;
    b[2] = (v & 0x3000) >> 12;
    b[3] = (v & 0xc000) >> 14;
    for (i = 0; i < (s32)g_player_count_495180; i++) {
        if (!(msg[0x13] & (1 << i)))
            a[i] = -1;
        if (!(msg[0x13] & (1 << (i + 4))))
            b[i] = -1;
    }
    p = (PLAYER_439EE0 *)g_players_498650;
    for (i = 0; i < (s32)g_player_count_495180; i++) {
        c = a[i];
        if (c != -1) {
            q = &((PLAYER_439EE0 *)g_players_498650)[c];
            if (p->prev == NULL) {
                if (g_498610 != c) {
                    Func_447860(p->field_88, &mat);
                    SnapFrogToOtherFrog_40c850((u8 *)q, (u8 *)p, &mat);
                }
            } else if (p->prev->id != c && g_498610 != c) {
                p->prev->next = NULL;
                p->prev = NULL;
                Func_447860(p->field_88, &mat);
                SnapFrogToOtherFrog_40c850((u8 *)q, (u8 *)p, &mat);
            }
        } else if (p->prev != NULL) {
            p->prev->next = NULL;
            p->prev = NULL;
            /* The original reads the link it just cleared. */
            Func_43a360(p->prev->id);
        }
        c = b[i];
        if (c != -1) {
            q = &((PLAYER_439EE0 *)g_players_498650)[c];
            if (p->next == NULL) {
                if (p->id == g_498610) {
                    m.type = 0xb;
                    m.id = 0x49d;
                    m.from = MNGetPlayerNumber_41b2f0();
                    m.size = 0xb;
                    m.seq = g_475928;
                    m.a = p->id;
                    m.b = q->id;
                    MNSendHost_41ba80((u8 *)&m, 0xb);
                } else {
                    Func_447860(q->field_88, &mat);
                    SnapFrogToOtherFrog_40c850((u8 *)p, (u8 *)q, &mat);
                }
            } else if (p->next->id != c) {
                p->next->prev = NULL;
                p->next = NULL;
                Func_447860(q->field_88, &mat);
                SnapFrogToOtherFrog_40c850((u8 *)p, (u8 *)q, &mat);
            }
        } else if (p->next != NULL) {
            p->next->prev = NULL;
            p->next = NULL;
            Func_43a360(p->id);
        }
        p++;
    }
}

/* Sets an object's position and grid cell from the map entity it stands on. */
/* FUNCTION 0x0043a190 */
void Func_43a190(OBJ_43A190 *o, SRC_43A190 *src)
{
    OBJ_43A190 *p;
    SVEC_43A190 v;
    MATRIX m;
    HEIGHTS_43A190 *h;
    GRID_43A190 *g;
    HOLDER_43A190 *hd;
    s32 y;
    s32 x0;
    VEC_43A190 r;
    u16 id;
    s32 xmax;
    s32 t;
    s32 zmax;

    p = o;
    if (g_495130 == 0) {
        o->flags &= ~4;
        p->ent = NULL;
        return;
    }
    id = src->id;
    if (id != 0xea60) {
        if (o->ent == NULL || o->ent->id != id)
            p->ent = GetNextEntityWithUniqueId_42ae50(id);
        if (p->ent != NULL && (hd = p->ent->field_08) != NULL) {
            v.vx = src->field_18;
            v.vy = src->field_1a;
            v.vz = src->field_1c;
            g = g_497028[p->ent->index];
            if (g->field_00 != 0) {
                h = g->heights;
                Func_447860(hd->field_10, &m);
                Func_447400(&m, &v, &r);
                x0 = g->x0;
                xmax = (g->width << 8) + x0;
                zmax = (g->depth << 8) + g->z0;
                if (r.vx > x0 && xmax > r.vx && r.vz > g->z0 && zmax > r.vz) {
                    p->field_104 = (r.vx - x0) >> 8;
                    p->field_108 = (r.vz - g->z0) >> 8;
                    switch (h->type) {
                    case 0:
                        t = h->value;
                        break;
                    case 1:
                        t = h->cells[g->width * p->field_108 + p->field_104];
                        break;
                    default:
                        t = 0;
                        break;
                    }
                    y = t << 16;
                    p->field_f0 = r.vx << 16;
                    p->field_f4 = y;
                    p->field_f8 = r.vz << 16;
                }
            }
        }
    } else {
        p->ent = NULL;
        p->flags &= ~4;
    }
    if (p->ent != NULL)
        p->flags |= 4;
    else
        p->flags &= ~4;
}

/* FUNCTION 0x0043a360 */
void Func_43a360(s8 id)
{
    SENDSLOT *s;
    s32 n;

    if (g_47cefc != NULL) {
        s = g_47cefc;
        n = 10;
        while (n--) {
            if (s->state == 1 && s->field_0f == id)
                s->state = 0;
            s++;
        }
    }
}
/* ---- Variables ---- */
#ifndef FROGGER_PORT
s32 g_48cf9c;
s32 g_48cfa0[4];
BLOB15_437260 g_48cfb0;
PTR32(void) g_48cfc0;
s32 g_48cfc4;
s32 g_48cfd0[4];
s32 g_48cfe0;
s32 g_48cff0[4];
s32 g_48d000[4];
BLOB19_437260 g_48d010;
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u437210.h"
s32 g_47ceec = {
#include "47ceec.h"
};
s32 g_47cef0 = {
#include "47cef0.h"
};
u32 g_47cef4[1] = {
#include "47cef4.h"
};
PTR32(TASK_437260) g_47cef8 = {
#include "47cef8.h"
};
PTR32(SENDSLOT) g_47cefc = {
#include "47cefc.h"
};
s32 g_47cf00 = {
#include "47cf00.h"
};
#endif
