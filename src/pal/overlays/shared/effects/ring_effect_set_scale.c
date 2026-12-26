/* cflags: @divpad -mvu0-use-vf0-vf5 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q x;
    vu0_q y;
    vu0_q z;
} Basis;

typedef struct {
    u8 pad00[0xC];
    f32 extent;
    u8 pad10[0xB0];
    Basis basis;
} Moby;

/*
 * The axes are read back through the basis. That gives the load an address
 * that cse does not join with the store of the scaled axis; the load falls
 * away after register allocation. `moby->basis.y` read directly is joined
 * at once and gives 216 bytes instead of 208.
 */
static __inline__ vu0_q basis_y(const Basis *basis) {
    return basis->y;
}

static __inline__ vu0_q basis_z(const Basis *basis) {
    return basis->z;
}

static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* Scales the three axes and sets the extent from the longer of the y axis and half the z axis. */
void ring_effect_set_scale(Moby *moby, f32 length, f32 width) {
    f32 a, b;

    moby->basis.x = vu0_scale_xyz(moby->basis.x, vu0_float_x(width));
    moby->basis.y = vu0_scale_xyz(moby->basis.y, vu0_float_x(width));
    moby->basis.z = vu0_scale_xyz(moby->basis.z, vu0_float_x(length));
    a = length_of(basis_y(&moby->basis));
    b = length_of(basis_z(&moby->basis)) * 0.5f;
    a = a < b ? b : a;
    moby->extent = a * 1024.0f;
}
