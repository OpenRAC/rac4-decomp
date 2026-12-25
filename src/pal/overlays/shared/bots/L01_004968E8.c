/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/pal/game.h"
extern s32 func_L01_00496AB8(const u8 *);
extern s32 rand_below(s32);
extern vu0_q func_L01_00495378(u8 *);
extern f32 D_L01_003AA3B0[][2];
extern s32 func_00453CE8(s32 *);

/* Picks an attack, 0 to 2, at random among those whose distance range holds the target; when
   another check passes it picks only 1 or 2. */
s32 func_L01_004968E8(u8 *moby) {
    vu0_q vec[1];
    s32 choice;
    s32 mask, count, i;
    vu0_q delta;
    f32 dist;
    if (func_L01_00496AB8(moby))
        return rand_below(4) ? 1 : 2;
    mask = 0;
    count = 0;
    delta = func_L01_00495378(moby);
    delta = vu0_sub_xyz(*(vu0_q *)(moby + 0x10), delta);
    vec[0] = vu0_sum_xy(vu0_mul(delta, delta));
    dist = vec_x(vec[0]);
    for (i = 0; i < 3; i++) {
        f32 lo = D_L01_003AA3B0[i][0];
        if (lo * lo <= dist && dist <= D_L01_003AA3B0[i][1] * D_L01_003AA3B0[i][1]) {
            count++;
            mask |= 1 << i;
        }
    }
    choice = rand_below(count + 1);
    {
        s32 j, bit;
        for (j = 0; j < 3; j++) {
            bit = 1 << j;
            if ((mask & bit) && func_00453CE8(&choice))
                return j;
        }
    }
    return rand_below(3);
}
