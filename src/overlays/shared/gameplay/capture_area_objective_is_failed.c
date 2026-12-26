#include "common.h"
#include "names/levels.h"

/* Returns whether the capture area objective has failed: the counter at pvars+0x80 is zero or less. */
s32 capture_area_objective_is_failed(u8 *moby) {
    return *(s32 *)(*(u8 **)(moby + 0xAC) + 0x80) <= 0;
}
