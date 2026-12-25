#include "common.h"

/* Returns the float at +0x2FC of the walker data, the driver aim pitch. */
f32 func_L01_004EB040(void *moby) {
    return *(f32*)(*(u32*)((u8*)moby + 0xac) + 0x2fc);
}
