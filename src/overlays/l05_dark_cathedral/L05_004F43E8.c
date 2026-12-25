#include "common.h"
/* Sets the byte at +0x11 of the moby's private data to 1. */
void func_L05_004F43E8(void *moby) {
    *(u8*)(*(u32*)((u8*)moby + 0xAC) + 17) = 1;
}
