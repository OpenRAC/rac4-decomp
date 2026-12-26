/* cflags: -mvu0-use-vf0-vf12 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    vu0_q middle;
    vu0_q scale;
} ScreenTransform;

extern vu0_q camera_position[];
extern ScreenTransform screen_transform;
extern f32 view_focal_scale[];

/* A vector whose x, y and z are 0; its w is what the register held, as on the disc. */
static __inline__ vu0_q clear_xyz(void) {
    vu0_q zero;

    __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(zero));
    return zero;
}

/* A matrix that scales all three axes by 1024. */
static __inline__ void scale_uniform(vu0_q *m) {
    vu0_q base[1], zero;

    zero = clear_xyz();
    base[0] = zero;
    m[2] = vu0_rotate_lanes(vu0_set_w(zero, vu0_w_const(0x4480)));
    m[1] = vu0_rotate_lanes(m[2]);
    m[0] = vu0_rotate_lanes(m[1]);
    vu0_store_axis(&m[3]);
}

/* The product of two matrices: the four rows of a turned by b. */
static __inline__ void transform_rows(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    vu0_q x, y, z, w, r0, r1, r2, r3;
    s32 acc;

    x = b[0];
    y = b[1];
    z = b[2];
    w = b[3];
    r0 = a[0];
    r1 = a[1];
    r2 = a[2];
    r3 = a[3];
    out[0] = vu0_turn4_row(r0, x, y, z, w, acc);
    out[1] = vu0_turn4_row(r1, x, y, z, w, acc);
    out[2] = vu0_turn4_row(r2, x, y, z, w, acc);
    out[3] = vu0_turn4_row(r3, x, y, z, w, acc);
}

/* Multiplies each row of a matrix by a vector. */
static __inline__ void scale_rows(vu0_q *out, const vu0_q *m, vu0_q scale) {
    out[0] = vu0_mul(m[0], scale);
    out[1] = vu0_mul(m[1], scale);
    out[2] = vu0_mul(m[2], scale);
    out[3] = vu0_mul(m[3], scale);
}

/* Moves a matrix by a vector: each row by its own w. */
static __inline__ void move_rows(vu0_q *m, vu0_q move) {
    m[0] = vu0_add_xyz(m[0], vu0_scale_xyz(move, vu0_float_x(((f32 *)&m[0])[3])));
    m[1] = vu0_add_xyz(m[1], vu0_scale_xyz(move, vu0_load_x(((f32 *)&m[1])[3])));
    m[2] = vu0_add_xyz(m[2], vu0_scale_xyz(move, vu0_load_x(((f32 *)&m[2])[3])));
    m[3] = vu0_add_xyz(m[3], vu0_scale_xyz(move, vu0_load_x(((f32 *)&m[3])[3])));
}

/* Makes the matrix from the world to the screen, for points in units of 1/1024: the camera's place and
 * axes, the distance of the picture, and the screen's middle and size. */

void camera_build_screen_matrix(void) {
    vu0_q m[4];
    vu0_q middle, size;
    u64 zw_pair;

    scale_uniform(m);
    m[3] = vu0_scale_xyz(vu0_neg_xyz(camera_position[0]), vu0_const_x(0x44800000));
    ((f32 *)&m[3])[3] = 1.0f;
    transform_rows(m, m, camera_position - 16);
    zw_pair = vu0_pair_const(0, 0x3F800000);
    scale_rows(m, m, vu0_join(vu0_load_pair(view_focal_scale[0], view_focal_scale[0]), zw_pair));
    middle = screen_transform.middle;
    move_rows(m, vu0_join(vu0_quad_floats(vec_x(middle), vec_y(middle)), vu0_pair_const(0, 0)));
    size = screen_transform.scale;
    scale_rows(&camera_position[5], m, vu0_join(vu0_quad_floats(vec_x(size), vec_y(size)), zw_pair));
}
