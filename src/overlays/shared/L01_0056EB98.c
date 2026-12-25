/* cflags: @divpad -mvu0-use-vf0-vf5 -ffast-math -fno-gcse -fno-cse-skip-blocks */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 angle;
    f32 angle_weight;
    f32 range;
    f32 range_weight;
    f32 shade;
    f32 angle_scale;
    f32 range_scale;
    u8 ready;
} Falloff;

extern s32 func_L01_0056ED38(vu0_q, vu0_q *);
extern f32 func_004539F0(f32, f32);
extern f32 func_00453BF8(f32, f32);

/* The smaller of two. */
static __inline__ f32 least(f32 a, f32 b) {
    return a > b ? b : a;
}

/* One part: its weight, less in proportion to the value. */
static __inline__ f32 part_of(f32 weight, f32 value, f32 limit, f32 scale) {
    return weight * (1.0f - least(value, limit) * scale);
}

/* The sum of two parts. */
static __inline__ f32 add(f32 a, f32 b) {
    return a + b;
}

/* The square of the distance on the ground. */
static __inline__ f32 distance_xy2(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q v = vu0_sub_xyz(a, b);

    saved[0] = vu0_sum_xy(vu0_mul(v, v));
    return vu0_read_x(saved[0]);
}

/* Whether something stands in the way. */
static __inline__ u8 hidden(vu0_q at, vu0_q *from) {
    return func_L01_0056ED38(at, from) ^ 1;
}

/* How strongly a source at one point with a heading reaches another: a part for the angle and a part for the distance, both
 * falling off linearly, and less when the way is blocked. */
f32 func_L01_0056EB98(vu0_q from, vu0_q at, const vu0_q *facing, Falloff *falloff) {
    vu0_q turn[1];
    f32 total = 0.0f;
    f32 zero;

    turn[0] = *facing;
    if (!falloff->ready) {
        falloff->ready = 1;
        falloff->angle_scale = 1.0f / falloff->angle;
        falloff->range_scale = 1.0f / (falloff->range * falloff->range);
    }
    zero = total; /* the disc has this copy (mov.s) and compares both weights with zero through it */
    if (falloff->angle_weight != zero) {
        f32 angle = func_00453BF8(func_004539F0(vec_x(from) - vec_x(at), vec_y(from) - vec_y(at)), ((f32 *)turn)[2]);

        total = add(part_of(falloff->angle_weight, angle, falloff->angle, falloff->angle_scale), total);
    }
    if (falloff->range_weight != zero) {
        total += part_of(falloff->range_weight, distance_xy2(at, from), falloff->range * falloff->range, falloff->range_scale);
    }
    if (falloff->shade < 1.0f && hidden(at, &from)) {
        total *= falloff->shade;
    }
    return total;
}
