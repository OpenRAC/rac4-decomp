#include "common.h"

/* Sets the word at +0x94 of the moby's private data to 1. */
void func_L04_00486AD0(u8 *moby) {
    *(s32 *)(*(u8 **)(moby + 0xAC) + 0x94) = 1;
}
