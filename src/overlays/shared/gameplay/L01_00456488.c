#include "common.h"

/* Returns 1 when the moby is in state 0x13 or 0x14. */
s32 func_L01_00456488(u8 *moby) {
    return (u32)(moby[0x20] - 0x13) < 2;
}
