#include "common.h"

/* Clears bit 0x2 of the mode flags of the moby. */
void func_L01_004393D0(void *moby) {
    *(u16*)((u8*)moby + 0x34) &= 0xfffd;
}
