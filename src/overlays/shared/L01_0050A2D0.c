#include "common.h"

/* Returns 1 when the moby is in mode 5 and state 0x1A. */
s64 func_L01_0050A2D0(u8 *moby) {
    s64 result = 0;
    if (*(u8 *)(moby + 0x69) == 0x5) {
        s32 matches = *(u8 *)(moby + 0x20) == 0x1A;
        result = matches;
    }
    return result;
}
