/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

extern void vi_buf_begin_put(void *, s32 *, s32 *, s32 *, s32 *);

/* Gets the writable spans of the video decoder's input ring. */
void video_dec_begin_put(u8 *decoder, s32 *first, s32 *first_size, s32 *second, s32 *second_size) {
    vi_buf_begin_put(decoder + 0x48, first, first_size, second, second_size);
}
