#include "common.h"

/* Sets the flag byte at pvars +0x48B. */
void func_L01_00492760(void *moby) {
    *(u8*)(*(u32*)((u8*)moby + 0xac) + 0x48b) = 0x1;
}
