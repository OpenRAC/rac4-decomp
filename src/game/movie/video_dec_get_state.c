#include "common.h"
#include "names/game.h"

// Return the word at +0xA8.
s32 video_dec_get_state(void *arg0) {
    return *(s32 *)((u8 *)arg0 + 0xA8);
}
