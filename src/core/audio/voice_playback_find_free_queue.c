#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u8 voice_playback_queued_blocks_short[];
extern u8 voice_playback_cooldowns_short[3];

/* Returns the first of three slots whose two flag bytes are both clear, or -1. */
s32 voice_playback_find_free_queue(void) {
    s32 ret = -1;
    s32 i;

    for (i = 0; i < 3; i++) {
        if (voice_playback_queued_blocks_short[i] == 0 && voice_playback_cooldowns_short[i] == 0) {
            ret = i;
            break;
        }
    }
    return ret;
}
