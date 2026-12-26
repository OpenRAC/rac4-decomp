#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern u8 sound_system_short[];
s32 sound_reverb_changes_enabled = 0;
/* When `sound_reverb_changes_enabled` is set, stores the new reverb settings in the sound state and flags those that
   changed. */
void sound_set_reverb_level(s32 value, s32 reverb_type, s32 reverb_depth, s32 reverb_delay, s32 reverb_feedback) {
    u8 *sound;
    u8 dirty;
    if (sound_reverb_changes_enabled == 0) {
        return;
    }
    sound = sound_system_short;
    *(s32 *)(sound + 0x2A8) = value;
    if (sound[0x40] != reverb_type) {
        dirty = sound[0x43];
        sound[0x40] = reverb_type;
        sound[0x43] = dirty | 1;
    }
    if (*(s32 *)(sound + 0x2AC) != reverb_depth) {
        dirty = sound[0x43];
        *(s32 *)(sound + 0x2AC) = reverb_depth;
        sound[0x43] = dirty | 4;
    }
    if (sound[0x41] != reverb_delay || sound[0x42] != reverb_feedback) {
        dirty = sound[0x43];
        sound[0x42] = reverb_feedback;
        sound[0x41] = reverb_delay;
        sound[0x43] = dirty | 2;
    }
}
