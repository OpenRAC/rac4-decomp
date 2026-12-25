/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

/* Ignore height only when the vertical separation is below a positive limit. */
f32 distance_ignoring_small_height(vu0_q a, vu0_q b, f32 limit)
{
    union { vu0_q q; f32 x; } squared, root;
    vu0_q delta;
    s32 planar;

    if (limit > 0.0f) {
        planar = fabs_asm(vec_z(a) - vec_z(b)) < limit;
        if ((u8)planar) {
            delta = vu0_sub_xyz(a, b);
            root.q = vu0_sqrt_x(&squared.q, vu0_sum_xy(vu0_mul(delta, delta)));
            return vu0_read_x(root.q);
        }
    }

    delta = vu0_sub_xyz(a, b);
    root.q = vu0_sqrt_x(&squared.q, vu0_sum_scheduled_xyz(vu0_mul(delta, delta), vu0_ones()));
    return vu0_read_x(root.q);
}
