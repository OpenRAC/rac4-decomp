#include "common.h"
#include "names/levels.h"

/* Returns the toggle object's progress, 0 to 1. */
f32 toggle_object_get_progress(void *moby) {
    return *(f32*)(*(u32*)((u8*)moby + 0xac) + 0x4);
}
