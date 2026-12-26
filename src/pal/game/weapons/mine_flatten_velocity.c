/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf4 */
#include "vu0.h"
#include "names/pal/game.h"

extern void mine_offset_along_normal(u8 *, u8 *, f32);

/* Removes from the vector at 0x40 of the moby's private data its component along the direction
   at 0x60, through `mine_offset_along_normal`. */
void mine_flatten_velocity(u8 *moby) {
    u8 scratch[0x30] __attribute__((aligned(16)));
    vu0_q ones;
    vu0_q vec2;
    u8 *vars;
    vu0_q vec4;
    vu0_q vec5;
    vu0_q vec6;

    ones = vu0_ones();
    vec2 = vu0_copy(ones);
    vars = *(u8 **)(moby + 0xAC);
    vec4 = *(vu0_q *)(vars + 0x60);
    vec5 = vu0_sum_xyz(vu0_mul(vec4, vec4), ones);
    vu0_unit_direction((vu0_q *)(scratch + 0x20), (vu0_q *)(scratch), (vu0_q *)(scratch + 0x10), vec5, vec4);
    vec6 = vu0_reduce_xyz(vu0_mul(*(vu0_q *)(vars + 0x40), *(vu0_q *)(scratch + 0x20)), vec2);
    *(vu0_q *)(scratch) = vec6;
    mine_offset_along_normal(moby, (vars + 0x40), -(vec_x(vec6)));
}
