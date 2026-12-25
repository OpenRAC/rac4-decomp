/* Not matching yet: SIZE ours 376 / disc 380 (tools/try_func.py func_L01_004EE3A0 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "vu0.h"

typedef struct {
    vu0_q q;
} Vector;

typedef struct {
    u8 pad0[0x10];
    Vector position;
    u8 pad20[0xA0];
    Vector basis[3];
} Moby;

extern void func_0046C880(void *, s32, Vector *);

/* a x b scaled to length 1; a zero vector stays zero. */
static __inline__ void unit_cross(Vector *out, const Vector *a, const Vector *b) {
    Vector r;

    r.q = vu0_cross_xyz(b->q, a->q, b->q);
    vu0_normalize(&r.q);
    *out = r;
}

/* Makes the first two axes unit length and square to the third. */
static __inline__ void square_x(Vector *m) {
    unit_cross(&m[0], &m[1], &m[2]);
}

static __inline__ void square_y(Vector *m) {
    unit_cross(&m[1], &m[2], &m[0]);
}

/* Hangs the object on the first joint of another one, turned around its third axis by an angle. */
void func_L01_004EE3A0(Moby *moby, void *parent, f32 angle) {
    Vector rows[4];
    f32 pair[2];
    s32 vf15;

    func_0046C880(parent, 0, rows);
    moby->basis[2] = rows[2];
    vu0_sin_cos(angle, pair, vf15);
    moby->basis[0].q = vu0_set_xyz(moby->basis[0].q, vu0_pack(vu0_pair_floats(pair[1], pair[0]), vu0_pair_const(0, 0)));
    moby->position = rows[3];
    square_y(moby->basis);
    square_x(moby->basis);
}
