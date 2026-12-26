#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 func_L00_0066A9F8();
extern s32 func_L00_0066CE90();
extern s32 level_sound_index_offset;
extern s32 level_sound_count;
extern s32 level_sound_records;
extern u8 sound_system_short[];

/* Plays a level sound by index on a moby, records the moby, index and an extra word in the voice
   record, and returns the voice handle, or -1. */
s16 sound_play_level_sound(s32 sound_index, s32 arg1, s32 moby, s32 extra) {
    s32 base = level_sound_records;
    s32 voice;
    u8 *voice_record;

    if (base == 0) {
        return -1;
    }
    sound_index += level_sound_index_offset;
    if (sound_index >= level_sound_count) {
        return -1;
    }
    voice = func_L00_0066CE90(base + (sound_index << 5), arg1, moby, 0, 0x400);
    if (voice >= 0) {
        voice_record = sound_system_short + (voice << 7);
        *(s32 *)(voice_record + 0x2DC) = moby;
        *(s16 *)(voice_record + 0x2CA) = sound_index;
        *(s32 *)(voice_record + 0x310) = extra;
    }
    return func_L00_0066A9F8(voice);
}
