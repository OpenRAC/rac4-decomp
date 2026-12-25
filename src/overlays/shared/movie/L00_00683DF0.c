#include "common.h"
#include "names/game.h"

void vi_buf_count(s32);                               /* extern */

/* Gets the number of queued bytes of the video decoder's input ring, which is at +0x48 of the
   decoder. */
void func_L00_00683DF0(s32 decoder) {
    vi_buf_count(decoder + 0x48);
}
