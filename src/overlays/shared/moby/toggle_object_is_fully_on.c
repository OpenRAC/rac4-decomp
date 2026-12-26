#include "common.h"
#include "names/levels.h"
/* Returns 1 when the toggle object's progress has reached 1. */
s32 toggle_object_is_fully_on(void *moby) {
    s32 result;

    result = 1;
    if (!((*(f32 *)((u8 *)((*(void **)((u8 *)(moby) + 0xAC))) + 4)) >= 1.0f)) {
        result = 0;
    }
    return result;
}
