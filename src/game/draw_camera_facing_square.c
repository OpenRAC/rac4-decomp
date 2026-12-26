/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 D_00221270;
extern s32 *ribbon_strip_colors;
extern void *ribbon_strip_uvs;
extern vu0_q camera_view_axes[];
extern vu0_q billboard_corner_offsets[];
extern u8 billboard_texture_coords[];
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void draw_buffers_submit_quad(void *, s32);
extern void copy_aligned(void *, const void *, s32);

/* Turns a point by a matrix. */
static __inline__ void place(vu0_q *out, vu0_q point, const vu0_q *m)
{
    vu0_q turned[1];

    turned[0] = vu0_turn4(point, m);
    *out = turned[0];
}

/* Makes a matrix that faces the camera, with its place moved along the view by a distance. */
static __inline__ void face_camera(const vu0_q *position, vu0_q *m, f32 size, f32 distance)
{
    vu0_q ahead = camera_view_axes[0];
    vu0_q side = camera_view_axes[1];
    vu0_q up = camera_view_axes[2];
    vu0_q at;

    side = vu0_scale_xyz(side, vu0_float_x(size));
    up = vu0_scale_xyz(up, vu0_float_x(size));
    at = vu0_resize_at(&ahead, -distance);
    at = vu0_add_xyz(at, *position);
    at = vu0_set_w(at, vu0_w_bits(0x3F800000));
    m[0] = ahead;
    m[1] = side;
    m[2] = up;
    m[3] = at;
}

/* The texture corners of the n-th kind of square. */
static __inline__ const void *corners(s32 n)
{
    return billboard_texture_coords + n * 0x20;
}

/* Draws a square that faces the camera: at a position moved towards it by a distance, in one color. */
void draw_camera_facing_square(vu0_q position, s32 color, f32 size, f32 distance)
{
    vu0_q m[4];
    s32 i;

    gs_set_blend_mode(&D_00221270, 0, 1, 1);
    copy_aligned(ribbon_strip_uvs, corners(3), 0x20);
    ribbon_strip_colors[0] = color;
    ribbon_strip_colors[1] = color;
    ribbon_strip_colors[2] = color;
    ribbon_strip_colors[3] = color;
    face_camera(&position, m, size, distance);
    for (i = 0; i < 4; i++) {
        place((vu0_q *)D_00221270 + i, billboard_corner_offsets[i], m);
    }
    draw_buffers_submit_quad(&D_00221270, 1);
}
