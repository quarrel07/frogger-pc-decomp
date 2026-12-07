/* FROGGER.EXE, functions 0x44fd00 to 0x451370. */
#include <stddef.h>
#include <string.h>
#include "frogger.h"

typedef s32 (__stdcall *COMFN)(KR_ARGS);

typedef struct COM_OBJ {
    PTR32(COMFN) vtbl;
} COM_OBJ;

/* Joystick state as the device returns it (0x50 bytes). */
typedef struct JOYSTATE {
    s32 x;
    s32 y;
    s32 z;
    s32 rx;
    s32 ry;
    s32 rz;
    s32 slider[2];
    s32 pov[4];
    u8 buttons[32];
} JOYSTATE;

/* A 400-byte input slot of the table at 0x499fc0. */
typedef struct SLOT_499FC0 {
    u16 state;
    u16 flags;
    u16 field_04;
    u16 field_06;
    s32 x_low;  /* 0x08 */
    s32 x_high;
    s32 y_low;
    s32 y_high;
    s32 x_scale;
    s32 x_center;
    s32 y_scale;
    s32 y_center;
    s32 rz_scale;
    s32 rz_center;
    s32 z_scale;
    s32 z_center;
    u32 field_38[10];
    PTR32(void) field_60;
    PTR32(void) field_64;
    u32 field_68[12];
    PTR32(COM_OBJ) field_98;
    s32 field_9c[4];
    PTR32(void) field_ac;
    char field_b0[20];
    char field_c4[40];
    volatile JOYSTATE joy;           /* 0xec: collected since the last tick */
    JOYSTATE poll;          /* 0x13c: read from the device */
    s32 field_18c;
} SLOT_499FC0;

typedef struct APP_INFO {
    u32 field_00;
    PTR32(void) window;
} APP_INFO;

typedef struct WORD4 {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} WORD4;

/* Matches the system joyinfoex_tag layout (0x34 bytes). */
typedef struct JOYINFOEX_ {
    u32 dwSize;
    u32 rest[12];
} JOYINFOEX_;

/* DirectInput device instance, capabilities and property blocks. */
typedef struct DEV_INSTANCE {
    u32 size;
    WORD4 guid_instance;
    WORD4 guid_product;
    u32 dev_type;
    char instance_name[260];
    char product_name[260];
} DEV_INSTANCE;

typedef struct DEV_CAPS {
    u32 size;
    u32 flags;
    u8 type;
    u8 subtype;
    u16 type_hi;
    u32 axes;
    u32 buttons;
    u32 povs;
    u32 rest[5];
} DEV_CAPS;

typedef struct PROP_DWORD {
    u32 size;
    u32 header_size;
    u32 obj;
    u32 how;
    u32 data;
} PROP_DWORD;

typedef struct PROP_RANGE {
    u32 size;
    u32 header_size;
    u32 obj;
    u32 how;
    s32 min;
    s32 max;
} PROP_RANGE;

/* Mouse state as the device returns it. */
typedef struct MOUSESTATE {
    s32 x;
    s32 y;
    s32 z;
    u32 buttons;
} MOUSESTATE;

/* Mouse state collected by the timer callback since the last tick. */
typedef struct MOUSETOTAL {
    volatile s32 x;
    volatile s32 y;
    volatile s32 z;
    u32 buttons;
} MOUSETOTAL;

/* The input slot seen as 64-bit button masks. */
typedef struct INPUT_SLOT {
    u16 state;
    u16 flags;
    u16 field_04;
    s16 field_06;
    s32 x_low;  /* 0x08 */
    s32 x_high;
    s32 y_low;
    s32 y_high;
    s32 x_scale;
    s32 x_center;
    s32 y_scale;
    s32 y_center;
    s32 rz_scale;
    s32 rz_center;
    s32 z_scale;
    s32 z_center;
    unsigned __int64 released;  /* 0x38 */
    unsigned __int64 pressed;   /* 0x40 */
    unsigned __int64 held;      /* 0x48 */
    unsigned __int64 last;      /* 0x50 */
    unsigned __int64 changed;   /* 0x58 */
    PTR32(u32) field_60;
    PTR32(s32) field_64;
    u32 field_68[6];
    PTR32(u32) field_80;
    u32 field_84;
    u32 field_88;
    u32 field_8c;
    u32 field_90;
    u32 field_94;
    u32 field_98[21];
    JOYSTATE joy;
    JOYSTATE poll;
    s32 field_18c;
} INPUT_SLOT;

