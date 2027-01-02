/* FROGGER.EXE, functions 0x41b020 to 0x41cc50. */
#include <stddef.h>
#include <string.h>
#include "frogger.h"

/* A COM interface pointer: methods are called through its table. */
typedef s32 (__stdcall *COMFN)(KR_ARGS);
typedef struct IFACE {
    PTR32(COMFN) vtbl;
} IFACE;

/* DirectPlay player name block (DPNAME). */
typedef struct NET_NAME {
    u32 size;
    u32 flags;
    PTR32(char) short_name;
    PTR32(char) long_name;
} NET_NAME;

typedef struct NET_GUID {
    u32 a, b, c, d;
} NET_GUID;

/* DirectPlay session description (DPSESSIONDESC2). */
typedef struct NET_SESSION_DESC {
    u32 size;
    u32 flags;
    NET_GUID instance_guid;
    NET_GUID app_guid;
    s32 max_players;
    s32 cur_players;
    s32 name;
    s32 password;
    u32 field_38[6];
} NET_SESSION_DESC;

#ifndef FROGGER_PORT   /* declared by the system headers */
void *__cdecl malloc(unsigned int size);
#endif
void __cdecl free(void *p);

extern PTR32(IFACE) g_474d38;
extern PTR32(IFACE) g_474d3c;
extern PTR32(IFACE) g_474d40;
extern s32 g_474db8;
extern s32 g_474dc4;
extern u8 g_46e400[];

/* DirectPlay lobby connection settings (DPLCONNECTION). */
typedef struct NET_CONNECTION {
    u32 size;
    u32 flags;
    PTR32(NET_SESSION_DESC) session;
    PTR32(NET_NAME) player_name;
} NET_CONNECTION;

s32 MNCreateLobbyObject_41b570(void);
s32 Func_41b540(void);
void __cdecl MNSetLocalPlayerName_41b400(char *name);
s32 MNCreatePlayer_41c400(void);
void MNGetSessionDescription_41c290(void);

#ifndef FROGGER_PORT   /* the game never calls it */
__declspec(dllimport) s32 __stdcall WideCharToMultiByte(u32 page, u32 flags, const u16 *wide, s32 wide_len,
                                                        char *out, s32 out_size, const char *unknown, s32 *used);

/* DROPPED (very likely): v3.0e's linker threw this function away, and two traces show it. The import list has an earlier use of
 * WideCharToMultiByte than any in the exe, and the text "-" stands with this file's texts, though only u43fbc0.c still uses it.
 * The game's own installer (SETUP.EXE, 0x40d625) has this function: the same call with the same text, for DirectPlay. So does
 * Microsoft's DirectPlay sample "Duel". Its place in this file and its name aren't known. */
int WideToAnsi(char *out, u16 *wide, int out_size)
{
    int length;
    s32 used;
    length = WideCharToMultiByte(0, 0, wide, -1, out, out_size, "-", &used);
    return length;
}
#endif

/* FUNCTION 0x0041b020 */
s32 Func_41b020(void)
{
    NET_CONNECTION *conn = 0;
    u32 size = 0;
    if (MNCreateLobbyObject_41b570() == 0
        && g_474d40->vtbl[0x20 / 4](g_474d40, 0, 0, &size) == 0x8877001e) {
        conn = (NET_CONNECTION *)malloc(size);
        if (g_474d40->vtbl[0x20 / 4](g_474d40, 0, conn, &size) == 0) {
            conn->session->flags = 0x44;
            conn->session->max_players = 4;
            if (g_474d40->vtbl[0x30 / 4](g_474d40, 0, 0, conn) == 0
                && g_474d40->vtbl[0xc / 4](g_474d40, 0, &g_474d38, 0) == 0
                && g_474d38->vtbl[0](g_474d38, g_46e400, &g_474d3c) == 0) {
                if (conn->flags & 2) {
                    g_474db8 = 1;
                } else {
                    g_474db8 = 0;
                }
                MNSetLocalPlayerName_41b400(conn->player_name->short_name);
                MNCreatePlayer_41c400();
                MNGetSessionDescription_41c290();
                g_474dc4 = 1;
                if (conn != 0) {
                    free(conn);
                }
                return 1;
            }
        }
    }
    Func_41b540();
    if (conn != 0) {
        free(conn);
    }
    g_474dc4 = 0;
    return 0;
}
extern PTR32(u8) g_474d68;

/* FUNCTION 0x0041b160 */
void Func_41b160(void)
{
    if (g_474db8 != 0) {
        *(u32 *)(g_474d68 + 4) |= 0x20;
        g_474d3c->vtbl[0x7c / 4](g_474d3c, g_474d68, 0);
    }
}
void __cdecl MNSendMNSystemMessage_41bb20(s32 to, u8 value);

/* FUNCTION 0x0041b190 */
void MNSignalGameStart_41b190(void)
{
    if (g_474db8 != 0) {
        MNSendMNSystemMessage_41bb20(0, 7);
    }
}
extern s32 g_474dcc;

/* FUNCTION 0x0041b1b0 */
void __cdecl MNSetGameMessageHandlerCallback_41b1b0(void *value)
{
    g_474dcc = (s32)ADDR32(value);
}
extern PTR32(void) g_474d64;

/* FUNCTION 0x0041b1c0 */
void Func_41b1c0(void)
{
    if (g_474d64 != 0) {
        free(g_474d64);
        g_474d64 = 0;
    }
}

#pragma pack(1)
/* A 5-byte network message: type byte and a player id. */
typedef struct NET_MSG5 {
    u8 type;
    s32 id;
} NET_MSG5;
#pragma pack()
extern s32 g_474dac;
extern s32 g_497098;
s32 __cdecl MNSend_41c4c0(s32 from, s32 to, s32 flags, void *data, s32 size);

