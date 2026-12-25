#include "common.h"
#include "names/core.h"

/* Empties a keyboard's key event queue by zeroing its start and count. */
void usb_keyboard_clear_events(u8 *keyboard) {
    *(s16 *)(keyboard + 0x26) = 0;
    *(s16 *)(keyboard + 0x24) = 0;
}
