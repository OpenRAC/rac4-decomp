/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "vu0.h"
#include "names/levels.h"

typedef union {
    s32 count;
    vu0_q point;
} Path;

/* Returns the length of v. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* Returns the dot product of a and b. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The point a distance further along a path than a moby is; returns the path point before it. */
s32 path_advance_point(u8 *moby, Path *path, vu0_q *out, s32 segment, s32 dir, f32 ahead) {
    s32 next;
    s32 last;
    vu0_q from, step;
    f32 segment_length;
    f32 distance;

    last = path->count - 1;
    if (segment == last) {
        next = 0;
        if (dir <= 0) {
            next = path->count - 2;
        }
    } else {
        if (segment == 0) {
            next = 1;
            if (dir < next) {
                next = last;
            }
        } else {
            next = segment + dir;
        }
    }
    from = path[segment + 1].point;
    step = vu0_sub_xyz(path[next + 1].point, from);
    segment_length = length(step);

    step = unit_of(step);
    distance = dot(vu0_sub_xyz(*(vu0_q *)(moby + 0x10), path[segment + 1].point), step) + ahead;
    if (segment_length < distance) {
        vu0_q here;
        s32 last;

        segment = next;
        last = path->count - 1;
        if (segment == last) {
            next = 0;
            if (dir <= 0) {
                next = path->count - 2;
            }
        } else {
            if (segment == 0) {
                next = 1;
                if (dir < next) {
                    next = last;
                }
            } else {
                next = segment + dir;
            }
        }
        distance -= segment_length;
        here = path[segment + 1].point;
        step = vu0_sub_xyz(path[next + 1].point, here);
        step = unit_of(step);
    }
    step = vu0_resize_at(&step, distance);
    *out = vu0_add_xyz(step, path[segment + 1].point);
    return segment;
}
