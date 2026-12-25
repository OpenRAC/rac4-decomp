#include "common.h"

/* Returns the float at +4 of the moby's private data, a charge level that is full at 1. */
f32 func_L05_003E2760(void *moby) {
    return *(f32*)(*(u32*)((u8*)moby + 0xac) + 0x4);
}
