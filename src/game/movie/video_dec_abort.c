#include "common.h"
#include "names/game.h"

// Set the word at +0xA8 of the object to one.
void video_dec_abort(void *arg0) {
    *(s32 *)((u8 *)arg0 + 0xA8) = 1;
}
