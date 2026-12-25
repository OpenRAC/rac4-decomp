/* cflags: @divpad -mvu0-use-vf0-vf5 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 D_00222B20[2];
extern vu0_q moby_get_random_surface_point(vu0_q *, s32);
extern void effect_spawn_spark_burst(s32 *, vu0_q, vu0_q, s32, s32, s32, u32, s32, f32, f32, f32);
extern void func_0044E7C8(s32 *, vu0_q *, vu0_q, s32, u32, s32, s32, f32);

/* Blows sparks away from a point, more of them the larger the amount, and leaves a flash there. */
void func_L01_004A4B08(vu0_q *point, f32 amount) {
    vu0_q from;
    vu0_q speed;
    vu0_q step;
    vu0_q saved[2];

    amount = amount < 1.0f ? amount : 1.0f;
    amount = amount > 0.0f ? amount : 0.0f;
    from = moby_get_random_surface_point(point, -1);
    speed = vu0_sub_xyz(from, vu0_scale_xyz(*point, vu0_const_x(0x3A800000)));
    step = vu0_resize_copy_in(speed, 0.083333336f, saved);
    effect_spawn_spark_burst(D_00222B20, from, step, (s32)(amount * 10.0f) + 6, 0x1E, 0x3C, 0x4F804020, 0, 0.0f, 0.033333335f, 0.0f);
    func_0044E7C8(D_00222B20, point, 0, 0xFFFF, 0x4F804020, 6, 0xC, 1.0f);
}
