/* cflags: -G0 */
/* C adapted from rac3-decomp func_003B2478 (NTSC-U func_003ACED0, commit 403f30a9) */
#include "common.h"
#include "names/game.h"

extern void func_004F1C50(void *);
extern s32 func_004F2048();
extern s32 func_004F2070();
extern s32 mpeg_stop_dma_callback();
extern s32 mpeg_restart_dma_callback();
extern s32 func_004F20F0();
extern s32 vi_buf_create(void *, s32, s32, s32, s32, s32);
extern void func_001415E8(void);
extern void func_00142248(s32, s32, void *, s32);
/* Sets up the video decoder: registers its MPEG callbacks and creates its input ring. Returns 1. */
s32 video_dec_create(s32 decoder, s32 arg1, s32 arg2, s32 data, s32 tags, s32 block_count, s32 time_stamps, s32 time_stamp_max) {
    func_001415E8();
    func_00142248(decoder, 0, &func_004F2048, 0);
    func_00142248(decoder, 1, &func_004F2070, 0);
    func_00142248(decoder, 2, &mpeg_stop_dma_callback, 0);
    func_00142248(decoder, 3, &mpeg_restart_dma_callback, 0);
    func_00142248(decoder, 5, &func_004F20F0, 0);
    func_004F1C50((void *)decoder);
    vi_buf_create((void *)(decoder + 0x48), data, tags, block_count, time_stamps, time_stamp_max);
    return 1;
}
