#include "common.h"

/* Returns whether the moby's dormant word (pvars +0xF0) is set. */
s32 func_L01_004C5F40(void *moby) {
    return *(u32*)(*(u32*)((u8*)moby + 0xac) + 0xf0) != 0;
}
