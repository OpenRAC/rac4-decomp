#include "common.h"
#include "names/levels.h"

/* Returns the word at pvars +0x1C divided by the one at +0x18, as a float; for the lift these
   are probably its timer and duration. */
f32 lift_get_progress_l13(void *moby) {
    u32 vars=*(u32*)((u8*)moby+0xAC);return (f32)*(s32*)(vars+0x1C)/(f32)*(s32*)(vars+0x18);
}
