/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    vu0_q position;
    u8 pad10[0x1C0];
    vu0_q f1D0;
    u8 pad1E0[0x1B0];
    vu0_q f390;
    u8 pad3A0[0xD0];
} Camera;

extern s32 current_view;
extern Camera cameras[];
extern vu0_q camera_position;
extern u8 strip_texcoord_sets[];
extern vu0_q unit_square_corners[];
extern vu0_q *quad_corners;
extern u32 *quad_colors;
extern u8 *quad_uvs;
extern void copy_aligned(void *, const void *, u32);
extern void gs_set_texture(void *, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void draw_buffers_submit_quad(void *, s32);

static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* A vector scaled to length 1, from the sum of its squares; a zero vector stays zero. */
static __inline__ vu0_q unit_sum(vu0_q v, vu0_q sum) {
    vu0_q r, *p = &r;

    r = v;
    vu0_normalize_sum(p, sum);
    return r;
}

/* The cross product of two vectors. */
static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

/* The point in front of a camera, by its position and its axis. */
static __inline__ vu0_q ahead(const vu0_q *axis, const vu0_q *position, vu0_q distance) {
    return vu0_add_xyz(*position, vu0_scale_xyz(*axis, distance));
}

/* The axes of a sheet that faces along a vector, with its origin. */
static __inline__ void face(const vu0_q *origin, vu0_q way, vu0_q *m, vu0_q up) {
    vu0_q front, across, side, top, square;
    s32 acc;

    front = way;
    across = cross(up, front);
    square = vu0_mul(across, across);
    top = vu0_cross_acc(across, front, across, acc);
    side = unit_sum(across, vu0_sum_acc(square, vu0_ones(), acc));
    top = vu0_resize_at(&top, 0.75f);
    way = vu0_resize_copy(way, 0.0f);
    m[3] = vu0_set_w(vu0_add_xyz(way, *origin), vu0_w_const(0x3F80));
    m[1] = side;
    m[2] = top;
    m[0] = front;
}

/* A point turned and moved by a matrix. */
static __inline__ void transform(vu0_q *out, const vu0_q *point, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(*point, m);
    *out = r[0];
}

/* Draws a textured sheet one unit in front of the current camera, turned to face the camera
   position. */
void camera_overlay_quad_draw(void) {
    vu0_q m[4];
    vu0_q point;
    s32 i;

    point = ahead(&cameras[current_view].f390, &cameras[current_view].position, vu0_const_x(0x3F800000));
    copy_aligned(quad_uvs, entry(strip_texcoord_sets, 3), 0x20);
    face(&point, vu0_sub_xyz(camera_position, point), m, cameras[current_view].f1D0);
    for (i = 0; i < 4; i++) {
        transform(&quad_corners[i], &unit_square_corners[i], m);
    }
    quad_colors[0] = 0x80808080;
    quad_colors[1] = 0x80808080;
    quad_colors[2] = 0x80808080;
    quad_colors[3] = 0x80808080;
    gs_set_texture(&quad_corners, 0x16);
    gs_set_blend_mode(&quad_corners, 0xD, 1, 1);
    draw_buffers_submit_quad(&quad_corners, 1);
}
