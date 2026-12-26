/* cflags: @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

/* steps = (s32)(delta.z / step); store steps in *count if non-null; return start.z + delta.z * steps - ((steps * steps + steps) >> 1) * step. */
f32 ballistic_descent_height(vu0_q start, vu0_q delta, s32 *count, f32 step)
{
    f32 height_delta;
    s32 steps;
    f32 result;

    height_delta = vec_z(delta);
    steps = height_delta / step;
    result = vec_z(start) + height_delta * (f32)steps - (f32)((steps * steps + steps) >> 1) * step;
    if (count != NULL) {
        *count = steps;
    }
    return result;
}
