#include "common.h"

/* Sets the pvar flag at +0x283. */
void func_L01_00488888(void *moby) {
    *(u8*)(*(u32*)((u8*)moby + 0xac) + 0x283) = 0x1;
}
