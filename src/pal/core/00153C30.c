/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_001908B0. */
#include "common.h"

typedef struct {
    u8 reserved[2];
    s16 type;
    s16 id;
    u8 pad06[8];
    u16 flags;
} InputDevice;

typedef struct {
    u32 time;
    u16 key;
    u16 reserved;
    u16 leds;
    u16 modifiers;
    u16 action;
    u16 pad0E;
} KeyEvent;

typedef struct {
    u16 start;
    u16 count;
    KeyEvent events[10];
} KeyQueue;

typedef struct {
    InputDevice device;
    s32 error;
    u8 pad14[8];
    s32 state;
    u8 leds;
    u8 modifiers;
    u8 pad22[2];
    KeyQueue queue;
    u8 padC8[24];
    u8 held[32];
    s32 keyCount;
    u8 keys[8];
    u8 pad10C[4];
} Keyboard;

typedef struct {
    u32 time;
    u8 buttons;
    s8 x;
    s8 y;
    s8 wheel;
} MouseEvent;

typedef struct {
    InputDevice device;
    s32 error;
    u8 pad14[8];
    s32 state;
    s32 read;
    s32 write;
    u8 pad28[20];
    u16 count;
    u8 pad3E[2];
    MouseEvent events[5];
} Mouse;

typedef struct {
    u8 client[40];
    s32 reply;
    s32 lock;
    u8 pad30[12];
    s32 closeRequest;
    s32 keyboardCount;
    s32 mouseCount;
    u8 pad48[8];
    s32 keyboardsConnected;
    s32 miceConnected;
    u8 pad58[12];
    s32 keyboardChanged;
    s32 mouseChanged;
    u8 pad6C[4];

    unsigned long interval;
    u8 pad78[16];
    Keyboard keyboards[4];
    Mouse mice[4];
} InputState;

typedef struct {
    u32 time;
    s16 type;
    s16 id;
    u16 pad08;
    u8 leds;
    u8 modifiers;
    s32 error;
    u32 count;
    u8 data[8];
} InputReport;

typedef struct {
    s16 major;
    s16 minor;
} InputVersion;

typedef struct {
    u8 keyboards;
    u8 mice;
    u8 count;
    u8 max;
    InputReport reports[16];
} InputReadArgs;

typedef struct {
    u8 keyboards;
    u8 mice;
    u8 count;
    u8 pad3;
    InputDevice devices[8];
} InputDeviceArgs;

typedef struct {
    u16 keyboards;
    u16 mice;
    InputVersion version;
    s16 x2C8;
    InputVersion result;
    s16 x2CE;
    s32 error;
} InputInitArgs;

typedef struct {
    InputReadArgs read;
    u8 pad1C4[0x3C];
    InputDeviceArgs devices;
    u8 pad284[0x3C];
    InputInitArgs init;
} __attribute__((aligned(64))) InputRpcBuf;

extern InputState D_001BCCA8;
extern InputRpcBuf D_001B95C0;
extern s32 func_0012A718(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 func_00126BE0(s32);
extern void func_00154240(void);
extern s32 func_00152F00(InputDevice *device);
extern s32 func_00153050(InputDevice *device);
extern void func_00153170(s32 id);
extern void func_001536E8(InputReport *report);
extern void func_00153930(InputReport *report);

static __inline__ void updateDevices(void)
{
    s32 i;
    s32 n;
    InputDevice *device;
    InputDeviceArgs *args = &D_001B95C0.devices;

    func_0012A718(&D_001BCCA8, 1, 1, args, 0x90, args, 0x90, func_00154240, args);
    func_00126BE0(D_001BCCA8.reply);
    if (D_001BCCA8.keyboardsConnected != args->keyboards) {
        D_001BCCA8.keyboardsConnected = args->keyboards;
    }
    if (D_001BCCA8.miceConnected != args->mice) {
        D_001BCCA8.miceConnected = args->mice;
    }
    n = D_001BCCA8.keyboardCount + D_001BCCA8.mouseCount;
    for (i = 0; i < n; i++) {
        device = &D_001B95C0.devices.devices[i];
        if (device->type == 0) {
            func_00153170(device->id);
        } else if (device->type == 1) {
            func_00152F00(device);
        } else if (device->type == 2) {
            func_00153050(device);
        }
    }
}

void func_00153AF0(void);

void func_00153C30(void) {
    s32 i;
    s32 j;
    InputReport *report;
    InputReadArgs *read;

    D_001B95C0.read.max = 16;
    D_001B95C0.devices.count = D_001BCCA8.keyboardCount + D_001BCCA8.mouseCount;
    D_001B95C0.devices.mice = 0;
    D_001B95C0.devices.keyboards = 0;
    for (i = 0; i < D_001BCCA8.keyboardCount; i++) {
        D_001BCCA8.keyboards[i].device.id = -1;
    }
    for (i = 0; i < D_001BCCA8.mouseCount; i++) {
        D_001BCCA8.mice[i].device.id = -1;
    }
    func_00153AF0();
    while (D_001BCCA8.keyboardsConnected == 0 && D_001BCCA8.miceConnected == 0) {
        updateDevices();
    }
    for (;;) {
        if (D_001B95C0.devices.keyboards != D_001BCCA8.keyboardsConnected || D_001B95C0.devices.mice != D_001BCCA8.miceConnected) {
            updateDevices();
        }
        read = &D_001B95C0.read;
        func_0012A718(&D_001BCCA8, 2, 1, read, 0x1D0, read, 0x1D0, func_00154240, read);
        func_00126BE0(D_001BCCA8.reply);
        if (D_001BCCA8.closeRequest != 0) {
            if (func_0012A718(&D_001BCCA8, 4, 1, 0, 0, 0, 0, func_00154240, 0) >= 0) {
                func_00126BE0(D_001BCCA8.reply);
            }
            D_001BCCA8.closeRequest = 0;
            continue;
        }
        if (D_001BCCA8.keyboardsConnected != read->keyboards) {
            D_001BCCA8.keyboardsConnected = read->keyboards;
        }
        if (D_001BCCA8.miceConnected != read->mice) {
            D_001BCCA8.miceConnected = read->mice;
        }
        for (j = 0; j < read->count; j++) {
            report = &read->reports[j];
            if (report->type == 1) {
                func_001536E8(report);
            } else if (report->type == 2) {
                func_00153930(report);
            }
        }
    }
}
