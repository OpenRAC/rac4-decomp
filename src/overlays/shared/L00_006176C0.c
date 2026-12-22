/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "ee_color.h"

extern s32 func_00453508(u8 *);
extern s32 func_00490AC8(u8 *);

s32 func_L00_006176C0(u8 *arg0) {
    s32 value0;
    u8 *ptr1;
    u8 *ptr2;
    f32 scalar3;
    f32 scalar4;
    s16 value5;
    s32 value6;
    s32 value7;

    ptr1 = (arg0);
    ptr2 = (ptr1 + 0x20);
    *(vu0_q *)(ptr1 + 0x20) = vu0_sub_z(*(vu0_q *)(ptr1 + 0x20), vu0_scalar(0x3B449BA6));
    scalar3 = *(f32 *)(ptr2 + 0x14);
    scalar4 = (*(f32 *)(ptr2 + 0x10) + 0.00100000005f);
    *(f32 *)(ptr2 + 0x10) = scalar4;
    value5 = *(s16 *)(ptr1 + 0xA);
    *(vu0_q *)(ptr1 + 0x10) = vu0_add_xyz(*(vu0_q *)(ptr1 + 0x10), *(vu0_q *)(ptr1 + 0x20));
    *(f32 *)(ptr1 + 0xC) = ((scalar3 * scalar4) * 210000.0f);
    *(s32 *)(ptr1 + 0x4) = (ee_alpha(value5) | ee_rgb(0xD2, 0xD2, 0xFF));
    *(u8 *)(ptr1 + 0x8) = (*(u8 *)(ptr1 + 0x8) + *(u8 *)(ptr2 + 0x18));
    arg0 += 10;
    value6 = func_00453508(arg0);
    value0 = value6;
    if (value6 != 0) {
        value7 = func_00490AC8(ptr1);
        value0 = value7;
    }
    return value0;
}
