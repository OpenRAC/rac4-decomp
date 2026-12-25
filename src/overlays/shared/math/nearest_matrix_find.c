/* cflags: @divpad -mvu0-use-vf0-vf3 -fno-gcse */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

static __inline__ void copy_rows(vu0_q *out, const vu0_q *in) {
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = vu0_axis_w();
}

static __inline__ vu0_q root(vu0_q v) {
    vu0_q r;
    __asm__("vsqrt Q, %1x\n\tvwaitq\n\tvaddq.x %0, $vf0, Q" : "=j"(r) : "j"(v));
    return r;
}

static __inline__ f32 distance(vu0_q a, vu0_q b, vu0_q *saved) {
    vu0_q v, r;

    v = vu0_sub_xyz(a, b);
    v = vu0_sum_lo_xyz(vu0_square(v), vu0_ones());
    saved[0] = v;
    r = root(v);
    saved[1] = r;
    return vu0_read_x(saved[1]);
}

/* Finds the matrix nearest to a point; gives its position and its inverse turn, and returns its number. */
s32 nearest_matrix_find(s32 unused0, vu0_q (*matrices)[4], s32 count, vu0_q point, s32 unused4, vu0_q *position, vu0_q *inverse_rows) {
    vu0_q saved[2];
    vu0_q inverse[4];
    s32 i;
    s32 nearest_index = 0;
    f32 nearest = 9999.0f;

    for (i = 0; i < count; i++) {
        f32 d = distance(point, matrices[i][3], saved);

        if (d < nearest) {
            nearest = d;
            nearest_index = i;
        }
    }
    copy_rows(inverse, matrices[nearest_index]);
    vu0_transpose(inverse, inverse);
    inverse_rows[0] = inverse[0];
    inverse_rows[1] = inverse[1];
    inverse_rows[2] = inverse[2];
    *position = matrices[nearest_index][3];
    return nearest_index;
}
