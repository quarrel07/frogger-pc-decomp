/* FROGGER.EXE, functions 0x43d6a0 to 0x43dc80. */
#include <stddef.h>
#include "frogger.h"

char *strcpy(char *d, const char *s);
extern u8 g_48cdf0[0x100];
void Func_43ab80(void);
void Func_43ab80(void);
int sprintf(char *d, const char *fmt, ...);
extern s32 g_47f618;
__declspec(dllimport) s32 __stdcall ShowCursor(s32 show);
void Func_43dc70(const char *msg);
extern s32 g_47f5f0;
extern s32 g_47f5f4;
extern s32 g_47f5f8;
extern s32 g_47f614;
void Func_43dbe0(void);

typedef struct RECT_43D6A0 {
    s32 left, top, right, bottom;
} RECT_43D6A0;

s32 Player_InitMovie(s32 *movie, s32 a, s32 b, char *name, s32 size);
void Player_SetPreloadAmount(s32 movie, s32 size);
s32 Player_InitVideoSystem(s32 wnd, s32 a);
s32 Player_InitSoundSystem(s32 wnd);
s32 Movie_GetXSize(s32 movie);
s32 Movie_GetYSize(s32 movie);
s32 Player_InitVideo(s32 *video, s32 movie, s32 w, s32 h, s32 x, s32 y, s32 a, s32 b, s32 cw, s32 ch, s32 c, s32 d, s32 flags);
s32 Player_InitPlaybackMode(s32 wnd, s32 video, s32 a, s32 b);
s32 Movie_GetSoundChannels(s32 movie);
s32 Movie_GetSoundPrecision(s32 movie);
s32 Movie_GetSoundRate(s32 movie);
s32 Player_InitSound(s32 *sound, s32 size, s32 a, s32 b, s32 c, s32 ch, s32 rate, s32 prec, s32 d);
void Movie_SetSyncAdjust(s32 movie, s32 sound, s32 a);
s32 Player_InitMoviePlayback(s32 movie, s32 video, s32 sound);
void Player_MapVideo(s32 video, s32 a);
void Player_StartTimer(s32 movie);
s32 Movie_GetTotalFrames(s32 movie);
s32 Movie_GetCurrentFrame(s32 movie);
s32 Player_PlayFrame(s32 movie, s32 video, s32 sound, s32 a, RECT_43D6A0 *r, s32 b, s32 c, s32 d);
s32 Player_GetDDErrorCode(void);
void Func_43dc80(s32 code);
s32 Func_457930(void *p);
void MRReadInput_450da0(void);
int sprintf(char *d, const char *fmt, ...);
char *strcpy(char *d, const char *s);
char *strcat(char *d, const char *s);
#pragma intrinsic(strcpy, strcat)
extern char g_cd_drive_496f80[];
extern PTR32(char) g_47f600[];
extern PTR32(PTR32(char)) g_48ad50;
typedef struct APP_INFO {
    s32 instance;
    s32 window;
    s32 dc;
    u8 field_0c[0x464];
} APP_INFO;
extern APP_INFO g_49ab40;
extern s32 g_47f618;
typedef struct INPUT_43D {    /* an input slot: SLOT_499FC0 in u44fd00.c */
    u8 field_00[0x40];
    unsigned __int64 held;
    u8 field_48[0x148];
} INPUT_43D;
extern INPUT_43D g_slots_499fc0[4];

