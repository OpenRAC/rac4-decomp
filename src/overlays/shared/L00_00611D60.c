/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"

extern void func_00490AC8(u8 *);

void func_L00_00611D60(u8 *arg0) {
    vu0_q vec0;
    f32 scalar1;
    vu0_q vec2;
    vu0_q vec3;
    f32 scalar4;
    vu0_q vec5;
    u8 value6;
    vu0_q vec7;
    s32 value8;
    s32 value9;
    s32 value10;
    s32 value11;
    s32 value12;
    s32 value13;

    vec0 = vu0_scalar(0x3F79999A);
    scalar1 = *(f32 *)(arg0 + 0xC);
    vec2 = *(vu0_q *)(arg0 + 0x20);
    vec3 = vu0_scale_xyz(vec2, vec0);
    scalar4 = (scalar1 + 6300.0f);
    vec5 = *(vu0_q *)(arg0 + 0x10);
    value6 = *(u8 *)(arg0 + 0x4);
    vec7 = vu0_add_xyz(vec5, vec3);
    *(vu0_q *)(arg0 + 0x10) = vec7;
    value8 = (value6 + -4);
    *(f32 *)(arg0 + 0xC) = scalar4;
    *(vu0_q *)(arg0 + 0x20) = vec3;
    if (value8 <= 0) {
        func_00490AC8(arg0);
    } else {
        value9 = (value8 << 8);
        value10 = (value9 | 0x60000000);
        value11 = (value8 << 16);
        value12 = (value11 | value10);
        value13 = (value12 | value8);
        *(s32 *)(arg0 + 0x4) = value13;
    }
}
