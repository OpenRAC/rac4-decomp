#include "common.h"

extern s32 func_004534D0(u8 *);
extern void func_L01_005ABDE8(u8 *, f32, f32, f32);

s32 func_L01_003D6EA0(u8 *arg0, s32 arg1) {
    u8 *s1 = *(u8 **)(arg0 + 0xAC);

    switch (arg1) {
    case 0:
        *(s32 *)(arg0 + 0x98) = 0;
        *(s32 *)(s1 + 0x4C4) = 5;
        *(s32 *)(s1 + 0x1E4) = 1;
        *(u8 *)(s1 + 0x2B1) = 0;
        *(s32 *)(s1 + 0xF0) |= 0x80;
        break;
    case 1:
        if (func_004534D0(s1 + 0x4C4) != 0) {
            *(s32 *)(arg0 + 0x98) = *(s32 *)(*(u8 **)(arg0 + 0x24) + 0x10);
        }
        if (*(f32 *)(arg0 + 0x70) < *(f32 *)(*(u8 **)(arg0 + 0x24) + 0x24)) {
            *(f32 *)(arg0 + 0x70) += 0.005f;
        } else {
            *(f32 *)(arg0 + 0x70) = *(f32 *)(*(u8 **)(arg0 + 0x24) + 0x24);
        }
        if (*(u8 *)(s1 + 0x123) == 6) {
            func_L01_005ABDE8(arg0, 0.0f, 1.0f, 2.0f);
        } else {
            func_L01_005ABDE8(arg0, 0.0f, 13.0f, 24.0f);
        }
        break;
    case 4:
    {
        u8 *v1 = *(u8 **)(arg0 + 0x24);
        *(s32 *)(arg0 + 0x98) = *(s32 *)(v1 + 0x10);
        *(f32 *)(arg0 + 0x70) = *(f32 *)(v1 + 0x24);
        *(u8 *)(s1 + 0x2B1) = 1;
        *(s32 *)(s1 + 0xF4) |= 0x800;
        *(f32 *)(s1 + 0x1F4) = 1.0f;
        *(s32 *)(s1 + 0xF0) &= ~0x80;
        *(s32 *)(s1 + 0x13C) = 0;
        break;
    }
    }
    return 1;
}
