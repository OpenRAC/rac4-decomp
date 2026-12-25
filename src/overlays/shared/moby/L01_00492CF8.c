#include "common.h"

/* Returns 1 when the object is in state 2. */
s32 func_L01_00492CF8(void *moby) {
    return *(u8*)((u8*)moby + 0x20) == 0x2;
}