extern SLOT_499FC0 g_slots_499fc0[4];
extern PTR32(COM_OBJ) g_input_488a28;
extern PTR32(APP_INFO) g_MRDisplay_ptr_488980;
extern s32 g_499fa0[4];
extern s32 g_499e60[4];
extern u32 g_499f90;
extern PTR32(void) g_lock_49a600;
extern u8 g_lock_49a820[];
extern u16 g_joy_message_499e70;
extern PTR32(COM_OBJ) g_device_488a34;
extern PTR32(COM_OBJ) g_488a30;
extern u8 g_46e0c0[];
extern u8 g_46e1b0[];
extern u8 g_46cef0[];
extern u8 g_488a90[];
extern u8 g_499e90[0x100];
extern s32 g_488a38;
extern WORD4 g_499fb0;
extern u8 g_46e1a0[];
extern u8 g_46cf80[];
extern s32 g_488a2c;
extern u32 g_488a40[];
extern u8 g_46d260[];
extern s32 g_499dbc;
extern s32 g_488acc;

__declspec(dllimport) void __stdcall InitializeCriticalSection(void *section);
__declspec(dllimport) u32 __stdcall RegisterWindowMessageA(const char *name);
s32 __stdcall DirectInputCreateA(void *instance, u32 version, PTR32(COM_OBJ) *out, void *outer);
void Func_44fe50(void);
void Func_44ff20(void);
void Func_44ffb0(void);
void Func_450600(void);
void Func_451370(void);
__declspec(dllimport) void __stdcall DeleteCriticalSection(void *section);
void Func_450020(void);
s32 __stdcall Func_450190(void *device, void *context);
__declspec(dllimport) void __stdcall EnterCriticalSection(void *section);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void *section);
__declspec(dllimport) s32 __stdcall ResetEvent(void *handle);
__declspec(dllimport) s32 __stdcall CloseHandle(void *handle);
__declspec(dllimport) u32 __stdcall joyGetPosEx(u32 id, JOYINFOEX_ *info);
void MRPrintf_45b840(const char *fmt, ...);
__declspec(dllimport) void *__stdcall SetFocus(void *hwnd);
__declspec(dllimport) s32 __stdcall MessageBoxA(void *hwnd, const char *text, const char *caption, u32 type);
int sprintf(char *buf, const char *fmt, ...);
#ifndef FROGGER_PORT   /* declared by the system headers */
char *strncpy(char *dst, const char *src, u32 n);
#endif
void Func_45d3f0(SLOT_499FC0 *slot);
void MRRemapInput_4512a0(s32 i, void *a, void *b);
u16 Func_4512e0(s32 i, s32 a, s32 b);

/* FUNCTION 0x0044fd00 */
s32 MRInitialiseInput_44fd00(void)
{
    memset(g_499fa0, 0xff, sizeof(g_499fa0));
    memset(g_499e60, 0xff, sizeof(g_499e60));
    g_499f90 = 0;
    InitializeCriticalSection(g_lock_49a820);
    g_lock_49a600 = g_lock_49a820;
    if (DirectInputCreateA(*(PTR32(void) *)g_MRDisplay_ptr_488980, 0x500, &g_input_488a28, 0))
        return 0;
    memset(g_slots_499fc0, 0, sizeof(g_slots_499fc0));
    Func_44fe50();
    Func_44ff20();
    g_joy_message_499e70 = RegisterWindowMessageA("MSJSTICK_VJOYD_MSGSTR");
    Func_44ffb0();
    Func_450600();
    Func_451370();
    return 1;
}

/* FUNCTION 0x0044fdc0 */
void Func_44fdc0(void)
{
    g_lock_49a600 = 0;
    DeleteCriticalSection(g_lock_49a820);
    Func_450020();
    if (g_488a30) {
        g_488a30->vtbl[0x20 / 4](g_488a30);
        g_488a30->vtbl[2](g_488a30);
        g_488a30 = 0;
    }
    if (g_device_488a34) {
        g_device_488a34->vtbl[0x20 / 4](g_device_488a34);
        g_device_488a34->vtbl[2](g_device_488a34);
        g_device_488a34 = 0;
    }
    if (g_input_488a28) {
        g_input_488a28->vtbl[2](g_input_488a28);
        g_input_488a28 = 0;
    }
    memset(g_slots_499fc0, 0, sizeof(g_slots_499fc0));
}

