/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

/* The sum of the x, y and z of v as a float; the vector is kept in a slot of its own. */
#define sum_float(v, weight, acc)                                            \
    __extension__({                                                          \
        vu0_q saved_[1];                                                     \
        vu0_q r_ = vu0_sum_acc(v, weight, acc);                              \
        saved_[0] = r_;                                                      \
        vu0_read_x(r_);                                                      \
    })

/* Where the segment from a to end enters (or leaves) the unit sphere, as a fraction, or -1. */
f32 segment_unit_sphere_fraction(const vu0_q *start, const vu0_q *end)
{
    vu0_q origin = *start, ones = vu0_ones(), delta;
    f32 qa, qb, qc, disc, root, t0, t1, inv;
    s32 acc;

    delta = vu0_sub_xyz(*end, origin);
    qa = sum_float(vu0_mul(delta, delta), ones, acc);
    qb = 2.0f * sum_float(vu0_mul(origin, delta), ones, acc);
    qc = sum_float(vu0_mul(origin, origin), ones, acc) - 1.0f;

    disc = qb * qb - 4.0f * qa * qc;
    if (qa <= 0.0f || disc < 0.0f) return -1.0f;
    root = sqrt_asm(disc);
    inv = 0.5f / qa;
    t0 = (-qb - root) * inv;
    t1 = (-qb + root) * inv;
    if (1.0f < t0) return -1.0f;
    if (t0 < 0.0f) {
        if (t1 < 0.0f || 1.0f < t1) return -1.0f;
        return t1;
    }
    return t0;
}
