/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

extern s32 func_L01_004F3210(u8 *, u8 *);
extern s32 D_0021DDB8;

s32 func_L01_004EFC68(u8 *arg0) {
    union { vu0_q q; f32 x; } slot0;
    u8 *ptr1;
    u8 *ptr2;
    s32 value3;
    s32 value4;
    u8 *ptr5;
    vu0_q vec6;
    s32 value7;

    if (arg0 != 0) {
        goto block9;
    }
    return 0;
block9: ;
    ptr1 = *(u8 **)(arg0 + 0xAC);
    ptr2 = *(u8 **)(ptr1 + 0x4C);
    if (*(u8 *)(arg0 + 0x20) == 3) {
        return 1;
    }
    value3 = func_L01_004F3210(arg0, ptr1);
    if (value3 == 0) {
        value4 = *(s32 *)(ptr2 + 0x40);
        goto block21;
    }
    return 1;
block21: ;
    ptr5 = ((u8 *(*)(s32))value4)(*(s32 *)(arg0 + 0xB8));
    vec6 = *(vu0_q *)(ptr5);
    slot0.q = vu0_dot_xyz(vec6, vec6);
    if ((1.0000001e-06f < vec_x(slot0.q)) != 0) {
        return 1;
    }
    value7 = 0;
    for (; value7 < 2; ++value7) {
        if (*(s32 *)(((ptr1 + 0x50) + (value7 * 4))) >= 0) {
            return 1;
        }
    }
    return (D_0021DDB8 < (s32)((u32)(*(s32 *)(ptr1 + 0x48)) + (u32)(30)));
}
