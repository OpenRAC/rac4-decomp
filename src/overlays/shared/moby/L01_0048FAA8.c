#include "common.h"

/* Returns 1 when the object is in state 3. */
s32 func_L01_0048FAA8(void *moby) {
    return *(u8*)((u8*)moby + 0x20) == 0x3;
}
