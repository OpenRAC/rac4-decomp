#include "common.h"

/* Clears bit 0x2 of the moby's flags at 0x34. */
void func_L01_004B9038(void *moby) {
    *(u16*)((u8*)moby + 0x34) &= 0xfffd;
}
