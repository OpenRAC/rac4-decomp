/* cflags: -mvu0-use-vf0-vf9 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

#define dot(a, b, weight, acc) \
    __extension__({ \
        vu0_q saved_[1]; \
        saved_[0] = vu0_sum_after(vu0_mul(a, b), weight, acc); \
        vu0_read_x(saved_[0]); \
    })

static __inline__ f32 root(vu0_q sum) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(sum, saved));
}

static __inline__ vu0_q between(const vu0_q *a, const vu0_q *b) {
    return vu0_sub_xyz(*b, *a);
}

/* Returns 1 when a point moving along a segment stays clear of a moving sphere. */
s32 moving_point_misses_sphere(vu0_q start, vu0_q end, vu0_q center, vu0_q center_end, f32 radius, f32 speed, f32 extra) {
    vu0_q path, way, ones, offset, drift;
    f32 a, b, c, t, reach, limit;
    s32 clear, acc;

    offset = vu0_sub_xyz(center, start);
    {
        vu0_q weight = vu0_ones();
        vu0_q step, resized;
        s32 nonzero, state;

        step = between(&start, &end);
        vu0_resize_start_acc(step, speed, weight, resized, nonzero, state, acc);
        if (nonzero) {
            vu0_wait_times_q(resized, step, state);
        } else {
            resized = vu0_clear_xyz(resized);
        }
        path = resized;
    }
    ones = vu0_ones();
    c = dot(offset, offset, ones, acc);
    drift = vu0_sub_xyz(center_end, path);
    b = dot(offset, drift, ones, acc);
    a = dot(drift, drift, ones, acc);
    t = -b / a;
    reach = radius + extra;
    way = vu0_sub_xyz(end, start);
    limit = root(vu0_sum_after(vu0_mul(way, way), ones, acc)) / speed;
    clear = 0;
    if (0.0f <= t && t < limit && reach * reach < c + b * t) {
        clear = 1;
    } else if (limit <= t && reach * reach < c + (b + b) * limit + a * limit * limit) {
        clear = 1;
    } else if (t < 0.0f && reach * reach < c) {
        clear = 1;
    }
    return clear;
}
