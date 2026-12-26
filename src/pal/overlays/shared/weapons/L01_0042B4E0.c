/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"

s32 comet_spark_color_red = 0x40;
s32 comet_spark_color_green = 0x40;
s32 comet_spark_color_blue = 0x40;
s32 comet_spark_color_alpha = 0xFF;
s32 comet_spark_life = 0x1E;
s32 D_L01_002212FC = 0x5A;
s32 D_L01_00221300 = 0x96;
f32 comet_spark_speed = 3.0f;
s32 comet_spark_count = 1;
s32 comet_spark_additive = 0;
f32 comet_spark_min_side_direction = -1.0f;
f32 comet_spark_max_side_direction = 1.0f;
f32 comet_spark_min_up_direction = -1.0f;
f32 comet_spark_max_up_direction = 1.0f;
extern f32 rand_range_pal(f32, f32);
extern u8 *particle_spawn_smoke_puff(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32);

/* Throws sparks from a point in random directions, all at one speed. */
void func_L01_0042B4E0__pal(vu0_q *position) {
    s32 i;

    for (i = 0; i < comet_spark_count; i++) {
        vu0_q velocity;
        f32 x = rand_range_pal(comet_spark_min_side_direction, comet_spark_max_side_direction);
        f32 y = rand_range_pal(comet_spark_min_side_direction, comet_spark_max_side_direction);
        f32 z = rand_range_pal(comet_spark_min_up_direction, comet_spark_max_up_direction);

        velocity = vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
        velocity = vu0_resize_copy(velocity, comet_spark_speed * 0.020000001f);
        particle_spawn_smoke_puff(position, &velocity,
                      (comet_spark_color_alpha << 24) | (comet_spark_color_blue << 16) | (comet_spark_color_green << 8) | comet_spark_color_red,
                      (comet_spark_color_blue << 16) | (comet_spark_color_green << 8) | comet_spark_color_red,
                      comet_spark_life, D_L01_002212FC, D_L01_00221300, comet_spark_additive);
    }
}
