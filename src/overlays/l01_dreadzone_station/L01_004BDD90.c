/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

extern u8 *D_L01_003660F8[];

/* Returns the length of a vector in x and y. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

/* Returns the nearest of the ten listed objects to the owner's target point, or null. */
u8 *func_L01_004BDD90(u8 *owner) {
    u8 *state = *(u8 **)(owner + 0xAC);
    u8 *item;
    u8 *nearest = 0;
    f32 best = 999999.875f;
    s32 i;

    for (i = 0, item = D_L01_003660F8[0]; i < 10; item = D_L01_003660F8[++i]) {
        if (item) {
            vu0_q position = *(vu0_q *)(item + 0xA0);
            f32 distance = length_xy(vu0_sub_xyz(*(vu0_q *)(state + 0x3B0), position));

            if (distance < best) {
                nearest = item;
                best = distance;
            }
        }
    }
    return nearest;
}
