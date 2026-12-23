/* cflags: -mvu0-use-vf0-vf3 */
#include "vu0.h"

extern void func_004EA8D0(s32, u8 *, s32, s32);
extern void func_004EA490(s32, u8 *, u8 *);
extern f32 D_L01_00220F70;

void func_L01_0040F338(u8 *arg0) {
    u8 *ptr0;
    u8 *ptr1;
    vu0_q vec2;
    vu0_q vec3;
    u8 *ptr4;
    vu0_q vec5;
    vu0_q vec6;
    s32 value7;
    s32 value8;
    u8 *ptr9;
    f32 scalar10;
    vu0_q vec11;
    f32 scalar12;
    vu0_q vec13;
    f32 scalar14;
    vu0_q vec15;
    vu0_q vec16;

    ptr0 = (arg0 + 0x10);
    ptr1 = *(u8 **)(arg0 + 0xAC);
    vec2 = *(vu0_q *)(arg0 + 0x10);
    vec3 = *(vu0_q *)(ptr1 + 0x40);
    ptr4 = (ptr1 + 0x40);
    *(vu0_q *)(ptr1 + 0x60) = vec2;
    vec5 = *(vu0_q *)(arg0 + 0x10);
    vec6 = vu0_add_xyz(vec5, vec3);
    *(vu0_q *)(arg0 + 0x10) = vec6;
    value7 = *(s32 *)(ptr1 + 0xA0);
    func_004EA8D0(value7, ptr4, 0, 0);
    value8 = *(s32 *)(ptr1 + 0x90);
    ptr9 = (ptr1 + 0x80);
    func_004EA490(value8, ptr0, ptr9);
    scalar10 = D_L01_00220F70;
    vec11 = *(vu0_q *)(ptr1 + 0x80);
    scalar12 = (scalar10 * 0.00027777778f);
    vec13 = *(vu0_q *)(ptr1 + 0x40);
    scalar14 = -(scalar12);
    vec15 = vu0_scale_f(vec11, scalar14);
    vec16 = vu0_add_xyz(vec13, vec15);
    *(vu0_q *)(ptr1 + 0x80) = vec15;
    *(vu0_q *)(ptr1 + 0x40) = vec16;
}
