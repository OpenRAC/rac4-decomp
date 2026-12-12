/* cflags: -mvu0-use-vf0-vf3 */
#include "vu0.h"

extern u8 *D_003367B8[];

f32 func_00511E28(const vu0_q *point, u8 **out) {
    vu0_q ones;
    union { vu0_q q; f32 x; } norm;
    int remaining;
    u8 *item;
    u8 **cursor;
    vu0_q a, b, v;
    f32 distance;
    f32 best = 9999.0f;

    cursor = D_003367B8;
    item = *cursor;
    ones = vu0_ones();
    remaining = 9;
    do {
        if (item) {
            a = *(vu0_q *)(item + 0xA0);
            b = *point;
            v = vu0_sub_xyz(a, b);
            norm.q = vu0_reduce_xyz(vu0_square(v), ones);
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