/* Plays a movie file from the disc until it ends or a key is pressed. */
/* FUNCTION 0x0043d6a0 */
s32 Func_43d6a0(s32 index)
{
    RECT_43D6A0 r;
    char name[48];
    char msg[256];
    s32 err;
    s32 code;
    s32 flags;

    ShowCursor(0);
    g_47f614 = 1;
    Func_43dc70("Starting to Play Stream.\n");
    g_48ad50 = &g_47f600[index];
    strcpy(name, g_cd_drive_496f80);
    strcat(name, ":\\video\\");
    strcat(name, *g_48ad50);
    Func_43dc70("InitMovie.\n");
    err = Player_InitMovie(&g_47f5f0, 0, 0, name, 0x400000);
    if (err != 0)
        return 0;
    Player_SetPreloadAmount(g_47f5f0, 0x400000);
    if (err != 0) {
        Func_43dbe0();
        return 0;
    }
    Func_43dc70("InitVideoSystem.\n");
    if (Player_InitVideoSystem(g_49ab40.window, 1) != 0) {
        Func_43dbe0();
        return 0;
    }
    Func_43dc70("InitSound.\n");
    if (Player_InitSoundSystem(g_49ab40.window) != 0) {
        Func_43dbe0();
        return 0;
    }
    r.left = r.top = 0;
    r.right = 0x280;
    r.bottom = 0x1e0;
    if (Movie_GetXSize(g_47f5f0) <= 0x140)
        flags = 8;
    else
        flags = 0;
    if (Player_InitVideo(&g_47f5f4, g_47f5f0, Movie_GetXSize(g_47f5f0), Movie_GetYSize(g_47f5f0),
                         r.left, r.top, 0, 0, 0x280, 0x1e0, 0, 1,
                         flags | 4) != 0) {
        Func_43dbe0();
        return 0;
    }
    if (Player_InitPlaybackMode(g_49ab40.window, g_47f5f4, 1, 0) != 0) {
        Func_43dbe0();
        return 0;
    }
    if (Movie_GetSoundChannels(g_47f5f0) != 0 && Movie_GetSoundPrecision(g_47f5f0) != 0
        && Movie_GetSoundRate(g_47f5f0) != 0) {
        if (Player_InitSound(&g_47f5f8, 0x4000, Movie_GetSoundPrecision(g_47f5f0) == 4 ? 4 : 1,
                             Movie_GetSoundPrecision(g_47f5f0) != 4, 0x1000,
                             Movie_GetSoundChannels(g_47f5f0), Movie_GetSoundRate(g_47f5f0),
                             Movie_GetSoundPrecision(g_47f5f0), 2) != 0) {
            Func_43dbe0();
            return 0;
        }
    }
    Movie_SetSyncAdjust(g_47f5f0, g_47f5f8, 4);
    if (Player_InitMoviePlayback(g_47f5f0, g_47f5f4, g_47f5f8) != 0) {
        Func_43dbe0();
        return 0;
    }
    Player_MapVideo(g_47f5f4, 0);
    Player_StartTimer(g_47f5f0);
    Func_43dc70("About to starting playing.\n");
    while (Movie_GetCurrentFrame(g_47f5f0) < Movie_GetTotalFrames(g_47f5f0)) {
        Func_457930(0);
        Func_43ab80();
        err = Player_PlayFrame(g_47f5f0, g_47f5f4, g_47f5f8, 0, &r, 0, 0, 0);
        if (err == 0x3f2) {
            code = Player_GetDDErrorCode();
            Func_43dc80(code);
            sprintf(msg, "Playback system attempted to lock DirectDraw surface and failed (DirectDraw error %x)\n", code);
            Func_43dc70(msg);
        }
        if (err == 0x3f3)
            Func_43dc70("Playback system attempted to unlock DirectDraw surface and failed.\n");
        if (err == 0x3fb)
            Func_43dc70("an error has occurred when attempting to blit the image to the buffer (in buffered mode only).\n");
        if (err == 0x3f4)
            Func_43dc70("the DirectSound system has failed to start playing sound.\n");
        if (err == 0x3f5)
            Func_43dc70("the DirectSound system has failed to return the current position of playback from the sound buffer.\n");
        if (err == 0x3f6)
            Func_43dc70("an attempt to Lock the DirectSound buffer has failed.\n");
        if (err == 0x19)
            Func_43dc70("A disk IO error has occurred whilst streaming.\n");
        if (err == 0x20)
            Func_43dc70("This return informs the caller that the Player has decoded the last video frame of the movie.\n");
        if (err == 0x1d)
            Func_43dc70("A serious problem. The Streamer internal cyclic buffers are continually empty. Streamer simply cannot get the data rate required to play the movie from the specified device.\n");
        if (g_47f618 == 0) {
            MRReadInput_450da0();
            if ((g_48cdf0[1] & 2) || (g_48cdf0[0x1c] & 2) || (g_slots_499fc0[0].held & 0x1000))
                break;
        }
    }
    Func_43dbe0();
    Func_43dc70("Finished playing stream correctly.\n");
    g_47f618 = 0;
    return 0;
}


/* Movie player library (import thunks). */
void Player_StopTimer(s32 movie);
void Player_ReturnPlaybackMode(void);
void Player_ShutDownSound(s32 *sound);
void Player_ShutDownVideo(s32 *video);
void Player_ShutDownMovie(s32 *movie);
void Player_ShutDownVideoSystem(void);
void Player_ShutDownSoundSystem(void);

