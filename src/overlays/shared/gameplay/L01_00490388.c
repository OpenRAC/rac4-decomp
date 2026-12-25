#include "common.h"

/* Returns 1 when the done flag at pvars +0x48 is set. */
s32 func_L01_00490388(void *moby) {
    return *(u32*)(*(u32*)((u8*)moby + 0xac) + 0x48) != 0;
}
