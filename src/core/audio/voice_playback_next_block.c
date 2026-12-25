#include "common.h"
#include "names/core.h"

extern s32 D_002130B0[];

static s32 D_0021E080 = 0;

/* Returns the next 0x780-byte block of the 16-block playback ring and advances the ring index. */
s32 voice_playback_next_block(void) {
    s32 index = D_0021E080;
    s32 next = index + 1;
    s32 block = index * 0x780 + (s32)&D_002130B0[0];
    s32 wrapped;

    if (next >= 0) {
        wrapped = ((next ^ 0x10) == 0) ? 0 : next;
    } else {
        wrapped = 0x10;
    }
    D_0021E080 = wrapped;
    return block;
}