/* FUNCTION 0x0044fe50 */
void Func_44fe50(void)
{
    COM_OBJ *obj;
    SLOT_499FC0 *slot;
    s32 n;

    g_input_488a28->vtbl[0x14 / 4](g_input_488a28, g_46e1b0);
    g_input_488a28->vtbl[0xc / 4](g_input_488a28, g_46e1b0, &obj, 0);
    obj->vtbl[0](obj, g_46e0c0, &g_488a30);
    obj->vtbl[2](obj);
    g_488a30->vtbl[0x2c / 4](g_488a30, g_46cef0);
    g_488a30->vtbl[0x34 / 4](g_488a30, g_MRDisplay_ptr_488980->window, 6);
    g_488a30->vtbl[0x1c / 4](g_488a30);
    slot = g_slots_499fc0;
    for (n = 4; n; n--) {
        slot->flags = 4;
        slot->field_64 = g_488a90;
        slot->state = 4;
        memset(slot->field_9c, 0, sizeof(slot->field_9c));
        slot++;
    }
    memset(g_499e90, 0, sizeof(g_499e90));
}

/* FUNCTION 0x0044ff20 */
void Func_44ff20(void)
{
    COM_OBJ *obj;

    g_input_488a28->vtbl[0xc / 4](g_input_488a28, g_46e1a0, &obj, 0);
    obj->vtbl[0](obj, g_46e0c0, &g_device_488a34);
    obj->vtbl[2](obj);
    g_device_488a34->vtbl[0x2c / 4](g_device_488a34, g_46cf80);
    memset(&g_499fb0, 0, sizeof(g_499fb0));
    g_488a38 = 0;
    g_device_488a34->vtbl[0x34 / 4](g_device_488a34, g_MRDisplay_ptr_488980->window, 5);
    g_device_488a34->vtbl[0x1c / 4](g_device_488a34);
}

/* FUNCTION 0x0044ffb0 */
void Func_44ffb0(void)
{
    Func_450020();
    if (g_lock_49a600)
        EnterCriticalSection(g_lock_49a600);
    g_488a2c = 0;
    g_input_488a28->vtbl[0x10 / 4](g_input_488a28, 4, Func_450190, 0, 1);
    if (g_lock_49a600)
        LeaveCriticalSection(g_lock_49a600);
    g_499f90 &= ~0x10000;
    Func_450600();
    Func_451370();
}

/* FUNCTION 0x00450020 */
void Func_450020(void)
{
    s32 n;
    SLOT_499FC0 *slot;

    if (g_lock_49a600)
        EnterCriticalSection(g_lock_49a600);
    slot = g_slots_499fc0;
    for (n = 4; n; n--) {
        if (slot->field_98) {
            if (slot->flags & 0x200)
                slot->field_98->vtbl[0x58 / 4](slot->field_98, 1);
            slot->field_98->vtbl[0x20 / 4](slot->field_98);
            if (slot->field_ac) {
                ResetEvent(slot->field_ac);
                CloseHandle(slot->field_ac);
            }
            slot->field_98->vtbl[2](slot->field_98);
        }
        slot->field_98 = 0;
        slot->state = 4;
        slot->flags = 4;
        slot->field_06 = 0;
        slot->x_center = 0;
        slot->x_scale = 0;
        slot->x_low = 0;
        slot->x_high = 0;
        slot->y_center = 0;
        slot->y_scale = 0;
        slot->y_low = 0;
        slot->y_high = 0;
        slot->z_center = 0;
        slot->z_scale = 0;
        slot->rz_center = 0;
        slot->rz_scale = 0;
        slot->field_60 = 0;
        memset(slot->field_b0, 0, sizeof(slot->field_b0));
        memset(slot->field_c4, 0, sizeof(slot->field_c4));
        slot++;
    }
    if (g_lock_49a600)
        LeaveCriticalSection(g_lock_49a600);
    g_488a2c = 0;
}

/* FUNCTION 0x00450150 */
s32 Func_450150(void)
{
    JOYINFOEX_ info;
    u32 id = 0;
    s32 count = 0;
    u32 (__stdcall *get)(u32, JOYINFOEX_ *) = joyGetPosEx;

    do {
        info.dwSize = 0x34;
        if (get(id, &info) == 0)
            count++;
        id++;
    } while ((s32)id < 0x10);
    return count;
}

/* Joystick enumeration callback: asks for unplugged devices to be
 * plugged in, then sets up the next input slot for the device. */
