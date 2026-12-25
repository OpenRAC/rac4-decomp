#include "common.h"

/* Returns 1 when moby byte +0x69 is 7 and its state is 0x1B. */
s64 func_L01_0045C0A0(u8 *moby) {
    s64 result = 0;
    if (*(u8 *)(moby + 0x69) == 7) {
        s32 t = *(u8 *)(moby + 0x20) == 0x1B;
        result = t;
    }
    return result;
}
