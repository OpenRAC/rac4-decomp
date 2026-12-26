#include "common.h"
#include "names/levels.h"

/* Returns the driver camera yaw stored at +0x2E4 of the walker data. */
f32 walker_get_camera_yaw(void *moby) {
    return *(f32*)(*(u32*)((u8*)moby + 0xac) + 0x2e4);
}
