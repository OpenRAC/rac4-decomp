#include "common.h"
#include "names/game.h"

extern void *moby_get_motion_vars(void);

/* Stores a collision radius and three further floats (+0x90 to +0x98) in the motion data of a
   moby; returns 0 without it. */
s32 moby_motion_set_collision_size(f32 radius, f32 b, f32 c, f32 d) {
    u8 *motion = (u8 *)moby_get_motion_vars();

    if (motion == 0) {
        return 0;
    }
    *(f32 *)(motion + 0x78) = radius;
    *(f32 *)(motion + 0x90) = b;
    *(f32 *)(motion + 0x94) = c;
    *(f32 *)(motion + 0x98) = d;
    return 1;
}
