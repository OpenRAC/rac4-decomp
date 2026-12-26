/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_07.h"
#include "names/levels.h"

extern u8 *level_cuboids[];
extern void pose_interpolate(u8 *a0, u8 *a1, s32 a2, s32 a3, u8 *t0, u8 *t1);

/* Moves and turns the moby from the start position and angles toward a cuboid's position and
   angles; does nothing when the cuboid index is -1. The blend factor is passed on in a float
   register. From rac3-decomp's func_L05_004512F8. */
void moby_lerp_to_cuboid(u8 *moby, s32 start_position, s32 start_angles, s32 cuboid_index) {
    if (cuboid_index != -1) {
        u8 *t = level_cuboids[0] + (cuboid_index << 7);
        pose_interpolate(moby + 16, moby + 240, start_position, start_angles, t + 48, t + 112);
    }
}
