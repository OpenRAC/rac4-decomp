#include "common.h"

/* Returns 1 when the moby's state is 2 or 3. */
s32 func_L01_004E4DF0(void *moby) {
    return (u8)(*(u8*)((u8*)moby + 0x20) - 2) < 2;
}
