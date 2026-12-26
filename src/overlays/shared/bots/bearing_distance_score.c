/* cflags: @divpad -mvu0-use-vf0-vf5 -ffast-math -fno-gcse -fno-cse-skip-blocks */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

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

extern s32 tactical_map_line_is_clear(vu0_q, vu0_q *);
extern f32 math_atan2(f32, f32);
extern f32 angle_distance(f32, f32);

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
    return tactical_map_line_is_clear(at, from) ^ 1;
}

/* Returns how strongly a source at one point with a heading reaches another: a part for the
   angle off the heading and a part for the ground distance, each falling off linearly, scaled
   down when the line is blocked. */
f32 bearing_distance_score(vu0_q from, vu0_q source, const vu0_q *heading, Falloff *falloff) {
    vu0_q turn[1];
    f32 total = 0.0f;
    f32 zero;

    turn[0] = *heading;
    if (!falloff->ready) {
        falloff->ready = 1;
        falloff->angle_scale = 1.0f / falloff->angle;
        falloff->range_scale = 1.0f / (falloff->range * falloff->range);
    }
    zero = total; /* the disc has this copy (mov.s) and compares both weights with zero through it */
    if (falloff->angle_weight != zero) {
        f32 angle = angle_distance(math_atan2(vec_x(from) - vec_x(source), vec_y(from) - vec_y(source)), ((f32 *)turn)[2]);

        total = add(part_of(falloff->angle_weight, angle, falloff->angle, falloff->angle_scale), total);
    }
    if (falloff->range_weight != zero) {
        total += part_of(falloff->range_weight, distance_xy2(source, from), falloff->range * falloff->range, falloff->range_scale);
    }
    if (falloff->shade < 1.0f && hidden(source, &from)) {
        total *= falloff->shade;
    }
    return total;
}
