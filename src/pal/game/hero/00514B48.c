/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 -fno-schedule-insns */
#include "vu0.h"

extern void func_00514820(s32, vu0_q, f32, f32, f32);

/* Rotates the hero by three angles about a point 0.6 above his position. */
void func_00514B48(s32 hero, f32 angle_x, f32 angle_y, f32 angle_z) {
    func_00514820(hero, vu0_set_z(vu0_zero(), vu0_scalar(0x3F19999A)), angle_x, angle_y, angle_z);
}
