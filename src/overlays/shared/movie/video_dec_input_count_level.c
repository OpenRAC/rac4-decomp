#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void vi_buf_count(s32);                               /* extern */

/* Gets the number of queued bytes of the video decoder's input ring, which is at +0x48 of the
   decoder. */
void video_dec_input_count_level(s32 decoder) {
    vi_buf_count(decoder + 0x48);
}
