/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

extern f32 func_004725D8(f32, f32);
extern u8 *func_L00_00617B48(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Spawns a small explosion at a point, drifting in a random direction. offset and velocity are read before they are set, as
 * on the disc: only their w is left. */
void func_L01_003DA480(vu0_q position, f32 scale) {
    s32 vf15;
    f32 pair[2];
    vu0_q offset;
    vu0_q velocity;
    f32 angle;

    func_004725D8(0.1f, 0.2f);
    scale *= 0.8f;
    angle = func_004725D8(0.0f, 6.2831855f);
    vu0_sin_cos(angle, pair, vf15);
    offset = vu0_set_xyz(offset, vu0_join(vu0_quad_floats(pair[1] * scale, pair[0] * scale), vu0_pair_const(0, 0)));
    offset = vu0_add_xyz(offset, position);
    velocity = vu0_set_x(velocity, vu0_const_x(0));
    velocity = vu0_set_y(velocity, vu0_const_x(0));
    velocity = vu0_set_z(velocity, vu0_const_x(0x3DCCCCCD));
    func_L00_00617B48(&offset, &velocity, 0x14, 0x50FFFF, 1, 0, 0x40, 2, 21000.0f, 42000.0f, -0.0055555557f);
}
