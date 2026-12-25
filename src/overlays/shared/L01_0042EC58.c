/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

s32 D_0022134C = 0;
s32 D_00221350 = 0;
f32 D_00221354 = 0;
extern void func_00472798(vu0_q *, f32, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern void func_00494990(vu0_q *, vu0_q *, s32);

/* Spawns a spark at a random offset from position that flies away from it and up. */
void func_L01_0042EC58(vu0_q *position) {
    vu0_q start;
    vu0_q velocity;
    f32 speed;

    func_00472798(&start, 0.25f, 0.75f);
    start = vu0_add_xyz(start, *position);
    velocity = vu0_sub_xyz(start, *position);
    speed = rand_range(2.0f, 3.0f) * 0.016666668f;
    velocity = vu0_scale_xyz(velocity, vu0_float_x(speed));
    velocity = vu0_add_z(velocity, vu0_load_x(D_00221354));
    func_00494990(&start, &velocity, rand_int(D_00221350, D_0022134C));
}
