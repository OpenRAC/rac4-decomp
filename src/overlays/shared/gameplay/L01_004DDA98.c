#include "common.h"

/* Returns whether the moby is in state 2. */
s32 func_L01_004DDA98(void *moby) {
    return *(u8*)((u8*)moby + 0x20) == 0x2;
}
