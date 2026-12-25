/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_004F11F8(s32);
extern s32 D_221ED4_[];
#define D_221ED4 (D_221ED4_[0])

/* MPEG callback that stops the DMA of the video input ring and returns 1. */
s32 mpeg_stop_dma_callback(void) {
    func_004F11F8(D_221ED4 + 0x48);
    return 1;
}
