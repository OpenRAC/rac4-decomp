#include "common.h"

/* Sets the byte at +0x423 of the moby's pvars to 1. */
void func_L10_004D53A8(void *moby) {
    *(u8*)(*(u32*)((u8*)moby + 0xac) + 0x423) = 0x1;
}
