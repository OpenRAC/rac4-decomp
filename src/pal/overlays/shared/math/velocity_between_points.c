/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern f32 seconds_per_frame;

/* Writes the velocity that takes `from` to `to` between the two times, in units per second. */
void velocity_between_points(u8 *velocity, u8 *from, u8 *to, u8 *from_time, u8 *to_time) {
    s32 start_time;
    s32 end_time;
    f32 tick_scale;
    vu0_q delta;

    start_time = *(s32 *)(from_time);
    end_time = *(s32 *)(to_time);
    tick_scale = seconds_per_frame;
    delta = vu0_sub_xyz(*(vu0_q *)(to), *(vu0_q *)(from));
    *(vu0_q *)(velocity) = delta;
    *(vu0_q *)(velocity) = vu0_scale_f(delta, (1.0f / ((f32)((end_time - start_time)) / (tick_scale * 1000.0f))));
}
