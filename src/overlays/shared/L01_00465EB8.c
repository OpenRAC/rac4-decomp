#include "common.h"

/* Sets the pvar flag at +0xC. */
void func_L01_00465EB8(void *moby) {
    *(u8*)(*(u32*)((u8*)moby + 0xac) + 0xc) = 0x1;
}
