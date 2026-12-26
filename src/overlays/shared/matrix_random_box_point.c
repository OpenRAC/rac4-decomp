/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern f32 rand_range(f32, f32);

/* A random point of the cube of side 2 around a matrix' place, in its axes; 0 without a matrix. */
void matrix_random_box_point(const vu0_q *m, vu0_q *out) {
    f32 x = rand_range(-1.0f, 1.0f);
    f32 y = rand_range(-1.0f, 1.0f);
    f32 z = rand_range(-1.0f, 1.0f);
    vu0_q xy = vu0_quad_floats(x, y);
    vu0_q zw = vu0_quad_floats(z, 1.0f);
    vu0_q point = vu0_join(xy, zw);

    if (m == 0) {
        *out = 0;
    } else {
        *out = vu0_add_xyz(vu0_turn(point, m), m[3]);
    }
}
