/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void signal_sema(s32);
extern void wait_sema(s32);

typedef struct {
    u8 pad0[0x14];
    s32 handle;
    u8 pad1[4];
    s32 state;
    u8 pad2[0xF0];
} UsbKeyboard;

typedef struct {
    u8 pad0[0x2C];
    s32 lock_sema;
    u8 pad1[0x10];
    s32 max_keyboards;
    u8 pad2[0x14];
    s32 open_count;
    u8 pad3[0x2C];
    UsbKeyboard keyboards[1];
} UsbInputState;

extern UsbInputState usb_input_state;

/* Closes keyboard 'handle': releases it and returns its slot to state 1. Returns 0, or
   0x80000004 for a bad handle. */
s32 usb_keyboard_close(s32 handle) {
    s32 index = handle - 1;
    UsbKeyboard *keyboard;

    if ((usb_input_state.max_keyboards < index) || (index < 0)) {
        return 0x80000004;
    }
    keyboard = (UsbKeyboard *)((u8 *)&usb_input_state + (((index << 4) + index) << 4) + 0x88);
    wait_sema(usb_input_state.lock_sema);
    if ((keyboard->handle != 0) && (keyboard->handle == handle)) {
        usb_input_state.open_count = usb_input_state.open_count - 1;
        keyboard->handle = 0;
    }
    if (keyboard->state == 4) {
        keyboard->state = 1;
    }
    signal_sema(usb_input_state.lock_sema);
    return 0;
}
