/* Not matching yet: BYTES 270/372 (81 words differ) (tools/try_func.py func_L10_004D46D8 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 count;
    u8 pad4[0xC];
    vu0_q points[1];
} Type1;

extern f32 func_L10_004D4678(vu0_q from, vu0_q line, vu0_q point, f32 length);

static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* Finds the place on a closed path nearest to a point, as the number of the side plus the share along it. */
f32 func_L10_004D46D8(Type1 *path, vu0_q point) {
    f32 best = 0.0f;
    f32 nearest = 1.0e8f;
    s32 i;

    for (i = 0; i < path->count; i++) {
        s32 next = 0;
        vu0_q from = ((vu0_q *)path)[1 + i];
        vu0_q line;
        f32 share;

        if (i != path->count - 1) {
            next = i + 1;
        }
        line = vu0_sub_xyz(((vu0_q *)path)[1 + next], from);
        share = func_L10_004D4678(from, line, point, vec_w(from));

        if (!(share >= 1.0f)) {
            f32 distance = length_of(vu0_sub_xyz(vu0_add_xyz(from, vu0_scale_xyz(line, vu0_float_x(share))), point));

            if (distance < nearest) {
                nearest = distance;
                best = i + share;
            }
        }
    }
    return best;
}
