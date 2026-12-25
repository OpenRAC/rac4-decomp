/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

extern f32 func_L01_00594A10(f32, f32, f32);

/* Interpolates a position and three angles by t. */
void pose_interpolate(vu0_q *out_position, f32 *out_angles, vu0_q *from_position, f32 *from_angles, f32 t, vu0_q *to_position, f32 *to_angles) {
    vu0_q start = *from_position;

    *out_position = vu0_add_xyz(start, vu0_scale_xyz(vu0_sub_xyz(*to_position, start), vu0_float_x(t)));
    out_angles[2] = func_L01_00594A10(from_angles[2], to_angles[2], t);
    out_angles[1] = func_L01_00594A10(from_angles[1], to_angles[1], t);
    out_angles[0] = func_L01_00594A10(from_angles[0], to_angles[0], t);
}
