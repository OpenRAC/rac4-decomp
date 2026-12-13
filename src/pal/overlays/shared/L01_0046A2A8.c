/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"

extern s32 func_L01_00474AC8(u8 *, vu0_q, s32, f32);

s32 func_L01_0046A2A8(u8 *arg0) {
    s32 value0;

    value0 = func_L01_00474AC8(arg0, vu0_add_xyz(*(vu0_q *)(arg0 + 0x10), vu0_scale_xyz(*(vu0_q *)(arg0 + 0xC0), vu0_scalar(0x3F800000))), *(u8 *)(*(u8 **)(arg0 + 0xAC) + 0x28B), *(f32 *)(arg0 + 0xF8));
    return value0;
}
