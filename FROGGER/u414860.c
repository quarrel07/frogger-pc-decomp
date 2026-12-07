/* FROGGER.EXE, functions 0x414860 to 0x4160b0. */
#include <stddef.h>
#include <string.h>
#include "frogger.h"

/* A pair of script words (saved position / counter). */
typedef struct SCRIPT_PAIR {
    s32 a;
    s32 b;
} SCRIPT_PAIR;

/* A running script. Commands receive (owner, script, args) and advance pc. */
typedef struct SCRIPT {
    u16 flags;
    u16 field_02;
    s16 field_04[3];
    s16 field_0a[3];
    s16 field_10[3];
    s16 field_16[3];
    s16 field_1c[3];
    s16 field_22[3];
    s16 field_28[3];
    s16 field_2e[3];
    s32 index;
    PTR32(s32) pc;
    PTR32(s32) field_3c;
    SCRIPT_PAIR cur;
    SCRIPT_PAIR saved;
    s16 field_50[3];
    u16 field_56;
    s32 field_58;
    PTR32(void) field_5c[2];
    s32 field_64[2];
    u8 field_6c[2];
    u8 field_6e[2];
    u16 field_70;
    u16 field_72;
    u16 field_74;
    u16 field_76;
    s32 field_78;
    PTR32(s32) field_7c;
    s32 regs[6];
} SCRIPT;

typedef struct SCRIPT_OWNER {
    u32 field_00;
    u32 field_04;
    PTR32(void) field_08;
    u32 field_0c;
    PTR32(void) field_10;
    u32 field_14[8];
    PTR32(void) field_34;
    u32 field_38;
    PTR32(void) field_3c[6];
    s32 field_54;
    s32 field_58;
} SCRIPT_OWNER;

typedef struct OWNER_LINK {
    u32 field_00[2];
    u32 field_08;
} OWNER_LINK;

typedef struct OWNER_OBJECT {
    u16 field_00[3];
    u16 field_06;
    u32 field_08;
    PTR32(OWNER_LINK) field_0c;
} OWNER_OBJECT;

/* A 0x2d4-byte player record. */
typedef struct PLAYER {
    u32 flags;
    u32 field_04;
    s32 camera;
    s32 field_0c;
    u8 field_10[0x78];
    PTR32(void) field_88;
    u8 field_8c[0x24];
    PTR32(void) field_b0;
    u8 field_b4[0x4c];
    s32 field_100;
    u8 field_104[0x30];
    u32 field_134;
    u8 field_138[0x18];
    PTR32(struct SPRITE) field_150;
    u8 field_154[0x160];
    PTR32(void) field_2b4;
    u8 field_2b8[0x1c];
} PLAYER;

typedef struct OWNER_POSITION {
    u32 field_00[5];
    s32 field_14;
    s32 field_18;
    s32 field_1c;
} OWNER_POSITION;

