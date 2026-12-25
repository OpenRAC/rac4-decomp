#include "common.h"

/* Returns 1 when the moby is in mode 7 and state 26. */
s64 func_L01_00469778(u8 *moby) {
    s64 result = 0;
    if (*(u8 *)(moby + 0x69) == 0x7) {
        s32 t = *(u8 *)(moby + 0x20) == 0x1A;
        result = t;
    }
    return result;
}
