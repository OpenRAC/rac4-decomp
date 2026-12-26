#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void vi_buf_end_put(s32);                               /* extern */

/* Records bytes written of the video decoder's input ring, which is at +0x48 of the decoder. */
void video_dec_end_put_level(s32 decoder) {
    vi_buf_end_put(decoder + 0x48);
}
