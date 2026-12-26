#include "common.h"
#include "names/levels.h"

/* Returns the float at +0x2F8 of the walker data, the driver aim yaw. */
f32 walker_get_driver_yaw(void *moby) {
    return *(f32*)(*(u32*)((u8*)moby + 0xac) + 0x2f8);
}
