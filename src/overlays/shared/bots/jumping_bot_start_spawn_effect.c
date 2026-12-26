/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

/* Pass the object and its fields at +0x10 and +0xF0, with a stack copy of the object, to `spawn_effect_class_dispatch`. */
extern s32 spawn_effect_class_dispatch(s32 unused0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern u8 D_222B20[];

/* Passes the moby, its position, its rotation and a copy of the moby pointer to a shared
   handler. */
void jumping_bot_start_spawn_effect(void *moby) {
    spawn_effect_class_dispatch((s32)D_222B20, (s32)moby, (s32)moby + 0x10, (s32)moby + 0xF0, (s32)&moby, 1, 0);
}
