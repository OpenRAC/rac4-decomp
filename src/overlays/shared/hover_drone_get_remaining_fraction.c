#include "common.h"
#include "names/levels.h"

extern s32 func_004B8F68(void *p);
extern s64 hover_drone_is_destroyed(u8 *object);

/* Returns the fraction left as 1 minus the float at pvar 0x280 over the total at pvar 0x284; 1.0
   when the total is 0 or the first check matches, and 0.0 when func_004B8F68 returns nonzero. */
f32 hover_drone_get_remaining_fraction(u8 *moby) {
    u8 *pvars;
    s32 total;
    f32 fraction;

    pvars = *(u8 **)(moby + 0xAC);
    if (hover_drone_is_destroyed(moby) != 0) {
        goto block_6;
    }
    if (func_004B8F68(moby) != 0) {
        return 0.0f;
    }
    total = *(s32 *)(pvars + 0x284);
    if (total != 0) {
        goto compute;
    }
block_6:
    return 1.0f;
compute:
    fraction = 1.0f - (*(f32 *)(pvars + 0x280) / (f32)total);
    return fraction;
}
