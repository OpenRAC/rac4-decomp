#include "common.h"

/* Returns 1 while the running byte at pvars +0x28 is set. */
s32 func_L01_0048FF10(void *moby) {
    return *(u8*)(*(u32*)((u8*)moby + 0xac) + 0x28) != 0;
}
