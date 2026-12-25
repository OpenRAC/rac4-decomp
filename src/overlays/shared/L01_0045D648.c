#include "common.h"

/* Clears bit 1 (0x2) of the moby halfword at +0x34. */
void func_L01_0045D648(void *moby) {
    *(u16*)((u8*)moby + 0x34) &= 0xfffd;
}
