#include "common.h"

/* Returns whether the byte at pvars+0x108 is set. */
s32 func_L01_004D8F98(void *moby) {
    return *(u8*)(*(u32*)((u8*)moby + 0xac) + 0x108) != 0;
}
