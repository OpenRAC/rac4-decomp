#include "common.h"
/* Returns true when the byte at +0x312 of the moby's private data is nonzero. */
s32 func_L04_004A06E8(void *moby) {
    return (*(u8 *)((u8 *)((*(void **)((u8 *)(moby) + 0xAC))) + 0x312)) != 0;
}
