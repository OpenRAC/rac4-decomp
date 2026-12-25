#include "common.h"

/* Returns whether the byte at offset 0x2DF of the moby's private data is set. */
s32 func_L01_004CFD50(void *moby) {
    return *(u8*)(*(u32*)((u8*)moby + 0xac) + 0x2df) != 0;
}
