#include "common.h"
#include "names/game.h"

void vi_buf_begin_put(s32);                               /* extern */

/* Gets the writable space of the video decoder's input ring, which is at +0x48 of the decoder. */
void func_L00_00683D08(s32 decoder) {
    vi_buf_begin_put(decoder + 0x48);
}
