/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

s32 D_L01_002213FC = 46;
s32 D_L01_00221400 = 25;
f32 D_L01_00221404 = -0.048000004f;
extern void func_00473078(vu0_q *, f32, f32);
extern f32 func_00472EB8(f32, f32);
extern s32 func_00472E70(s32, s32);
extern void func_00495548(vu0_q *, vu0_q *, s32);

/* Spawns a spark at a random offset from position that flies away from it and up. */
void func_L01_0042F9B0(vu0_q *position) {
    vu0_q start;
    vu0_q velocity;
    f32 speed;

    func_00473078(&start, 0.25f, 0.75f);
    start = vu0_add_xyz(start, *position);
    velocity = vu0_sub_xyz(start, *position);
    speed = func_00472EB8(2.0f, 3.0f) * 0.020000001f;
    velocity = vu0_scale_xyz(velocity, vu0_float_x(speed));
    velocity = vu0_add_z(velocity, vu0_load_x(D_L01_00221404));
    func_00495548(&start, &velocity, func_00472E70(D_L01_00221400, D_L01_002213FC));
}
