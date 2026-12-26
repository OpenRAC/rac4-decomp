/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

s32 fire_burst_spark_max_life = 46;
s32 fire_burst_spark_min_life = 25;
f32 fire_burst_spark_vertical_push = -0.048000004f;
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern f32 rand_range_pal(f32, f32);
extern s32 rand_int_pal(s32, s32);
extern void particle_spawn_growing_puff_over_floor(vu0_q *, vu0_q *, s32);

/* Spawns a spark at a random offset from position that flies away from it and up. */
void fire_burst_spark_spawn(vu0_q *position) {
    vu0_q start;
    vu0_q velocity;
    f32 speed;

    vector_random_speed_pal(&start, 0.25f, 0.75f);
    start = vu0_add_xyz(start, *position);
    velocity = vu0_sub_xyz(start, *position);
    speed = rand_range_pal(2.0f, 3.0f) * 0.020000001f;
    velocity = vu0_scale_xyz(velocity, vu0_float_x(speed));
    velocity = vu0_add_z(velocity, vu0_load_x(fire_burst_spark_vertical_push));
    particle_spawn_growing_puff_over_floor(&start, &velocity, rand_int_pal(fire_burst_spark_min_life, fire_burst_spark_max_life));
}