typedef struct VECTOR {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;

typedef struct OWNER_MATRIX {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} OWNER_MATRIX;

/* A 0x128-byte view record. */
typedef struct VIEW {
    u8 field_00[0xf4];
    s32 field_f4;
    u8 field_f8[0x30];
} VIEW;

/* A 0x5c-byte slot: a position and an object pointer. */
typedef struct OBJECT_SLOT {
    u8 field_00[0xc];
    s16 pos[3];
    u16 field_12;
    u32 field_14;
    PTR32(OWNER_OBJECT) object;
    u32 field_1c[16];
} OBJECT_SLOT;

typedef struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef s32 (__fastcall *SCRIPT_COMMAND)(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args);

/* An object with its own matrix at 0x18. */
typedef struct SCRIPT_BODY {
    u32 field_00[6];
    OWNER_MATRIX matrix;
} SCRIPT_BODY;

typedef void (__fastcall *SCRIPT_CALLBACK)(SCRIPT_OWNER *owner);

extern s32 g_Game_over_no_new_sound_48545c;
extern PTR32(s32) g_Scripts_47c598[];
/* Words per script command, indexed by opcode. */
extern s32 g_474918[];
extern PLAYER g_players_498650[4];
extern VIEW g_Cameras_497120[];
extern OBJECT_SLOT g_Checkpoint_data_496d70[5];
extern u32 g_Checkpoints_496d64;
extern PTR32(void) g_callbacks_47c790[];
extern u32 g_part_list_count_494764;
extern s32 g_Game_map_theme_g_495118;
extern u32 g_4747c8[]; /* holds pointers; the element type is a placeholder */

s32 MRSNDPlaySound_44c290(s32 id, s16 *pos, s32 a, s32 b);
void MRAnimEnvFlipbookSetAction_451510(void *a, s32 b);
void MRAnimEnvSingleSetAction_453e00(void *a, s32 b);
int rand(void);
void __fastcall BranchToNewScript_415f90(s32 *args, SCRIPT *script, s32 *ret);
s32 Func_446f60(u32 value);
void Func_447000(VECTOR *in, VECTOR *out);
void MRGenerateYXMatrixFromZColumn_45af60(OWNER_MATRIX *matrix);
void __fastcall FROG_FALL_409970(PLAYER *player);
void JumpFrog_405980(PLAYER *player, s32 dir, s32 c, s32 d, s32 e);
void Func_447480(void *matrix, SVECTOR *in, SVECTOR *out);
void __fastcall PlayMovingSound_40e770(SCRIPT_OWNER *owner, s32 b, s32 c, s32 d);
void __fastcall FrogKill_408c50(PLAYER *frog, s32 value, void *extra);
s32 Func_446ee0(s32 angle);
void __fastcall LiveEntityInitPop_42bdd0(SCRIPT_OWNER *owner);
void __fastcall LiveEntityStartPolyPiecePop_42be60(SCRIPT_OWNER *owner);
void __fastcall UpdateScriptCallbacks_415fd0(SCRIPT *script, SCRIPT_OWNER *owner);
s32 Func_446f00(s32 angle);
void Func_4478f0(void *matrix, OWNER_MATRIX *rot);
void Func_447170(SVECTOR *angles, OWNER_MATRIX *out);
void Func_447c70(OWNER_MATRIX *a, OWNER_MATRIX *b, void *out);
void __fastcall ResetScript_415f70(SCRIPT *script);
void __fastcall UpdateScriptInfo_415be0(SCRIPT_OWNER *owner);
void __fastcall StartScript_415f40(SCRIPT *script, s32 index, s32 *base);
s32 __fastcall ENTSCR_NO_COLLISION_command_416090(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args);
s32 __fastcall ENTSCR_COLLISION_command_4160b0(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args);

/* FUNCTION 0x00414860 */
s32 __fastcall ENTSCR_PLAY_SOUND_command_414860(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    if (g_Game_over_no_new_sound_48545c == 0)
        MRSNDPlaySound_44c290(args[0], 0, 0, 0);
    script->pc = args + 1;
    return 0;
}

/* FUNCTION 0x004148a0 */
s32 __fastcall ENTSCR_SET_ACTION_command_4148a0(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    if (owner->field_0c & 0x1000)
        MRAnimEnvFlipbookSetAction_451510(owner->field_34, args[0]);
    else
        MRAnimEnvSingleSetAction_453e00(owner->field_34, args[0]);
    script->pc = args + 1;
    return 0;
}

/* FUNCTION 0x004148e0 */
s32 __fastcall ENTSCR_WAIT_UNTIL_ACTION_FINISHED_command_4148e0(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    if (owner->field_0c & 0x1000) {
        if (((s16 *)*(PTR32(u8) *)((u8 *)owner->field_34 + 0x20))[3] - 1 <= ((s16 *)*(PTR32(u8) *)((u8 *)owner->field_34 + 0x20))[6]) {
            script->pc = args;
            return 0;
        }
    } else {
        if (((s16 *)*(PTR32(u8) *)((u8 *)owner->field_34 + 0x20))[5] - 1 <= ((s16 *)*(PTR32(u8) *)((u8 *)owner->field_34 + 0x20))[8]) {
            script->pc = args;
            return 0;
        }
    }
    return 1;
}

/* FUNCTION 0x00414930 */
s32 __fastcall ENTSCR_WAIT_UNTIL_TIMER_command_414930(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    if (args[0] == 1) {
        if (script->regs[args[1]] <= script->field_72) {
            script->pc = args + 2;
            return 0;
        }
    } else {
        if (script->field_72 >= args[1]) {
            script->pc = args + 2;
            return 0;
        }
    }
    return 1;
}

/* FUNCTION 0x00414980 */
s32 __fastcall ENTSCR_SET_TIMER_command_414980(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    if (args[0] == 1)
        script->field_72 = script->regs[args[1]];
    else
        script->field_72 = args[1];
    script->pc = args + 2;
    return 0;
}

/* FUNCTION 0x004149b0 */
s32 __fastcall ENTSCR_END_command_4149b0(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    return 2;
}

/* FUNCTION 0x004149c0 */
s32 __fastcall ENTSCR_RESTART_command_4149c0(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    script->pc = g_Scripts_47c598[script->index];
    return 0;
}

/* FUNCTION 0x004149e0 */
s32 __fastcall ENTSCR_WAIT_UNTIL_PATH_END_command_4149e0(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    /* One test per flag bit (a single 0xf0000 mask picks another register). */
    if (owner->field_08) {
        if (((OWNER_OBJECT *)owner->field_08)->field_0c->field_08 & 0x10000
            || ((OWNER_OBJECT *)owner->field_08)->field_0c->field_08 & 0x20000
            || ((OWNER_OBJECT *)owner->field_08)->field_0c->field_08 & 0x40000
            || ((OWNER_OBJECT *)owner->field_08)->field_0c->field_08 & 0x80000) {
            script->pc = args;
            return 0;
        }
    }
    return 1;
}

/* FUNCTION 0x00414a10 */
s32 __fastcall ENTSCR_DEVIATE_command_414a10(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    s32 i = args[1];

    if (i > 2) {
        i -= 3;
        if (args[0] != 1) {
            script->field_2e[i] = args[2];
            script->field_22[i] = -args[3];
            script->field_28[i] = args[4];
        } else {
            script->field_2e[i] = script->regs[args[2]];
            script->field_22[i] = -script->regs[args[3]];
            script->field_28[i] = args[4];
        }
    } else {
        if (args[0] != 1) {
            script->field_2e[i] = args[2];
            script->field_22[i] = args[3];
            script->field_28[i] = args[4];
        } else {
            script->field_2e[i] = script->regs[args[2]];
            script->field_22[i] = script->regs[args[3]];
            script->field_28[i] = args[4];
        }
    }
    script->pc = args + 5;
    return 0;
}

/* FUNCTION 0x00414ab0 */
s32 __fastcall ENTSCR_WAIT_DEVIATED_command_414ab0(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    if (script->field_28[0] == 0 && script->field_28[1] == 0 && script->field_28[2] == 0) {
        script->pc = args;
        return 0;
    }
    return 1;
}

/* FUNCTION 0x00414ae0 */
s32 __fastcall ENTSCR_PLAY_RNDSOUND_command_414ae0(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    if (g_Game_over_no_new_sound_48545c == 0 && rand() % *(s16 *)&args[1] == 1)
        MRSNDPlaySound_44c290(args[0], 0, 0, 0);
    script->pc = args + 2;
    return 0;
}

/* FUNCTION 0x00414b30 */
s32 __fastcall ENTSCR_SETLOOP_command_414b30(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    script->cur.a = (s32)ADDR32(args);
    script->pc = args;
    while (*args != 12)
        args += g_474918[*args];
    script->cur.b = (s32)ADDR32((args + 1));
    return 0;
}

/* FUNCTION 0x00414b60 */
s32 __fastcall ENTSCR_ENDLOOP_command_414b60(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    script->pc = PTR_OF(s32 *, script->cur.a);
    return 1;
}

/* FUNCTION 0x00414b70 */
s32 __fastcall ENTSCR_BREAKLOOP_IF_TIMER_command_414b70(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    s32 value;

    if (args[0] == 1)
        value = script->regs[args[1]];
    else
        value = args[1];
    if (script->field_72 < value) {
        script->pc = args + 2;
        return 0;
    }
    script->pc = PTR_OF(s32 *, script->cur.b);
    script->cur.a = 0;
    script->cur.b = 0;
    return 0;
}

/* FUNCTION 0x00414bc0 */
s32 __fastcall ENTSCR_SCRIPT_IF_command_414bc0(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    switch (args[1]) {
    case 0:
        if (owner->field_0c & 0x3c0) {
            BranchToNewScript_415f90(args, script, args);
            return 0;
        }
        break;
    case 1:
        if (!(owner->field_0c & 0x3c0)) {
            BranchToNewScript_415f90(args, script, args);
            return 0;
        }
        break;
    case 2:
        if (script->field_28[0] == 0 && script->field_28[1] == 0 && script->field_28[2] == 0) {
            BranchToNewScript_415f90(args, script, args);
            return 0;
        }
        break;
    case 3:
        if (script->field_10[0] == 0 && script->field_10[1] == 0 && script->field_10[2] == 0) {
            BranchToNewScript_415f90(args, script, args);
            return 0;
        }
        break;
    case 4:
        if (owner->field_0c & 0x3c) {
            BranchToNewScript_415f90(args, script, args);
            return 0;
        }
        break;
    case 5:
        if (!(owner->field_0c & 0x3c)) {
            BranchToNewScript_415f90(args, script, args);
            return 0;
        }
        break;
    case 6:
        if (rand() % args[3] == 1) {
            BranchToNewScript_415f90(args, script, args);
            return 0;
        }
        break;
    case 7:
        break;
    case 8:
        if (((OWNER_OBJECT *)owner->field_08)->field_0c->field_08 & 0xf0000) {
            BranchToNewScript_415f90(args, script, args);
            return 0;
        }
        break;
    case 9:
        BranchToNewScript_415f90(args, script, args);
        return 0;
    }
    script->pc = args + 4;
    return 0;
}

/* FUNCTION 0x00414d40 */
s32 __fastcall ENTSCR_PAUSE_ENTITY_ON_PATH_command_414d40(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    ((OWNER_OBJECT *)owner->field_08)->field_0c->field_08 &= ~1;
    script->pc = args;
    return 0;
}

/* FUNCTION 0x00414d60 */
s32 __fastcall ENTSCR_UNPAUSE_ENTITY_ON_PATH_command_414d60(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    ((OWNER_OBJECT *)owner->field_08)->field_0c->field_08 |= 1;
    script->pc = args;
    return 0;
}

/* FUNCTION 0x00414d80 */
s32 __fastcall ENTSCR_ROTATE_command_414d80(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    script->field_16[args[0]] = args[1];
    script->field_0a[args[0]] = args[2];
    script->field_10[args[0]] = args[3];
    script->pc = args + 4;
    return 0;
}

/* FUNCTION 0x00414dc0 */
s32 __fastcall ENTSCR_WAIT_UNTIL_ROTATED_command_414dc0(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    if (script->field_10[0] == 0 && script->field_10[1] == 0 && script->field_10[2] == 0) {
        script->pc = args;
        return 0;
    }
    return 1;
}

/* FUNCTION 0x00414df0 */
s32 __fastcall ENTSCR_HOME_IN_ON_FROG_command_414df0(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    VECTOR d;
    VECTOR dir;
    s32 dist;

    if (g_players_498650[0].field_04 != 2 && g_players_498650[0].field_04 != 4
        && g_players_498650[0].field_04 != 0x108) {
        d.vx = ((OWNER_POSITION *)g_players_498650[0].field_88)->field_14 - ((OWNER_POSITION *)owner->field_10)->field_14;
        d.vy = ((OWNER_POSITION *)g_players_498650[0].field_88)->field_18 - ((OWNER_POSITION *)owner->field_10)->field_18;
        d.vz = ((OWNER_POSITION *)g_players_498650[0].field_88)->field_1c - ((OWNER_POSITION *)owner->field_10)->field_1c;
        dist = Func_446f60(d.vy * d.vy + d.vz * d.vz + d.vx * d.vx);
        if ((args[0] == 1 && Func_446f60(d.vy * d.vy + d.vz * d.vz + d.vx * d.vx) < script->regs[args[2]])
            || dist < args[2]) {
            if (dist > 4) {
                Func_447000(&d, &dir);
                ((OWNER_MATRIX *)owner->field_10)->m[0][2] = dir.vx;
                ((OWNER_MATRIX *)owner->field_10)->m[1][2] = dir.vy;
                ((OWNER_MATRIX *)owner->field_10)->m[2][2] = dir.vz;
                MRGenerateYXMatrixFromZColumn_45af60(owner->field_10);
                if (args[0] == 1) {
                    ((OWNER_MATRIX *)owner->field_10)->t[0] += (script->regs[args[1]] >> 8) * ((OWNER_MATRIX *)owner->field_10)->m[0][2] >> 12;
                    ((OWNER_MATRIX *)owner->field_10)->t[1] += (script->regs[args[1]] >> 8) * ((OWNER_MATRIX *)owner->field_10)->m[1][2] >> 12;
                    ((OWNER_MATRIX *)owner->field_10)->t[2] += (script->regs[args[1]] >> 8) * ((OWNER_MATRIX *)owner->field_10)->m[2][2] >> 12;
                } else {
                    ((OWNER_MATRIX *)owner->field_10)->t[0] += ((OWNER_MATRIX *)owner->field_10)->m[0][2] * (args[1] >> 8) >> 12;
                    ((OWNER_MATRIX *)owner->field_10)->t[1] += ((OWNER_MATRIX *)owner->field_10)->m[1][2] * (args[1] >> 8) >> 12;
                    ((OWNER_MATRIX *)owner->field_10)->t[2] += ((OWNER_MATRIX *)owner->field_10)->m[2][2] * (args[1] >> 8) >> 12;
                }
            } else {
                ((OWNER_POSITION *)owner->field_10)->field_14 = ((OWNER_POSITION *)g_players_498650[0].field_88)->field_14;
                ((OWNER_POSITION *)owner->field_10)->field_18 = ((OWNER_POSITION *)g_players_498650[0].field_88)->field_18 + 10;
                ((OWNER_POSITION *)owner->field_10)->field_1c = ((OWNER_POSITION *)g_players_498650[0].field_88)->field_1c;
            }
        }
    }
    script->pc = args + 3;
    return 0;
}

/* FUNCTION 0x00415010 */
s32 __fastcall ENTSCR_EJECT_FROG_command_415010(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    s32 a;
    s32 b;
    u16 i;

    if (args[0] == 1) {
        a = script->regs[args[1]];
        b = script->regs[args[2]];
    } else {
        a = args[1];
        b = args[2];
    }
    for (i = 0; i < 4; i++) {
        if (owner->field_0c & (4 << i)) {
            PLAYER *player = &g_players_498650[i];
            VIEW *view = &g_Cameras_497120[player->camera];

            if (b == 0)
                FROG_FALL_409970(player);
            else if (player->flags & 4)
                JumpFrog_405980(player, (player->field_0c - player->field_100) & 3, 2, a, b);
            else
                JumpFrog_405980(player, (player->field_0c - view->field_f4) & 3, 2, a, b);
        }
    }
    script->pc = args + 3;
    return 0;
}

/* FUNCTION 0x00415100 */
s32 __fastcall ENTSCR_RETURN_GOSUB_IF_command_415100(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    switch (args[0]) {
    case 0:
        if (owner->field_0c & 0x3c0)
            return 2;
        break;
    case 1:
        if (!(owner->field_0c & 0x3c0))
            return 2;
        break;
    case 2:
        if (script->field_28[0] == 0 && script->field_28[1] == 0 && script->field_28[2] == 0)
            return 2;
        break;
    case 3:
        if (script->field_10[0] == 0 && script->field_10[1] == 0 && script->field_10[2] == 0)
            return 2;
        break;
    case 4:
        if (owner->field_0c & 0x3c)
            return 2;
        break;
    case 5:
        if (!(owner->field_0c & 0x3c))
            return 2;
        break;
    case 6:
        if (rand() % args[3] == 1)
            return 2;
        break;
    case 7:
    case 8:
        break;
    case 9:
        return 2;
    }
    script->pc = args + 1;
    return 0;
}

/* FUNCTION 0x00415210 */
s32 __fastcall ENTSCR_CHOOSE_RND_CHECKPOINT_command_415210(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    s16 tries = 0;
    s16 i;

    if (rand() % 5 < 2) {
        i = rand() % 5;
        do {
            if (!(g_Checkpoints_496d64 & (1 << i))) {
                g_Checkpoint_data_496d70[i].object->field_06 |= 8;
                if (g_Checkpoint_data_496d70[i].object->field_06 != 0) {
                    *(u32 *)&script->field_50[0] = *(u32 *)&g_Checkpoint_data_496d70[i].pos[0];
                    script->field_50[2] = g_Checkpoint_data_496d70[i].pos[2];
                    script->field_58 = i;
                    goto done;
                }
            }
            i++;
            if (i >= 5) {
                i = 0;
                tries++;
            }
        } while (tries <= 1);
    script->field_50[1] = -20000;
    script->field_50[0] = 0;
    script->field_50[2] = 0;
    } else {
    script->field_50[1] = -20000;
    script->field_50[0] = 0;
    script->field_50[2] = 0;
    }
done:
    script->pc = args;
    return 0;
}

/* FUNCTION 0x004152e0 */
s32 __fastcall ENTSCR_APPEAR_ENTITY_command_4152e0(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    ((OWNER_POSITION *)owner->field_10)->field_14 = script->field_50[0];
    ((OWNER_POSITION *)owner->field_10)->field_18 = script->field_50[1];
    ((OWNER_POSITION *)owner->field_10)->field_1c = script->field_50[2];
    ((OWNER_OBJECT *)owner->field_08)->field_06 &= ~1;
    ((OWNER_OBJECT *)owner->field_08)->field_06 &= ~8;
    script->pc = args;
    return 0;
}

/* FUNCTION 0x00415320 */
s32 __fastcall ENTSCR_DISAPPEAR_ENTITY_command_415320(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    ((OWNER_OBJECT *)owner->field_08)->field_06 |= 1;
    ((OWNER_OBJECT *)owner->field_08)->field_06 |= 8;
    script->pc = args;
    return 0;
}

/* FUNCTION 0x00415340 */
s32 __fastcall ENTSCR_START_SCRIPT_command_415340(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    script->index = args[0];
    script->pc = g_Scripts_47c598[args[0]];
    script->pc = args + 1;
    return 0;
}

/* FUNCTION 0x00415370 */
s32 __fastcall ENTSCR_AWARD_FROG_POINTS_command_415370(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    script->pc = args + 1;
    return 0;
}

/* FUNCTION 0x00415380 */
s32 __fastcall ENTSCR_AWARD_FROG_LIVES_command_415380(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    script->pc = args + 1;
    return 0;
}

/* FUNCTION 0x00415390 */
s32 __fastcall ENTSCR_AWARD_FROG_TIME_command_415390(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    script->pc = args + 1;
    return 0;
}

/* FUNCTION 0x004153a0 */
s32 __fastcall ENTSCR_STOP_ROTATE_command_4153a0(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    script->field_10[0] = 0;
    script->field_10[1] = 0;
    script->field_10[2] = 0;
    script->pc = args;
    return 0;
}

/* FUNCTION 0x004153c0 */
s32 __fastcall ENTSCR_STOP_DEVIATE_command_4153c0(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    script->field_28[0] = 0;
    script->field_28[1] = 0;
    script->field_28[2] = 0;
    script->pc = args;
    return 0;
}

/* FUNCTION 0x004153e0 */
s32 __fastcall ENTSCR_CLEAR_DEVIATE_command_4153e0(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    script->field_22[0] = 0;
    script->field_22[1] = 0;
    script->field_22[2] = 0;
    script->field_2e[0] = 0;
    script->field_2e[1] = 0;
    script->field_2e[2] = 0;
    script->field_1c[0] = 0;
    script->field_1c[1] = 0;
    script->field_1c[2] = 0;
    script->field_28[0] = 0;
    script->field_28[1] = 0;
    script->field_28[2] = 0;
    script->pc = args;
    return 0;
}

/* FUNCTION 0x00415420 */
s32 __fastcall ENTSCR_PREPARE_REGISTERS_command_415420(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    s32 i;

    script->field_74 = args[0];
    script->field_7c = PTR_OF(s32 *, (script->field_78 + script->field_74));
    for (i = 0; i < args[1]; i++)
        script->regs[i] = script->field_7c[i];
    script->pc = args + 2;
    return 0;
}

/* FUNCTION 0x00415470 */
s32 __fastcall ENTSCR_RETURN_DEVIATE_command_415470(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    u16 axis = *(u16 *)(args + 1);

    (void)owner; /* keeps args out of ECX, as in the original */
    if (args[0] == 1) {
        if (axis > 3) {
            axis -= 3;
            script->field_2e[axis] = 0;
            script->field_22[axis] = -script->regs[args[2]];
            script->field_28[axis] = -1;
        } else {
            script->field_2e[axis] = 0;
            script->field_22[axis] = script->regs[args[2]];
            script->field_28[axis] = -1;
        }
    } else {
        if (axis > 2) {
            axis -= 3;
            script->field_2e[axis] = 0;
            script->field_22[axis] = -args[2];
            script->field_28[axis] = -1;
        } else {
            script->field_2e[axis] = 0;
            script->field_22[axis] = args[2];
            script->field_28[axis] = -1;
        }
    }
    script->pc = args + 3;
    return 0;
}

/* FUNCTION 0x00415520 */
s32 __fastcall ENTSCR_REGISTER_CALLBACK_command_415520(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    script->field_5c[args[0]] = g_callbacks_47c790[args[1]];
    script->field_64[args[0]] = args[2];
    script->field_6c[args[0]] = args[3];
    script->field_6e[args[0]] = 2;
    script->pc = args + 4;
    return 0;
}

/* FUNCTION 0x00415560 */
s32 __fastcall ENTSCR_SET_ENTITY_TYPE_command_415560(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    script->field_70 = args[0];
    script->pc = args + 1;
    return 0;
}

/* FUNCTION 0x00415580 */
s32 __fastcall ENTSCR_PLAY_SOUND_DISTANCE_command_415580(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    SVECTOR v;
    volatile s32 best = 9999999;
    u16 i;
    s16 dy;
    s16 dx;
    s16 dz;
    u32 d;

    i = 0;
    do {
        PLAYER *player = &g_players_498650[i++];

        if (player->flags & 1) {
            switch (args[3]) {
            case 0:
                v.vy = 0;
                v.vz = 0;
                v.vx = args[4];
                break;
            case 1:
                v.vx = 0;
                v.vz = 0;
                v.vy = args[4];
                break;
            case 2:
                v.vx = 0;
                v.vy = 0;
                v.vz = args[4];
                break;
            }
            Func_447480(owner->field_10, &v, &v);
            v.vx += ((OWNER_POSITION *)owner->field_10)->field_14;
            v.vy += ((OWNER_POSITION *)owner->field_10)->field_18;
            v.vz += ((OWNER_POSITION *)owner->field_10)->field_1c;
            dx = ((OWNER_POSITION *)player->field_88)->field_14 - v.vx;
            dy = ((OWNER_POSITION *)player->field_88)->field_18 - v.vy;
            dz = ((OWNER_POSITION *)player->field_88)->field_1c - v.vz;
            d = dy * dy + dz * dz + dx * dx;
            if (Func_446f60(d) <= best)
                best = Func_446f60(d);
        }
    } while (i < 4);
    if (g_Game_over_no_new_sound_48545c == 0) {
        if (args[0] == 1) {
            if (script->regs[args[1]] < Func_446f60(best))
                MRSNDPlaySound_44c290(script->regs[args[2]], 0, 0, 0);
        } else {
            Func_446f60(best);
            if (Func_446f60(best) < args[1])
                MRSNDPlaySound_44c290(args[2], 0, 0, 0);
        }
    }
    script->pc = args + 5;
    return 0;
}

/* FUNCTION 0x00415740 */
s32 __fastcall ENTSCR_PLAY_MOVING_SOUND_command_415740(SCRIPT_OWNER *owner, SCRIPT *script, s16 *args)
{
    s32 c;
    s32 d;

    if (*(s32 *)(args + 2) == 1) {
        c = script->regs[*(s32 *)(args + 4)];
        d = script->regs[*(s32 *)(args + 6)];
    } else {
        c = *(s32 *)(args + 4);
        d = *(s32 *)(args + 6);
    }
    if (owner->field_54 == 0)
        PlayMovingSound_40e770(owner, args[0], c, d);
    script->pc = (s32 *)(args + 8);
    return 0;
}

/* Parts, effects and sounds: used by the commands below. */
typedef struct MODEL_PART {
    u8 field_00[0x10];
    u8 r;
    u8 g;
    u8 b;
    u8 field_13;
    u8 field_14;
    u8 field_15;
    u8 field_16;
    u8 field_17[7];
    u16 field_1e;
} MODEL_PART;

typedef struct MODEL_GROUP {
    u8 field_00[0x10];
    u16 count;
    u16 field_12;
    PTR32(PTR32(MODEL_PART)) parts;
} MODEL_GROUP;

typedef struct EFFECT_PART {
    u32 field_00[3];
    u16 field_0c;
    s16 field_0e;
} EFFECT_PART;

typedef struct EFFECT {
    u32 field_00[4];
    u32 field_10;
    s16 field_14;
    u16 field_16;
    u32 field_18[5];
    PTR32(EFFECT_PART) field_2c;
} EFFECT;

typedef struct SOUND_VOICE {
    u32 field_00[9];
    s32 handle;
} SOUND_VOICE;

EFFECT *MRCreate3DSprite_4540a0(void *matrix, s32 flags, void *data);
void GameAddObjectToViewports_430fb0(EFFECT *effect);
void MRSNDPitchBend_44c5d0(s32 handle, s32 value);

/* FUNCTION 0x00415790 */
s32 __fastcall ENTSCR_STOP_command_415790(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    return 1;
}

/* FUNCTION 0x004157a0 */
s32 __fastcall ENTSCR_MUTATE_MESH_COLOR_command_4157a0(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    s32 b;
    s32 g;
    MODEL_PART *part;
    s32 depth;
    s32 r;
    u32 n;
    u32 i;
    PTR32(MODEL_PART) *parts;

    if (!(((OWNER_OBJECT *)owner->field_08)->field_06 & 2)) {
        depth = ((OWNER_POSITION *)owner->field_10)->field_18;
        if (depth >= 0)
            depth = 0;
        r = (-(depth << 4) >> 9) + 0x10;
        g = (-(depth << 5) >> 9) + 0x40;
        b = (-(depth << 5) >> 9) + 0x60;
        if (owner->field_0c & 2) {
            for (i = 0; i < g_part_list_count_494764; i++) {
                part = owner->field_3c[i];
                if (part) {
                    parts = ((MODEL_GROUP *)part)->parts;
                    n = ((MODEL_GROUP *)part)->count;
                    while (n--) {
                        part = *parts;
                        part->field_1e |= 3;
                        part->field_14 = 0x40;
                        part->field_15 = 0x80;
                        part->field_16 = 0xc0;
                        part->r = r;
                        part->g = g;
                        part->b = b;
                        parts++;
                    }
                }
            }
        } else {
            for (i = 0; i < g_part_list_count_494764; i++) {
                part = owner->field_3c[i];
                if (part) {
                    part->field_1e |= 3;
                    part->field_14 = 0x40;
                    part->field_15 = 0x80;
                    part->field_16 = 0xc0;
                    part->r = r;
                    part->g = g;
                    part->b = b;
                }
            }
        }
    }
    script->pc = args;
    return 0;
}

/* FUNCTION 0x004158d0 */
s32 __fastcall ENTSCR_NO_COLL_CHECKPOINT_command_4158d0(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    OWNER_OBJECT *object = g_Checkpoint_data_496d70[script->field_58].object;

    if (object)
        object->field_06 |= 8;
    script->pc = args;
    return 0;
}

/* FUNCTION 0x00415900 */
s32 __fastcall ENTSCR_KILL_SAFE_FROG_command_415900(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    s32 i;

    if (owner->field_0c & 0x3c) {
        for (i = 0; i < 4; i++) {
            if (owner->field_0c & (4 << i)) {
                FrogKill_408c50(&g_players_498650[i], args[0], 0);
                if (args[1] != 0)
                    MRSNDPlaySound_44c290(args[1], 0, 0, 0);
            }
        }
    }
    script->pc = args + 2;
    return 0;
}

/* FUNCTION 0x00415980 */
s32 __fastcall ENTSCR_COLL_CHECKPOINT_command_415980(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        if (g_Checkpoint_data_496d70[i].object)
            g_Checkpoint_data_496d70[i].object->field_06 &= ~8;
    }
    script->pc = args;
    return 0;
}

