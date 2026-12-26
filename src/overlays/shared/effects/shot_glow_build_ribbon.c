/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

extern vu0_q *quad_corners;
extern u32 *quad_colors;
extern f32 (*quad_uvs)[2];
extern vu0_q camera_position[];
extern vu0_q ground_sheet_normal[];
extern vu0_q ground_sheet_lift_axis[];
vu0_q *ground_sheet_normal_ptr = ground_sheet_normal;
vu0_q *ground_sheet_lift_axis_ptr = ground_sheet_lift_axis;
vu0_q point_offset_along_axis(vu0_q, f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Fills the corners, colours and texture places of a ribbon of two quads that faces the camera and fades out at its end. */
void shot_glow_build_ribbon(vu0_q start, u32 color, f32 width, f32 lift) {
    vu0_q next = point_offset_along_axis(start, 30.0f);
    vu0_q dir = unit_of(vu0_sub_xyz(camera_position[0], start));
    vu0_q side;

    side = vu0_cross_xyz(*ground_sheet_normal_ptr, dir, *ground_sheet_normal_ptr);
    start = vu0_add_xyz(start, vu0_scale_xyz(*ground_sheet_lift_axis_ptr, vu0_float_x(lift)));
    side = vu0_scale_xyz(side, vu0_float_x(width));
    quad_corners[0] = vu0_add_xyz(start, side);
    quad_corners[1] = vu0_sub_xyz(start, side);
    quad_corners[2] = vu0_add_xyz(next, side);
    quad_corners[3] = vu0_sub_xyz(next, side);
    quad_uvs[0][0] = 0.0f;
    quad_uvs[1][0] = 1.0f;
    quad_uvs[2][0] = 0.0f;
    quad_uvs[3][0] = 1.0f;
    quad_uvs[0][1] = 0.0f;
    quad_uvs[1][1] = 0.0f;
    quad_uvs[2][1] = 1.0f;
    quad_uvs[3][1] = 1.0f;
    quad_colors[0] = color;
    quad_colors[1] = color;
    quad_colors[2] = color;
    quad_colors[3] = color;
    start = point_offset_along_axis(next, 10.0f);
    quad_corners[4] = vu0_add_xyz(start, side);
    quad_corners[5] = vu0_sub_xyz(start, side);
    quad_uvs[4][0] = 0.0f;
    quad_uvs[5][0] = 1.0f;
    quad_uvs[4][1] = 0.0f;
    quad_uvs[5][1] = 0.0f;
    quad_colors[4] = color & 0xFFFFFF;
    quad_colors[5] = color & 0xFFFFFF;
}
