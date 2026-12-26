/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

extern void signal_sema(s32);
extern void wait_sema(s32);

typedef struct {
    s32 bits[8];
} UsbKeyBitmap;

typedef struct {
    u8 pad0[0x10];
    s32 error;
    u8 pad14[8];
    s32 state;
    u8 pad20[0xC0];
    UsbKeyBitmap held_keys;
    u8 pad100[0x10];
} UsbKeyboard;

typedef struct {
    u8 pad0[0x2C];
    s32 lock_sema;
    u8 pad30[0x10];
    s32 max_keyboards;
    u8 pad44[0x44];
    UsbKeyboard keyboards[1];
} UsbInputState;

extern UsbInputState usb_input_state;

/* Copies the 256-bit held key bitmap of keyboard 'handle' to keys. Returns 0 or an error code. */
s32 usb_keyboard_get_held_keys(s32 handle, UsbKeyBitmap *keys) {
    s32 index = handle - 1;
    UsbKeyboard *keyboard;
    s32 status;

    if (usb_input_state.max_keyboards < index || index < 0 || keys == NULL) {
        return 0x80000004;
    }
    keyboard = &usb_input_state.keyboards[index];
    switch (keyboard->state) {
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
    if (keyboard->error != 0) {
        return keyboard->error;
    }
    wait_sema(usb_input_state.lock_sema);
    *keys = keyboard->held_keys;
    signal_sema(usb_input_state.lock_sema);
    return 0;
}
