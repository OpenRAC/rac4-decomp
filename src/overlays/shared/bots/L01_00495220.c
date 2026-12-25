/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

extern vu0_q func_L01_00495378(u8 *);
extern f32 D_L01_003AA3B0[][2];

/* Test the squared XY distance against the selected inclusive range. */
s32 func_L01_00495220(u8 *self, s32 index) {
    vu0_q distance[1];
    vu0_q point = func_L01_00495378(self);
    vu0_q delta = vu0_sub_xyz(*(vu0_q *)(self + 0x10), point);
    f32 distSquared, lo, hi;
    s32 result = 0;

    distance[0] = vu0_sum_xy(vu0_square(delta));
    distSquared = vu0_read_x(distance[0]);
    lo = D_L01_003AA3B0[index][0];
    if (lo * lo <= distSquared) {
        hi = D_L01_003AA3B0[index][1];
        if (distSquared <= hi * hi)
            result = 1;
    }
    return result;
}
