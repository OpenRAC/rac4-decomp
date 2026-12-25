#include "common.h"

/* Returns 1 when the moby's class is 0x1B0B. */
s32 func_L41_004114C8(u8 *moby) {
    return *(s16 *)(moby + 0xBC) == 0x1B0B;
}
