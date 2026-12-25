/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 sound_from_handle(s16);
s32 sound_voice_stop(s32);

/* Stops the sound behind a handle, if the handle still resolves to a voice. */
void sound_stop_handle(s32 handle) {
    s32 voice;

    voice = sound_from_handle((s16) handle);
    if (voice != 0) {
        sound_voice_stop(voice);
    }
}
