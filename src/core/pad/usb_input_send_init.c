/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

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
    s16 result_revision;
    s32 error;
} InputInitArgs;

typedef struct {
    InputReadArgs read;
    u8 pad1C4[0x3C];
    InputDeviceArgs devices;
    u8 pad284[0x3C];
    InputInitArgs init;
} __attribute__((aligned(64))) InputRpcBuf;

extern InputState usb_input_state_full;
extern InputRpcBuf usb_input_rpc_buffer;
extern const char str_driver_version[];
extern const char str_fatal_error_library_version_and_driver[];
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 wait_sema(s32);
extern s32 libc_printf(const char *fmt, ...);
extern void usb_input_rpc_end(void);

/* Tells the input module how many keyboards and mice to serve, waits for its answer and stops the game on an error or if the
 * module is of another version. */
void usb_input_send_init(void) {
    InputRpcBuf *buffer = &usb_input_rpc_buffer;
    InputInitArgs *args;

    buffer->init.keyboards = usb_input_state_full.keyboardCount;
    buffer->init.mice = usb_input_state_full.mouseCount;
    buffer->init.version.major = 1;
    buffer->init.version.minor = 8;
    buffer->init.x2C8 = 8;
    buffer->init.result.major = 0;
    buffer->init.result.minor = 0;
    buffer->init.result_revision = 0;
    buffer->init.error = 0;
    args = &buffer->init;
    if (sce_sif_call_rpc(&usb_input_state_full, 3, 1, args, 0x20, args, 0x20, usb_input_rpc_end, args) >= 0) {
        wait_sema(usb_input_state_full.reply);
    }
    if (buffer->init.error != 0) {
        for (;;) {
        }
    }
    libc_printf(str_driver_version, usb_input_rpc_buffer.init.result.major, usb_input_rpc_buffer.init.result.minor, usb_input_rpc_buffer.init.result_revision);
    if (usb_input_rpc_buffer.init.version.major != usb_input_rpc_buffer.init.result.major || usb_input_rpc_buffer.init.version.minor != usb_input_rpc_buffer.init.result.minor) {
        libc_printf(str_fatal_error_library_version_and_driver);
        for (;;) {
        }
    }
}
