#include "common.h"
#include "names/core.h"
#include "names/levels.h"
#include "names/resident_data.h"

/* Returns bit 0 of the halfword the callee writes (shifted right once) when the global at 0x172188 is not -1; otherwise 0. */
extern s32 usb_keyboard_get_leds(s32 arg0, s16 *arg1);
extern s32 usb_keyboard_device_id[];

/* Returns bit 1 of the USB keyboard LED state, or 0 when no keyboard is open or the read fails.
   This is probably the caps lock light. */
s32 usb_keyboard_caps_lock_is_on(void) {
    s16 leds;

    if (usb_keyboard_device_id[0] == -1) {
        return 0;
    }
    leds = 0;
    if (usb_keyboard_get_leds(usb_keyboard_device_id[0], &leds) != 0) {
        return 0;
    }
    return ((u16)leds >> 1) & 1;
}
