#include "common.h"
#include "names/game.h"

extern s32 D_00222FA4;

void vi_buf_restart_dma(s32);                               /* extern */

/* Restarts the input DMA of the video decoder at D_00222FA4 and returns 1. */
s32 func_L00_006841C0(void) {
    vi_buf_restart_dma(D_00222FA4 + 0x48);
    return 1;
}
