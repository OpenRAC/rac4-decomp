#include "common.h"
#include "names/game.h"

extern void sound_keep_playing_on_moby(s32 *handle_ptr, s32 owner, s32 param);

/* Keeps a sound going in one of the hero's handle slots at 0x2D30, starting it on the given moby
   when needed, and records that moby at 0x2D54. */
/* Registers a handle slot in the object's table and stores the owner id into that slot. */
void hero_keep_loop_sound(s32 *hero, s32 slot, s32 moby, s32 sound) {
    s32 offset = slot * 4;
    sound_keep_playing_on_moby((s32 *)((u8 *)hero + (offset + 0x2D30)), moby, sound);
    *(s32 *)((u8 *)hero + offset + 0x2D54) = moby;
}
