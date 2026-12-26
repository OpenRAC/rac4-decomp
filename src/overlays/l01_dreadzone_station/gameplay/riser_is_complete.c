#include "common.h"
#include "names/levels.h"
/* Returns 1 when the progress at pvars +0x64 has reached 1. */
s32 riser_is_complete(void *moby) {
    s32 complete;

    complete = 1;
    if (!((*(f32 *)((u8 *)((*(void **)((u8 *)(moby) + 0xAC))) + 0x64)) >= 1.0f)) {
        complete = 0;
    }
    return complete;
}
