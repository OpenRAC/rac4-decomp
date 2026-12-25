#include "common.h"

/* Returns 1 when the byte at 0x20 (a moby's state) is 1. */
s32 func_L01_004AF0D0(void *moby) {
    return *(u8*)((u8*)moby + 0x20) == 0x1;
}