/* FUNCTION 0x00450190 */
s32 __stdcall Func_450190(void *device, void *context)
{
    DEV_INSTANCE *inst = (DEV_INSTANCE *)device;
    PROP_RANGE range;
    PROP_DWORD prop;
    COM_OBJ *dev;
    DEV_CAPS caps;
    char text[256];
    SLOT_499FC0 *slot;
    s32 hr;

    SetFocus(g_MRDisplay_ptr_488980->window);
    if (!inst)
        return 1;
    if (g_488a2c == 4)
        return 0;
    do {
        hr = g_input_488a28->vtbl[0x14 / 4](g_input_488a28, &inst->guid_instance);
        if (hr) {
            if (hr != 1)
                return 1;
            sprintf(text, "%s (%s)\nis currently unplugged. Please plug this device back in.",
                    inst->instance_name, inst->product_name);
            if (MessageBoxA(g_MRDisplay_ptr_488980->window, text, "Frogger v3.0e", 0x31) == 2)
                return 1;
        }
    } while (hr);
    slot = &g_slots_499fc0[g_488a2c];
    *(WORD4 *)slot->field_9c = inst->guid_instance;
    g_input_488a28->vtbl[0xc / 4](g_input_488a28, &inst->guid_instance, &dev, 0);
    dev->vtbl[0](dev, g_46e0c0, &slot->field_98);
    dev->vtbl[0x8 / 4](dev);
    slot->field_98->vtbl[0x2c / 4](slot->field_98, g_46d260);
    slot->field_98->vtbl[0x34 / 4](slot->field_98, g_MRDisplay_ptr_488980->window, 5);
    memset(&caps, 0, sizeof(caps));
    caps.size = sizeof(caps);
    slot->field_98->vtbl[0xc / 4](slot->field_98, &caps);
    strncpy(slot->field_b0, inst->instance_name, 20);
    strncpy(slot->field_c4, inst->product_name, 40);
    switch (caps.subtype) {
    case 2:
    case 3:
    case 5:
        slot->state = 2;
        slot->flags |= 0x108;
        break;
    case 4:
        slot->state = 1;
        slot->flags |= 8;
        break;
    case 6:
        slot->state = 3;
        slot->flags |= 0x108;
    default:
        MRPrintf_45b840("WARNING!: Found an unknown joystick type\n");
        slot->state = 2;
        break;
    }
    slot->field_06 = caps.buttons;
    if (caps.povs)
        slot->flags |= 0x400;
    if (caps.flags & 0x100)
        Func_45d3f0(slot);

    prop.size = sizeof(prop);
    prop.header_size = 0x10;
    prop.obj = 0;
    prop.how = 0;
    if (slot->flags & 0x200)
        prop.data = 0;
    else
        prop.data = 1;
    slot->field_98->vtbl[0x18 / 4](slot->field_98, 9, &prop);
    prop.data = 0;
    slot->field_98->vtbl[0x18 / 4](slot->field_98, 2, &prop);
    prop.obj = 0;
    prop.data = 2000;
    prop.how = 1;
    slot->field_98->vtbl[0x18 / 4](slot->field_98, 5, &prop);
    prop.obj = 4;
    slot->field_98->vtbl[0x18 / 4](slot->field_98, 5, &prop);
    prop.obj = 8;
    if (slot->field_98->vtbl[0x18 / 4](slot->field_98, 5, &prop) != 0x80070002)
        slot->flags |= 0x800;
    prop.obj = 0x14;
    if (slot->field_98->vtbl[0x18 / 4](slot->field_98, 5, &prop) != 0x80070002)
        slot->flags |= 0x1000;

    range.size = sizeof(range);
    range.header_size = 0x10;
    range.how = 1;
    range.obj = 0;
    slot->field_98->vtbl[0x14 / 4](slot->field_98, 4, &range);
    slot->x_center = (range.max + range.min) >> 1;
    slot->x_scale = 0x800000 / (range.max - slot->x_center);
    slot->x_low = (range.max + range.min) >> 2;
    slot->x_high = (range.max + range.min) * 3 >> 2;
    range.obj = 4;
    slot->field_98->vtbl[0x14 / 4](slot->field_98, 4, &range);
    slot->y_center = (range.max + range.min) >> 1;
    slot->y_scale = 0x800000 / (range.max - slot->y_center);
    slot->y_low = (range.max + range.min) >> 2;
    slot->y_high = (range.max + range.min) * 3 >> 2;
    if (slot->flags & 0x800) {
        range.obj = 8;
        slot->field_98->vtbl[0x14 / 4](slot->field_98, 4, &range);
        slot->z_center = (range.max + range.min) >> 1;
        slot->z_scale = 0x800000 / (range.max - slot->z_center);
    }
    if (slot->flags & 0x1000) {
        range.obj = 0x14;
        slot->field_98->vtbl[0x14 / 4](slot->field_98, 4, &range);
        slot->rz_center = (range.max + range.min) >> 1;
        slot->rz_scale = 0x800000 / (range.max - slot->rz_center);
    }
    switch (slot->field_98->vtbl[0x1c / 4](slot->field_98)) {  /* in the order of the texts in the exe */
    case 0x8007001e:
        MRPrintf_45b840("DIERR_INPUTLOST\n");
        break;
    case 0x80070057:
        MRPrintf_45b840("DIERR_INVALIDPARAM \n");
        break;
    case 0x80070005:
        MRPrintf_45b840("DIERR_OTHERAPPHASPRIO\n");
        break;
    }
    slot->field_60 = g_488a40;
    g_488a2c++;
    return 1;
}

