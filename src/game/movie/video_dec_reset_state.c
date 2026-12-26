#include "common.h"
#include "names/game.h"

// Clear the word at +0xA8.
void video_dec_reset_state(void *arg0) {
    *(s32 *)((u8 *)arg0 + 0xA8) = 0;
}
