#include "common.h"
/* Returns whether the progress value at pvars+0x3C has reached 1. */
s32 func_L01_004D9AA8(void *moby) {
    s32 complete;

    complete = 1;
    if (!((*(f32 *)((u8 *)((*(void **)((u8 *)(moby) + 0xAC))) + 0x3C)) >= 1.0f)) {
        complete = 0;
    }
    return complete;
}