s32 *MNFindCurrentGamePlayers_41bc10(void);
s32 *MNGetPlayerList_41b4a0(void);

/* FUNCTION 0x0041b1e0 */
void MNIssuePlayerNumbers_41b1e0(void)
{
    NET_MSG5 msg;
    s32 *list;
    u32 n;
    u32 size;
    s32 i;
    msg.type = 6;
    if (g_474db8 != 0) {
        MNFindCurrentGamePlayers_41bc10();
        list = MNGetPlayerList_41b4a0();
        if (list != 0) {
            n = *list;
            Func_41b1c0();
            size = n * 8 + 9;
            g_474d64 = malloc(size);
            *(u8 *)g_474d64 = 9;
            *(u32 *)((u8 *)g_474d64 + 1) = size;
            *(u32 *)((u8 *)g_474d64 + 5) = n;
            for (i = 0; n != 0; i++) {
                n--;
                *(s32 *)((u8 *)g_474d64 + n * 8 + 9) = *PTR_OF(s32 *, list[n + 1]);
                *(s32 *)((u8 *)g_474d64 + n * 8 + 0xd) = i;
                if (*PTR_OF(s32 *, list[n + 1]) == g_497098) {
                    g_474dac = i;
                } else {
                    msg.id = i;
                    MNSend_41c4c0(g_497098, *PTR_OF(s32 *, list[n + 1]), 1, &msg, 5);
                }
            }
            MNSend_41c4c0(g_497098, 0, 1, g_474d64, size);
        }
    }
}
extern s32 g_474dc0;

/* FUNCTION 0x0041b2d0 */
s32 MNIsNetGameRunning_41b2d0(void)
{
    return g_474dc0;
}
extern s32 g_474dbc;

/* FUNCTION 0x0041b2e0 */
void MNStopPoll_41b2e0(void)
{
    g_474dbc = 0;
}

/* FUNCTION 0x0041b2f0 */
s32 MNGetPlayerNumber_41b2f0(void)
{
    return g_474dac;
}

/* FUNCTION 0x0041b300 */
s32 MNHost_41b300(void)
{
    return g_474db8;
}
extern PTR32(void) g_474db0;

/* FUNCTION 0x0041b310 */
void __cdecl MNRegisterWindow_41b310(void *hwnd)
{
    g_474db0 = hwnd;
}
__declspec(dllimport) s32 __stdcall SendMessageA(void *hwnd, u32 msg, u32 wp, s32 lp);

/* FUNCTION 0x0041b320 */
void __cdecl MNPostMessage_41b320(u32 msg, u32 wp, s32 lp)
{
    SendMessageA(g_474db0, msg, wp, lp);
}
extern PTR32(char) g_474ddc;
void MNValidateLocalPlayerName_41b340(void);


__declspec(dllimport) s32 __stdcall GetComputerNameA(char *buf, u32 *size);

/* FUNCTION 0x0041b340 */
void MNValidateLocalPlayerName_41b340(void)
{
    u32 size = 199;
    char name[200];
    if (g_474ddc == 0) {
        GetComputerNameA(name, &size);
        if (g_474db8 != 0) {
            strcat(name, " (Host)");
        }
        g_474ddc = malloc(strlen(name) + 1);
        strcpy(g_474ddc, name);
    }
}
void MNDeleteLocalPlayerName_41b460(void);

/* FUNCTION 0x0041b400 */
void __cdecl MNSetLocalPlayerName_41b400(char *name)
{
    u32 len = strlen(name);
    MNDeleteLocalPlayerName_41b460();
    if (len != 0) {
        g_474ddc = malloc(len + 1);
        strcpy(g_474ddc, name);
        return;
    }
    MNValidateLocalPlayerName_41b340();
}

/* FUNCTION 0x0041b460 */
void MNDeleteLocalPlayerName_41b460(void)
{
    if (g_474ddc != 0) {
        free(g_474ddc);
    }
    g_474ddc = 0;
}
__declspec(dllimport) s32 __stdcall FreeConsole(void);
extern s32 g_474d50;
#ifndef FROGGER_PORT   /* the game never calls it */
__declspec(dllimport) s32 __stdcall AllocConsole(void);
__declspec(dllimport) s32 __stdcall GetStdHandle(s32);

/* v3.0e (very likely): the handle that 0x41b480 reads, and traces of both calls at this place (config/dropped.tsv). */
/* DROPPED, from the press build of July 21, 1997: 0x0040b040 */
void OpenDebugConsole(void)
{
    g_474d50 = 0;
    if (AllocConsole()) {
        g_474d50 = GetStdHandle(-11);
    }
}
#endif

/* FUNCTION 0x0041b480 */
void MNKillDebugConsole_41b480(void)
{
    if (g_474d50 != 0) {
        FreeConsole();
    }
}
extern PTR32(s32) g_474d54;

/* FUNCTION 0x0041b490 */
s32 *MNGetServiceProviderList_41b490(void)
{
    return g_474d54;
}
extern PTR32(s32) g_474d60;

/* FUNCTION 0x0041b4a0 */
s32 *MNGetPlayerList_41b4a0(void)
{
    return g_474d60;
}

__declspec(dllimport) void __stdcall CoUninitialize(void);

/* FUNCTION 0x0041b4b0 */
s32 Func_41b4b0(void)
{
    s32 result = 0x80004005;
    if (g_474d3c != 0) {
        result = g_474d3c->vtbl[2](g_474d3c);
        g_474d3c = 0;
    }
    CoUninitialize();
    return result;
}
__declspec(dllimport) s32 __stdcall CoInitialize(void *reserved);
__declspec(dllimport) s32 __stdcall CoCreateInstance(void *clsid, void *outer,
                                                     u32 ctx, void *iid, void *out);
extern s32 g_474dc8;
extern u8 g_46e410[];

