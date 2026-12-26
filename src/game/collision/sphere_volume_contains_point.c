/* cflags: @divpad -mvu0-use-vf0-vf4 -mno-split-addresses */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    vu0_q pad0[3];
    vu0_q center;
    vu0_q rows[4];
} Volume;

extern Volume *level_spheres[];

/* Returns the length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    vu0_q product = vu0_square(v);
    vu0_q weight = vu0_ones();

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(product, weight), saved));
}

/* Tells whether a point lies in volume index, a unit sphere in its own space; out receives the local point. */
s32 sphere_volume_contains_point(vu0_q point, s32 index, vu0_q *out) {
    Volume *volume;
    vu0_q offset;
    vu0_q local;

    if (index >= 0) {
        volume = level_spheres[0] + index;
        offset = point;
        offset = vu0_sub_xyz(offset, volume->center);
        offset = vu0_set_w(offset, vu0_w_bits(0));
        local = vu0_turn_self(offset, volume->rows);
        if (out) {
            vu0_store_quad(out, local);
        }
        if (length_of(local) < 1.0f) {
            return 1;
        }
    }
    return 0;
}
