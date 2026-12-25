/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void libc_memset(void *, s32, s32);

typedef struct { u8 f0[4]; s16 f4; u8 f6[2]; u8 f8[8]; s32 f10; u8 f14[8]; s32 f1c; u8 f20[4]; s16 f24; s16 f26; u8 f28[0xB8]; u8 fe0[0x20]; s32 f100; u8 f104[8]; u8 f10c[4]; } E110;
typedef struct { u64 a; u64 b; } __attribute__((packed)) Unal16;
typedef struct { u8 pad0[0x40]; s32 n; u8 pad44[0x20]; s32 f64; u8 pad68[0x20]; E110 e[1]; } S;
extern S usb_input_state[];

/* Registers a newly reported keyboard in a free slot. Returns 0 when it takes a slot, 1 if that
   device id is already registered or no slot is free. */
s32 usb_keyboard_attach(u8 *device) {
    s32 i;
    E110 *keyboard;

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
        keyboard = &usb_input_state[0].e[i];
        *(Unal16 *)keyboard = *(Unal16 *)device;
        keyboard->f1c = 1;
        keyboard->f10 = 0;
        usb_input_state[0].f64 = 1;
        keyboard->f100 = 0;
        libc_memset(keyboard->f104, 0, 8);
        keyboard->f26 = 0;
        keyboard->f24 = 0;
        libc_memset(keyboard->fe0, 0, 0x20);
        return 0;
    }
    return 1;
}
