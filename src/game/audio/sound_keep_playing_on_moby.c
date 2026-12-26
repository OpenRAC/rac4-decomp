#include "common.h"
#include "names/game.h"

void *sound_from_handle(s16);
s32 sound_play_moby(s32, s32, s32);

// Look up the object for the halfword handle at handle_ptr. When it is missing,
// or belongs to owner and has a clear +0x10 byte, replace the handle with
// `sound_play_moby`(param, 4, owner).
void sound_keep_playing_on_moby(s32 *handle_ptr, s32 owner, s32 param) {
    u8 *object = (u8 *)sound_from_handle(*(s16 *)handle_ptr);

    if (object == 0 || (owner == *(s32 *)(object + 0x1C) && object[0x10] == 0)) {
        *handle_ptr = sound_play_moby(param, 4, owner);
    }
}
