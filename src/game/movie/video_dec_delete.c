#include "common.h"
#include "names/game.h"

extern void func_00142140(s32 a);
extern void vi_buf_delete(s32 a);

/* Deletes the video decoder's input ring and its MPEG object, then returns 1. */
s32 video_dec_delete(s32 decoder) {
    vi_buf_delete(decoder + 0x48);
    func_00142140(decoder);
    return 1;
}
