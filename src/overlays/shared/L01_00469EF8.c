#include "common.h"

/* Clears bit 1 of the moby's halfword flags at +0x34. */
void func_L01_00469EF8(void *moby) {
    *(u16*)((u8*)moby + 0x34) &= 0xfffd;
}
