#include "common.h"

/* Clears the flag byte at +0xBD of the moby's private data. */
void func_L05_003E4458(void *moby) {
    *(u8*)(*(u32*)((u8*)moby + 0xac) + 0xBD) = 0;
}
