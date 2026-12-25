#include "common.h"

/* Clears the flag byte at +0xE of the moby's private data. */
void func_L05_003E27A0(void *moby) {
    *(u8*)(*(u32*)((u8*)moby + 0xac) + 0xE) = 0;
}
