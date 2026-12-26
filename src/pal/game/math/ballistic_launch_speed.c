/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/pal/game.h"

/* Returns the vertical speed needed to get from `from` to `to` with horizontal speed `speed` under
   gravity `gravity`; time_out, when given, gets the flight time. */
f32 ballistic_launch_speed(vu0_q from, vu0_q to, u8 *time_out, f32 speed, f32 gravity) {
    union { vu0_q q; f32 x; } slot0;
    union { vu0_q q; f32 x; } slot1;
    f32 vertical;
    vu0_q vec3;
    f32 time;

    vec3 = vu0_sub_xyz(to, from);
    slot1.q = vu0_sqrt_x(&slot0.q, vu0_sum_xy(vu0_mul(vec3, vec3)));
    time = (vec_x(slot1.q) / speed);
    if (time_out != 0) {
        *(f32 *)(time_out) = time;
    }
    vertical = 0.0f;
    if ((time == 0.0f) == 0) {
        vertical = (-(((vec_z(from) - vec_z(to)) + ((gravity * (time * time)) * 0.5f))) / time);
    }
    return vertical;
}
