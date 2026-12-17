/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"
extern s32 func_L01_004952C0(const u8 *);
extern s32 func_00472560(s32);
extern vu0_q func_L01_00495378(u8 *);
extern f32 D_L01_003AA3B0[][2];
extern s32 func_004534D0(s32 *);

s32 func_L01_004950F0(u8 *obj) {
    vu0_q vec[1];
    s32 pick;
    s32 mask, count, i;
    vu0_q delta;
    f32 dist;
    if (func_L01_004952C0(obj))
        return func_00472560(4) ? 1 : 2;
    mask = 0;
    count = 0;
    delta = func_L01_00495378(obj);
    delta = vu0_sub_xyz(*(vu0_q *)(obj + 0x10), delta);
    vec[0] = vu0_sum_xy(vu0_mul(delta, delta));
    dist = vec_x(vec[0]);
    for (i = 0; i < 3; i++) {
        f32 lo = D_L01_003AA3B0[i][0];
        if (lo * lo <= dist && dist <= D_L01_003AA3B0[i][1] * D_L01_003AA3B0[i][1]) {
            count++;
            mask |= 1 << i;
        }
    }
    pick = func_00472560(count + 1);
    {
        s32 j, bit;
        for (j = 0; j < 3; j++) {
            bit = 1 << j;
            if ((mask & bit) && func_004534D0(&pick))
                return j;
        }
    }
    return func_00472560(3);
}
