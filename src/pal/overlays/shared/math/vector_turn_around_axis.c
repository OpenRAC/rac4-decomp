/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern vu0_q vector_turn_toward(void *, vu0_q, vu0_q, s32, f32, f32, s32);
extern f32 lerp_float_pal(f32, f32, f32);

/* A vector times a number. */
static __inline__ vu0_q scaled(vu0_q v, f32 k) {
    return vu0_scale_xyz(v, vu0_float_x(k));
}

static __inline__ vu0_q unit_of(vu0_q v, vu0_q ones) {
    vu0_q r;
    vu0_q *p = &r;

    r = v;
    vu0_normalize_sum(p, vu0_sum_lo_xyz(vu0_mul(*p, *p), ones));
    return r;
}

static __inline__ f32 dot(vu0_q a, vu0_q b, vu0_q ones) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_slot_xyz(vu0_mul(a, b), ones, &saved[1]);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Turns one vector part of the way to another around an axis; the part along the axis goes evenly from one to the other. */
vu0_q vector_turn_around_axis(void *state, vu0_q from, vu0_q to, vu0_q axis, s32 is_unit, f32 part, f32 limit, s32 flag) {
    f32 a, b;
    vu0_q turned, unit, ones;

    if (is_unit != 0) {
        unit = axis;
        ones = vu0_ones();
    } else {
        vu0_q weight = vu0_ones();

        ones = vu0_copy(weight);
        unit = unit_of(axis, weight);
    }
    a = dot(unit, from, ones);
    b = dot(unit, to, ones);
    turned = vector_turn_toward(state, vu0_sub_xyz(from, scaled(unit, a)), vu0_sub_xyz(to, scaled(unit, b)), is_unit, part, limit, flag);

    return vu0_add_xyz(turned, scaled(unit, lerp_float_pal(a, b, part)));
}
