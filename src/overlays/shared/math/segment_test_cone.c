/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 D_002239D0[2];
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern vu0_q segment_closest_point_to_line(void *, vu0_q, vu0_q, vu0_q, vu0_q);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ s32 is_within(vu0_q a, vu0_q b, f32 reach) {
    vu0_q way = vu0_sub_xyz(a, b);
    s32 r = 1;

    if (!(dot(way, way) < reach * reach)) {
        r = 0;
    }
    return (u8)r;
}

/* The place on the axis from which a cone of an angle touches the sphere round its tip. */
static __inline__ vu0_q cone_tip(vu0_q tip, vu0_q axis, f32 radius, f32 angle, f32 *cosine) {
    f32 turn[2];
    s32 vf15;

    vu0_sin_cos(angle * 0.5f * 1.4142135f, turn, vf15);
    *cosine = turn[1];
    return vu0_sub_xyz(tip, vu0_scale_xyz(axis, vu0_float_x(radius / turn[0])));
}

/* Tests a line against a cone with a sphere round its tip: 1 when the line lies inside, 0 when it touches it, -1 when it passes by. */
s32 segment_test_cone(vu0_q from, vu0_q to, f32 radius, f32 angle, vu0_q tip, vu0_q *axis) {
    f32 from_along = dot(vu0_sub_xyz(from, tip), *axis);
    f32 to_along = dot(vu0_sub_xyz(to, tip), *axis);
    f32 cosine;
    vu0_q start, near, place, way0, way1;
    f32 a, b;

    if (from_along < -radius && to_along < -radius) {
        return -1;
    }
    way0 = unit_of(vu0_sub_xyz(from, start = cone_tip(tip, *axis, radius, angle, &cosine)));
    way1 = unit_of(vu0_sub_xyz(to, start));
    a = dot(way0, *axis);
    b = dot(way1, *axis);
    if (cosine < a) {
        if (cosine < b) {
            return 1;
        }
        return 0;
    }
    if (cosine < b) {
        return 0;
    }
    near = from;
    if (from_along < -radius) {
        f32 part = (to_along + radius) / (to_along - from_along);

        near = vector_lerp(to, near, part);
    } else if (to_along < -radius) {
        f32 part = (from_along + radius) / (from_along - to_along);

        near = vector_lerp(near, to, part);
    }
    place = segment_closest_point_to_line(D_002239D0, tip, *axis, near, to);
    if (is_within(place, tip, radius)) {
        return 0;
    }
    if (cosine < dot(unit_of(vu0_sub_xyz(place, start)), *axis)) {
        return 0;
    }
    return -1;
}
