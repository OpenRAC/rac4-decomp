#include "common.h"
#include "names/levels.h"

/* Returns the float at +0x2FC of the walker data, the driver aim pitch. */
f32 walker_get_driver_pitch(void *moby) {
    return *(f32*)(*(u32*)((u8*)moby + 0xac) + 0x2fc);
}
