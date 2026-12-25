#include "common.h"

/* Sets the pvar byte at 0x283 to 1. */
void func_L01_004BC120(void *moby) {
    *(u8*)(*(u32*)((u8*)moby + 0xac) + 0x283) = 0x1;
}
