/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 vi_buf_count(s32);

/* Returns the number of bytes waiting in the video decoder's input ring; the value passes
   through from the ring's count. */
void video_dec_input_count(s32 decoder) {
    vi_buf_count(decoder + 0x48);
}
