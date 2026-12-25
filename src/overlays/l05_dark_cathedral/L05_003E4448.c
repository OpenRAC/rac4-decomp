#include "common.h"

/* Returns 1 when the flag byte at +0xBD of the moby's private data is nonzero. */
s32 func_L05_003E4448(void *moby) {
    return *(u8*)(*(u32*)((u8*)moby + 0xAC) + 189) != 0;
}
