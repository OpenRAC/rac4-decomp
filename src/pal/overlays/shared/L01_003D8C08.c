/* cflags: -mvu0-use-vf0-vf3 */
#include "vu0.h"

extern u8 *D_L01_003660F8[];

u8 *func_L01_003D8C08(vu0_q point) {
    vu0_q ones;
    union { vu0_q q; f32 x; } norm;
    int remaining;
    u8 *item, *winner;
    u8 **cursor;
    vu0_q a, b, v;
    f32 distance;
    f32 best = 999999.0f;

    cursor = D_L01_003660F8;
    item = *cursor;
    winner = 0;
    ones = vu0_ones();
    remaining = 9;
    do {
        if (item) {
            a = *(vu0_q *)(item + 0xA0);
            b = point;
            v = vu0_sub_xyz(b, a);
            norm.q = vu0_reduce_xyz(vu0_square(v), ones);
            distance = vu0_read_x(norm.q);
            if (distance < best) {
                best = distance;
                winner = item;
            }
        }
        item = *++cursor;
    } while (--remaining >= 0);
    return winner;
}
