/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

/* The vector of a length in the direction of two angles. */
vu0_q vector_from_angles(f32 length, f32 yaw, f32 pitch) {
    f32 lanes[2];
    f32 rise, reach, y, x;
    s32 vf15;

    vu0_sin_cos(pitch, lanes, vf15);
    rise = lanes[0];
    reach = lanes[1];
    vu0_sin_cos(yaw, lanes, vf15);
    y = lanes[0];
    x = lanes[1];
    return vu0_join(vu0_quad_floats(x * length * reach, y * length * reach), vu0_z_and_zero(rise * length));
}
