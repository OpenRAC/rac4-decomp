/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

s32 D_00221238 = 0x40;
s32 D_0022123C = 0x40;
s32 D_00221240 = 0x40;
s32 D_00221244 = 0xFF;
s32 D_00221248 = 0x1E;
s32 D_0022124C = 0x5A;
s32 D_00221250 = 0x96;
f32 D_00221254 = 3.0f;
s32 D_00221258 = 1;
s32 D_0022125C = 0;
f32 D_00221260 = -1.0f;
f32 D_00221264 = 1.0f;
f32 D_00221268 = -1.0f;
f32 D_0022126C = 1.0f;
extern f32 rand_range(f32, f32);
extern u8 *particle_spawn_smoke_puff(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32);

/* Throws sparks from a point in random directions, all at one speed. */
void func_L01_0042A860(vu0_q *position) {
    s32 i;

    for (i = 0; i < D_00221258; i++) {
        vu0_q velocity;
        f32 x = rand_range(D_00221260, D_00221264);
        f32 y = rand_range(D_00221260, D_00221264);
        f32 z = rand_range(D_00221268, D_0022126C);

        velocity = vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
        velocity = vu0_resize_copy(velocity, D_00221254 * 0.016666668f);
        particle_spawn_smoke_puff(position, &velocity,
                      (D_00221244 << 24) | (D_00221240 << 16) | (D_0022123C << 8) | D_00221238,
                      (D_00221240 << 16) | (D_0022123C << 8) | D_00221238,
                      D_00221248, D_0022124C, D_00221250, D_0022125C);
    }
}