/* FUNCTION 0x0043dbe0 */
void Func_43dbe0(void)
{
    Func_43dc70("Starting Shutdown!\n");
    Player_StopTimer(g_47f5f0);
    Player_ReturnPlaybackMode();
    Player_ShutDownSound(&g_47f5f8);
    Player_ShutDownVideo(&g_47f5f4);
    Player_ShutDownMovie(&g_47f5f0);
    Player_ShutDownVideoSystem();
    Player_ShutDownSoundSystem();
    g_47f5f0 = 0;
    g_47f5f4 = 0;
    g_47f5f8 = 0;
    ShowCursor(1);
    Func_43dc70("Finished Shutdown!\n");
    g_47f614 = 0;
}

void MRPrintf_45b840(const char *fmt, ...);

/* FUNCTION 0x0043dc70 */
void Func_43dc70(const char *msg)
{
    MRPrintf_45b840(msg);
}

/* Report an error code: passes its message to Func_43dc70. The cases are in the order of their texts in
 * the exe (0x4813f0 down to 0x47fa14), which is also the order of the DDERR_ names. */
/* FUNCTION 0x0043dc80 */
void Func_43dc80(s32 code)
{
    switch (code) {
    case 0:
        Func_43dc70("No error.\n");
        break;
    case (s32)0x88760005:
        Func_43dc70("This object is already initialized.\n");
        break;
    case (s32)0x8876023e:
        Func_43dc70("Return if a clipper object is attached to the source surface passed into a BltFast call.\n");
        break;
    case (s32)0x8876000a:
        Func_43dc70("This surface can not be attached to the requested surface.\n");
        break;
    case (s32)0x88760014:
        Func_43dc70("This surface can not be detached from the requested surface.\n");
        break;
    case (s32)0x88760249:
        Func_43dc70("Windows can not create any more DCs.\n");
        break;
    case (s32)0x88760247:
        Func_43dc70("Can't duplicate primary & 3D surfaces, or surfaces that are implicitly created.\n");
        break;
    case (s32)0x88760237:
        Func_43dc70("An attempt was made to set a cliplist for a clipper object that is already monitoring an hwnd.\n");
        break;
    case (s32)0x88760190:
        Func_43dc70("No src color key specified for this operation.\n");
        break;
    case (s32)0x88760028:
        Func_43dc70("Support is currently not available.\n");
        break;
    case (s32)0x88760232:
        Func_43dc70("A DirectDraw object representing this driver has already been created for this process.\n");
        break;
    case (s32)0x88760037:
        Func_43dc70("An exception was encountered while performing the requested operation.\n");
        break;
    case (s32)0x88760245:
        Func_43dc70("An attempt was made to set the cooperative level when it was already set to exclusive.\n");
        break;
    case (s32)0x80004005:
        Func_43dc70("Generic failure.\n");
        break;
    case (s32)0x8876005a:
        Func_43dc70("Height of rectangle provided is not a multiple of reqd alignment.\n");
        break;
    case (s32)0x8876023b:
        Func_43dc70("The CooperativeLevel HWND has already been set. It can not be reset while the process has surfaces or palettes created.\n");
        break;
    case (s32)0x8876023a:
        Func_43dc70("HWND used by DirectDraw CooperativeLevel has been subclassed, this prevents DirectDraw from restoring state.\n");
        break;
    case (s32)0x8876024c:
        Func_43dc70("This surface can not be restored because it is an implicitly created surface.\n");
        break;
    case (s32)0x8876005f:
        Func_43dc70("Unable to match primary surface creation request with existing primary surface.\n");
        break;
    case (s32)0x88760064:
        Func_43dc70("One or more of the caps bits passed to the callback are incorrect.\n");
        break;
    case (s32)0x8876006e:
        Func_43dc70("DirectDraw does not support the provided cliplist.\n");
        break;
    case (s32)0x88760231:
        Func_43dc70("The GUID passed to DirectDrawCreate is not a valid DirectDraw driver identifier.\n");
        break;
    case (s32)0x88760078:
        Func_43dc70("DirectDraw does not support the requested mode.\n");
        break;
    case (s32)0x88760082:
        Func_43dc70("DirectDraw received a pointer that was an invalid DIRECTDRAW object.\n");
        break;
    case (s32)0x80070057:
        Func_43dc70("One or more of the parameters passed to the function are incorrect.\n");
        break;
    case (s32)0x88760091:
        Func_43dc70("The pixel format was invalid as specified.\n");
        break;
    case (s32)0x88760243:
        Func_43dc70("Returned when the position of the overlay on the destination is no longer legal for that destination.\n");
        break;
    case (s32)0x88760096:
        Func_43dc70("Rectangle provided was invalid.\n");
        break;
    case (s32)0x887600a0:
        Func_43dc70("Operation could not be carried out because one or more surfaces are locked.\n");
        break;
    case (s32)0x887600aa:
        Func_43dc70("There is no 3D present.\n");
        break;
    case (s32)0x887600b4:
        Func_43dc70("Operation could not be carried out because there is no alpha accleration hardware present or available.\n");
        break;
    case (s32)0x8876023f:
        Func_43dc70("No blitter hardware present.\n");
        break;
    case (s32)0x887600cd:
        Func_43dc70("No cliplist available.\n");
        break;
    case (s32)0x88760238:
        Func_43dc70("No clipper object attached to surface object.\n");
        break;
    case (s32)0x887600d2:
        Func_43dc70("Operation could not be carried out because there is no color conversion hardware present or available.\n");
        break;
    case (s32)0x887600d7:
        Func_43dc70("Surface doesn't currently have a color key\n");
        break;
    case (s32)0x887600dc:
        Func_43dc70("Operation could not be carried out because there is no hardware support of the destination color key.\n");
        break;
    case (s32)0x887600d4:
        Func_43dc70("Create function called without DirectDraw object method SetCooperativeLevel being called.\n");
        break;
    case (s32)0x8876024a:
        Func_43dc70("No DC was ever created for this surface.\n");
        break;
    case (s32)0x88760240:
        Func_43dc70("No DirectDraw ROP hardware.\n");
        break;
    case (s32)0x88760233:
        Func_43dc70("A hardware-only DirectDraw object creation was attempted but the driver did not support any hardware.\n");
        break;
    case (s32)0x88760235:
        Func_43dc70("Software emulation not available.\n");
        break;
    case (s32)0x887600e1:
        Func_43dc70("Operation requires the application to have exclusive mode but the application does not have exclusive mode.\n");
        break;
    case (s32)0x887600e6:
        Func_43dc70("Flipping visible surfaces is not supported.\n");
        break;
    case (s32)0x887600f0:
        Func_43dc70("There is no GDI present.\n");
        break;
    case (s32)0x88760239:
        Func_43dc70("Clipper notification requires an HWND or no HWND has previously been set as the CooperativeLevel HWND.\n");
        break;
    case (s32)0x887600fa:
        Func_43dc70("Operation could not be carried out because there is no hardware present or available.\n");
        break;
    case (s32)0x88760242:
        Func_43dc70("VideoPrintf(ed when GetOverlayPosition is called on an overlay that UpdateOverlay has never been called on to establish a destination.\n");
        break;
    case (s32)0x88760104:
        Func_43dc70("Operation could not be carried out because there is no overlay hardware present or available.\n");
        break;
    case (s32)0x8876023c:
        Func_43dc70("No palette object attached to this surface.\n");
        break;
    case (s32)0x8876023d:
        Func_43dc70("No hardware support for 16 or 256 color palettes.\n");
        break;
    case (s32)0x88760118:
        Func_43dc70("Operation could not be carried out because there is no appropriate raster op hardware present or available.\n");
        break;
    case (s32)0x88760122:
        Func_43dc70("Operation could not be carried out because there is no rotation hardware present or available.\n");
        break;
    case (s32)0x88760136:
        Func_43dc70("Operation could not be carried out because there is no hardware support for stretching.\n");
        break;
    case (s32)0x8876013c:
        Func_43dc70("DirectDrawSurface is not in 4 bit color palette and the requested operation requires 4 bit color palette.\n");
        break;
    case (s32)0x8876013d:
        Func_43dc70("DirectDrawSurface is not in 4 bit color index palette and the requested operation requires 4 bit color index palette.\n");
        break;
    case (s32)0x88760140:
        Func_43dc70("DirectDrawSurface is not in 8 bit color mode and the requested operation requires 8 bit color.\n");
        break;
    case (s32)0x88760244:
        Func_43dc70("Returned when an overlay member is called for a non-overlay surface.\n");
        break;
    case (s32)0x8876014a:
        Func_43dc70("Operation could not be carried out because there is no texture mapping hardware present or available.\n");
        break;
    case (s32)0x88760246:
        Func_43dc70("An attempt has been made to flip a surface that is not flippable.\n");
        break;
    case (s32)0x887600ff:
        Func_43dc70("Requested item was not found.\n");
        break;
    case (s32)0x88760248:
        Func_43dc70("Surface was not locked.\xa0 An attempt to unlock a surface that was not locked at all, or by this process, has been attempted.\n");
        break;
    case (s32)0x8876024d:
        Func_43dc70("The surface being used is not a palette-based surface.\n");
        break;
    case (s32)0x8876014f:
        Func_43dc70("Operation could not be carried out because there is no hardware support for vertical blank synchronized operations.\n");
        break;
    case (s32)0x88760154:
        Func_43dc70("Operation could not be carried out because there is no hardware support for zbuffer blitting.\n");
        break;
    case (s32)0x8876015e:
        Func_43dc70("Overlay surfaces could not be z layered based on their BltOrder because the hardware does not support z layering of overlays.\n");
        break;
    case (s32)0x88760168:
        Func_43dc70("The hardware needed for the requested operation has already been allocated.\n");
        break;
    case (s32)0x8007000e:
        Func_43dc70("DirectDraw does not have enough memory to perform the operation.\n");
        break;
    case (s32)0x8876017c:
        Func_43dc70("DirectDraw does not have enough memory to perform the operation.\n");
        break;
    case (s32)0x8876017e:
        Func_43dc70("The hardware does not support clipped overlays.\n");
        break;
    case (s32)0x88760180:
        Func_43dc70("Can only have ony color key active at one time for overlays.\n");
        break;
    case (s32)0x88760241:
        Func_43dc70("Returned when GetOverlayPosition is called on a hidden overlay.\n");
        break;
    case (s32)0x88760183:
        Func_43dc70("Access to this palette is being refused because the palette is already locked by another thread.\n");
        break;
    case (s32)0x88760234:
        Func_43dc70("This process already has created a primary surface.\n");
        break;
    case (s32)0x88760236:
        Func_43dc70("Region passed to Clipper::GetClipList is too small.\n");
        break;
    case (s32)0x8876019a:
        Func_43dc70("This surface is already attached to the surface it is being attached to.\n");
        break;
    case (s32)0x887601a4:
        Func_43dc70("This surface is already a dependency of the surface it is being made a dependency of.\n");
        break;
    case (s32)0x887601ae:
        Func_43dc70("Access to this surface is being refused because the surface is already locked by another thread.\n");
        break;
    case (s32)0x887601b8:
        Func_43dc70("Access to surface refused because the surface is obscured.\n");
        break;
    case (s32)0x887601c2:
        Func_43dc70("Access to this surface is being refused because the surface memory is gone. The DirectDrawSurface object representing this surface should have Restore called on it.\n");
        break;
    case (s32)0x887601cc:
        Func_43dc70("The requested surface is not attached.\n");
        break;
    case (s32)0x887601d6:
        Func_43dc70("Height requested by DirectDraw is too large.\n");
        break;
    case (s32)0x887601e0:
        Func_43dc70("Size requested by DirectDraw is too large, but the individual height and width are OK.\n");
        break;
    case (s32)0x887601ea:
        Func_43dc70("Width requested by DirectDraw is too large.\n");
        break;
    case (s32)0x80004001:
        Func_43dc70("Action not supported.\n");
        break;
    case (s32)0x887601fe:
        Func_43dc70("FOURCC format requested is unsupported by DirectDraw.\n");
        break;
    case (s32)0x88760208:
        Func_43dc70("Bitmask in the pixel format requested is unsupported by DirectDraw.\n");
        break;
    case (s32)0x88760219:
        Func_43dc70("Vertical blank is in progress.\n");
        break;
    case (s32)0x8876021c:
        Func_43dc70("Informs DirectDraw that the previous Blt which is transfering information to or from this Surface is incomplete.\n");
        break;
    case (s32)0x8876024b:
        Func_43dc70("This surface can not be restored because it was created in a different mode.\n");
        break;
    case (s32)0x88760230:
        Func_43dc70("Rectangle provided was not horizontally aligned on required boundary.\n");
        break;
    default:
        Func_43dc70("Unrecognized error value.\n");
        break;
    }
}
/* ---- Variables ---- */
#ifndef FROGGER_PORT
PTR32(PTR32(char)) g_48ad50;
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u43d6a0.h"
s32 g_47f5f0 = {
#include "47f5f0.h"
};
s32 g_47f5f4 = {
#include "47f5f4.h"
};
s32 g_47f5f8 = {
#include "47f5f8.h"
};
PTR32(char) g_47f600[5] = {
#include "47f600.h"
};
s32 g_47f614 = {
#include "47f614.h"
};
s32 g_47f618 = {
#include "47f618.h"
};
u32 g_47f61c[1] = {
#include "47f61c.h"
};
u32 g_47f620[1] = {
#include "47f620.h"
};
#endif