/* FUNCTION 0x0041b4e0 */
s32 Func_41b4e0(void)
{
    s32 result;
    if (g_474d3c != 0) {
        Func_41b4b0();
    }
    CoInitialize(0);
    result = CoCreateInstance(g_46e410, 0, 1, g_46e400, &g_474d3c);
    g_474dc8 = 1;
    return result;
}
extern PTR32(s32) g_474d6c;
s32 MNClose_41b5c0(void);

/* FUNCTION 0x0041b520 */
s32 __cdecl MNInitialise_41b520(void *value)
{
    s32 result;
    MNClose_41b5c0();
    g_474d6c = (s32 *)value;
    result = Func_41b4e0();
    MNCreateLobbyObject_41b570();
    return result;
}
extern PTR32(IFACE) g_474d44;

/* FUNCTION 0x0041b540 */
s32 Func_41b540(void)
{
    s32 result;
    if (g_474d44 != 0) {
        result = g_474d44->vtbl[2](g_474d44);
        g_474d44 = 0;
    }
    return result;
}
extern u8 g_46e490[];

s32 __stdcall DirectPlayLobbyCreateA(void *guid, PTR32(IFACE) *out, void *outer, s32 a, s32 b);

/* FUNCTION 0x0041b570 */
s32 MNCreateLobbyObject_41b570(void)
{
    s32 result = 0x80004005;
    Func_41b540();
    if (g_474d44 == 0) {
        result = DirectPlayLobbyCreateA(0, &g_474d44, 0, 0, 0);
        if (result == 0) {
            g_474d44->vtbl[0](g_474d44, g_46e490, &g_474d40);
            return result;
        }
    }
    return result;
}
extern PTR32(s32) g_474d58;
extern PTR32(s32) g_474d5c;
void MNStopPolling_41cc10(void);
void __cdecl MNDeleteSessionList_41c220(PTR32(s32) *list);
void __cdecl MNDeleteServiceProviderList_41b740(PTR32(s32) *list);
extern u32 g_474da8;
void Func_41b840(void);

/* FUNCTION 0x0041b5c0 */
s32 MNClose_41b5c0(void)
{
    MNStopPolling_41cc10();
    if (g_474dc8 != 0) {
        Func_41b540();
        Func_41b4b0();
        MNKillDebugConsole_41b480();
        Func_41b840();
        MNDeleteLocalPlayerName_41b460();
        MNDeleteServiceProviderList_41b740(&g_474d54);
        MNDeleteSessionList_41c220(&g_474d58);
        MNDeleteSessionList_41c220(&g_474d5c);
        Func_41b1c0();
        g_474dc0 = 0;
        g_474dc8 = 0;
        g_474dbc = 0;
        g_474dac = -1;
        return 0;
    }
    return 0;
}

/* A counted list of (address, size, name) entries. */
typedef struct ADDR_ENTRY {
    PTR32(void) addr;
    u32 size;
    PTR32(void) name;
} ADDR_ENTRY;
typedef struct ADDR_LIST {
    u32 count;
    ADDR_ENTRY e[1];
} ADDR_LIST;
s32 __stdcall MNCallBack_41b650(void *sp, void *conn, u32 size, NET_NAME *name, u32 flags,
                          ADDR_LIST **context);

/* FUNCTION 0x0041b650 */
s32 __stdcall MNCallBack_41b650(void *sp, void *conn, u32 size, NET_NAME *name, u32 flags,
                          ADDR_LIST **context)
{
    ADDR_LIST *old = *context;
    u32 n = old->count;
    ADDR_LIST *list = (ADDR_LIST *)(malloc(n * sizeof(ADDR_ENTRY) + sizeof(ADDR_LIST)));
    memcpy(list, old, n * sizeof(ADDR_ENTRY) + 4);
    list->e[n].addr = malloc(size);
    memcpy(list->e[n].addr, conn, size);
    list->e[n].size = size;
    list->e[n].name = malloc(strlen(name->short_name) + 1);
    strcpy(list->e[n].name, name->short_name);
    list->count++;
    free(old);
    *context = list;
    return 1;
}

/* FUNCTION 0x0041b740 */
void __cdecl MNDeleteServiceProviderList_41b740(PTR32(s32) *list)
{
    s32 n;
    s32 *q;
    s32 *p = *list;
    if (p != 0) {
        n = *p;
        if (n != 0) {
            q = p + n * 3 + 1;
            do {
                q -= 3;
                n--;
                free(PTR_OF(void *, q[0]));
                free(PTR_OF(void *, q[2]));
            } while (n != 0);
        }
        free(p);
        *list = 0;
    }
}

/* FUNCTION 0x0041b790 */
s32 *MNFindServiceProviders_41b790(void)
{
    MNDeleteServiceProviderList_41b740(&g_474d54);
    g_474d54 = malloc(4);
    if (g_474d54 != 0) {
        *g_474d54 = 0;
        g_474d3c->vtbl[0x8c / 4](g_474d3c, 0, MNCallBack_41b650, &g_474d54, 0);
    }
    return g_474d54;
}
s32 __stdcall MNEnumAddressCallback_41b7e0(void *type, u32 size, void *data, void *context);

extern u8 g_46e4f0[];
extern u8 g_46e500[];
extern PTR32(void) g_4970ac;

/* FUNCTION 0x0041b7e0 */
s32 __stdcall MNEnumAddressCallback_41b7e0(void *type, u32 size, void *data, void *context)
{
    void *p;
    if (memcmp(type, g_46e4f0, 16) == 0) {
        p = data;       /* nothing reads p, but the exe has this compare */
    }
    if (memcmp(type, g_46e500, 16) == 0) {
        g_4970ac = data;
    }
    return 1;
}

/* FUNCTION 0x0041b820 */
s32 __cdecl MNInitializeConnection_41b820(s32 id)
{
    return g_474d3c->vtbl[0x98 / 4](g_474d3c, id, 0);
}
extern PTR32(void) g_474d48;

