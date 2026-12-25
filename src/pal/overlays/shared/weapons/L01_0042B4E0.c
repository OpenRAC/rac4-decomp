/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

s32 D_L01_002212E8 = 0x40;
s32 D_L01_002212EC = 0x40;
s32 D_L01_002212F0 = 0x40;
s32 D_L01_002212F4 = 0xFF;
s32 D_L01_002212F8 = 0x1E;
s32 D_L01_002212FC = 0x5A;
s32 D_L01_00221300 = 0x96;
f32 D_L01_00221304 = 3.0f;
s32 D_L01_00221308 = 1;
s32 D_L01_0022130C = 0;
f32 D_L01_00221310 = -1.0f;
f32 D_L01_00221314 = 1.0f;
f32 D_L01_00221318 = -1.0f;
f32 D_L01_0022131C = 1.0f;
extern f32 func_00472EB8(f32, f32);
extern u8 *particle_spawn_smoke_puff(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32);

/* Throws sparks from a point in random directions, all at one speed. */
void func_L01_0042B4E0__pal(vu0_q *position) {
    s32 i;

    for (i = 0; i < D_L01_00221308; i++) {
        vu0_q velocity;
        f32 x = func_00472EB8(D_L01_00221310, D_L01_00221314);
        f32 y = func_00472EB8(D_L01_00221310, D_L01_00221314);
        f32 z = func_00472EB8(D_L01_00221318, D_L01_0022131C);

        velocity = vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
        velocity = vu0_resize_copy(velocity, D_L01_00221304 * 0.020000001f);
        particle_spawn_smoke_puff(position, &velocity,
                      (D_L01_002212F4 << 24) | (D_L01_002212F0 << 16) | (D_L01_002212EC << 8) | D_L01_002212E8,
                      (D_L01_002212F0 << 16) | (D_L01_002212EC << 8) | D_L01_002212E8,
                      D_L01_002212F8, D_L01_002212FC, D_L01_00221300, D_L01_0022130C);
    }
}
