#include "common.h"

s32 func_L01_00456488(u8 *a0);

/* Returns 1.0 when the moby is in state 0x13 or 0x14, otherwise 0.0. */
f32 func_L01_00456458(u8 *moby) {
    if (!func_L01_00456488(moby)) {
        return 0.0f;
    }
    return 1.0f;
}
