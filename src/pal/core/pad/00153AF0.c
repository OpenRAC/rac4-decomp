/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/core.h"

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
    s16 patch;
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
    InputVersion result;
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
extern char D_001A44C8[];
extern char D_001A44E8[];
extern s32 libc_printf(const char *, ...);
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 func_00126BE0(s32);
extern void func_00154240(void);

/* Starts the input module with the device counts and halts when it reports an error or another version. */
void func_00153AF0__pal(void)
{
    D_001B95C0.init.keyboards = D_001BCCA8.keyboardCount;
    D_001B95C0.init.mice = D_001BCCA8.mouseCount;
    D_001B95C0.init.version.major = 1;
    D_001B95C0.init.version.minor = 8;
    D_001B95C0.init.version.patch = 8;
    D_001B95C0.init.result.major = 0;
    D_001B95C0.init.result.minor = 0;
    D_001B95C0.init.result.patch = 0;
    D_001B95C0.init.error = 0;
    if (sce_sif_call_rpc(&D_001BCCA8, 3, 1, &D_001B95C0.init, 0x20, &D_001B95C0.init, 0x20, func_00154240, &D_001B95C0.init) >= 0) {
        func_00126BE0(D_001BCCA8.reply);
    }
    if (D_001B95C0.init.error != 0) {
        for (;;) {
        }
    }
    libc_printf(D_001A44C8, D_001B95C0.init.result.major, D_001B95C0.init.result.minor, D_001B95C0.init.result.patch);
    if (D_001B95C0.init.version.major != D_001B95C0.init.result.major || D_001B95C0.init.version.minor != D_001B95C0.init.result.minor) {
        libc_printf(D_001A44E8);
        for (;;) {
        }
    }
}
