/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern f32 rand_range_pal(f32, f32);
extern u8 *func_L00_0061AB40(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Spawns one particle at a random heading around a point, drifting upward. */
void spark_spawn_rising(vu0_q center, f32 radius) {
    s32 vf15;
    f32 pair[2];
    vu0_q ring_position;
    vu0_q velocity;
    f32 angle;

    rand_range_pal(0.1f, 0.2f);
    radius *= 0.8f;
    angle = rand_range_pal(0.0f, 6.2831855f);
    vu0_sin_cos(angle, pair, vf15);
    ring_position = vu0_set_xyz(ring_position, vu0_join(vu0_quad_floats(pair[1] * radius, pair[0] * radius), vu0_pair_const(0, 0)));
    ring_position = vu0_add_xyz(ring_position, center);
    velocity = vu0_set_x(velocity, vu0_const_x(0));
    velocity = vu0_set_y(velocity, vu0_const_x(0));
    velocity = vu0_set_z(velocity, vu0_const_x(0x3DCCCCCD));
    func_L00_0061AB40(&ring_position, &velocity, 0x11, 0x50FFFF, 1, 0, 0x40, 2, 21000.0f, 42000.0f, -0.008f);
}
