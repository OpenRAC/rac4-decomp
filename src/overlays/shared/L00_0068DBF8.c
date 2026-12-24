/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} Row;

typedef struct {
    Row rows[4];
    vu0_q position;
} View;

extern View D_0022C980;
extern vu0_q D_00336070[4];

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

static __inline__ vu0_q vector(f32 x, f32 y, f32 z) {
    return join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ void set_distance(vu0_q *plane, vu0_q point) {
    *plane = vu0_set_w(*plane, vu0_w_float(dot(*plane, point)));
}

static __inline__ void set_normal(vu0_q *plane, vu0_q normal) {
    *plane = vu0_set_xyz(*plane, normal);
}

static __inline__ f32 sum(const f32 *a, const f32 *b) {
    return *a + *b;
}

/* The part of the right side's normal that one row of the matrix gives. */
static __inline__ f32 right_side(const Row *row) {
    return row->w + row->x;
}

/* Makes the four side planes of the picture from the camera's matrix and position. */
void func_L00_0068DBF8(void) {
    vu0_q *eye = &D_0022C980.position;
    vu0_q position = *eye;

    set_normal(&D_00336070[0], vector(right_side(&D_0022C980.rows[0]), right_side(&D_0022C980.rows[1]), right_side(&D_0022C980.rows[2])));
    vu0_normalize(&D_00336070[0]);
    set_distance(&D_00336070[0], position);
    set_normal(&D_00336070[1], vector(D_0022C980.rows[0].w + D_0022C980.rows[0].y, D_0022C980.rows[1].w + D_0022C980.rows[1].y, D_0022C980.rows[2].w + D_0022C980.rows[2].y));
    vu0_normalize(&D_00336070[1]);
    set_distance(&D_00336070[1], position);
    set_normal(&D_00336070[2], vector(D_0022C980.rows[0].w - D_0022C980.rows[0].x, D_0022C980.rows[1].w - D_0022C980.rows[1].x, D_0022C980.rows[2].w - D_0022C980.rows[2].x));
    vu0_normalize(&D_00336070[2]);
    set_distance(&D_00336070[2], position);
    set_normal(&D_00336070[3], vector(D_0022C980.rows[0].w - D_0022C980.rows[0].y, D_0022C980.rows[1].w - D_0022C980.rows[1].y, D_0022C980.rows[2].w - D_0022C980.rows[2].y));
    vu0_normalize(&D_00336070[3]);
    set_distance(&D_00336070[3], position);
}
