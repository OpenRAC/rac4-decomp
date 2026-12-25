/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void func_00126BC0(s32);
extern s32 func_00126BE0(s32);

typedef struct {
    u8 pad0[4];
    s16 f4;
    u8 pad6[8];
    u16 fE;
    s32 f10;
    u8 pad14[0xC];
    s32 f20;
    s32 f24;
    u8 pad28[0x14];
    u16 f3C;
    u8 pad3E[2];
    u8 f40[0x28];
} Type2;

typedef struct {
    u8 pad0[0x2C];
    s32 f2C;
    u8 pad30[0x14];
    s32 f44;
    u8 pad48[0x480];
    Type2 e[1];
} Type1;

extern Type1 usb_input_state;

/* Handles one mouse report: finds the mouse by device id and appends the buttons, movement and
   optional wheel to its five-entry ring buffer. */
void usb_mouse_handle_report(u8 *report) {
    Type2 *mouse;
    u8 *data;
    u8 *event;
    s32 i;
    s32 next;
    s32 write_index;

    data = report + 0x14;
    for (i = 0; i < usb_input_state.f44; i++) {
        if (usb_input_state.e[i].f4 == *(s16 *)(report + 6)) {
            break;
        }
    }
    if (i < usb_input_state.f44) {
        mouse = &usb_input_state.e[i];
        event = (u8 *)mouse + mouse->f24 * 8 + 0x40;
        if (mouse->fE & 0x8000) {
            if (*data++ != 1) {
                return;
            }
        }
        if (*(s32 *)(report + 0xC) != 0) {
            mouse->f10 = *(s32 *)(report + 0xC);
            return;
        }
        func_00126BE0(usb_input_state.f2C);
        *(s32 *)event = *(s32 *)report;
        event[4] = *data;
        data += 1;
        event[5] = *data;
        data += 1;
        event[6] = *data;
        data += 1;
        if (mouse->fE & 0x4000) {
            event[7] = *data;
        }
        next = mouse->f24 + 1;
        mouse->f24 = next;
        write_index = next % 5;
        mouse->f24 = write_index;
        if (write_index == mouse->f20) {
            mouse->f20 = write_index + 1;
            mouse->f20 = (write_index + 1) % 5;
        } else {
            mouse->f3C += 1;
        }
        func_00126BC0(usb_input_state.f2C);
    }
}
