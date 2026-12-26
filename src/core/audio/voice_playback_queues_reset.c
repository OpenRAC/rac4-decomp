#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s8 voice_playback_cooldowns;
extern s8 voice_playback_queued_blocks[];
extern s32 voice_playback_draining_second;
extern s32 voice_playback_draining_third;
extern s8 voice_playback_third_slot_cooldown;
extern s8 voice_playback_second_slot_cooldown;

static s32 voice_playback_draining = 0;

/* Clears the global flag bytes and counters. */
void voice_playback_queues_reset(void) {
    voice_playback_draining = 0;
    voice_playback_queued_blocks[0] = 0;
    voice_playback_queued_blocks[2] = 0;
    voice_playback_queued_blocks[1] = 0;
    voice_playback_draining_second = 0;
    voice_playback_draining_third = 0;
    voice_playback_third_slot_cooldown = 0;
    voice_playback_second_slot_cooldown = 0;
    voice_playback_cooldowns = 0;
}
