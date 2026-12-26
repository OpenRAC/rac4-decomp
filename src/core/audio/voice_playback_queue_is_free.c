/* cflags: -G16 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

s32 voice_playback_draining[3] = {0};
extern u8 voice_playback_queued_blocks[];
extern u8 voice_playback_cooldowns[3];

/* A slot is available when it is unblocked and any active cooldown has expired. */
s32 voice_playback_queue_is_free(s32 slot)
{
    if (voice_playback_draining[slot] == 1) {
        if (voice_playback_queued_blocks[slot] == 0 && voice_playback_cooldowns[slot] == 0) {
            return 1;
        }
        return 0;
    }
    if (voice_playback_queued_blocks[slot] == 0) {
        return 1;
    }
    return 0;
}