/* FUNCTION 0x004159b0 */
s32 __fastcall ENTSCR_CHANGE_ENTITY_ANIM_command_4159b0(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    if ((owner->field_0c & 2) && !(((OWNER_OBJECT *)owner->field_08)->field_06 & 2)) {
        if (owner->field_0c & 0x1000)
            MRAnimEnvFlipbookSetAction_451510(owner->field_34, args[0]);
        else
            MRAnimEnvSingleSetAction_453e00(owner->field_34, args[0]);
    }
    script->pc = args + 1;
    return 0;
}

/* FUNCTION 0x00415a00 */
s32 __fastcall ENTSCR_CREATE_3D_SPRITE_command_415a00(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    EFFECT *effect;
    SVECTOR pos;
    s32 n;

    if (g_Game_map_theme_g_495118 != 5) {
        effect = MRCreate3DSprite_4540a0(owner->field_10, 0x80, (u8 *)g_4747c8);
        effect->field_2c->field_0c |= 0x1000;
        effect->field_2c->field_0e = -0x10;
        GameAddObjectToViewports_430fb0(effect);
    } else {
        n = ((OWNER_OBJECT *)owner->field_08)->field_00[2];
        pos.vx = 0;
        pos.vy = -0x40;
        pos.vz = (0x13 - n) << 7;
        n -= 0x12;
        while (n--) {
            effect = MRCreate3DSprite_4540a0(owner->field_10, 0x80, (u8 *)g_4747c8);
            effect->field_2c->field_0c |= 0x1000;
            effect->field_2c->field_0e = -0x10;
            effect->field_10 = *(u32 *)&pos.vx;
            effect->field_14 = pos.vz;
            pos.vz += 0x100;
            GameAddObjectToViewports_430fb0(effect);
        }
    }
    script->pc = args + 1;
    return 0;
}

