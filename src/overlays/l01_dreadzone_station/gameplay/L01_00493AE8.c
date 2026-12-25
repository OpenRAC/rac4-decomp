#include "common.h"
/* Returns 1 when the progress at pvars +0x64 has reached 1. */
s32 func_L01_00493AE8(void *moby) {
    s32 raised;

    raised = 1;
    if (!((*(f32 *)((u8 *)((*(void **)((u8 *)(moby) + 0xAC))) + 0x64)) >= 1.0f)) {
        raised = 0;
    }
    return raised;
}
