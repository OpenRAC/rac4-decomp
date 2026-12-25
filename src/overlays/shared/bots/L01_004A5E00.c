#include "common.h"

/* Returns 1 if any of the eight words at offset 0xA0 of the moby's pvars is not zero. */
s32 func_L01_004A5E00(const u8 *moby)
{
    const u8 *pvars = *(const u8 *const *)(moby + 0xAC);
    const u32 *entries = (const u32 *)(pvars + 0xA0);
    s32 index;

    for (index = 0; index < 8; index++) {
        if (entries[index] != 0) {
            return 1;
        }
    }
    return 0;
}