/* FUNCTION 0x0041b840 */
void Func_41b840(void)
{
    if (g_474d48 != 0) {
        free(g_474d48);
        g_474d48 = 0;
    }
}
extern s32 g_4970a8;

/* FUNCTION 0x0041b860 */
s32 __cdecl MNCreateConnectionRaw_41b860(ADDR_LIST *list, u32 index)
{
    void *addr;
    if (list->count < index) {
        return 0;
    }
    Func_41b840();
    addr = list->e[index].addr;
    if (g_474d40->vtbl[0x14 / 4](g_474d40, MNEnumAddressCallback_41b7e0, list->e[index].addr, list->e[index].size,
                                 0) != 0) {
        return 0;
    }
    g_4970a8 = 0;
    return MNInitializeConnection_41b820((s32)ADDR32(addr)) == 0;
}

/* FUNCTION 0x0041b8c0 */
void __cdecl MNCreateConnection_41b8c0(u32 index)
{
    MNCreateConnectionRaw_41b860((ADDR_LIST *)g_474d54, index);
}

/* A player entry in the enumerated player list. */
typedef struct NET_PLAYER {
    s32 id;
    u32 type;
    NET_NAME name;
    u32 flags;
} NET_PLAYER;

/* FUNCTION 0x0041b8e0 */
s32 __stdcall MNEnumPlayerCallBack_41b8e0(s32 id, u32 type, NET_NAME *name, u32 flags, NET_PLAYER ***context)
{
    NET_PLAYER **old = *context;
    s32 n = (s32)ADDR32(old[0]);
    NET_PLAYER **list = (NET_PLAYER **)malloc(n * 4 + 8);
    memcpy(list, old, n * 4 + 4);
    list[n + 1] = (NET_PLAYER *)(malloc(sizeof(NET_PLAYER)));
    list[n + 1]->name = *name;
    list[n + 1]->id = id;
    list[n + 1]->type = type;
    list[n + 1]->flags = flags;
    if (name->short_name != 0) {
        list[n + 1]->name.short_name = malloc(strlen(name->short_name) + 1);
        strcpy(list[n + 1]->name.short_name, name->short_name);
    } else {
        list[n + 1]->name.short_name = 0;
    }
    if (name->long_name != 0) {
        list[n + 1]->name.long_name = malloc(strlen(name->long_name) + 1);
        strcpy(list[n + 1]->name.long_name, name->long_name);
    } else {
        list[n + 1]->name.long_name = 0;
    }
    list[0] = PTR_OF(NET_PLAYER *, ((s32)ADDR32(list[0]) + 1));
    free(old);
    *context = list;
    return 1;
}

/* FUNCTION 0x0041ba50 */
void __cdecl MNSendClientHostID_41ba50(s32 to)
{
    NET_MSG5 msg;
    msg.id = g_497098;
    msg.type = 1;
    MNSend_41c4c0(g_497098, to, 1, &msg, 5);
}
extern s32 g_4970b0;

/* FUNCTION 0x0041ba80 */
void __cdecl MNSendHost_41ba80(void *data, s32 size)
{
    MNSend_41c4c0(g_497098, g_4970b0, 0, data, size);
}

/* FUNCTION 0x0041bab0 */
void __cdecl MNSendHostGuaranteed_41bab0(void *data, s32 size)
{
    MNSend_41c4c0(g_497098, g_4970b0, 1, data, size);
}

/* FUNCTION 0x0041bae0 */
void __cdecl MNBroadcastGuaranteed_41bae0(void *data, s32 size)
{
    MNSend_41c4c0(g_497098, 0, 1, data, size);
}

/* FUNCTION 0x0041bb00 */
void __cdecl MNBroadcast_41bb00(void *data, s32 size)
{
    MNSend_41c4c0(g_497098, 0, 0, data, size);
}

/* FUNCTION 0x0041bb20 */
void __cdecl MNSendMNSystemMessage_41bb20(s32 to, u8 value)
{
    u8 b = value;
    MNSend_41c4c0(g_497098, to, 1, &b, 1);
}

/* FUNCTION 0x0041bb50 */
void MNRemoveAllRemotePlayers_41bb50(void)
{
    MNSendMNSystemMessage_41bb20(0, 0);
}

/* FUNCTION 0x0041bb60 */
void __cdecl MNDeletePlayerList_41bb60(s32 *list)
{
    s32 n;
    PTR32(s32) *p;
    if (list != 0) {
        n = *list;
        if (n != 0) {
            p = (PTR32(s32) *)list + n + 1;
            do {
                p--;
                n--;
                if (PTR_OF(void *, (*p)[5]) != 0) {
                    free(PTR_OF(void *, (*p)[5]));
                }
                if (PTR_OF(void *, (*p)[4]) != 0) {
                    free(PTR_OF(void *, (*p)[4]));
                }
                free(*p);
            } while (n != 0);
        }
        free(list);
    }
}

/* FUNCTION 0x0041bbc0 */
s32 *__cdecl MNFindPlayers_41bbc0(void *guid, s32 flags)
{
    if (g_474d60 != 0) {
        MNDeletePlayerList_41bb60(g_474d60);
    }
    g_474d60 = malloc(4);
    *g_474d60 = 0;
    g_474d3c->vtbl[0x30 / 4](g_474d3c, guid, MNEnumPlayerCallBack_41b8e0, &g_474d60, flags);
    return g_474d60;
}

/* FUNCTION 0x0041bc10 */
s32 *MNFindCurrentGamePlayers_41bc10(void)
{
    return MNFindPlayers_41bbc0(g_474d68 + 8, 0);
}

