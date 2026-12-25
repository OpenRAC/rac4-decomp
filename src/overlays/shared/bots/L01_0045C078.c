#include "common.h"

/* Returns 1 when moby byte +0x69 is 8 and its state is 0x1C. */
s64 func_L01_0045C078(u8 *moby) {
    s64 result = 0;
    if (*(u8 *)(moby + 0x69) == 8) {
        s32 t = *(u8 *)(moby + 0x20) == 0x1C;
        result = t;
    }
    return result;
}
