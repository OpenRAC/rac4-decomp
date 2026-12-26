/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 streak_burst_default_normal[2];
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void vector_random_speed(vu0_q *, f32, f32);
extern u8 *particle_spawn_white_streak(vu0_q *, vu0_q *, s32, f32);

/* Throws count streaks from a place on a surface: each gets a random velocity along the surface, one along its normal
   and the given drift. Without a normal the surface is level. */
void effect_spawn_streak_burst(void *unused, vu0_q *position, vu0_q *drift, vu0_q *normal, s32 count, f32 slowest, f32 fastest,
                       f32 lowest, f32 highest, s32 shortest, s32 longest, f32 gravity) {
    vu0_q saved[1];
    vu0_q velocity;
    vu0_q place;
    f32 pull;
    s32 level;
    s32 i;

    place = *position;
    pull = gravity * (1.0f / 3600.0f);
    level = 0;

    if (normal == NULL) {
        normal = (vu0_q *)streak_burst_default_normal;
        level = 1;
    }
    for (i = 0; i < count; i++) {
        f32 rise;
        s32 life;

        vector_random_speed(&velocity, slowest * (1.0f / 60.0f), fastest * (1.0f / 60.0f));
        if (level) {
            velocity = vu0_set_z(velocity, vu0_lit_x(0.0f));
        } else {
            vu0_q up = *normal;
            vu0_q along = vu0_reduce_xyz(vu0_mul(velocity, up), vu0_ones());
            saved[0] = along;
            velocity = vu0_sub_xyz(velocity, vu0_scale(up, vu0_float_x(vu0_read_x(along))));
        }
        rise = rand_range(lowest, highest) * (1.0f / 60.0f);
        velocity = vu0_add_xyz(vu0_scale_xyz(*normal, vu0_float_x(rise)), velocity);
        velocity = vu0_add_xyz(velocity, *drift);
        life = rand_int(shortest, longest);
        particle_spawn_white_streak(&place, &velocity, life, pull);
    }
}
