#include "common.h"

/* Clears the byte at +0x33 of the moby's pvars. */
void func_L13_00459428(void *moby) {
    *(u8*)(*(u32*)((u8*)moby + 0xac) + 0x33) = 0;
}
