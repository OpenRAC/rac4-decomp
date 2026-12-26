/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void signal_sema(s32);
extern s32 wait_sema(s32);

typedef struct {
    u8 pad0[4];
    s16 device_id;
    u8 pad6[8];
    u16 fE;
    s32 f10;
    u8 pad14[0xC];
    s32 read_index;
    s32 write_index;
    u8 pad28[0x14];
    u16 report_count;
    u8 pad3E[2];
    u8 reports[0x28];
} UsbMouse;

typedef struct {
    u8 pad0[0x2C];
    s32 lock_sema;
    u8 pad30[0x14];
    s32 max_mice;
    u8 pad48[0x480];
    UsbMouse mice[1];
} UsbInputState;

extern UsbInputState usb_input_state;

/* Handles one mouse report: finds the mouse by device id and appends the buttons, movement and
   optional wheel to its five-entry ring buffer. */
void usb_mouse_handle_report(u8 *report) {
    UsbMouse *mouse;
    u8 *data;
    u8 *event;
    s32 i;
    s32 next;
    s32 write_index;

    data = report + 0x14;
    for (i = 0; i < usb_input_state.max_mice; i++) {
        if (usb_input_state.mice[i].device_id == *(s16 *)(report + 6)) {
            break;
        }
    }
    if (i < usb_input_state.max_mice) {
        mouse = &usb_input_state.mice[i];
        event = (u8 *)mouse + mouse->write_index * 8 + 0x40;
        if (mouse->fE & 0x8000) {
            if (*data++ != 1) {
                return;
            }
        }
        if (*(s32 *)(report + 0xC) != 0) {
            mouse->f10 = *(s32 *)(report + 0xC);
            return;
        }
        wait_sema(usb_input_state.lock_sema);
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
        next = mouse->write_index + 1;
        mouse->write_index = next;
        write_index = next % 5;
        mouse->write_index = write_index;
        if (write_index == mouse->read_index) {
            mouse->read_index = write_index + 1;
            mouse->read_index = (write_index + 1) % 5;
        } else {
            mouse->report_count += 1;
        }
        signal_sema(usb_input_state.lock_sema);
    }
}
