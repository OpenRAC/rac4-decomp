/* Not matching yet: BYTES 14/416 (4 words differ) (tools/try_func.py func_L01_0056EB98 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf5 */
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

static __inline__ f32 least(f32 a, f32 b) {
    return fmin_asm(a, b);
}

static __inline__ f32 distance_xy2(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q v = vu0_sub_xyz(a, b);

    saved[0] = vu0_sum_xy(vu0_mul(v, v));
    return vu0_read_x(saved[0]);
}

static __inline__ u8 hidden(vu0_q at, vu0_q *from) {
    return func_L01_0056ED38(at, from) ^ 1;
}

/* How strongly a source at one point with a heading reaches another: a part for the angle and a part for the distance, both
 * falling off linearly, and less when the way is blocked. */
f32 func_L01_0056EB98(vu0_q from, vu0_q at, const vu0_q *facing, Falloff *falloff) {
    vu0_q turn[1];
    f32 total = 0.0f;

    turn[0] = *facing;
    if (!falloff->ready) {
        falloff->ready = 1;
        falloff->angle_scale = 1.0f / falloff->angle;
        falloff->range_scale = 1.0f / (falloff->range * falloff->range);
    }
    if (falloff->angle_weight != 0.0f) {
        f32 angle = func_00453BF8(func_004539F0(vec_x(from) - vec_x(at), vec_y(from) - vec_y(at)), ((f32 *)turn)[2]);

        total += falloff->angle_weight * (1.0f - least(angle, falloff->angle) * falloff->angle_scale);
    }
    if (falloff->range_weight != 0.0f) {
        total += falloff->range_weight * (1.0f - least(distance_xy2(at, from), falloff->range * falloff->range) * falloff->range_scale);
    }
    if (falloff->shade < 1.0f && hidden(at, &from)) {
        total *= falloff->shade;
    }
    return total;
}
