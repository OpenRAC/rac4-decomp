/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern f32 rand_range_pal(f32, f32);
extern u8 *func_L00_0061AB40(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Spawns one particle at a random heading around a point, above it, drifting downward. velocity
   and position are read before they are set: only their w is left over. */
void spark_spawn_falling(vu0_q origin, f32 radius) {
    f32 sc[2];
    vu0_q velocity;
    vu0_q position;
    f32 angle;
    s32 vf15;

    rand_range_pal(0.1f, 0.2f);
    radius *= 0.8f;
    angle = rand_range_pal(0.0f, 6.2831855f);
    vu0_sin_cos(angle, sc, vf15);
    position = vu0_set_xyz(position, vu0_join(vu0_quad_floats(sc[1] * radius, sc[0] * radius), vu0_pair_const(0, 0)));
    velocity = vu0_set_x(velocity, vu0_const_x(0));
    position = vu0_add_xyz(position, origin);
    position = vu0_add_z(position, vu0_const_x(0x40566666));
    velocity = vu0_set_y(velocity, vu0_const_x(0));
    velocity = vu0_set_z(velocity, vu0_const_x(0xBDCCCCCD));
    func_L00_0061AB40(&position, &velocity, 0x11, 0x50FFFF, 1, 0, 0x40, 21000.0f, 42000.0f, 0.008f, 2);
}
