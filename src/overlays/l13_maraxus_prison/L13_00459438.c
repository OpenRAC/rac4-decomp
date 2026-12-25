#include "common.h"
/* Sets the byte at +0x33 of the moby's pvars to 1. */
void func_L13_00459438(void *moby) {
    *(u8*)(*(u32*)((u8*)moby + 0xAC) + 51) = 1;
}
