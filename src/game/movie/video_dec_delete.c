#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern void mpeg_delete(s32 a);
extern void vi_buf_delete(s32 a);

/* Deletes the video decoder's input ring and its MPEG object, then returns 1. */
s32 video_dec_delete(s32 decoder) {
    vi_buf_delete(decoder + 0x48);
    mpeg_delete(decoder);
    return 1;
}
