/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

extern f32 distance_ignoring_small_height(vu0_q, vu0_q, f32);
extern f32 segment_nearest_point_xy(vu0_q *, const vu0_q *, const vu0_q *, const vu0_q *);

/* Dot product of two directions, with the caller's accumulator. */
#define DOT(a, b) __extension__({ vu0_q s_[1]; s_[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc); vu0_read_x(s_[0]); })

/* The length of a vector in x and y. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* A vector turned to one of its lanes, kept in a slot. */
static __inline__ vu0_q turned(vu0_q v, s32 lane) {
    vu0_q saved[1];

    v = vu0_turn_to(v, lane * 4);
    saved[0] = v;
    return v;
}

/* The length of a vector. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* The distance of two places. */
static __inline__ f32 distance(const vu0_q *a, const vu0_q *b) {
    vu0_q from = *a;

    return length(vu0_sub_xyz(*b, from));
}

/* The same in x and y. */
static __inline__ f32 distance_level(const vu0_q *a, const vu0_q *b) {
    vu0_q from = *a;

    return length_xy(vu0_sub_xyz(*b, from));
}

/* Finds the point of the line from a to b that is nearest to a position and returns how far away it is. When the position is at the
 * height of one of the ends, within the limit, the point is looked for level and gets the height of the line there. */
f32 segment_nearest_point_with_height(vu0_q *nearest, const vu0_q *position, const vu0_q *a, const vu0_q *b, f32 limit) {
    vu0_q start, direction, point, at, line;
    f32 along, here, there, size;
    s32 i, acc, near;
    f32 z = vu0_load_f(&((const f32 *)position)[2]);

    if (limit > 0.0f) {
        near = 0;
        if (fabs_asm(z - ((const f32 *)a)[2]) < limit && fabs_asm(z - ((const f32 *)b)[2]) < limit) {
            near = 1;
        }
        if ((u8)near) {
            f32 result = segment_nearest_point_xy(nearest, position, a, b);
            f32 part = distance_level(nearest, a) / distance_level(b, a);

            *nearest = vu0_lerp_xyz(*a, *b, vu0_float_x(part));
            return result;
        }
    }
    direction = vu0_sub_xyz(*b, *a);
    line = direction;
    start = *a;
    vu0_normalize(&line);
    direction = line;

    here = DOT(*position, direction);
    there = DOT(start, direction);
    size = DOT(direction, direction);
    along = -(-here + there) / size;
    *nearest = vu0_scale_xyz(direction, vu0_float_x(along));
    *nearest = vu0_add_xyz(*nearest, start);
    point = *nearest;
    for (i = 0; i < 3; i++) {
        if (vu0_lane_by(*(const vu0_q *)&point, i) > vu0_lane_by(*a, i) && vu0_lane_by(*nearest, i) > vu0_lane_by(*b, i)) {
            break;
        }
        at = turned(*nearest, i);
        /* One read a line: two on one line would be taken together. */
        if (vec_x_here(at) < vu0_lane_by(*a, i) &&
            vec_x_here(at) < vu0_lane_by(*b, i)) {
            break;
        }
    }
    if (i < 3) {
        f32 to_a = distance(a, nearest);
        f32 to_b = distance(b, nearest);

        near = 1;
        if (!(to_a < to_b)) {
            near = 0;
        }
        if ((u8)near) {
            *nearest = *a;
        } else {
            *nearest = *b;
        }
    }
    return distance_ignoring_small_height(*position, *nearest, 0.0f);
}
