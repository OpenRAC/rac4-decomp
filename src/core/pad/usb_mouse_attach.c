/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct { u8 f0[4]; s16 f4; u8 f6[2]; u8 f8[8]; s32 f10; s32 f14; s32 f18; s32 f1c; s32 f20; s32 f24; u8 f28[0x14]; s16 f3c; u8 f3e[0x2a]; } E68;
typedef struct { u64 a; u64 b; } __attribute__((packed)) Unal16;
typedef struct { u8 pad0[0x44]; s32 n; u8 pad48[0x20]; s32 f68; u8 pad6C[0x45C]; E68 e[1]; } S;
extern S usb_input_state[];

/* Registers a newly reported mouse in a free slot. Returns 0 when it takes a slot, 1 if that
   device id is already registered or no slot is free. */
s32 usb_mouse_attach(u8 *device) {
    s32 i;
    E68 *mouse;

    for (i = 0; i < usb_input_state[0].n; i++) {
        if (usb_input_state[0].e[i].f4 == *(s16 *)(device + 4)) {
            return 1;
        }
    }
    for (i = 0; i < usb_input_state[0].n; i++) {
        if (usb_input_state[0].e[i].f4 == -1) {
            break;
        }
    }
    if (i < usb_input_state[0].n) {
        mouse = &usb_input_state[0].e[i];
        *(Unal16 *)mouse = *(Unal16 *)device;
        mouse->f1c = 1;
        mouse->f10 = 0;
        usb_input_state[0].f68 = 1;
        mouse->f20 = 0;
        mouse->f24 = 0;
        mouse->f3c = 0;
        return 0;
    }
    return 1;
}
