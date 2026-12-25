#include "common.h"

/* Returns the angle at +0x230 of the turret's private data, which turns its two arms. */
f32 func_L01_004FD448(void *moby) {
    return *(f32*)(*(u32*)((u8*)moby + 0xac) + 0x230);
}
