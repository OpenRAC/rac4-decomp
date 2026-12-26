#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern u8 moby_class_slot[];
extern s32 extra_class_data[];
extern u8 sound_system[];
extern s32 sound_voice_start(s32, s32, s32, s32, s32);
extern s32 sound_voice_make_handle(s32);

/* Plays a class's sound at a position, records the given moby as its owner and returns the
   handle, or -1. */
/* Register an indexed entry when its capacity permits it. */
s32 sound_play_class_at(s32 sound_index, s32 flags, s32 moby, s32 position, s32 class_id)
{
    s32 moby_class = extra_class_data[moby_class_slot[class_id]];
    s32 sounds;
    s32 voice_index;
    s32 voice;
    if (moby_class == 0) {
        return -1;
    }
    sounds = *(s32 *)(moby_class + 0x28);
    if (sounds == 0 || sound_index >= *(u8 *)(moby_class + 0xD)) {
        return -1;
    }
    voice_index = sound_voice_start(sounds + (sound_index << 5), flags, 0, position, 0x400);
    if (voice_index >= 0) {
        voice = (s32)sound_system + (voice_index << 7);
        *(s32 *)(voice + 0x2DC) = moby;
        *(s16 *)(voice + 0x2CA) = sound_index;
        *(s32 *)(voice + 0x308) = class_id;
    }
    return sound_voice_make_handle(voice_index);
}
