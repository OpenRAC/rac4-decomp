#include "common.h"

/* Returns 1 when the byte at +0x108 of the moby's vars is nonzero; the wave spawner clears it
   when a wave ends. */
s32 func_L05_004EF048(void *moby) {
    return *(u8*)(*(u32*)((u8*)moby + 0xac) + 0x108) != 0;
}
