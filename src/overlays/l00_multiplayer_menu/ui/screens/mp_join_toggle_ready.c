#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern u8 main_pad_short[];

/* Toggles the ready flag of each joined slot whose pad presses button bit 0x40; slot 0's pad
   only counts once its button has been released. */
void mp_join_toggle_ready(u8 *menu) {
    u32 i = 0;
    u8 *pads = (u8 *)main_pad_short;
    s32 stride = 0x5C0;
    u8 *ready = menu + 0x294;
    s32 *p = (s32 *)(menu + 0x264);
    do {
        s32 pad = *p;
        i += 1;
        if (~pad != 0 && (*(s32 *)(pads + pad * stride + 0x1A8) & 0x40) && (pad != 0 || menu[0x298] != 0)) {
            *ready ^= 1;
        }
        p += 1;
        ready += 1;
    } while (i < 4);
}
