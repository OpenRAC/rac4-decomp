#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 voice_player_playback_buffers[];

static s32 voice_playback_fill_index = 0;

/* Returns the next 0x780-byte block of the 16-block playback ring and advances the ring index. */
s32 voice_playback_next_block(void) {
    s32 index = voice_playback_fill_index;
    s32 next = index + 1;
    s32 block = index * 0x780 + (s32)&voice_player_playback_buffers[0];
    s32 wrapped;

    if (next >= 0) {
        wrapped = ((next ^ 0x10) == 0) ? 0 : next;
    } else {
        wrapped = 0x10;
    }
    voice_playback_fill_index = wrapped;
    return block;
}