/* FUNCTION 0x00415af0 */
s32 __fastcall ENTSCR_PITCH_BEND_MOVING_SOUND_command_415af0(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    s32 low;
    s32 high;
    s32 scale;
    s32 value;
    s32 handle;
    s32 shift;

    if (args[0] == 1) {
        low = script->regs[args[1]];
        high = script->regs[args[2]];
        scale = script->regs[args[3]];
        shift = script->regs[args[4]];
        value = script->regs[args[4]];
    } else {
        low = args[1];
        high = args[2];
        scale = args[3];
        shift = args[4];
        value = args[5];
    }
    if (owner->field_54 != 0 && (PTR_OF(SOUND_VOICE *, owner->field_54))->handle != -1) {
        handle = (PTR_OF(SOUND_VOICE *, owner->field_54))->handle;
        value -= Func_446ee0(script->field_72 << scale) >> shift;
        if (value < low)
            value = low;
        else if (value > high)
            value = high;
        MRSNDPitchBend_44c5d0(handle, value);
    }
    script->pc = args + 6;
    return 0;
}

/* FUNCTION 0x00415bb0 */
s32 __fastcall ENTSCR_POP_command_415bb0(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    if (owner->field_58 == 0) {
        LiveEntityInitPop_42bdd0(owner);
        LiveEntityStartPolyPiecePop_42be60(owner);
    }
    script->pc = args;
    return 0;
}

