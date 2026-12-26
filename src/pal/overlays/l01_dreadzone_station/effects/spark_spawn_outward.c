/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern f32 rand_range_pal(f32, f32);
extern u8 *func_L00_0061AB40(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Throws one spark out from a point, at a random heading. speed and place are read before they are set, as on the
   disc: only their w is left over. */
void spark_spawn_outward(vu0_q origin, f32 size) {
    f32 sc[2];
    vu0_q speed;
    vu0_q place;
    f32 angle;
    s32 vf15;

    rand_range_pal(0.1f, 0.2f);
    size *= 0.8f;
    angle = rand_range_pal(0.0f, 6.2831855f);
    vu0_sin_cos(angle, sc, vf15);
    place = vu0_set_xyz(place, vu0_join(vu0_quad_floats(sc[1] * size, sc[0] * size), vu0_pair_const(0, 0)));
    speed = vu0_set_x(speed, vu0_const_x(0));
    place = vu0_add_xyz(place, origin);
    place = vu0_add_z(place, vu0_const_x(0x40566666));
    speed = vu0_set_y(speed, vu0_const_x(0));
    speed = vu0_set_z(speed, vu0_const_x(0xBDCCCCCD));
    func_L00_0061AB40(&place, &speed, 0x11, 0x50FFFF, 1, 0, 0x40, 21000.0f, 42000.0f, 0.008f, 2);
}
