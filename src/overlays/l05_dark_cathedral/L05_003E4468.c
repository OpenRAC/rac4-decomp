#include "common.h"
/* Sets the flag byte at +0xBD of the moby's private data. */
void func_L05_003E4468(void *moby) {
    *(u8*)(*(u32*)((u8*)moby + 0xAC) + 189) = 1;
}
