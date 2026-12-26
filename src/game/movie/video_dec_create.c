/* cflags: -G0 */
/* C adapted from rac3-decomp func_003B2478 (NTSC-U func_003ACED0, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern void video_dec_reset_state(void *);
extern s32 video_dec_error_callback();
extern s32 video_dec_no_data_callback();
extern s32 mpeg_stop_dma_callback();
extern s32 mpeg_restart_dma_callback();
extern s32 mpeg_time_stamp_callback();
extern s32 vi_buf_create(void *, s32, s32, s32, s32, s32);
extern void mpeg_create(void);
extern void mpeg_add_callback(s32, s32, void *, s32);
/* Sets up the video decoder: registers its MPEG callbacks and creates its input ring. Returns 1. */
s32 video_dec_create(s32 decoder, s32 arg1, s32 arg2, s32 data, s32 tags, s32 block_count, s32 time_stamps, s32 time_stamp_max) {
    mpeg_create();
    mpeg_add_callback(decoder, 0, &video_dec_error_callback, 0);
    mpeg_add_callback(decoder, 1, &video_dec_no_data_callback, 0);
    mpeg_add_callback(decoder, 2, &mpeg_stop_dma_callback, 0);
    mpeg_add_callback(decoder, 3, &mpeg_restart_dma_callback, 0);
    mpeg_add_callback(decoder, 5, &mpeg_time_stamp_callback, 0);
    video_dec_reset_state((void *)decoder);
    vi_buf_create((void *)(decoder + 0x48), data, tags, block_count, time_stamps, time_stamp_max);
    return 1;
}
