/* Not matching yet: BYTES 48/208 (18 words differ) (tools/try_func.py func_L01_00446778 --diff). Not part of the build. */
/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0xC];
    f32 radius;
    u8 pad10[0xC0 - 0x10];
    vu0_q basis[3];
} Moby;

/* The root of a sum of squares. */
static __inline__ f32 root_of(vu0_q squares) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_own_ones(squares), saved));
}

/* Scales an object's axes, the third one on its own, and sets the radius that holds it. */
void func_L01_00446778(Moby *moby, f32 length, f32 width) {
    f32 a, b;

    vu0_q v;

    v = vu0_scale_xyz(moby->basis[1], vu0_float_x(width));
    moby->basis[1] = v;
    moby->basis[0] = vu0_scale_xyz(moby->basis[0], vu0_float_x(width));
    moby->basis[2] = vu0_scale_xyz(moby->basis[2], vu0_float_x(length));
    v = vu0_mul(v, v);
    a = root_of(v);
    v = moby->basis[2];
    v = vu0_mul(v, v);
    b = root_of(v) * 0.5f;
    moby->radius = (a < b ? b : a) * 1024.0f;
}
