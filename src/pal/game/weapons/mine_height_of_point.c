/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf6 */
#include "vu0.h"
#include "names/pal/game.h"

/* Returns how far the point `point` lies from the moby `moby` along the direction at 0x60 of its
   private data, probably the surface normal. */
f32 mine_height_of_point(u8 *moby, u8 *point) {
    u8 scratch[0x30] __attribute__((aligned(16)));
    vu0_q ones;
    vu0_q vec2;
    vu0_q vec3;
    vu0_q displacement;
    vu0_q vec5;
    vu0_q vec6;

    ones = vu0_ones();
    vec2 = vu0_copy(ones);
    vec3 = *(vu0_q *)(*(u8 **)(moby + 0xAC) + 0x60);
    vec5 = vu0_squared_offset_xyz(vec3, ones, (const vu0_q *)(moby + 0x10), (const vu0_q *)(point), &displacement);
    vu0_unit_direction((vu0_q *)(scratch + 0x20), (vu0_q *)(scratch), (vu0_q *)(scratch + 0x10), vec5, vec3);
    vec6 = vu0_reduce_xyz(vu0_mul(displacement, *(vu0_q *)(scratch + 0x20)), vec2);
    *(vu0_q *)(scratch) = vec6;
    return vec_x(vec6);
}
