/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 vi_buf_restart_dma(s32);
extern s32 video_decoder_short_view[];
#define D_221ED4 (D_221ED4_[0])

/* MPEG callback that restarts the DMA of the video input ring and returns 1. */
s32 mpeg_restart_dma_callback(void) {
    vi_buf_restart_dma(video_decoder_short + 0x48);
    return 1;
}
