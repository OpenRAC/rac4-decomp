/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void libc_memset(void *, s32, s32);

typedef struct { u8 f0[4]; s16 device_id; u8 f6[2]; u8 f8[8]; s32 f10; u8 f14[8]; s32 state; u8 f20[4]; s16 f24; s16 event_count; u8 f28[0xB8]; u8 fe0[0x20]; s32 f100; u8 f104[8]; u8 f10c[4]; } UsbKeyboard;
typedef struct { u64 a; u64 b; } __attribute__((packed)) Unal16;
typedef struct { u8 pad0[0x40]; s32 max_keyboards; u8 pad44[0x20]; s32 f64; u8 pad68[0x20]; UsbKeyboard keyboards[1]; } UsbInputState;
extern UsbInputState usb_input_state[];

/* Registers a newly reported keyboard in a free slot. Returns 0 when it takes a slot, 1 if that
   device id is already registered or no slot is free. */
s32 usb_keyboard_attach(u8 *device) {
    s32 i;
    UsbKeyboard *keyboard;

    for (i = 0; i < usb_input_state[0].max_keyboards; i++) {
        if (usb_input_state[0].keyboards[i].device_id == *(s16 *)(device + 4)) {
            return 1;
        }
    }
    for (i = 0; i < usb_input_state[0].max_keyboards; i++) {
        if (usb_input_state[0].keyboards[i].device_id == -1) {
            break;
        }
    }
    if (i < usb_input_state[0].max_keyboards) {
        keyboard = &usb_input_state[0].keyboards[i];
        *(Unal16 *)keyboard = *(Unal16 *)device;
        keyboard->state = 1;
        keyboard->f10 = 0;
        usb_input_state[0].f64 = 1;
        keyboard->f100 = 0;
        libc_memset(keyboard->f104, 0, 8);
        keyboard->event_count = 0;
        keyboard->f24 = 0;
        libc_memset(keyboard->fe0, 0, 0x20);
        return 0;
    }
    return 1;
}
