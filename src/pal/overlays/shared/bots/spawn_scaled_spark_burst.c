/* cflags: @divpad -mvu0-use-vf0-vf5 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 D_221280[2];
extern vu0_q moby_get_random_surface_point(vu0_q *, s32);
extern void effect_spawn_spark_burst(s32 *, vu0_q, vu0_q, s32, s32, s32, u32, s32, f32, f32, f32);
extern void moby_emit_drifting_volume_particles(s32 *, vu0_q *, vu0_q, s32, u32, s32, s32, f32);

/* Blows sparks away from a point, more of them the larger the amount, and leaves a flash there. */
void spawn_scaled_spark_burst(vu0_q *point, f32 amount) {
    vu0_q from;
    vu0_q speed;
    vu0_q step;
    vu0_q saved[2];

    amount = amount < 1.0f ? amount : 1.0f;
    amount = amount > 0.0f ? amount : 0.0f;
    from = moby_get_random_surface_point(point, -1);
    speed = vu0_sub_xyz(from, vu0_scale_xyz(*point, vu0_const_x(0x3A800000)));
    step = vu0_resize_copy_in(speed, 0.10000001f, saved);
    effect_spawn_spark_burst(D_221280, from, step, (s32)(amount * 10.0f) + 6, 0x19, 0x32, 0x4F804020, 0, 0.0f, 0.040000003f, 0.0f);
    moby_emit_drifting_volume_particles(D_221280, point, 0, 0xFFFF, 0x4F804020, 5, 0xA, 1.0f);
}
