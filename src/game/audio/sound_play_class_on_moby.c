#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 sound_voice_make_handle(s32);
extern s32 sound_voice_start(s32, s32, void *, s32, s32);
extern char sound_system_short[];
extern char extra_class_data_short[];
extern u8 moby_class_slot_short[];

/* Plays a sound from another class's sound list on a moby and returns the handle, or -1 when the
   class or sound does not exist. */
s32 sound_play_class_on_moby(s32 sound_index, s32 flags, s32 moby, s32 class_id) {
    char *moby_class;
    char *sounds;
    s32 voice_index;
    char *voice;

    if (moby == 0) {
        return -1;
    }
    if (class_id < 0) {
        return -1;
    }
    if (moby_class_slot_short[class_id] == 0xFF) {
        return -1;
    }
    moby_class = *(char **)(extra_class_data_short + (moby_class_slot_short[class_id] << 2));
    if (moby_class == 0) {
        return -1;
    }
    sounds = *(char **)(moby_class + 0x28);
    if (sounds == 0) {
        return -1;
    }
    if (sound_index >= *(u8 *)(moby_class + 0xD)) {
        return -1;
    }
    voice_index = sound_voice_start(sounds + (sound_index << 5), flags, (void *)moby, 0, 0x400);
    if (voice_index >= 0) {
        voice = sound_system_short + (voice_index << 7);
        *(s32 *)(voice + 0x2DC) = moby;
        *(s16 *)(voice + 0x2CA) = sound_index;
        *(s32 *)(voice + 0x308) = class_id;
    }
    return sound_voice_make_handle(voice_index);
}
