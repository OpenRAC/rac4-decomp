/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"

extern u8 *D_L05_00363038[];

f32 func_L05_0063C670(const vu0_q *point, u8 **out) {
    union { vu0_q q; f32 x; } squared;
    union { vu0_q q; f32 x; } norm;
    int remaining;
    u8 *item;
    u8 **cursor;
    vu0_q a, b, v;
    f32 distance;
    f32 best = 1e+10f;

    cursor = D_L05_00363038;
    item = *cursor;
    remaining = 9;
    do {
        if (item) {
            a = *(vu0_q *)(item + 0xA0);
            b = *point;
            v = vu0_sub_xyz(a, b);
            norm.q = vu0_sqrt_x(&squared.q, vu0_sum_xy(vu0_square(v)));
            distance = vu0_read_x(norm.q);
            if (distance < best) {
                best = distance;
                if (out) {
                    *out = item;
                }
            }
        }
        item = *++cursor;
    } while (--remaining >= 0);
    return best;
}