/* FUNCTION 0x00450600 */
void Func_450600(void)
{
    s32 i;
    SLOT_499FC0 *slot = g_slots_499fc0;

    for (i = 0; i < 4; i++, slot++) {
        if (g_499fa0[i] != slot->flags || g_499e60[i] != slot->state) {
            g_499fa0[i] = slot->flags;
            g_499e60[i] = slot->state;
            MRPrintf_45b840("PORT %1d: ", i);
            if (slot->flags & 8) {
                switch (slot->state) {
                case 1:
                    MRPrintf_45b840("PAD: ");
                    break;
                case 2:
                    MRPrintf_45b840("STICK: ");
                    break;
                case 3:
                    MRPrintf_45b840("WHEEL: ");
                    break;
                }
                if (slot->flags & 0x100)
                    MRPrintf_45b840("analogue ");
                if (slot->flags & 0x200)
                    MRPrintf_45b840("feedback ");
                if (slot->flags & 0x400)
                    MRPrintf_45b840("pov ");
                if (slot->flags & 0x800)
                    MRPrintf_45b840("throttle ");
                if (slot->flags & 0x1000)
                    MRPrintf_45b840("rudder ");
                MRPrintf_45b840("= %s:%s. ", slot->field_b0, slot->field_c4);
            }
            if (slot->flags & 4)
                MRPrintf_45b840("KEYBOARD");
            MRPrintf_45b840("\n");
        }
    }
}

/* Read by the timer callback below. */
extern u32 g_49a620[0x40];
extern MOUSESTATE g_499e80;
extern MOUSETOTAL g_49a610;

/* Timer callback polling the keyboard, mouse and joystick devices. */
/* FUNCTION 0x00450740 */
void __stdcall Func_450740(u32 id, u32 msg, u32 user, u32 dw1, u32 dw2)
{
    SLOT_499FC0 *slot;
    PTR32(COM_OBJ) *dev;
    s32 hr;
    u32 *src;
    u32 *dst;
    s32 n;

    if (!g_499dbc || !g_lock_49a600 || g_488acc)
        return;
    g_488acc = 1;
    EnterCriticalSection(g_lock_49a600);
    if (g_488a30) {
        g_488a30->vtbl[0x64 / 4](g_488a30);
        switch (g_488a30->vtbl[0x24 / 4](g_488a30, 0x100, g_49a620)) {
        case 0x8007000c:
        case 0x8007001e:
            g_488a30->vtbl[0x1c / 4](g_488a30);
            memset(g_499e90, 0, 0x100);
            break;
        case 0: {
            dst = (u32 *)g_499e90;
            src = g_49a620;
            for (n = 0x40; n != 0; n--)
                *dst++ |= *src++;
            break;
        }
        default:
            memset(g_499e90, 0, 0x100);
            break;
        }
    }
    if (g_488a38 && g_device_488a34) {
        g_device_488a34->vtbl[0x64 / 4](g_device_488a34);
        hr = g_device_488a34->vtbl[0x24 / 4](g_device_488a34, 0x10, &g_499e80);
        if (hr == 0x8007000c || hr == 0x8007001e)
            g_device_488a34->vtbl[0x1c / 4](g_device_488a34);
        g_49a610.x += g_499e80.x;
        g_49a610.y += g_499e80.y;
        g_49a610.z += g_499e80.z;
        g_49a610.buttons |= g_499e80.buttons;
    }
    slot = g_slots_499fc0;
    for (dev = &g_slots_499fc0[0].field_98; dev < &g_slots_499fc0[4].field_98; dev += 100, slot++) {
        if (*dev && (slot->flags & 8)) {
            slot->field_04 = 0;
            (*dev)->vtbl[0x64 / 4](*dev);
            switch (slot->field_98->vtbl[0x24 / 4](slot->field_98, 0x50, &slot->poll)) {
            case 0x8007000c:
            case 0x8007001e:
                slot->field_04 = 3;
                slot->field_98->vtbl[0x1c / 4](slot->field_98);
                break;
            case 0x8000000a:
            case 0x80070057:
                slot->field_04 = 1;
                break;
            case 0: {
                src = (u32 *)slot->poll.buttons;
                dst = (u32 *)slot->joy.buttons;
                for (n = 8; n != 0; n--)
                    *dst++ |= *src++;
                if (slot->poll.pov[0] != -1)
                    slot->joy.pov[0] = slot->poll.pov[0];
                if (slot->poll.x < slot->x_center && slot->joy.x > slot->poll.x)
                    slot->joy.x = slot->poll.x;
                else if (slot->poll.x > slot->x_center && slot->joy.x < slot->poll.x)
                    slot->joy.x = slot->poll.x;
                if (slot->poll.y < slot->y_center && slot->joy.y > slot->poll.y)
                    slot->joy.y = slot->poll.y;
                else if (slot->poll.y > slot->y_center && slot->joy.y < slot->poll.y)
                    slot->joy.y = slot->poll.y;
                if (slot->poll.z < slot->z_center && slot->joy.z > slot->poll.z)
                    slot->joy.y = slot->poll.y;
                else if (slot->poll.z > slot->z_center && slot->joy.z < slot->poll.z)
                    slot->joy.z = slot->poll.z;
                if (slot->poll.rz < slot->rz_center && slot->joy.rz > slot->poll.rz)
                    slot->joy.rz = slot->poll.rz;
                else if (slot->poll.rz > slot->rz_center && slot->joy.rz < slot->poll.rz)
                    slot->joy.rz = slot->poll.rz;
                break;
            }
            case 1:
                slot->field_04 = 2;
                break;
            }
        }
    }
    LeaveCriticalSection(g_lock_49a600);
    g_488acc = 0;
}

