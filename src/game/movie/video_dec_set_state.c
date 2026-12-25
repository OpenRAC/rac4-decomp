#include "common.h"
#include "names/game.h"

/* Sets the video decoder's state and returns the previous one. */
s32 video_dec_set_state(u8 *decoder, s32 state) {
    s32 previous = *(s32 *)(decoder + 0xA8);
    *(s32 *)(decoder + 0xA8) = state;
    return previous;
}
