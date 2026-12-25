#include "common.h"

/* Sets the moby's update distance byte at +0x30 to 0xFF. */
void func_L01_004E5DC0(void *moby) {
    *(u8*)((u8*)moby + 0x30) = 0xff;
}
