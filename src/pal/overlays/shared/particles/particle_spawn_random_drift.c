/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern void vector_random_speed(u8 *, f32, f32);
extern f32 rand_range(f32, f32);
f32 D_L01_002213F4 = 0.699999988f;
extern s32 color_swap_channels(s32, s32);
extern s32 rand_int(s32, s32);
extern void particle_spawn_falling_spark(u8 *, u8 *, s32, s32, s32, s32, s32, s32, f32);

/* Spawns one particle at a point with a random direction and speed, and a random lifetime of
   probably 17 to 29 frames. */
void particle_spawn_random_drift(u8 *position) {
    u8 scratch[0x30] __attribute__((aligned(16)));
    vu0_q origin;
    vu0_q end_point;
    f32 speed;
    f32 scalar4;
    s32 start_color;
    s32 end_color;
    s32 lifetime;

    vector_random_speed((scratch + 0x10), 0.25f, 0.75f);
    origin = *(vu0_q *)(position);
    end_point = vu0_add_xyz(*(vu0_q *)(scratch + 0x10), origin);
    *(vu0_q *)(scratch + 0x10) = end_point;
    *(vu0_q *)(scratch + 0x20) = vu0_sub_xyz(end_point, origin);
    speed = rand_range(1.0f, 3.0f);
    scalar4 = D_L01_002213F4;
    *(vu0_q *)(scratch + 0x20) = vu0_scale_f(*(vu0_q *)(scratch + 0x20), (speed * 0.0200000014f));
    start_color = color_swap_channels(0x4F007FFF, 0);
    end_color = color_swap_channels(0x1F00007F, 0);
    lifetime = rand_int(17, 29);
    *(s32 *)(scratch) = 0;
    particle_spawn_falling_spark(position, (scratch + 0x20), start_color, end_color, lifetime, 1, -1, -1, (scalar4 * 40000.0f));
}
