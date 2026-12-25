#include "common.h"

/* Clears bit 1 of the moby flags at +0x34. */
void func_L01_00495B70(void *moby) {
    *(u16*)((u8*)moby + 0x34) &= 0xfffd;
}
