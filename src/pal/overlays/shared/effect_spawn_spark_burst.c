/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern void particle_spawn_tailed_streak(vu0_q *, vu0_q *, s32, f32, u32, f32, f32, f32);

/* How far a vector goes along a direction. */
static __inline__ f32 along(vu0_q v, vu0_q way) {
    vu0_q saved[1];

    saved[0] = vu0_reduce_xyz(vu0_mul(v, way), vu0_ones());
    return vu0_read_x(saved[0]);
}

/* A vector with most of its part along a direction taken away. */
static __inline__ vu0_q dampen(vu0_q v, vu0_q way) {
    return vu0_sub_xyz(v, vu0_scale_xyz(vu0_scale_xyz(way, vu0_float_x(along(v, way))), vu0_lit_x(0.8f)));
}

/* Moves a point by a step. */
static __inline__ void add_to(vu0_q *point, const vu0_q *step) {
    *point = vu0_add_xyz(*point, *step);
}

/* Throws a number of sparks from a point, each with the given velocity and a random part. */
void effect_spawn_spark_burst(u8 *moby, vu0_q position, vu0_q velocity, s32 count, f32 spread, f32 speed, f32 size,
                       s32 low, s32 high, u32 color, vu0_q *normal)
{
    s32 i;
    vu0_q offset, place, drift;

    if (!low && !high) {
        low = 25;
        high = 50;
    }
    if (!color)
        color = 0x80003CFF;
    if (size == 0.0f)
        size = 0.0072000003f;
    for (i = 0; i < count; i++) {
        if (speed == 0.0f) {
            f32 x = rand_range_pal(-0.1f, 0.1f);
            f32 y = rand_range_pal(-0.1f, 0.1f);
            f32 z = rand_range_pal(-0.1f, 0.1f);

            offset = vu0_mul_xyz(velocity, vu0_join(vu0_xy_floats(x, y), vu0_z_float_q(z)));
        } else {
            vector_random_speed_pal(&offset, 0.0f, speed);
        }
        drift = vu0_add_xyz(velocity, offset);
        vector_random_speed_pal(&place, 0.0f, spread);
        if (normal)
            place = dampen(place, *normal);
        add_to(&place, &position);
        particle_spawn_tailed_streak(&place, &drift, rand_int_pal(low, high), size, color, 0.0f, 2.0f, 0.98800004f);
    }
}
