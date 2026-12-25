#include "common.h"

/* Returns 1 when the object's state byte is 2. */
s32 func_L15_004A1CC8(void *moby) {
    return *(u8*)((u8*)moby + 0x20) == 0x2;
}
