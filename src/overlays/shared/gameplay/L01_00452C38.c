#include "common.h"

/* Returns 1 when the barrier is switched on. */
s32 func_L01_00452C38(void *moby) {
    return *(u8*)(*(u32*)((u8*)moby + 0xAC) + 0x12) == 1;
}
