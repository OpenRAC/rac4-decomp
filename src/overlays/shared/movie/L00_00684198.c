#include "common.h"

extern s32 D_00222FA4;

void func_004F11F8(s32);                               /* extern */

/* Stops the input DMA of the video decoder at D_00222FA4 and returns 1. */
s32 func_L00_00684198(void) {
    func_004F11F8(D_00222FA4 + 0x48);
    return 1;
}