/* FUNCTION 0x0041bc30 */
s32 __stdcall MNSessionCallBack_41bc30(NET_SESSION_DESC *desc, u32 *timeout, u32 flags, s32 ***context)
{
    s32 **old;
    s32 n;
    s32 **list;
    if (desc != 0) {
        old = *context;
        n = (s32)ADDR32(old[0]);
        list = (s32 **)malloc(n * 4 + 8);
        memcpy(list, old, n * 4 + 4);
        list[n + 1] = (s32 *)malloc(0x50);
        *(NET_SESSION_DESC *)list[n + 1] = *desc;
        if (desc->name != 0) {
            ((NET_SESSION_DESC *)list[n + 1])->name = (s32)ADDR32(malloc(strlen(PTR_OF(char *, desc->name)) + 1));
            strcpy(PTR_OF(char *, ((NET_SESSION_DESC *)list[n + 1])->name), PTR_OF(char *, desc->name));
        } else {
            ((NET_SESSION_DESC *)list[n + 1])->name = 0;
        }
        if (desc->password != 0) {
            /* The original writes through the old list's (unused) slot here. */
            ((NET_SESSION_DESC *)old[n + 1])->password = (s32)ADDR32(malloc(strlen(PTR_OF(char *, desc->password)) + 1));
            ((NET_SESSION_DESC *)list[n + 1])->password = ((NET_SESSION_DESC *)old[n + 1])->password;
            strcpy(PTR_OF(char *, ((NET_SESSION_DESC *)list[n + 1])->password), PTR_OF(char *, desc->password));
        }
        list[0] = PTR_OF(s32 *, ((s32)ADDR32(list[0]) + 1));
        free(old);
        *context = list;
        return 1;
    }
    return 0;
}

/* Session list entry i of the current (g_474d58) and saved (g_474d5c) lists. */
#define SESS_A(i) (((PTR32(NET_SESSION_DESC) *)g_474d58)[(i) + 1])
#define SESS_B(i) (((PTR32(NET_SESSION_DESC) *)g_474d5c)[(i) + 1])



/* Unused names: they keep the next functions identical. */
typedef char pad_41bd90_0[1], pad_41bd90_1[1], pad_41bd90_2[1], pad_41bd90_3[1], pad_41bd90_4[1], pad_41bd90_5[1], pad_41bd90_6[1], pad_41bd90_7[1], pad_41bd90_8[1];

/* FUNCTION 0x0041bd90 */
s32 Func_41bd90(void)
{
    u32 n;
    u32 i = 0;
    NET_SESSION_DESC *a;
    NET_SESSION_DESC *b;
    if (g_474d58 == 0 || g_474d5c == 0 || g_474d5c[0] != (n = g_474d58[0]) || n == 0) {
        return 0;
    }
    for (; n > i; i++) {
        if (SESS_B(i)->size != SESS_A(i)->size) {
            return 0;
        }
        if (SESS_B(i)->flags != SESS_A(i)->flags) {
            return 0;
        }
        if (memcmp(&SESS_A(i)->instance_guid, &SESS_B(i)->instance_guid, 16) != 0) {
            return 0;
        }
        if (memcmp(&SESS_A(i)->app_guid, &SESS_B(i)->app_guid, 16) != 0) {
            return 0;
        }
        a = SESS_A(i);
        b = SESS_B(i);
        if (a->max_players != b->max_players) {
            return 0;
        }
        if (b->cur_players != a->cur_players) {
            return 0;
        }
        if (a->name != 0 && b->name == 0) {
            return 0;
        }
        if (a->name == 0 && b->name != 0) {
            return 0;
        }
        if (a->name != 0 && b->name != 0
            && strcmp(PTR_OF(char *, a->name), PTR_OF(char *, b->name)) != 0) {
            return 0;
        }
        if (SESS_A(i)->password != 0 && SESS_B(i)->password == 0) {
            return 0;
        }
        if (SESS_A(i)->password == 0 && SESS_B(i)->password != 0) {
            return 0;
        }
        if (SESS_A(i)->password != 0 && SESS_B(i)->password != 0
            && strcmp(PTR_OF(char *, SESS_A(i)->password), PTR_OF(char *, SESS_B(i)->password)) != 0) {
            return 0;
        }
    }
    return 1;
}

/* FUNCTION 0x0041bfb0 */
void Func_41bfb0(void)
{
    NET_SESSION_DESC **copy = 0;
    u32 n;
    u32 i;
    if (g_474d58 != 0) {
        if (g_474d5c != 0) {
            MNDeleteSessionList_41c220(&g_474d5c);
        }
        n = g_474d58[0];
        copy = (NET_SESSION_DESC **)malloc(n * 4 + 4);
        memcpy(copy, g_474d58, n * 4 + 4);
        for (i = 0; i < n; i++) {
            copy[i + 1] = (NET_SESSION_DESC *)malloc(0x50);
            *copy[i + 1] = *((PTR32(NET_SESSION_DESC) *)g_474d58)[i + 1];
            if (((PTR32(NET_SESSION_DESC) *)g_474d58)[i + 1]->name != 0) {
                copy[i + 1]->name = (s32)ADDR32(malloc(strlen(PTR_OF(char *, ((PTR32(NET_SESSION_DESC) *)g_474d58)[i + 1]->name)) + 1));
                strcpy(PTR_OF(char *, copy[i + 1]->name), PTR_OF(char *, ((PTR32(NET_SESSION_DESC) *)g_474d58)[i + 1]->name));
            } else {
                copy[i + 1]->name = 0;
            }
            if (((PTR32(NET_SESSION_DESC) *)g_474d58)[i + 1]->password != 0) {
                /* As in the original: the source entry gets the new buffer too. */
                ((PTR32(NET_SESSION_DESC) *)g_474d58)[i + 1]->password
                    = (s32)ADDR32(malloc(strlen(PTR_OF(char *, ((PTR32(NET_SESSION_DESC) *)g_474d58)[i + 1]->password)) + 1));
                copy[i + 1]->password = ((PTR32(NET_SESSION_DESC) *)g_474d58)[i + 1]->password;
                strcpy(PTR_OF(char *, copy[i + 1]->password), PTR_OF(char *, ((PTR32(NET_SESSION_DESC) *)g_474d58)[i + 1]->password));
            }
        }
    }
    g_474d5c = (s32 *)copy;
}
extern s32 g_49709c;
s32 *__cdecl MNFindSessions_41c150(NET_GUID *app, s32 flags);

