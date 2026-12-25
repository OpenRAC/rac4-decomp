#include "common.h"

/* Returns 1 when the byte at +0x69 is 2 and the moby's state is 0x12. */
s64 func_L05_004DB948(u8 *moby) {
    s64 result = 0;
    if (*(u8 *)(moby + 0x69) == 0x2) {
        s32 in_state = *(u8 *)(moby + 0x20) == 0x12;
        result = in_state;
    }
    return result;
}
