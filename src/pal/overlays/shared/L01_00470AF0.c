/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"

extern f32 D_L01_0022199C;
extern void func_004EB098(u8 *, u8 *, f32);
extern s32 func_004416B0(u8 *, u8 *, s32, u8 *, s32);

void func_L01_00470AF0(u8 *arg0) {
    u8 scratch[0x10] __attribute__((aligned(16)));
    u8 *ptr1;
    vu0_q vec2;
    u8 *ptr3;
    s32 value4;

    ptr1 = (arg0 + 0x10);
    vec2 = *(vu0_q *)(arg0 + 0x10);
    ptr3 = *(u8 **)(arg0 + 0xAC);
    *(vu0_q *)(scratch) = vec2;
    *(vu0_q *)(arg0 + 0x10) = vu0_add_xyz(vec2, *(vu0_q *)(ptr3));
    func_004EB098(ptr1, ptr3, ((D_L01_0022199C * 0.000400000019f) * 0.100000001f));
    value4 = func_004416B0(scratch, ptr1, 0x1000, arg0, 0);
    if (value4 != 0) {
        *(u8 *)(arg0 + 0x20) = 8;
    }
}
