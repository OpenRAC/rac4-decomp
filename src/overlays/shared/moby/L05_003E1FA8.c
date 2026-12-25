#include "common.h"

/* Returns the toggle object's progress, 0 to 1. */
f32 func_L05_003E1FA8(void *moby) {
    return *(f32*)(*(u32*)((u8*)moby + 0xac) + 0x4);
}
