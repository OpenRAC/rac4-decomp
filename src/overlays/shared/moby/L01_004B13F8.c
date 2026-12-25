#include "common.h"

/* Clears bit 1 (value 2) of the halfword at 0x34, a moby's mode flags. */
void func_L01_004B13F8(void *moby) {
    *(u16*)((u8*)moby + 0x34) &= 0xfffd;
}
