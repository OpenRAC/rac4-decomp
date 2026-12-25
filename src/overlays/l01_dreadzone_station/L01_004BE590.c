#include "common.h"

/* Clears bit 0x2 of the flags at +0x34 of the moby. */
void func_L01_004BE590(void *moby) {
    *(u16*)((u8*)moby + 0x34) &= 0xfffd;
}
