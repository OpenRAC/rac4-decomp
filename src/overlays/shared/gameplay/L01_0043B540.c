#include "common.h"

/* Sets the byte at +0x48B of the moby data to 1. */
void func_L01_0043B540(void *moby) {
    *(u8*)(*(u32*)((u8*)moby + 0xac) + 0x48b) = 0x1;
}
