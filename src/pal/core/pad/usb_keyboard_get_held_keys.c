/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

extern void func_00126BC0(s32);
extern void func_00126BE0(s32);

typedef struct {
    s32 f0[8];
} Type3;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[8];
    s32 f1C;
    u8 pad20[0xC0];
    Type3 fE0;
    u8 pad100[0x10];
} Type1;

typedef struct {
    u8 pad0[0x2C];
    s32 f2C;
    u8 pad30[0x10];
    s32 f40;
    u8 pad44[0x44];
    Type1 f88[1];
} Type2;

extern Type2 usb_input_state;

/* Copies the 256-bit held key bitmap of keyboard 'handle' to keys. Returns 0 or an error code. */
s32 usb_keyboard_get_held_keys(s32 handle, Type3 *keys) {
    s32 index = handle - 1;
    Type1 *keyboard;
    s32 status;

    if (usb_input_state.f40 < index || index < 0 || keys == NULL) {
        return 0x80000004;
    }
    keyboard = &usb_input_state.f88[index];
    switch (keyboard->f1C) {
    case 4:
        status = 1;
        break;
    case 1:
    case 2:
        status = 0x8000000F;
        break;
    case 6:
        status = 0x80000006;
        break;
    default:
        status = 0x80000000;
        break;
    }
    if (status != 1) {
        return status;
    }
    if (keyboard->f10 != 0) {
        return keyboard->f10;
    }
    func_00126BE0(usb_input_state.f2C);
    *keys = keyboard->fE0;
    func_00126BC0(usb_input_state.f2C);
    return 0;
}
