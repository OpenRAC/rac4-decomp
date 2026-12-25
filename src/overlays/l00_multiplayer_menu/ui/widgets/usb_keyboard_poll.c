#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void *libc_memset(void *, s32, s32);
extern s32 usb_keyboard_open(s32 arg0, s32 *arg1);
extern s32 usb_keyboard_read_events(s32, void *);
extern void usb_keyboard_events_to_chars(s32, void *, void *);
extern s32 func_00154C00(s32, void *);
extern s32 usb_keyboard_close(s32 arg0);
extern void usb_keyboard_get_held_keys(s32, void *);
extern s32 D_003B1720[];
extern s32 D_172160[];

typedef struct {
    u16 unk0;
    u16 unk2;
    u8 pad[0xAC];
} Info;

/* Polls the USB keyboard: opens it when none is open and one is present, otherwise turns its
   events into characters and closes it if reading fails. Returns the first word of the character
   buffer. */
s32 usb_keyboard_poll(void) {
    u8 held_keys[0x20];
    u8 keyboard_info[0x10];
    Info events;
    s32 i;

    libc_memset(D_003B1720, 0, 0x18);
    if (D_172160[10] == -1) {
        if (func_00154C00(0, keyboard_info) == 0) {
            usb_keyboard_open(0, &D_172160[10]);
        }
    } else if (usb_keyboard_read_events(D_172160[10], &events) == 0) {
        if (events.unk2 != 0) {
            usb_keyboard_events_to_chars(D_172160[10], &events, D_003B1720);
            for (i = events.unk2; i != 0; i--) {
            }
            usb_keyboard_get_held_keys(D_172160[10], held_keys);
        }
    } else {
        usb_keyboard_close(D_172160[10]);
        D_172160[10] = -1;
    }
    return D_003B1720[0];
}
