/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf5 */
#include "vu0.h"
#include "names/pal/game.h"

/* Returns whether segment arg0-arg1 crosses segment arg2-arg3 in the XY plane, writing the
   parameter along the first to t_out. */
s32 segment_intersect_2d(vu0_q arg0, vu0_q arg1, vu0_q arg2, vu0_q arg3, u8 *t_out) {
    u8 scratch[0x30] __attribute__((aligned(16)));
    s32 value1;
    s32 value2;
    s32 value3;
    s32 value4;
    s32 value5;
    f32 scalar6;
    f32 scalar7;
    f32 scalar8;
    f32 scalar9;
    f32 scalar10;
    f32 scalar11;
    f32 scalar12;
    f32 scalar13;
    f32 scalar14;
    f32 scalar15;

    *(vu0_q *)(scratch) = vu0_sub_xyz(arg1, arg0);
    *(vu0_q *)(scratch + 0x10) = vu0_sub_xyz(arg2, arg3);
    *(vu0_q *)(scratch + 0x20) = vu0_sub_xyz(arg0, arg2);
    scalar6 = *(f32 *)(scratch + 0x4);
    scalar7 = *(f32 *)(scratch + 0x10);
    scalar8 = *(f32 *)(scratch);
    scalar9 = *(f32 *)(scratch + 0x14);
    scalar10 = ((scalar6 * scalar7) - (scalar8 * scalar9));
    if ((__builtin_fabsf(scalar10) < 9.99999975e-05f) == 0) {
        scalar11 = *(f32 *)(scratch + 0x20);
        scalar12 = *(f32 *)(scratch + 0x24);
        scalar13 = (1.0f / scalar10);
        scalar14 = scalar9 * scalar11 - scalar7 * scalar12;
        scalar15 = scalar8 * scalar12 - scalar6 * scalar11;
        scalar14 *= scalar13;
        *(f32 *)(t_out) = scalar14;
        scalar15 *= scalar13;
        if ((scalar14 <= 0.0f) == 0) {
            if ((1.0f <= scalar14) == 0) {
                if ((scalar15 <= 0.0f) == 0) {
                    if ((1.0f <= scalar15) == 0) {
                        value1 = 1;
                    } else {
                        value1 = 0;
                    }
                    value2 = value1;
                } else {
                    value2 = 0;
                }
                value3 = value2;
            } else {
                value3 = 0;
            }
            value4 = value3;
        } else {
            value4 = 0;
        }
        value5 = value4;
    } else {
        value5 = 0;
    }
    return value5;
}
