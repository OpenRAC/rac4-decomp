/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct { u8 f0[4]; s16 device_id; u8 f6[2]; u8 f8[8]; s32 f10; s32 f14; s32 f18; s32 state; s32 read_index; s32 write_index; u8 f28[0x14]; s16 f3c; u8 f3e[0x2a]; } UsbMouse;
typedef struct { u64 a; u64 b; } __attribute__((packed)) Unal16;
typedef struct { u8 pad0[0x44]; s32 max_mice; u8 pad48[0x20]; s32 f68; u8 pad6C[0x45C]; UsbMouse mice[1]; } UsbInputState;
extern UsbInputState usb_input_state[];

/* Registers a newly reported mouse in a free slot. Returns 0 when it takes a slot, 1 if that
   device id is already registered or no slot is free. */
s32 usb_mouse_attach(u8 *device) {
    s32 i;
    UsbMouse *mouse;

    for (i = 0; i < usb_input_state[0].max_mice; i++) {
        if (usb_input_state[0].mice[i].device_id == *(s16 *)(device + 4)) {
            return 1;
        }
    }
    for (i = 0; i < usb_input_state[0].max_mice; i++) {
        if (usb_input_state[0].mice[i].device_id == -1) {
            break;
        }
    }
    if (i < usb_input_state[0].max_mice) {
        mouse = &usb_input_state[0].mice[i];
        *(Unal16 *)mouse = *(Unal16 *)device;
        mouse->state = 1;
        mouse->f10 = 0;
        usb_input_state[0].f68 = 1;
        mouse->read_index = 0;
        mouse->write_index = 0;
        mouse->f3c = 0;
        return 0;
    }
    return 1;
}
