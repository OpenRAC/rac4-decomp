/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

extern vu0_q camera_position;

/* A vector of the given length at right angles to an axis and to the line from a point to the camera. */
vu0_q trail_get_side_vector(s32 unused, vu0_q axis, vu0_q point, f32 length) {
    vu0_q view = vu0_sub_xyz(camera_position, point);
    vu0_q side = vu0_from_quad(axis);

    side = vu0_cross_xyz(side, view, side);
    {
        vu0_q scaled = side;
        scaled = vu0_resize_at(&scaled, length);
        return scaled;
    }
}
