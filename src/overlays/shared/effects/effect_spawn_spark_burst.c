/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern f32 rand_range(f32, f32);
extern void vector_random_speed(vu0_q *, f32, f32);
extern s32 rand_int(s32, s32);
extern s32 particle_spawn_tailed_streak(vu0_q *, vu0_q *, f32, s32, s32, f32, f32, f32);

static __inline__ vu0_q mul_xyz(vu0_q a, vu0_q b) {
    __asm__("vmul.xyz %0, %0, %1" : "+j"(a) : "j"(b));
    return a;
}

static __inline__ void move(vu0_q *v, const vu0_q *by) {
    *v = vu0_add_xyz(*v, *by);
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(saved[0]);
}

/* Throws sparks from a point: each starts a little off it, away from a surface if one is given, with a random change to its velocity. */
void effect_spawn_spark_burst(void *unused, vu0_q position, vu0_q velocity, s32 count, f32 radius, f32 spread, f32 size,
                       s32 low, s32 high, s32 color, vu0_q *normal) {
    s32 i;

    if (low == 0 && high == 0) {
        low = 0x1E;
        high = 0x3C;
    }
    if (color == 0) {
        color = 0x80003CFF;
    }
    if (size == 0.0f) {
        size = 0.005f;
    }
    for (i = 0; i < count; i++) {
        vu0_q change;
        vu0_q place;
        vu0_q flight;

        if (spread == 0.0f) {
            f32 x = rand_range(-0.1f, 0.1f);
            f32 y = rand_range(-0.1f, 0.1f);
            f32 z = rand_range(-0.1f, 0.1f);

            change = mul_xyz(velocity, vu0_join(vu0_xy_floats(x, y), vu0_z_float(z)));
        } else {
            vector_random_speed(&change, 0.0f, spread);
        }
        flight = vu0_add_xyz(velocity, change);
        vector_random_speed(&place, 0.0f, radius);
        if (normal != NULL) {
            vu0_q n = *normal;

            place = vu0_sub_xyz(place, vu0_scale_xyz(vu0_scale_xyz(n, vu0_float_x(dot(place, n))), vu0_lit_x(0.8f)));
        }
        move(&place, &position);
        particle_spawn_tailed_streak(&place, &flight, size, rand_int(low, high), color, 0.0f, 2.0f, 0.99f);
    }
}
