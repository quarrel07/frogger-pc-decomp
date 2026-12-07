/* FROGGER.EXE, functions 0x4368b0 to 0x436910. */
#include <stddef.h>
#include <string.h>
#include "frogger.h"

extern s32 g_495130;
extern u32 g_Game_flags_494774;
void GameEnd_430560(s32 a);
void Func_40d320(void);
void KillOptionsForStream_40d640(void);
void Func_43d6a0(s32 a);
void MRCreateDisplay_44d040(void);
void CreateOptionsAfterStream_40d4c0(void);
void Func_40d2f0(void);
void Func_40d2f0(void);
void GameEnd_430560(s32 a);

/* FUNCTION 0x004368b0 */
void Func_4368b0(void)
{
    if (g_495130 == 1)
        GameEnd_430560(0);
    Func_40d320();
    KillOptionsForStream_40d640();
    Func_43d6a0(4);
    MRCreateDisplay_44d040();
    CreateOptionsAfterStream_40d4c0();
    Func_40d2f0();
    g_Game_flags_494774 &= ~0x8000;
}
extern s32 g_Option_page_request_g_498500;
extern s32 g_Option_page_request_g_498500;

/* FUNCTION 0x00436900 */
void Func_436900(void)
{
    g_Option_page_request_g_498500 = 0x15;
}

/* Empty callbacks. */
/* FUNCTION 0x00436910 */
void OutroShutdown_436910(void)
{
}
