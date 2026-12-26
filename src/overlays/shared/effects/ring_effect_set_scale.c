/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0xC];
    f32 radius;
    u8 pad10[0xC0 - 0x10];
    vu0_q basis[3];
} Moby;

/* The root of a sum of squares. */
static __inline__ f32 root(vu0_q sum) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(sum, saved));
}

/*
 * Scales the three axes of an object, the third one by a length of its own and the other two by the width, and sets
 * its radius to 1024 times the longer of the second axis and half of the third.
 */
void ring_effect_set_scale(void *object, f32 length, f32 width) {
    Moby *moby = object;
    vu0_q row, side, by, across;
    f32 a, b;

    by = vu0_float_x(width);
    row = moby->basis[1];
    vu0_scale_onto(row, by);
    side = row;
    moby->basis[1] = side;
    moby->basis[0] = vu0_scale_xyz(moby->basis[0], by);
    by = vu0_float_x(length);
    vu0_scale_to(row, moby->basis[2], by);
    moby->basis[2] = row;
    vu0_square_self(side);
    a = root(vu0_sum_kept_xyz(side, vu0_ones()));
    across = moby->basis[2];
    vu0_square_self(across);
    b = root(vu0_sum_kept_xyz(across, vu0_ones())) * 0.5f;
    moby->radius = (a < b ? b : a) * 1024.0f;
}
