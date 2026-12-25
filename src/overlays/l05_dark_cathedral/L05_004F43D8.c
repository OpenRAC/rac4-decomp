#include "common.h"

/* Clears the byte at +0x11 of the moby's private data. */
void func_L05_004F43D8(void *moby) {
    *(u8*)(*(u32*)((u8*)moby + 0xac) + 0x11) = 0;
}
