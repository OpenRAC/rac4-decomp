/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"

extern s32 func_00472560(s32);

s32 func_L01_004B8D08(u8 *arg0) {
    union { vu0_q q; f32 x; } slot0;
    u8 value1;
    u8 value2;
    s32 value3;
    u8 *ptr4;
    u8 value5;
    u8 value6;
    u8 value7;
    u8 value8;
    s16 value9;
    s32 value10;
    f32 scalar11;
    u8 value12;
    u8 value13;
    vu0_q vec14;
    vu0_q vec15;
    vu0_q vec16;
    u8 value17;
    s32 value18;

    ptr4 = *(u8 **)(arg0 + 0xAC);
    value5 = *(u8 *)(ptr4 + 0x60D);
    if (value5 == 0) {
        value6 = *(u8 *)(ptr4 + 0x60C);
        value1 = value6;
        goto block21;
    }
    value7 = *(u8 *)(ptr4 + 0x60F);
    if (value7 == 0) {
        value8 = *(u8 *)(ptr4 + 0x60C);
        value1 = value8;
        goto block21;
    }
    value9 = *(s16 *)(ptr4 + 0x608);
    value10 = *(s32 *)(ptr4 + 0x284);
    scalar11 = *(f32 *)(ptr4 + 0x280);
    if ((scalar11 <= (f32)((value10 - value9))) != 0) {
        value3 = 3;
        goto block45;
    }
    value12 = *(u8 *)(ptr4 + 0x60C);
    value1 = value12;
block21: ;
    if (value1 != 0) {
        value13 = *(u8 *)(ptr4 + 0x610);
        value2 = value13;
        goto block38;
    }
    vec14 = *(vu0_q *)(ptr4 + 0x310);
    vec15 = *(vu0_q *)(ptr4 + 0x590);
    vec16 = vu0_sub_xyz(vec15, vec14);
    slot0.q = vu0_sum_xy(vu0_mul(vec16, vec16));
    if ((vec_x(slot0.q) < 36.0f) != 0) {
        value3 = 2;
        goto block45;
    }
    value17 = *(u8 *)(ptr4 + 0x610);
    value2 = value17;
block38: ;
    if (value2 == 0 || func_00472560(2) != 0) {
        value3 = 1;
        goto block45;
    }
    value3 = 0;
block45: ;
    return value3;
}
