/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u8 usb_keyboard_modifier_keys[];

/* True when the halfword at 0x4 is one of the eight bytes of the table. */
s32 usb_keyboard_is_modifier_key(void *arg0) {
    u16 value = *(u16 *)((u8 *)arg0 + 4);
    u32 i;

    for (i = 0; i < 8; i++) {
        if (value == usb_keyboard_modifier_keys[i]) {
            return 1;
        }
    }
    return 0;
}
