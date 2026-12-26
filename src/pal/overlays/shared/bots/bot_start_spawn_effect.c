/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/pal/levels.h"

extern s32 spawn_effect_class_dispatch(void *, void *, void *, void *, void *, s32, s32);
extern u8 D_00222C20[];

// Runs `spawn_effect_class_dispatch` on the object (position +0x10, rotation +0xF0, linked +0x5F0) and sets
// the linked object's halfword at +0x60E to 100.
void bot_start_spawn_effect(void *moby) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0xAC);
    spawn_effect_class_dispatch(D_00222C20, moby, (u8 *)moby + 0x10, (u8 *)moby + 0xF0, pvars + 0x5F0, 1, 0);
    *(s16 *)(pvars + 0x60E) = 0x64;
}
