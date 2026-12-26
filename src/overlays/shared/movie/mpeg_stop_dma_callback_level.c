#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 movie_video_decoder;

void vi_buf_stop_dma(s32);                               /* extern */

/* Stops the input DMA of the video decoder at `movie_video_decoder` and returns 1. */
s32 mpeg_stop_dma_callback_level(void) {
    vi_buf_stop_dma(movie_video_decoder + 0x48);
    return 1;
}
