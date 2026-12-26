/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern s32 mpeg_add_stream_callback(void *, u32, u64, s32, s32);

/* Registers a stream callback on the video decoder's MPEG object and returns 1. */
s32 video_dec_add_stream_callback(void *decoder, u32 stream_type, u64 arg2, s32 arg3, s32 arg4) {
    mpeg_add_stream_callback(decoder, stream_type, arg2, arg3, arg4);
    return 1;
}
