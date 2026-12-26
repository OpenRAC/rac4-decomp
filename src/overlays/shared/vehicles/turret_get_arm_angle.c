#include "common.h"
#include "names/levels.h"

/* Returns the angle at +0x230 of the turret's private data, which turns its two arms. */
f32 turret_get_arm_angle(void *moby) {
    return *(f32*)(*(u32*)((u8*)moby + 0xac) + 0x230);
}
