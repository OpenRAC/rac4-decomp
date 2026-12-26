/* cflags: -O2 -G0 -Wuninitialized */
#include "pal/profile_001721E0.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"


s32 usb_keyboard_get_leds(s32 handle, s16 *flags);

/* Returns bit 1 of the USB keyboard LED state, or 0 when no keyboard is open or the read fails.
   This is probably the caps lock light. */
s32 usb_keyboard_caps_lock_is_on(void) {
    s16 flags;

    if (online_session_state_pal.region20.words.f28 != -1) {
        flags = 0;
        if (usb_keyboard_get_leds(online_session_state_pal.region20.words.f28, &flags) == 0) {
            return ((u16)flags >> 1) & 1;
        }
    }
    return 0;
}
