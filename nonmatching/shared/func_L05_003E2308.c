/* Not matching yet: SIZE ours 276 / disc 288 (tools/try_func.py func_L05_003E2308 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

extern u8 *D_00222BA0[];
extern void func_0046BDD0(void *);
extern f32 func_004539F0(f32, f32);
extern f32 func_00453B58(f32, f32);
extern void func_00473A88(void *, s32, s32);

// aims a cuboid-bound object at its cuboid and switches it to state 1, or destroys it if unbound
void func_L05_003E2308(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0xAC);
    u8 *cuboid;
    vu0_q v0, v1, d;
    vu0_q scratch[2];
    f32 dist;
    f32 half;

    if (*(s32 *)pvars == -1) {
        func_0046BDD0(moby);
    } else {
        *(s16 *)(pvars + 0xC) = -1;
        pvars[0xE] = 1;
        *(s32 *)(pvars + 4) = 0;
        half = 1.5707964f;
        cuboid = D_00222BA0[0] + *(s32 *)pvars * 0x80;
        *(s32 *)(moby + 0xF4) = 0;
        v1 = *(vu0_q *)(moby + 0x10);
        v0 = *(vu0_q *)(cuboid + 0x30);
        *(f32 *)(moby + 0xF8) = func_004539F0(vec_x(v0) - vec_x(v1), vec_y(v0) - vec_y(v1));
        d = vu0_sub_xyz(*(vu0_q *)(moby + 0x10), *(vu0_q *)(cuboid + 0x30));
        d = vu0_square(d);
        scratch[1] = vu0_sqrt_x(&scratch[0], vu0_sum_xy(d));
        dist = vu0_read_x(scratch[1]);
        *(f32 *)(pvars + 8) = func_00453B58(half, func_004539F0(dist, *(f32 *)(cuboid + 0x38) - *(f32 *)(moby + 0x18)));
        func_00473A88(moby, 1, -1);
    }
}