extern NET_GUID GUID_NULL;

/* FUNCTION 0x0041c150 */
s32 *__cdecl MNFindSessions_41c150(NET_GUID *app, s32 flags)
{
    NET_SESSION_DESC desc;
    if (g_474d58 != 0) {
        Func_41bfb0();
        MNDeleteSessionList_41c220(&g_474d58);
    }
    g_474d58 = malloc(4);
    if (g_474d58 != 0) {
        *g_474d58 = 0;
        memset(&desc, 0, sizeof(desc));
        desc.size = 0x50;
        desc.app_guid = app != 0 ? *app : GUID_NULL;
        g_49709c = g_474d3c->vtbl[0x34 / 4](g_474d3c, &desc, 1000, MNSessionCallBack_41bc30, &g_474d58, flags);
    }
    return g_474d58;
}

/* FUNCTION 0x0041c200 */
s32 *MNFindActiveSessions_41c200(void)
{
    return MNFindSessions_41c150((NET_GUID *)g_474d6c, 0x11);
}

/* FUNCTION 0x0041c220 */
void __cdecl MNDeleteSessionList_41c220(PTR32(s32) *plist)
{
    s32 n;
    s32 *list = *plist;
    PTR32(s32) *p;
    if (list != 0) {
        n = *list;
        if (n != 0) {
            p = (PTR32(s32) *)list + n + 1;
            do {
                p--;
                n--;
                if (PTR_OF(void *, (*p)[12]) != 0) {
                    free(PTR_OF(void *, (*p)[12]));
                }
                if (PTR_OF(void *, (*p)[13]) != 0) {
                    free(PTR_OF(void *, (*p)[13]));
                }
                free(*p);
            } while (n != 0);
        }
        free(list);
        *plist = 0;
    }
}

/* FUNCTION 0x0041c290 */
void MNGetSessionDescription_41c290(void)
{
    u32 size = 0;
    s32 result;
    if (g_474d68 != 0) {
        free(g_474d68);
    }
    result = g_474d3c->vtbl[0x58 / 4](g_474d3c, 0, &size);
    if (result == 0 || result == 0x8877001e) {
        g_474d68 = malloc(size);
        g_474d3c->vtbl[0x58 / 4](g_474d3c, g_474d68, &size);
    }
}

/* FUNCTION 0x0041c300 */
void MNCloseSession_41c300(void)
{
    MNStopPolling_41cc10();
    g_474d3c->vtbl[0x10 / 4](g_474d3c);
    g_474db8 = 0;
    g_474dc0 = 0;
}

/* FUNCTION 0x0041c320 */
s32 __cdecl MNOpenSession_41c320(void *desc, s32 flags)
{
    g_49709c = g_474d3c->vtbl[0x60 / 4](g_474d3c, desc, flags);
    return g_49709c == 0;
}

/* FUNCTION 0x0041c350 */
s32 __cdecl MNJoinGame_41c350(s32 index)
{
    g_474db8 = 0;
    return MNOpenSession_41c320(PTR_OF(void *, g_474d58[index + 1]), 1);
}
extern NET_SESSION_DESC g_session_desc_4970c0;

/* FUNCTION 0x0041c380 */
void __cdecl MNNewGame_41c380(s32 name, s32 max_players)
{
    memset(&g_session_desc_4970c0, 0, sizeof(g_session_desc_4970c0));
    g_session_desc_4970c0.size = 0x50;
    g_session_desc_4970c0.app_guid = *(NET_GUID *)g_474d6c;
    g_session_desc_4970c0.max_players = max_players;
    g_session_desc_4970c0.name = name;
    g_session_desc_4970c0.flags = 0x44;
    g_474db8 = 1;
    MNOpenSession_41c320(&g_session_desc_4970c0, 2);
}
s32 __cdecl MNStartPolling_41cb70(u32 rate);

/* FUNCTION 0x0041c400 */
s32 MNCreatePlayer_41c400(void)
{
    s32 id;
    NET_NAME name;
    MNValidateLocalPlayerName_41b340();
    memset(&name, 0, sizeof(name));
    name.flags = 0;
    name.short_name = g_474ddc;
    name.size = 0x10;
    if (g_474d3c->vtbl[0x18 / 4](g_474d3c, &id, &name, 0, 0, 0, 0) == 0) {
        g_497098 = id;
        MNStartPolling_41cb70(0x19);
        g_474dc0 = 1;
        return 1;
    }
    return 0;
}

/* FUNCTION 0x0041c480 */
s32 __cdecl MNReceive_41c480(s32 a, s32 b, s32 c, s32 d, s32 e)
{
    s32 result = 0x80004005;
    if (g_474d3c != 0) {
        result = g_474d3c->vtbl[100 / 4](g_474d3c, a, b, c, d, e);
    }
    return result;
}

/* FUNCTION 0x0041c4c0 */
s32 __cdecl MNSend_41c4c0(s32 from, s32 to, s32 flags, void *data, s32 size)
{
    s32 result = 0x80004005;
    if (g_474d3c != 0) {
        result = g_474d3c->vtbl[0x68 / 4](g_474d3c, from, to, flags, data, size);
    }
    return result;
}

void MNCloseSession_41c300(void);
void Func_437210(void);

