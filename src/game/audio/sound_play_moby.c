#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"
extern s32 sound_voice_make_handle(s32);
extern s32 sound_voice_start(s32, s32, void *, s32, s32);
extern u8 sound_system_short[];
/* Plays sound number index from the moby's own class on that moby and returns the handle, or -1. */
s32 sound_play_moby(s32 sound_index, s32 flags, void *moby) {
    u8 *moby_class;
    s32 result = -1;
    s32 sound_count;
    s32 sounds;
    if (moby == 0) return -1;
    moby_class = *(u8 **)((u8 *)moby + 0x24);
    if (moby_class == 0) return -1;
    sounds = *(s32 *)(moby_class + 0x28);
    if (sounds == 0) return -1;
    sound_count = moby_class[0xD];
    if (sound_index >= sound_count) return -1;
    result = sound_voice_start(sounds + (sound_index << 5), flags, moby, 0, 0x400);
    if (result >= 0) {
        u8 *voice = sound_system_short + (result << 7);
        *(volatile s32 *)(voice + 0x308) = -1;
        *(void * volatile *)(voice + 0x2DC) = moby;
        *(volatile s16 *)(voice + 0x2CA) = sound_index;
    }
    return sound_voice_make_handle(result);
}
