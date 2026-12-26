#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 libc_memset(s32 *, s32, s32);
extern s32 usb_keyboard_events_view[];
#define D_003B1720 (D_003B1720_[0])

/* Clears six words at `usb_keyboard_events` and five bytes at +0xDC of the given object. */
void web_input_reset_keyboard(s32 object) {
    usb_keyboard_events = 0;
    libc_memset(&usb_keyboard_events + 1, 0, 0x14);
    libc_memset(object + 0xDC, 0, 5);
}
