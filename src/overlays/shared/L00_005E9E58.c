#include "common.h"
#include "vu0.h"

extern f32 func_004758E8(f32 *, f32 *, f32, f32, f32, f32);

/* Moves each component of position toward target with its velocity and returns the three filter
 * results as a vector. */
vu0_q func_L00_005E9E58(f32 *position, f32 *target, f32 *velocity, f32 acceleration, f32 damping, f32 limit) {
    f32 x, y, z;

    x = func_004758E8(&position[0], &velocity[0], target[0], acceleration, damping, limit);
    y = func_004758E8(&position[1], &velocity[1], target[1], acceleration, damping, limit);
    z = func_004758E8(&position[2], &velocity[2], target[2], acceleration, damping, limit);
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}
