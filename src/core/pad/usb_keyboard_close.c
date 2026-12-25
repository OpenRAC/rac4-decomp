/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void func_00126BC0(s32);
extern void func_00126BE0(s32);

typedef struct {
    u8 pad0[0x14];
    s32 f14;
    u8 pad1[4];
    s32 f1c;
    u8 pad2[0xF0];
} Type1;

typedef struct {
    u8 pad0[0x2C];
    s32 f2C;
    u8 pad1[0x10];
    s32 f40;
    u8 pad2[0x14];
    s32 f58;
    u8 pad3[0x2C];
    Type1 f88[1];
} Type2;

extern Type2 usb_input_state;

/* Closes keyboard 'handle': releases it and returns its slot to state 1. Returns 0, or
   0x80000004 for a bad handle. */
s32 usb_keyboard_close(s32 handle) {
    s32 index = handle - 1;
    Type1 *keyboard;

    if ((usb_input_state.f40 < index) || (index < 0)) {
        return 0x80000004;
    }
    keyboard = (Type1 *)((u8 *)&usb_input_state + (((index << 4) + index) << 4) + 0x88);
    func_00126BE0(usb_input_state.f2C);
    if ((keyboard->f14 != 0) && (keyboard->f14 == handle)) {
        usb_input_state.f58 = usb_input_state.f58 - 1;
        keyboard->f14 = 0;
    }
    if (keyboard->f1c == 4) {
        keyboard->f1c = 1;
    }
    func_00126BC0(usb_input_state.f2C);
    return 0;
}
