#include "common.h"

/* Writes 0xFF to the byte at +0x30 of the moby. */
void func_L01_004E6440(void *moby) {
    *(u8*)((u8*)moby + 0x30) = 0xff;
}
