/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"

extern f32 D_L01_002218EC;
extern void func_004EA168(u8 *, u8 *, f32);
extern s32 func_00441088(u8 *, u8 *, s32, u8 *, s32);

void func_L01_0046F698(u8 *arg0) {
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
    func_004EA168(ptr1, ptr3, ((D_L01_002218EC * 0.00027777778f) * 0.100000001f));
    value4 = func_00441088(scratch, ptr1, 0x1000, arg0, 0);
    if (value4 != 0) {
        *(u8 *)(arg0 + 0x20) = 8;
    }
}
