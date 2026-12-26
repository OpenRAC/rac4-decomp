#include "common.h"
#include "names/levels.h"

/* Returns 1 if bit 7 of the byte at +0x217 is set and bits 32 to 47 of the doubleword at +0x228
   are all clear. */
s32 area_fx_wants_outline_draw(const u8 *moby)
{
    s32 is_set = 0;
    if ((moby[0x217] & 0x80) != 0) {
        is_set = 1;
        if ((*(const u64 *)(moby + 0x228) & 0x0000FFFF00000000UL) != 0)
            is_set = 0;
    }
    return is_set;
}