/* Unused names: they keep the next functions identical. */
typedef char pad_41c500_0[1], pad_41c500_1[1], pad_41c500_2[1], pad_41c500_3[1], pad_41c500_4[1], pad_41c500_5[1], pad_41c500_6[1], pad_41c500_7[1], pad_41c500_8[1], pad_41c500_9[1], pad_41c500_10[1], pad_41c500_11[1];

/* FUNCTION 0x0041c500 */
void __cdecl MNDPlaySystemMessage_41c500(s32 *msg, s32 size, s32 from, s32 to)
{
    NET_MSG5 out;
    s32 *p;
    u32 i;
    switch (msg[0]) {
    case 3:
        MNPostMessage_41b320(0x47c, 0, 0);
        if (g_474db8 != 0) {
            MNSendClientHostID_41ba50(from);
            return;
        }
        break;
    case 5:
        if (msg[2] == g_497098 && g_474db8 == 0 && to == g_497098) {
            MNCloseSession_41c300();
        }
        MNPostMessage_41b320(0x47d, 0, 0);
        return;
    case 0x31:
        Func_437210();
        return;
    case 0x101:
        g_474db8 = 1;
        MNSendClientHostID_41ba50(0);
        if (g_474d64 != 0) {
            for (i = 0; i < *(u32 *)((u8 *)g_474d64 + 5); i++) {
                p = (s32 *)((u8 *)g_474d64 + 9) + i * 2;
                if (p[0] == g_4970b0) {
                    out.id = p[1];
                }
            }
            out.type = 10;
            MNSend_41c4c0(g_497098, 0, 1, &out, 5);
            MNPostMessage_41b320(0x483, out.id, 0);
        }
        MNPostMessage_41b320(0x480, 0, 0);
        break;
    }
}
extern s32 g_497110;
void __cdecl MNSystemMessage_41c750(void *msg, u32 size, s32 from, s32 to);

/* FUNCTION 0x0041c750 */
void __cdecl MNSystemMessage_41c750(void *msg, u32 size, s32 from, s32 to)
{
    NET_MSG5 *m = (NET_MSG5 *)msg;
    void *copy;
    s32 *list;
    switch (m->type) {
    case 0:
        MNPostMessage_41b320(0x47e, 0, 0);
        return;
    case 1:
        g_4970b0 = m->id;
        MNPostMessage_41b320(0x481, 0, 0);
        return;
    case 2:
        if (g_474db8 != 0) {
            MNBroadcast_41bb00(msg, size);
        }
        if (m->id != 0) {
            copy = malloc(size);
            memcpy(copy, msg, size);
            MNPostMessage_41b320(m->id, ADDR32(copy), 0);
            return;
        }
        break;
    case 3:
        if (g_474db8 != 0) {
            MNBroadcastGuaranteed_41bae0(msg, size);
        }
        if (m->id != 0) {
            copy = malloc(size);
            memcpy(copy, msg, size);
            MNPostMessage_41b320(m->id, ADDR32(copy), 0);
            return;
        }
        break;
    case 4:
        if (g_474db8 != 0) {
            MNBroadcast_41bb00(msg, size);
        }
        if (g_474dcc != 0) {
            PTR_OF(void (__cdecl *)(void *, u32, s32, s32), g_474dcc)(msg, size, from, to);
            return;
        }
        break;
    case 5:
        if (g_474db8 != 0) {
            MNBroadcastGuaranteed_41bae0(msg, size);
        }
        if (g_474dcc != 0) {
            PTR_OF(void (__cdecl *)(void *, u32, s32, s32), g_474dcc)(msg, size, from, to);
            return;
        }
        break;
    case 6:
        g_474dac = m->id;
        return;
    case 7:
        MNPostMessage_41b320(0x47f, 0, 0);
        list = MNGetPlayerList_41b4a0();
        if (list != 0) {
            g_497110 = *list;
            return;
        }
        break;
    case 9:
        Func_41b1c0();
        g_474d64 = malloc(m->id);
        memcpy(g_474d64, msg, m->id);
        return;
    case 10:
        MNPostMessage_41b320(0x483, m->id, 0);
        return;
    case 11:
        if (g_474dcc != 0) {
            PTR_OF(void (__cdecl *)(void *, u32, s32, s32), g_474dcc)(msg, size, from, to);
        }
        break;
    }
}

__declspec(dllimport) void *__stdcall GlobalAlloc(u32 flags, u32 size);
__declspec(dllimport) void *__stdcall GlobalLock(void *h);
__declspec(dllimport) void *__stdcall GlobalHandle(void *p);
__declspec(dllimport) s32 __stdcall GlobalUnlock(void *h);
__declspec(dllimport) void *__stdcall GlobalReAlloc(void *h, u32 size, u32 flags);

extern s32 g_474de0;
extern PTR32(void) g_474da4;

/* FUNCTION 0x0041c9a0 */
s32 MNReceiveMessages_41c9a0(void)
{
    u32 size;
    s32 from;
    s32 to;
    s32 count;
    s32 result;
    void *buf;
    if (g_474de0 == 0) {
        count = 0;
        g_474de0 = 1;
        if (g_474dc0 == 0) {
            g_474de0 = 0;
            return 0;
        }
        g_474d3c->vtbl[0x44 / 4](g_474d3c, g_497098, &count);
        if (count == 0) {
            g_474de0 = 0;
            return 1;
        }
        size = g_474da8;
        buf = g_474da4;
        for (;;) {
            from = 0;
            to = 0;
            result = MNReceive_41c480((s32)ADDR32(&from), (s32)ADDR32(&to), 1, (s32)ADDR32(buf), (s32)ADDR32(&size));
            if (result == 0x8877001e) {
                if (buf == 0) {
                    buf = GlobalLock(GlobalAlloc(0x42, size));
                    if (buf == 0) {
                        return 0x8007000e;
                    }
                    g_474da4 = buf;
                    g_474da8 = size;
                } else if (size > g_474da8) {
                    GlobalUnlock(GlobalHandle(buf));
                    buf = GlobalLock(GlobalReAlloc(GlobalHandle(buf), size, 0));
                    if (buf == 0) {
                        return 0x8007000e;
                    }
                    g_474da4 = buf;
                    g_474da8 = size;
                }
            } else if (result == 0 && (size >= 1 || size >= 4)) {
                if (from == 0) {
                    MNDPlaySystemMessage_41c500((s32 *)buf, size, from, to);
                } else {
                    MNSystemMessage_41c750(buf, size, from, to);
                }
            } else {
                g_474de0 = 0;
                return result;
            }
        }
    }
    return result;
}
void __stdcall MNTimerEvent_41cb50(u32 id, u32 msg, u32 user, u32 a, u32 b);



