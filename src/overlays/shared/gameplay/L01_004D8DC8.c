#include "common.h"

/* Returns whether the moby is in state 1. */
s32 func_L01_004D8DC8(void *moby) {
    return *(u8*)((u8*)moby + 0x20) == 0x1;
}
