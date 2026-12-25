#include "common.h"

/* Returns 1 when the moby is in mode 8 and state 27. */
s64 func_L01_004697A0(u8 *moby) {
    s64 result = 0;
    if (*(u8 *)(moby + 0x69) == 8) {
        s32 t = *(u8 *)(moby + 0x20) == 0x1B;
        result = t;
    }
    return result;
}
