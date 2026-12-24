/* Not matching yet: SIZE ours 220 / disc 208 (tools/try_func.py func_L01_00446778 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf5 -ffast-math @divpad */
#include "common.h"
#include "vu0.h"


typedef struct {
    u8 pad00[0xC];
    f32 radius;
    u8 pad10[0xC0 - 0x10];
    vu0_q basis[3];
} Moby;

/* The length of v's xyz, through the stack. */
static __inline__ f32 length_xyz(vu0_q v) {
    vu0_q saved[2];
    vu0_q ones = vu0_ones();
    vu0_q root = vu0_sqrt_held_x(vu0_sum_slot_xyz(vu0_mul(v, v), ones, saved), saved);

    saved[1] = root;
    return vu0_read_x(root);
}

/* Scales an object's basis, the third axis on its own, and sets the radius that holds it. */
void func_L01_00446778(Moby *moby, f32 length, f32 width) {
    f32 a, b;

    moby->basis[0] = vu0_scale_xyz(moby->basis[0], vu0_float_x(width));
    moby->basis[1] = vu0_scale_xyz(moby->basis[1], vu0_float_x(width));
    moby->basis[2] = vu0_scale_xyz(moby->basis[2], vu0_float_x(length));
    a = length_xyz(moby->basis[1]);
    b = length_xyz(moby->basis[2]) * 0.5f;
    moby->radius = (a < b ? b : a) * 1024.0f;
}
