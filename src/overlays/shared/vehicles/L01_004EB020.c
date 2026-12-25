#include "common.h"

/* Returns the float at +0x2F8 of the walker data, the driver aim yaw. */
f32 func_L01_004EB020(void *moby) {
    return *(f32*)(*(u32*)((u8*)moby + 0xac) + 0x2f8);
}
