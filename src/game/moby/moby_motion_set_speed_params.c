#include "common.h"
#include "names/game.h"

extern void *moby_get_motion_vars();

/* Stores seven movement floats (+0x9C to +0xB4) in the motion data of a moby; returns 0 without
   it. */
s32 moby_motion_set_speed_params(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g) {
    u8 *motion = (u8 *)moby_get_motion_vars();

    if (motion == 0) {
        return 0;
    }
    *(f32 *)(motion + 0xB0) = a;
    *(f32 *)(motion + 0xB4) = b;
    *(f32 *)(motion + 0x9C) = c;
    *(f32 *)(motion + 0xA0) = d;
    *(f32 *)(motion + 0xA4) = e;
    *(f32 *)(motion + 0xA8) = f;
    *(f32 *)(motion + 0xAC) = g;
    return 1;
}
