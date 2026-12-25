#include "common.h"
#include "names/game.h"

extern void *sound_from_handle(s16);

/* Returns 1 if the sound voice for the handle belongs to the given moby and is not idle, else 0. */
s32 sound_is_playing_on_moby(s32 moby, s16 handle) {
    s32 playing;
    u8 *voice;

    playing = 0;
    voice = sound_from_handle(handle);
    if (voice != 0) {
        if (moby == *(s32 *)(voice + 0x1C)) {
            playing = voice[0x10] != 0;
        }
    }
    return playing;
}
