#include "common.h"

/* Returns the progress at pvars +0x64, from 0 (lowered) to 1 (raised). */
f32 func_L01_00493958(void *moby) {
    return *(f32*)(*(u32*)((u8*)moby + 0xac) + 0x64);
}
