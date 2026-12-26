/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    f32 x, y, z, w;
} Row;

typedef struct {
    Row rows[4];
    vu0_q position;
} View;

extern View side_planes_view;
extern vu0_q view_side_planes[4];

/* Puts two halves together into one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* A vector from x, y and z, with w zero. */
static __inline__ vu0_q vector(f32 x, f32 y, f32 z) {
    return join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* The dot product of the x, y and z of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Sets a plane's w to its normal's dot product with a point on it. */
static __inline__ void set_distance(vu0_q *plane, vu0_q point) {
    *plane = vu0_set_w(*plane, vu0_w_float(dot(*plane, point)));
}

/* Sets a plane's x, y and z. */
static __inline__ void set_normal(vu0_q *plane, vu0_q normal) {
    *plane = vu0_set_xyz(*plane, normal);
}

/* The sum of two floats. */
static __inline__ f32 sum(const f32 *a, const f32 *b) {
    return *a + *b;
}

/* The part of the right side's normal that one row of the matrix gives. */
static __inline__ f32 right_side(const Row *row) {
    return row->w + row->x;
}

/* Makes the four side planes of the picture from the camera's matrix and position. */
void view_side_planes_build(void) {
    vu0_q *eye = &side_planes_view.position;
    vu0_q position = *eye;

    set_normal(&view_side_planes[0], vector(right_side(&side_planes_view.rows[0]), right_side(&side_planes_view.rows[1]), right_side(&side_planes_view.rows[2])));
    vu0_normalize(&view_side_planes[0]);
    set_distance(&view_side_planes[0], position);
    set_normal(&view_side_planes[1], vector(side_planes_view.rows[0].w + side_planes_view.rows[0].y, side_planes_view.rows[1].w + side_planes_view.rows[1].y, side_planes_view.rows[2].w + side_planes_view.rows[2].y));
    vu0_normalize(&view_side_planes[1]);
    set_distance(&view_side_planes[1], position);
    set_normal(&view_side_planes[2], vector(side_planes_view.rows[0].w - side_planes_view.rows[0].x, side_planes_view.rows[1].w - side_planes_view.rows[1].x, side_planes_view.rows[2].w - side_planes_view.rows[2].x));
    vu0_normalize(&view_side_planes[2]);
    set_distance(&view_side_planes[2], position);
    set_normal(&view_side_planes[3], vector(side_planes_view.rows[0].w - side_planes_view.rows[0].y, side_planes_view.rows[1].w - side_planes_view.rows[1].y, side_planes_view.rows[2].w - side_planes_view.rows[2].y));
    vu0_normalize(&view_side_planes[3]);
    set_distance(&view_side_planes[3], position);
}
