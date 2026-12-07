/* FROGGER.EXE, functions 0x4300a0 to 0x430140. */
#include <stddef.h>
#include "frogger.h"
void MCPlayTrack_446540(u32 id);
void MCPlayLoopingTrack_446560(u32 id);

extern char g_cd_drive_496f80;
extern s32 g_478540;
extern u32 g_478544;

/* FUNCTION 0x004300A0 */
void Func_4300a0(u32 id, s32 loop)
{
    if (g_cd_drive_496f80) {
        if (loop != 0)
            MCPlayLoopingTrack_446560(id);
        else
            MCPlayTrack_446540(id);
        g_478544 = id;
        g_478540 = 1;
    }
}
void MCStop_446580(void);

/* FUNCTION 0x004300E0 */
void Func_4300e0(void)
{
    if (g_cd_drive_496f80 && g_478540 != 0) {
        MCStop_446580();
        g_478540 = 0;
        g_478544 = 0;
    }
}
void Func_430110(void);
extern s32 g_478548;

/* FUNCTION 0x00430110 */
void Func_430110(void)
{
    if (g_cd_drive_496f80 && g_478548 == 0) {
        g_478548 = 1;
        MCStop_446580();
    }
}
void Func_430140(void);

/* FUNCTION 0x00430140 */
void Func_430140(void)
{
    if (g_cd_drive_496f80 && g_478548 == 1) {
        g_478548 = 0;
        Func_4300a0(g_478544, 1);
    }
}
/* ---- Variables ---- */
#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u4300a0.h"
s32 g_478540 = {
#include "478540.h"
};
u32 g_478544 = {
#include "478544.h"
};
s32 g_478548 = {
#include "478548.h"
};
#endif
