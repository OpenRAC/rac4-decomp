#include "common.h"

/* Returns the turret's heading. */
f32 func_L01_004FD438(void *moby) {
    return *(f32*)(*(u32*)((u8*)moby + 0xac) + 0x22c);
}
