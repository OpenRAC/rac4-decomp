/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_00142230(s32);
s32 video_dec_input_count();

/* Returns whether the decoder's input ring is empty and the MPEG decoder reports nothing left to
   show. */
s32 video_dec_is_flushed(s32 decoder) {
    s32 flushed;

    flushed = 0;
    if (video_dec_input_count() == 0) {
        flushed = func_00142230(decoder) != 0;
    }
    return flushed;
}
