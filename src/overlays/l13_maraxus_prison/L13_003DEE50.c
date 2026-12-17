/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"

extern void func_00473A88(u8 *, u8, s32);

void func_L13_003DEE50(u8 *arg0) {
    union { vu0_q q; f32 x; } slot0;
    vu0_q vec2;
    u8 *ptr3;
    s16 value4;
    vu0_q vec5;
    vu0_q vec6;
    u8 value7;
    vu0_q vec8;
    vu0_q vec9;

    vec2 = *(vu0_q *)(arg0 + 0x10);
    ptr3 = *(u8 **)(arg0 + 0xAC);
    *(vu0_q *)(ptr3 + 0x20) = vec2;
    value4 = *(s16 *)(ptr3 + 0x46);
    vec5 = *(vu0_q *)(arg0 + 0xF0);
    *(s32 *)(ptr3 + 0x4C) = -1;
    *(vu0_q *)(ptr3 + 0x30) = vec5;
    if (value4 != 0) {
        vec6 = *(vu0_q *)(ptr3);
        value7 = *(u8 *)(arg0 + 0xBE);
        *(vu0_q *)(arg0 + 0x10) = vu0_add_xyz(vec2, vec6);
        vec8 = *(vu0_q *)(ptr3 + 0x10);
        vec9 = *(vu0_q *)(ptr3 + 0x30);
        slot0.q = vu0_add_xyz(vec9, vec8);
        *(u8 *)(arg0 + 0xBE) = (value7 | 4);
        *(vu0_q *)(arg0 + 0xF0) = slot0.q;
        func_00473A88(arg0, 2, -1);
    } else {
        func_00473A88(arg0, 4, -1);
    }
}
