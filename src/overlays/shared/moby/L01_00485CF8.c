#include "common.h"

/* Clears bit 1 of the moby's mode bits (+0x34). */
void func_L01_00485CF8(void *moby) {
    *(u16*)((u8*)moby + 0x34) &= 0xfffd;
}
