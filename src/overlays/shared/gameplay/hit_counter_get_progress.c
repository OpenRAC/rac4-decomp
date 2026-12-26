#include "common.h"
#include "names/levels.h"

/* Returns the count divided by the limit. */
f32 hit_counter_get_progress(void *moby) {
    u32 vars=*(u32*)((u8*)moby+0xAC);return (f32)*(s32*)(vars+4)/(f32)*(s32*)vars;
}
