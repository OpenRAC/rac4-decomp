/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x34];
    u16 flags;
    u8 pad36[0x8A];
    vu0_q basis[3];
    vu0_q angles;
} Moby;

extern void vector_random_speed(vu0_q *, f32, f32);
extern void matrix_get_euler_angles(vu0_q *, vu0_q *);

/* The length of a vector's x, y and z. */
static __inline__ f32 length_of(vu0_q v, vu0_q weight) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(v), weight), saved));
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b, vu0_q weight) {
    vu0_q saved[1];

    saved[0] = vu0_sum_lo_xyz(vu0_mul(a, b), weight);
    return vu0_read_x(saved[0]);
}

/* Stores a vector rescaled to the given length. */
static __inline__ void set_resized(vu0_q *out, const vu0_q *v, f32 length, vu0_q weight) {
    *out = vu0_resize_by(v, length, weight);
}

/* Turns a moby so that its up axis is the given one, and keeps the lengths of its axes. */
void moby_set_up_axis(Moby *moby, vu0_q up, s32 force) {
    vu0_q ones = vu0_ones();
    vu0_q *basis;
    vu0_q side;
    f32 length_x, length_y, length_z;

    if (!force && dot(up, moby->basis[2], ones) > 0.999f) {
        return;
    }
    moby->flags |= 0x100;
    if (force) {
        length_x = 1.0f;
    } else {
        length_x = length_of(moby->basis[0], ones);
    }
    if (force) {
        length_y = 1.0f;
    } else {
        basis = moby->basis;
        length_y = length_of(basis[1], ones);
    }
    basis = moby->basis;
    if (force) {
        length_z = 1.0f;
    } else {
        length_z = length_of(basis[2], ones);
    }
    basis[2] = up;
    vector_random_speed(basis, 0.0f, 0.2f);
    side = vu0_cross_xyz(basis[2], moby->basis[0], basis[2]);
    basis[1] = side;
    vu0_cross_onto(&side, basis[2]);
    moby->basis[0] = side;
    set_resized(&basis[0], &moby->basis[0], length_x, ones);
    set_resized(&moby->basis[1], &basis[1], length_y, ones);
    set_resized(&moby->basis[2], &basis[2], length_z, ones);
    matrix_get_euler_angles(basis, &moby->angles);
}
