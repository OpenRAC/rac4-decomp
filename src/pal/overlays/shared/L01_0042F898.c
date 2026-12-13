/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"

extern void func_00472798(u8 *, f32, f32);
extern f32 func_004725D8(f32, f32);
f32 D_L01_002213F4 = 0.699999988f;
extern s32 func_00476518(s32, s32);
extern s32 func_00472590(s32, s32);
extern void func_00492AC8(u8 *, u8 *, s32, s32, s32, s32, s32, s32, f32);

void func_L01_0042F898(u8 *arg0) {
    u8 scratch[0x30] __attribute__((aligned(16)));
    vu0_q vec1;
    vu0_q vec2;
    f32 scalar3;
    f32 scalar4;
    s32 value5;
    s32 value6;
    s32 value7;

    func_00472798((scratch + 0x10), 0.25f, 0.75f);
    vec1 = *(vu0_q *)(arg0);
    vec2 = vu0_add_xyz(*(vu0_q *)(scratch + 0x10), vec1);
    *(vu0_q *)(scratch + 0x10) = vec2;
    *(vu0_q *)(scratch + 0x20) = vu0_sub_xyz(vec2, vec1);
    scalar3 = func_004725D8(1.0f, 3.0f);
    scalar4 = D_L01_002213F4;
    *(vu0_q *)(scratch + 0x20) = vu0_scale_f(*(vu0_q *)(scratch + 0x20), (scalar3 * 0.0200000014f));
    value5 = func_00476518(0x4F007FFF, 0);
    value6 = func_00476518(0x1F00007F, 0);
    value7 = func_00472590(17, 29);
    *(s32 *)(scratch) = 0;
    func_00492AC8(arg0, (scratch + 0x20), value5, value6, value7, 1, -1, -1, (scalar4 * 40000.0f));
}
