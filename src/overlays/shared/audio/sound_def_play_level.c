#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 func_L00_0066A9F8();
extern s32 func_L00_0066CE90();
extern s32 sound_def_count;
extern u8 *sound_defs;
extern u8 sound_system_short[];

/* Plays sound definition `sound_index` of `sound_defs`: starts a voice, records the definition and owner
   argument in its slot and returns the result of func_L00_0066A9F8. Returns -1 for a definition
   out of range. */
s32 sound_def_play_level(s32 sound_index, s32 arg1, s32 arg2, s32 arg3) {
    s32 voice;
    u8 *slot;

    if (sound_index >= sound_def_count || sound_index == 0xFFFFFFFF) {
        return -1;
    }
    voice = func_L00_0066CE90(sound_defs + (sound_index << 5), arg1, 0, arg2 + 0x40, arg3);
    if (voice >= 0) {
        slot = sound_system_short + (voice << 7);
        *(s32 *)(slot + 0x300) = arg2;
        *(s16 *)(slot + 0x2CA) = sound_index;
    }
    return func_L00_0066A9F8(voice);
}