/* FUNCTION 0x0041cb50 */
void __stdcall MNTimerEvent_41cb50(u32 id, u32 msg, u32 user, u32 a, u32 b)
{
    if (g_474dbc != 0) {
        MNReceiveMessages_41c9a0();
    }
}

/* Multimedia timer capabilities (TIMECAPS). */
typedef struct TIMER_CAPS {
    u32 period_min;
    u32 period_max;
} TIMER_CAPS;

__declspec(dllimport) u32 __stdcall timeGetDevCaps(TIMER_CAPS *caps, u32 size);
__declspec(dllimport) u32 __stdcall timeBeginPeriod(u32 period);
__declspec(dllimport) u32 __stdcall timeSetEvent(u32 delay, u32 resolution, void *proc,
                                                 u32 user, u32 flags);

extern TIMER_CAPS g_timer_caps_4970a0;
extern u16 g_timer_period_4970b4;
extern u32 g_474db4;

/* FUNCTION 0x0041cb70 */
s32 __cdecl MNStartPolling_41cb70(u32 rate)
{
    MNStopPolling_41cc10();
    if (g_timer_period_4970b4 == 0 && timeGetDevCaps(&g_timer_caps_4970a0, 8) == 0) {
        g_timer_period_4970b4 = (u16)(g_timer_caps_4970a0.period_max < g_timer_caps_4970a0.period_min
                                          ? g_timer_caps_4970a0.period_max
                                          : g_timer_caps_4970a0.period_min);
        if (g_timer_period_4970b4 > 10) {
            return 0;
        }
    }
    if (g_timer_period_4970b4 != 0) {
        timeBeginPeriod(g_timer_period_4970b4);
        g_474db4 = timeSetEvent(1000 / rate, g_timer_period_4970b4, (void *)MNTimerEvent_41cb50, 0, 1);
    }
    g_474dbc = 1;
}
__declspec(dllimport) u32 __stdcall timeEndPeriod(u32 period);
__declspec(dllimport) u32 __stdcall timeKillEvent(u32 id);

/* FUNCTION 0x0041cc10 */
void MNStopPolling_41cc10(void)
{
    g_474dbc = 0;
    if (g_474db4 != 0) {
        timeKillEvent(g_474db4);
        timeEndPeriod(g_timer_period_4970b4);
    }
    g_474db4 = 0;

}

/* FUNCTION 0x0041cc50 */
void __cdecl Func_41cc50(void *data, s32 to, s32 size)
{
    MNSend_41c4c0(g_497098, to, 0, data, size);
}
/* ---- Variables ---- */
#ifndef FROGGER_PORT
s32 g_497098;
s32 g_49709c;
TIMER_CAPS g_timer_caps_4970a0;
s32 g_4970a8;
PTR32(void) g_4970ac;
s32 g_4970b0;
u16 g_timer_period_4970b4;
NET_SESSION_DESC g_session_desc_4970c0;
s32 g_497110;
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u41b020.h"
PTR32(IFACE) g_474d38 = {
#include "474d38.h"
};
PTR32(IFACE) g_474d3c = {
#include "474d3c.h"
};
PTR32(IFACE) g_474d40 = {
#include "474d40.h"
};
PTR32(IFACE) g_474d44 = {
#include "474d44.h"
};
PTR32(void) g_474d48 = {
#include "474d48.h"
};
u32 g_474d4c[1] = {
#include "474d4c.h"
};
s32 g_474d50 = {
#include "474d50.h"
};
PTR32(s32) g_474d54 = {
#include "474d54.h"
};
PTR32(s32) g_474d58 = {
#include "474d58.h"
};
PTR32(s32) g_474d5c = {
#include "474d5c.h"
};
PTR32(s32) g_474d60 = {
#include "474d60.h"
};
PTR32(void) g_474d64 = {
#include "474d64.h"
};
PTR32(u8) g_474d68 = {
#include "474d68.h"
};
PTR32(s32) g_474d6c = {
#include "474d6c.h"
};
u32 g_474d70[13] = {
#include "474d70.h"
};
PTR32(void) g_474da4 = {
#include "474da4.h"
};
u32 g_474da8 = {
#include "474da8.h"
};
s32 g_474dac = {
#include "474dac.h"
};
PTR32(void) g_474db0 = {
#include "474db0.h"
};
u32 g_474db4 = {
#include "474db4.h"
};
s32 g_474db8 = {
#include "474db8.h"
};
s32 g_474dbc = {
#include "474dbc.h"
};
s32 g_474dc0 = {
#include "474dc0.h"
};
s32 g_474dc4 = {
#include "474dc4.h"
};
s32 g_474dc8 = {
#include "474dc8.h"
};
s32 g_474dcc = {
#include "474dcc.h"
};
u32 g_474dd0[3] = {
#include "474dd0.h"
};
PTR32(char) g_474ddc = {
#include "474ddc.h"
};
s32 g_474de0 = {
#include "474de0.h"
};
#endif
