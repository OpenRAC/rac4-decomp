/* cflags: -G16 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

s32 voice_playback_draining[3] = {0};
extern u8 voice_playback_queued_blocks[];
extern u8 voice_playback_cooldowns[3];

/* Clear expired slots and decrement the cooldown for unblocked slots. */
void voice_playback_queues_expire(void)
{
    u8 *blocked = voice_playback_queued_blocks;
    s32 slot;
    for (slot = 0; slot < 3; slot++) {
        if (voice_playback_draining[slot] == 1 && *(u8 *)((u32)slot + (u32)blocked) == 0) {
            if (voice_playback_cooldowns[slot] == 0) {
                voice_playback_draining[slot] = 0;
            } else {
                voice_playback_cooldowns[slot]--;
            }
        }
    }
}
