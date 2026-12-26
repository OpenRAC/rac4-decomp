#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u8 voice_playback_queued_blocks_short[];
s32 voice_playback_draining = 0;

// Check three entries: where the word is 1 the byte must be zero, otherwise the byte must be below 5; a failing check returns 1, and passing all three returns 0.
s32 voice_playback_has_audio(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if ((&voice_playback_draining)[i] == 1) {
            if (voice_playback_queued_blocks_short[i] != 0) {
                return 1;
            }
        } else if (voice_playback_queued_blocks_short[i] >= 5) {
            return 1;
        }
    }
    return 0;
}
