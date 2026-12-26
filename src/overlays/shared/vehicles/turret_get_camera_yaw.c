#include "common.h"
#include "names/levels.h"

/* Returns the turret's heading. */
f32 turret_get_camera_yaw(void *moby) {
    return *(f32*)(*(u32*)((u8*)moby + 0xac) + 0x22c);
}
