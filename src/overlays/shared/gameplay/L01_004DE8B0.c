#include "common.h"

/* Returns whether the counter at pvars+0x80 is zero or less. */
s32 func_L01_004DE8B0(u8 *moby) {
    return *(s32 *)(*(u8 **)(moby + 0xAC) + 0x80) <= 0;
}
