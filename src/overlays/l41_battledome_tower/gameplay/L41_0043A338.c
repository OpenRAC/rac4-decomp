#include "common.h"

/* Returns 1 when the item stand's item slot number is zero or less, meaning it has nothing to
   offer. */
s32 func_L41_0043A338(u8 *moby) {
    return *(s32 *)(*(u8 **)(moby + 0xAC) + 0x0) <= 0;
}
