/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

extern void vi_buf_end_put(void *, s32);

/* Records that byte_count bytes were written into the video decoder's input ring. */
void video_dec_end_put(u8 *decoder, s32 byte_count) {
    vi_buf_end_put(decoder + 0x48, byte_count);
}
