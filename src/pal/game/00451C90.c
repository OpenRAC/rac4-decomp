/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf4 -fno-schedule-insns */
#include "vu0.h"

void func_00451C90(s32 arg0, u8 *arg1, s32 arg2) {
    s32 value0;
    u8 value1;
    vu0_q vec2;
    u8 *ptr3;
    s32 value4;
    vu0_q vec5;
    s32 value6;
    vu0_q vec7;
    vu0_q vec8;
    vu0_q vec9;
    u8 *ptr10;
    u8 *ptr11;
    s32 value12;

    if (arg2 == 0) {
        value1 = *(u8 *)(arg1 + 0xA);
        value0 = value1;
        goto block2;
    }
    value0 = arg2;
block2: ;
    if (value0 <= 0) {
        goto block21;
    }
    vec2 = vu0_scalar(0x3FB504F3);
    ptr3 = arg1;
    value4 = value0;
    for (;;) {
        vec5 = *(vu0_q *)(ptr3 + 0x30);
        value6 = (value4 + -1);
        vec7 = *(vu0_q *)(ptr3 + 0x20);
        vec8 = vu0_scale(vec5, vec2);
        vec9 = vu0_rotate_quat(vec7, vec8);
        *(vu0_q *)(ptr3 + 0x20) = vec9;
        ptr10 = (ptr3 + 0x40);
        if (value6 == 0) break;
        ptr11 = ptr10;
        value12 = value6;
        ptr3 = ptr11;
        value4 = value12;
    }
block21: ;
}
