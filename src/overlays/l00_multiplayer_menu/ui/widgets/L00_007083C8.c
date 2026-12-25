#include "common.h"

/* Returns bit 0 of the halfword the callee writes (shifted right once) when the global at 0x172188 is not -1; otherwise 0. */
extern s32 func_00154F18(s32 arg0, s16 *arg1);
extern s32 D_00172188[];

/* Returns bit 1 of the USB keyboard LED state, or 0 when no keyboard is open or the read fails.
   This is probably the caps lock light. */
s32 func_L00_007083C8(void) {
    s16 leds;

    if (D_00172188[0] == -1) {
        return 0;
    }
    leds = 0;
    if (func_00154F18(D_00172188[0], &leds) != 0) {
        return 0;
    }
    return ((u16)leds >> 1) & 1;
}
