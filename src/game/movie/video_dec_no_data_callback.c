/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 movie_thread_yield();
s32 vi_buf_add_dma(s32);
extern s32 video_decoder_short_view[];
#define D_221ED4 (D_221ED4_[0])

/* MPEG callback for running out of input: switches threads and feeds more of the ring to DMA.
   Returns 1. */
s32 video_dec_no_data_callback(s32 a0, s32 a1, s32 a2) {
    movie_thread_yield();
    vi_buf_add_dma(video_decoder_short + 0x48);
    return 1;
}
