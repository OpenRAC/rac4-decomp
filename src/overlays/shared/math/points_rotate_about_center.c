/* cflags: -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    f32 x, y;
} Pair;

/* A row of three numbers. */
static __inline__ vu0_q row_of(f32 x, f32 y, f32 z) {
    vu0_q xy = vu0_quad_floats(x, y);
    vu0_q zw = vu0_z_and_zero(z);

    return vu0_join(xy, zw);
}

/* The numbers in between, one vector at a time. */
typedef union {
    f32 pair[2];
    vu0_q v;
} Scratch;

/* The matrix of a turn round an axis. */
static __inline__ void spin_matrix(vu0_q *m, vu0_q axis, f32 angle, Scratch *work) {
    s32 vf15;
    vu0_q lanes;
    f32 x, y, z, s, c;
    f32 xx, yy, zz;

    y = vec_y(axis);
    x = vec_x(axis);
    z = vec_z(axis);
    xx = x * x;
    yy = y * y;
    zz = z * z;
    lanes = vu0_call_c60(angle, vf15);
    work->pair[0] = s = vec_x(lanes);
    work->pair[1] = c = vec_x(__builtin_prot3w(lanes));
    m[0] = row_of(xx + (1.0f - xx) * c, x * y * (1.0f - c) + z * s, x * z * (1.0f - c) - y * s);
    m[1] = row_of(x * y * (1.0f - c) - z * s, yy + (1.0f - yy) * c, y * z * (1.0f - c) + x * s);
    m[2] = row_of(x * z * (1.0f - c) + y * s, y * z * (1.0f - c) - x * s, zz + (1.0f - zz) * c);
}

/* Turns points of a flat picture round a centre. */
void points_rotate_about_center(void *unused, f32 angle, Pair centre, s32 count, Pair *points) {
    vu0_q m[4];
    Scratch work;
    vu0_q middle, v, one;
    f32 y;
    s32 i;

    one = vu0_pair_const_q(0, 0x3F800000);
    v = vu0_join(vu0_pair_const(0, 0), one);
    work.v = vu0_rotated_axis();
    spin_matrix(m, work.v, angle, &work);
    y = centre.y;
    middle = vu0_join(vu0_pair_mixed(centre.x, y), one);
    m[3] = middle;
    for (i = 0; i < count; i++, points++) {
        vu0_q point;

        v = vu0_set_xy(v, vu0_join(vu0_load_pair(points->x, points->y), vu0_pair_const(0, 0)));
        point = vu0_sub_xyz(v, vu0_from_quad(middle));
        work.v = vu0_turn4(point, m);
        point = work.v;
        *points = *(Pair *)&point;
    }
}