/* The command table, and the matrices that the script runner works with. */
#ifdef FROGGER_PORT   /* 4-byte addresses in the exe's data */
extern FP<s32 (SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)> g_Script_commands_474850[];
#else
extern SCRIPT_COMMAND g_Script_commands_474850[];
#endif
extern OWNER_MATRIX g_4ab6c0;
extern OWNER_MATRIX g_MRRot_matrix_X_e_4ab6a0;
extern OWNER_MATRIX g_4ab6e0;

/* Runs one frame of an owner's script: commands, then movement and turning. */
/* FUNCTION 0x00415be0 */
void __fastcall UpdateScriptInfo_415be0(SCRIPT_OWNER *owner)
{
    SCRIPT_BODY *body = owner->field_08;
    SCRIPT *script = owner->field_3c[5];
    s32 result;
    s32 i;
    OWNER_MATRIX *bm;
    s32 c;
    s32 s;
    SVECTOR angles;
    OWNER_MATRIX m;

    if (!(script->flags & 1))
        return;
    do {
        result = g_Script_commands_474850[*script->pc](owner, script, script->pc + 1);
    } while (result == 0);
    for (i = 0; i < 3; i++) {
        if (script->field_28[i]) {
            if (script->field_28[i] < 0) {
                if (script->field_22[i] > 0) {
                    script->field_1c[i] += script->field_22[i] >> 8;
                    if (script->field_1c[i] >= script->field_2e[i]) {
                        script->field_1c[i] = script->field_2e[i];
                        script->field_22[i] = 0;
                        script->field_28[i] = 0;
                    }
                } else if (script->field_22[i] < 0) {
                    script->field_1c[i] += script->field_22[i] >> 8;
                    if (script->field_1c[i] <= script->field_2e[i]) {
                        script->field_1c[i] = script->field_2e[i];
                        script->field_22[i] = 0;
                        script->field_28[i] = 0;
                    }
                }
            } else {
                script->field_1c[i] += script->field_22[i] >> 8;
                if (--script->field_28[i] == 0)
                    script->field_22[i] = 0;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        if (script->field_10[i]) {
            if (script->field_10[i] < 0) {
                if (script->field_0a[i] > 0) {
                    script->field_04[i] += script->field_0a[i];
                    if (script->field_04[i] >= script->field_16[i]) {
                        script->field_04[i] = script->field_16[i] & 0xfff;
                        script->field_0a[i] = 0;
                        script->field_10[i] = 0;
                    }
                } else if (script->field_0a[i] < 0) {
                    script->field_04[i] += script->field_0a[i];
                    if (script->field_04[i] <= script->field_16[i]) {
                        script->field_04[i] = script->field_16[i] & 0xfff;
                        script->field_0a[i] = 0;
                        script->field_10[i] = 0;
                    }
                }
            } else {
                script->field_04[i] += script->field_0a[i];
                script->field_04[i] &= 0xfff;
                if (--script->field_10[i] == 0)
                    script->field_0a[i] = 0;
            }
        }
    }
    if (script->field_70 == 0) {
        if (script->field_04[0]) {
            c = Func_446f00(script->field_04[0]);
            s = Func_446ee0(script->field_04[0]);
            g_MRRot_matrix_X_e_4ab6a0.m[1][1] = c;
            g_MRRot_matrix_X_e_4ab6a0.m[1][2] = -s;
            g_MRRot_matrix_X_e_4ab6a0.m[2][1] = s;
            g_MRRot_matrix_X_e_4ab6a0.m[2][2] = c;
            Func_4478f0(owner->field_10, &g_MRRot_matrix_X_e_4ab6a0);
        }
        if (script->field_04[1]) {
            c = Func_446f00(script->field_04[1]);
            s = Func_446ee0(script->field_04[1]);
            g_4ab6e0.m[0][0] = c;
            g_4ab6e0.m[0][2] = s;
            g_4ab6e0.m[2][0] = -s;
            g_4ab6e0.m[2][2] = c;
            Func_4478f0(owner->field_10, &g_4ab6e0);
        }
        if (script->field_04[2]) {
            c = Func_446f00(script->field_04[2]);
            s = Func_446ee0(script->field_04[2]);
            g_4ab6c0.m[0][0] = c;
            g_4ab6c0.m[0][1] = -s;
            g_4ab6c0.m[1][0] = s;
            g_4ab6c0.m[1][1] = c;
            Func_4478f0(owner->field_10, &g_4ab6c0);
        }
    } else if (script->field_04[0] || script->field_04[1] || script->field_04[2]) {
        bm = &body->matrix;
        angles.vx = script->field_04[0];
        angles.vy = script->field_04[1];
        angles.vz = script->field_04[2];
        Func_447170(&angles, &m);
        Func_447c70(&m, bm, owner->field_10);
    }
    if (script->field_70 == 0) {
        ((OWNER_MATRIX *)owner->field_10)->t[0] += script->field_1c[0];
        ((OWNER_MATRIX *)owner->field_10)->t[1] += script->field_1c[1];
        ((OWNER_MATRIX *)owner->field_10)->t[2] += script->field_1c[2];
    } else {
        bm = &body->matrix;
        ((OWNER_MATRIX *)owner->field_10)->t[0] = bm->t[0] + script->field_1c[0];
        ((OWNER_MATRIX *)owner->field_10)->t[1] = bm->t[1] + script->field_1c[1];
        ((OWNER_MATRIX *)owner->field_10)->t[2] = bm->t[2] + script->field_1c[2];
    }
    UpdateScriptCallbacks_415fd0(script, owner);
    script->field_72++;
    switch (result) {
    case 2:
        if (script->flags & 2) {
            script->pc = script->field_3c;
            script->cur.a = script->saved.a;
            script->cur.b = script->saved.b;
            script->flags &= ~2;
        } else {
            script->flags = 0;
        }
        break;
    }
}

/* FUNCTION 0x00415f40 */
void __fastcall StartScript_415f40(SCRIPT *script, s32 index, s32 *base)
{
    ResetScript_415f70(script);
    script->flags = 1;
    script->index = index;
    script->pc = g_Scripts_47c598[index];
    script->field_78 = base[2] + 0x18;
}

/* FUNCTION 0x00415f70 */
void __fastcall ResetScript_415f70(SCRIPT *script)
{
    memset(script, 0, sizeof(SCRIPT));
    script->field_70 = 0;
}

/* FUNCTION 0x00415f90 */
void __fastcall BranchToNewScript_415f90(s32 *args, SCRIPT *script, s32 *ret)
{
    if (args[0] == 1) {
        script->field_3c = ret + 4;
        script->saved.a = script->cur.a;
        script->saved.b = script->cur.b;
        script->flags |= 2;
    }
    script->pc = g_Scripts_47c598[args[2]];
    script->cur.a = 0;
    script->cur.b = 0;
}

/* FUNCTION 0x00415fd0 */
void __fastcall UpdateScriptCallbacks_415fd0(SCRIPT *script, SCRIPT_OWNER *owner)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        SCRIPT_CALLBACK callback = (SCRIPT_CALLBACK)script->field_5c[i];

        if (callback == 0)
            continue;
        if (script->field_6c[i] != 1 && script->field_6e[i] == 3)
            continue;
        switch (script->field_64[i]) {
        case 0:
            if (owner->field_0c & 0x3c0)
                callback(owner);
            break;
        case 1:
            if (!(owner->field_0c & 0x3c0))
                callback(owner);
            break;
        case 2:
            if (script->field_28[0] == 0 && script->field_28[1] == 0 && script->field_28[2] == 0)
                callback(owner);
            break;
        case 3:
            if (script->field_10[0] == 0 && script->field_10[1] == 0 && script->field_10[2] == 0)
                callback(owner);
            break;
        case 4:
            if (owner->field_0c & 0x3c)
                callback(owner);
            break;
        case 5:
            if (!(owner->field_0c & 0x3c))
                callback(owner);
            break;
        case 6:
            break;
        case 7:
            callback(owner);
            break;
        }
    }
}

/* FUNCTION 0x00416090 */
s32 __fastcall ENTSCR_NO_COLLISION_command_416090(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    ((OWNER_OBJECT *)owner->field_08)->field_06 |= 8;
    script->pc = args;
    return 0;
}

/* FUNCTION 0x004160b0 */
s32 __fastcall ENTSCR_COLLISION_command_4160b0(SCRIPT_OWNER *owner, SCRIPT *script, s32 *args)
{
    ((OWNER_OBJECT *)owner->field_08)->field_06 &= ~8;
    script->pc = args;
    return 0;
}
/* ---- Variables ---- */
#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u414860.h"
u32 g_4747c0[2] = {
#include "4747c0.h"
};
u32 g_4747c8[34] = {
#include "4747c8.h"
};
SCRIPT_COMMAND g_Script_commands_474850[50] = {
#include "474850.h"
};
s32 g_474918[50] = {
#include "474918.h"
};
#endif