extern u8 g_49a720[0x100];

/* Copies the polled device state into each input slot as button bits
 * and scaled axes. */
/* FUNCTION 0x00450a70 */
void Func_450a70(void)
{
    u32 a, b, c, d, e;
    s32 i;
    s32 n;
    SLOT_499FC0 *slot;

    Func_450740(a, b, c, d, e);
    i = 0;
    if (g_488a38) {
        g_499fb0.a = 0;
        do {
            if (((u8 *)&g_49a610.buttons)[i] & 0x80)
                g_499fb0.a |= 1 << i;
            i++;
        } while (i < 4);
        g_499fb0.b = g_49a610.x;
        g_499fb0.c = g_49a610.y;
        g_499fb0.d = g_49a610.z;
    }
    memcpy(g_49a720, g_499e90, 0x100);
    slot = g_slots_499fc0;
    n = 4;
    do {
        if (slot->flags & 8) {
            volatile u8 *p;

            switch (slot->state) {
            case 1:
                slot->field_68[0] = 0;
                slot->field_68[1] = slot->joy.x;
                p = slot->joy.buttons;
                slot->field_68[2] = slot->joy.y;
                for (i = 0; i < (s16)slot->field_06; i++)
                    slot->field_68[0] |= (*p++ & 0x80) << i;
                slot->field_68[0] >>= 7;
                if (slot->x_low > slot->joy.x)
                    slot->field_68[0] |= 0x400;
                else if (slot->x_high < slot->joy.x)
                    slot->field_68[0] |= 0x800;
                if (slot->y_low > slot->joy.y)
                    slot->field_68[0] |= 0x1000;
                else if (slot->y_high < slot->joy.y)
                    slot->field_68[0] |= 0x2000;
                break;
            case 2:
            case 3:
                slot->field_68[0] = 0;
                slot->field_68[1] = (slot->joy.x - slot->x_center) * slot->x_scale >> 16;
                slot->field_68[2] = (slot->joy.y - slot->y_center) * slot->y_scale >> 16;
                if (slot->flags & 0x800)
                    slot->field_68[3] = (slot->joy.z - slot->z_center) * slot->z_scale >> 16;
                if (slot->flags & 0x1000)
                    slot->field_68[4] = (slot->joy.rz - slot->rz_center) * slot->rz_scale >> 16;
                p = slot->joy.buttons;
                for (i = 0; i < (s16)slot->field_06; i++)
                    slot->field_68[0] |= (*p++ & 0x80) << i;
                slot->field_68[0] >>= 7;
                if (slot->x_low > slot->joy.x)
                    slot->field_68[0] |= 0x400;
                else if (slot->x_high < slot->joy.x)
                    slot->field_68[0] |= 0x800;
                if (slot->y_low > slot->joy.y)
                    slot->field_68[0] |= 0x1000;
                else if (slot->y_high < slot->joy.y)
                    slot->field_68[0] |= 0x2000;
                if (slot->flags & 0x400) {
                    slot->field_68[5] = slot->joy.pov[0];
                    switch ((u32)slot->joy.pov[0]) {
                    case 0:
                        slot->field_68[0] |= 0x10000;
                        break;
                    case 4500:
                        slot->field_68[0] |= 0x18000;
                        break;
                    case 9000:
                        slot->field_68[0] |= 0x8000;
                        break;
                    case 13500:
                        slot->field_68[0] |= 0x28000;
                        break;
                    case 18000:
                        slot->field_68[0] |= 0x20000;
                        break;
                    case 22500:
                        slot->field_68[0] |= 0x24000;
                        break;
                    case 27000:
                        slot->field_68[0] |= 0x4000;
                        break;
                    case 31500:
                        slot->field_68[0] |= 0x14000;
                        break;
                    }
                }
                break;
            }
        }
        slot++;
    } while (--n);
}

