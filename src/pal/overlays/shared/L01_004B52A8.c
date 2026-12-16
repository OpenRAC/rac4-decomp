/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"

extern vu0_q func_L01_004B53C8(u8 *);
extern s32 func_00472560(s32);

s32 func_L01_004B52A8(u8 *arg0) {
    union { vu0_q q; f32 x; } slot0;
    u8 value1;
    s32 value2;
    u8 *ptr3;
    u8 *ptr4;
    u8 value5;
    vu0_q vec6;
    vu0_q vec7;
    u8 value8;
    s32 value9;

    ptr3 = *(u8 **)(arg0 + 0xAC);
    ptr4 = *(u8 **)(ptr3 + 0x320);
    if (ptr4 == 0) {
        goto block13;
    }
    if (*(s16 *)(ptr4 + 0xBC) == 0x2038) {
        value5 = *(u8 *)(ptr3 + 0x685);
        value1 = value5;
        goto block30;
    }
block13: ;
    vec6 = func_L01_004B53C8(arg0);
    vec7 = vu0_sub_xyz(*(vu0_q *)(arg0 + 0x10), vec6);
    slot0.q = vu0_sum_xy(vu0_mul(vec7, vec7));
    if ((36.0f < vec_x(slot0.q)) == 0) {
        goto block39;
    }
    value8 = *(u8 *)(ptr3 + 0x685);
    value1 = value8;
block30: ;
    if (value1 && !func_00472560(3)) {
        return 2;
    }
    return 1;
block39: ;
    return 0;
}
