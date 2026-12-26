/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

extern vu0_q camera_position;

/* The corners of a ribbon of half width f12 from a to b, turned to face the camera. */
void ribbon_get_camera_corners(vu0_q *corners, vu0_q a, vu0_q b, f32 width) {
    vu0_q view = vu0_sub_xyz(camera_position, a);
    vu0_q along = vu0_sub_xyz(b, a);
    vu0_q side = vu0_cross_xyz(along, view, along);
    vu0_q back;

    {
        vu0_q scaled = side;

        scaled = vu0_resize_at(&scaled, width);
        side = scaled;
    }
    corners[0] = vu0_add_xyz(a, side);
    back = vu0_neg_xyz(side);
    corners[1] = vu0_add_xyz(a, back);
    corners[2] = vu0_add_xyz(b, side);
    corners[3] = vu0_add_xyz(b, back);
}