void MRClearInput_4511f0(INPUT_SLOT *slot);

/* Input timer tick: reads every device and turns the raw state into
 * held, pressed and released masks per slot. */
/* FUNCTION 0x00450da0 */
void MRReadInput_450da0(void)
{
    u16 bit;
    INPUT_SLOT *slot;
    s32 i;
    s32 reset;
    s32 n;

    if (g_499dbc == 1 && g_lock_49a600) {
        EnterCriticalSection(g_lock_49a600);
        Func_450a70();
        slot = (INPUT_SLOT *)g_slots_499fc0;
        for (i = 0; i < 4; slot++, i++) {
            reset = 0;
            if (slot->field_04 == 0) {
                if (slot->flags & 1) {
                    MRClearInput_4511f0(slot);
                    slot->flags &= ~1;
                    if (slot->flags & 8)
                        g_499f90 &= ~(1 << i);
                }
                switch (slot->state) {
                case 1:
                case 2:
                case 3: {
                    s32 *key;
                    u32 *joy;
                    u32 *gjoy;
                    s32 *gkey;
                    u32 buttons;

                    joy = slot->field_60;
                    key = slot->field_64;
                    gjoy = g_488a40;
                    gkey = (s32 *)g_488a90;
                    slot->last = slot->held;
                    buttons = slot->field_68[0];
                    slot->held = 0;
                    if (slot->flags & 8) {
                        bit = 0;
                        while (*joy) {
                            if (buttons & *joy)
                                slot->held |= (unsigned __int64)1 << bit;
                            bit++;
                            joy++;
                        }
                        bit = 0x20;
                        while (*gjoy) {
                            if (*gjoy & buttons)
                                slot->held |= (unsigned __int64)1 << bit;
                            bit++;
                            gjoy++;
                        }
                    }
                    if (slot->flags & 4) {
                        bit = 0;
                        while (*key != -1) {
                            if (g_499e90[*key] & 0x80)
                                slot->held |= (unsigned __int64)1 << bit;
                            bit++;
                            key++;
                        }
                        bit = 0x20;
                        while (*gkey != -1) {
                            if (g_499e90[*gkey] & 0x80)
                                slot->held |= (unsigned __int64)1 << bit;
                            bit++;
                            gkey++;
                        }
                    }
                    slot->changed = slot->held ^ slot->last;
                    slot->released = slot->last & slot->changed;
                    slot->pressed = slot->changed & slot->held;
                    break;
                }
                case 4: {
                    s32 *key = slot->field_64;
                    s32 *gkey = (s32 *)g_488a90;

                    slot->last = slot->held;
                    bit = 0;
                    slot->held = 0;
                    while (*key != -1) {
                        if (g_499e90[*key] & 0x80)
                            slot->held |= (unsigned __int64)1 << bit;
                        bit++;
                        key++;
                    }
                    bit = 0x20;
                    while (*gkey != -1) {
                        if (g_499e90[*gkey] & 0x80)
                            slot->held |= (unsigned __int64)1 << bit;
                        bit++;
                        gkey++;
                    }
                    slot->changed = slot->held ^ slot->last;
                    slot->released = slot->last & slot->changed;
                    slot->pressed = slot->changed & slot->held;
                    break;
                }
                default:
                    slot->flags |= 2;
                    reset = 1;
                    break;
                }
            } else {
                if (slot->flags & 8)
                    g_499f90 |= 1 << i;
                reset = 1;
            }
            if (reset) {
                slot->flags |= 1;
                MRClearInput_4511f0(slot);
            } else if (slot->field_80) {
                slot->field_90 = slot->field_8c;
                slot->field_8c = *slot->field_80;
                slot->field_94 = slot->field_90 ^ slot->field_8c;
                slot->field_84 = slot->field_90 & slot->field_94;
                slot->field_88 = slot->field_8c & slot->field_94;
            }
        }
        memset(g_499e90, 0, sizeof(g_499e90));
        memset(&g_49a610, 0, sizeof(g_49a610));
        for (n = 0, slot = (INPUT_SLOT *)g_slots_499fc0; n < 4; n++, slot++) {
            memset(&slot->joy, 0, sizeof(slot->joy));
            slot->joy.x = slot->x_center;
            slot->joy.y = slot->y_center;
            slot->joy.z = slot->z_center;
            slot->joy.rz = slot->rz_center;
        }
        LeaveCriticalSection(g_lock_49a600);
    }
}

