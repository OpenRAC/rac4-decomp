/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

extern void func_004E1F90(s32, s32, u8 *);
extern void func_0046C880(u8 *, s32, vu0_q *);
extern vu0_q func_L01_004954B8(u8 *);
extern f32 func_00473FE8(vu0_q, s32, s32, f32, f32);
extern void func_L01_00497290(u8 *, vu0_q, vu0_q, vu0_q, f32);


/* Aims along the second axis of the joint frame and spawns an effect at ground height. */
void func_L01_00495398(u8 *moby, s32 joint) {
    vu0_q m[4];
    vu0_q dir;
    u8 *vars = *(u8 **)(moby + 0xAC);

    func_004E1F90(0x11, 0, moby);
    func_0046C880(moby, joint, m);
    dir = vu0_resize_own_ones(&m[1], 0.5f);
    {
        vu0_q pos = func_L01_004954B8(moby);
        f32 z = func_00473FE8(pos, 0, 0, 0.5f, 32.0f);
        func_L01_00497290(moby, m[3], dir, vu0_set_z(pos, vu0_float_x(z)), (f32)vars[0x288]);
    }
}
