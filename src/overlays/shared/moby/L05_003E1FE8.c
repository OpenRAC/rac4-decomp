#include "common.h"
/* Returns 1 when the toggle object's progress has reached 1. */
s32 func_L05_003E1FE8(void *moby) {
    s32 result;

    result = 1;
    if (!((*(f32 *)((u8 *)((*(void **)((u8 *)(moby) + 0xAC))) + 4)) >= 1.0f)) {
        result = 0;
    }
    return result;
}