/* Clears a slot's button masks, values and mouse state. */
/* FUNCTION 0x004511f0 */
void MRClearInput_4511f0(INPUT_SLOT *slot)
{
    slot->released = 0;
    slot->pressed = 0;
    slot->held = 0;
    slot->last = 0;
    slot->changed = 0;
    slot->field_84 = 0;
    slot->field_88 = 0;
    slot->field_8c = 0;
    slot->field_90 = 0;
    slot->field_94 = 0;
    switch (slot->state) {
    case 1:
        memset(slot->field_68, 0, 12);
        break;
    case 2:
    case 3:
        memset(slot->field_68, 0, sizeof(slot->field_68));
        break;
    case 4:
        slot->field_68[0] = 0;
        break;
    }
    memset(&g_499fb0, 0, sizeof(g_499fb0));
}

/* FUNCTION 0x004512a0 */
void MRRemapInput_4512a0(s32 i, void *a, void *b)
{
    if (a)
        g_slots_499fc0[i].field_60 = a;
    if (b)
        g_slots_499fc0[i].field_64 = b;
}

/* FUNCTION 0x004512e0 */
u16 Func_4512e0(s32 i, s32 a, s32 b)
{
    if (a) {
        switch (g_slots_499fc0[i].state) {
        case 1:
        case 2:
        case 3:
            g_slots_499fc0[i].flags |= 8;
            break;
        }
    } else {
        g_slots_499fc0[i].flags &= ~8;
    }
    if (b)
        g_slots_499fc0[i].flags |= 4;
    else if (g_slots_499fc0[i].state != 4)
        g_slots_499fc0[i].flags &= ~4;
    return g_slots_499fc0[i].flags;
}

/* FUNCTION 0x00451370 */
void Func_451370(void)
{
    s32 i;

    if (!g_input_488a28)
        return;
    for (i = 0; i < 4; i++) {
        if (g_slots_499fc0[0].field_98) {
            if (g_499dbc)
                g_slots_499fc0[0].field_98->vtbl[0x1c / 4](g_slots_499fc0[0].field_98);
            else
                g_slots_499fc0[0].field_98->vtbl[0x20 / 4](g_slots_499fc0[0].field_98);
        }
    }
    if (g_488a30 && g_device_488a34) {
        g_488a30->vtbl[0x20 / 4](g_488a30);
        if (g_device_488a34)
            g_device_488a34->vtbl[0x20 / 4](g_device_488a34);
        g_488a30->vtbl[0x34 / 4](g_488a30, g_MRDisplay_ptr_488980->window, 6);
        if (g_499dbc == 1) {
            g_488a30->vtbl[0x1c / 4](g_488a30);
            if (g_device_488a34) {
                g_device_488a34->vtbl[0x34 / 4](g_device_488a34, g_MRDisplay_ptr_488980->window, 5);
                g_device_488a34->vtbl[0x1c / 4](g_device_488a34);
            }
        } else if (g_device_488a34) {
            g_device_488a34->vtbl[0x34 / 4](g_device_488a34, g_MRDisplay_ptr_488980->window, 6);
        }
    }
}
/* ---- Variables ---- */
#ifndef FROGGER_PORT
s32 g_499e60[4];
u16 g_joy_message_499e70;
MOUSESTATE g_499e80;
u8 g_499e90[0x100];
u32 g_499f90;
s32 g_499fa0[4];
WORD4 g_499fb0;
SLOT_499FC0 g_slots_499fc0[4];
PTR32(void) g_lock_49a600;
MOUSETOTAL g_49a610;
u32 g_49a620[0x40];
u8 g_49a720[0x100];
u8 g_lock_49a820[24];
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u44fd00.h"
PTR32(COM_OBJ) g_input_488a28 = {
#include "488a28.h"
};
s32 g_488a2c = {
#include "488a2c.h"
};
PTR32(COM_OBJ) g_488a30 = {
#include "488a30.h"
};
PTR32(COM_OBJ) g_device_488a34 = {
#include "488a34.h"
};
s32 g_488a38 = {
#include "488a38.h"
};
u32 g_488a40[20] = {
#include "488a40.h"
};
u8 g_488a90[60] = {
#include "488a90.h"
};
s32 g_488acc = {
#include "488acc.h"
};
#endif
