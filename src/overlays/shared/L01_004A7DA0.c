#include "common.h"

extern u8 *func_0047D4E8(u8 *);
extern s32 func_00472560(s32);
extern s32 func_L01_004A70D8(void *, s32, ...);
extern void func_0045D7B0(s32, s32, s32, u8 *, f32, f32, f32, f32);

extern s32 D_0021DDB8;
extern s32 D_0024AD20[];
extern s16 D_0024AD4C[];
extern s32 D_0021DE10;

void func_L01_004A7DA0(u8 *arg0, f32 arg1) {
    u8 *s0 = *(u8 **)(arg0 + 0xAC);
    u8 *s3 = func_0047D4E8(arg0);
    s32 a2;

    if (s0[0x688] != 0) {
        return;
    }
    if (arg0[0x20] == 0x18) {
        return;
    }
    if (arg0[0x69] == 5) {
        return;
    }
    if (D_0021DDB8 - *(s32 *)(s3 + 0x50) < 0x1C20) {
        return;
    }
    if (D_0024AD20[0] == 1) {
        return;
    }
    if (D_0024AD4C[0] > 0) {
        return;
    }
    if (func_00472560(8) != 0) {
        return;
    }

    a2 = -1;
    if (D_0021DE10 == 0xD && s0[0x679] == 1 && (s0[0x674] == 8 || arg0[0x20] == 0x12)) {
        a2 = 0x2896;
    } else if (s0[0x679] == 1) {
        if (arg1 < (f32)*(s32 *)(s0 + 0x54) * 0.1f) {
            a2 = (s16)func_L01_004A70D8(s0 + 0x697, 5, 0x2A6E, 0x2A6F, 0x2A70, 0x2A72, 0x2AB8);
        } else {
            a2 = (s16)func_L01_004A70D8(s0 + 0x697, 4, 0x2A76, 0x2A77, 0x2A81, 0x2A73);
        }
    } else if (s0[0x679] == 2) {
        if (arg1 < (f32)*(s32 *)(s0 + 0x54) * 0.1f) {
            a2 = (s16)func_L01_004A70D8(s0 + 0x697, 5, 0x2A71, 0x2A74, 0x2ABD, 0x2ABF, 0x2ABE);
        } else {
            a2 = (s16)func_L01_004A70D8(s0 + 0x697, 6, 0x2A7C, 0x2A7D, 0x2A7E, 0x2A7F, 0x2A80, 0x2A78);
        }
    }

    if (a2 >= 0) {
        *(s32 *)(s3 + 0x18) = D_0021DDB8;
        *(s32 *)(s0 + 0x6D4) = a2;
        *(s32 *)(s3 + 0x50) = D_0021DDB8;
        func_0045D7B0(a2, -1, 3, arg0, 1.0f, 1.0f, 0.0f, 64.0f);
    }
}
