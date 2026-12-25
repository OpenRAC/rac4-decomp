#include "common.h"

/* Sets the byte at pvars +0x48B to 1. */
void func_L01_004C4950(void *moby) {
    *(u8*)(*(u32*)((u8*)moby + 0xac) + 0x48b) = 0x1;
}
