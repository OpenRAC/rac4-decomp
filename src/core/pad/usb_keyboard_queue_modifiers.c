/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_001901A8 and func_001908B0. */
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

extern InputState usb_input_state;
extern InputRpcBuf usb_input_rpc_buffer;
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 wait_sema(s32);
extern void usb_input_rpc_end(void);
extern s32 usb_keyboard_attach(u8 *device);
extern s32 usb_mouse_attach(u8 *device);
extern void usb_input_disconnect_device(s32 id);
extern void usb_keyboard_handle_report(InputReport *report);
extern void usb_mouse_handle_report(u8 *report);

static __inline__ void updateKey(Keyboard *keyboard, u8 key, s32 action)
{
    s32 index = key >> 3;
    u8 mask = 1 << (key & 7);
    u8 bits = keyboard->held[index];

    switch (action) {
    case 1:
    case 3:
        bits |= mask;
        break;
    case 2:
        bits &= ~mask;
        break;
    }
    keyboard->held[index] = bits;
}

static __inline__ s32 queueKey(Keyboard *keyboard, InputReport *report, u8 key, s32 action)
{
    KeyQueue *queue = &keyboard->queue;
    s32 index = queue->count;

    updateKey(keyboard, key, action);
    if (queue->count >= 10) {
        return 0x8000000D;
    }
    queue->events[index].time = report->time;
    queue->events[index].key = key;
    queue->events[index].leds = report->leds;
    queue->events[index].modifiers = report->modifiers;
    queue->events[index].action = action;
    queue->count++;
    return 0;
}

extern u8 usb_keyboard_modifier_keys[8];

/* Queues a press or release event for each of the eight modifier keys whose bit changed since
   the last report, and updates the held key bitmap. */
void usb_keyboard_queue_modifiers(Keyboard *keyboard, InputReport *report) {
    u8 previous = keyboard->modifiers;
    u8 modifiers = report->modifiers;
    u8 changed = previous ^ modifiers;
    s32 i;

    for (i = 0; i < 8; i++) {
        u8 mask = 1 << i;

        if (changed & mask) {
            u8 key = usb_keyboard_modifier_keys[i];
            s32 action = (modifiers & mask) ? 1 : 2;

            queueKey(keyboard, report, key, action);

            updateKey(keyboard, key, action);
        }
    }
}

static __inline__ void updateDevices(void)
{
    s32 i;
    s32 n;
    InputDevice *device;
    InputDeviceArgs *args = &usb_input_rpc_buffer.devices;

    sce_sif_call_rpc(&usb_input_state, 1, 1, args, 0x90, args, 0x90, usb_input_rpc_end, args);
    wait_sema(usb_input_state.reply);
    if (usb_input_state.keyboardsConnected != args->keyboards) {
        usb_input_state.keyboardsConnected = args->keyboards;
    }
    if (usb_input_state.miceConnected != args->mice) {
        usb_input_state.miceConnected = args->mice;
    }
    n = usb_input_state.keyboardCount + usb_input_state.mouseCount;
    for (i = 0; i < n; i++) {
        device = &usb_input_rpc_buffer.devices.devices[i];
        if (device->type == 0) {
            usb_input_disconnect_device(device->id);
        } else if (device->type == 1) {
            usb_keyboard_attach((u8 *)device);
        } else if (device->type == 2) {
            usb_mouse_attach((u8 *)device);
        }
    }
}

void usb_input_send_init(void);

/* Body of the keyboard and mouse thread: waits for a device to be connected, then loops forever
   reading reports and passing them to the keyboard or mouse handler. */
void usb_input_thread(void *unused) {
    s32 i;
    s32 j;
    InputReport *report;
    InputReadArgs *read;

    usb_input_rpc_buffer.read.max = 16;
    usb_input_rpc_buffer.devices.count = usb_input_state.keyboardCount + usb_input_state.mouseCount;
    usb_input_rpc_buffer.devices.mice = 0;
    usb_input_rpc_buffer.devices.keyboards = 0;
    for (i = 0; i < usb_input_state.keyboardCount; i++) {
        usb_input_state.keyboards[i].device.id = -1;
    }
    for (i = 0; i < usb_input_state.mouseCount; i++) {
        usb_input_state.mice[i].device.id = -1;
    }
    usb_input_send_init();
    while (usb_input_state.keyboardsConnected == 0 && usb_input_state.miceConnected == 0) {
        updateDevices();
    }
    for (;;) {
        if (usb_input_rpc_buffer.devices.keyboards != usb_input_state.keyboardsConnected || usb_input_rpc_buffer.devices.mice != usb_input_state.miceConnected) {
            updateDevices();
        }
        read = &usb_input_rpc_buffer.read;
        sce_sif_call_rpc(&usb_input_state, 2, 1, read, 0x1D0, read, 0x1D0, usb_input_rpc_end, read);
        wait_sema(usb_input_state.reply);
        if (usb_input_state.closeRequest != 0) {
            if (sce_sif_call_rpc(&usb_input_state, 4, 1, 0, 0, 0, 0, usb_input_rpc_end, 0) >= 0) {
                wait_sema(usb_input_state.reply);
            }
            usb_input_state.closeRequest = 0;
            continue;
        }
        if (usb_input_state.keyboardsConnected != read->keyboards) {
            usb_input_state.keyboardsConnected = read->keyboards;
        }
        if (usb_input_state.miceConnected != read->mice) {
            usb_input_state.miceConnected = read->mice;
        }
        for (j = 0; j < read->count; j++) {
            report = &read->reports[j];
            if (report->type == 1) {
                usb_keyboard_handle_report(report);
            } else if (report->type == 2) {
                usb_mouse_handle_report((u8 *)report);
            }
        }
    }
}
