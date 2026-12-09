#include "common.h"

typedef int u128 __attribute__((mode(TI)));
extern u8 *func_L00_005DD000(s32 arg0, s32 arg1);
extern void func_L00_005E4118(void *);
extern f32 func_L00_005E6118(f32, f32);
extern void func_L01_0050C1F0(void *arg0, s32 arg1);

// Allocates a 0xA0-byte object, fills it from the arguments and the float pair, and returns it (NULL on failure).
void *func_L01_0050C020(s32 arg0, u128 *arg1, u128 *arg2, s32 arg3, s32 arg4, f32 fparg0, f32 fparg1) {
    u8 *temp_v0;
    u8 *temp_v0_2;
    u8 *temp_s1;
    u8 *temp_a1;
    u128 temp_q;
    u128 temp_q2;
    f32 temp_f0;
    f32 temp_f21;
    f32 temp_f22;
    f32 temp_f23;

    temp_v0 = func_L00_005DD000(0x2683, 0xA0);
    if (temp_v0 != NULL) {
        temp_q = *arg1;
        *(s32 *)(temp_v0 + 0xB8) = arg0;
        *(u128 *)(temp_v0 + 0x10) = temp_q;
        temp_v0[0x30] = 0xFF;
        *(u16 *)(temp_v0 + 0x32) = 0x40;
        temp_v0[0x31] = 1;
        temp_s1 = *(u8 **)(temp_v0 + 0xAC);
        temp_f22 = func_L00_005E6118(-3.1415927f, 3.1415927f);
        temp_f21 = func_L00_005E6118(-3.1415927f, 3.1415927f);
        temp_f0 = func_L00_005E6118(-3.1415927f, 3.1415927f);
        *(f32 *)(temp_v0 + 0xF0) = temp_f22;
        temp_v0_2 = temp_v0 + 0xF0;
        *(f32 *)(temp_v0_2 + 8) = temp_f0;
        *(f32 *)(temp_v0_2 + 4) = temp_f21;
        temp_f23 = *(f32 *)(*(u8 **)(temp_v0 + 0x24) + 0x24) * 0.9f;
        *(u16 *)(temp_v0 + 0x34) |= 0x20;
        *(f32 *)(temp_v0 + 0x70) = temp_f23;
        func_L00_005E4118(temp_v0);
        func_L01_0050C1F0(temp_v0, 0);
        temp_q2 = *arg2;
        *(s32 *)(temp_s1 + 0x70) = arg3 ^ 1;
        *(u128 *)(temp_s1 + 0x60) = temp_q2;
        if (fparg0 <= 0.0f) {
            *(f32 *)(temp_s1 + 0x74) = 0.0033333334f;
        } else {
            *(f32 *)(temp_s1 + 0x74) = fparg0;
        }
        temp_a1 = temp_s1 + 0x50;
        *(s32 *)(temp_s1 + 0x78) = 0x96;
        *(u8 **)(temp_s1 + 0x34) = temp_a1;
        *(s32 *)(temp_s1 + 0x7C) = arg0;
        *(u32 *)(temp_a1 + 4) = 0xFF4080FF;
        *(s32 *)(*(u8 **)(temp_s1 + 0x34) + 8) = -0x7FC0;
        *(s32 *)(temp_s1 + 0x90) = arg4;
        *(f32 *)(temp_s1 + 0x8C) = fparg1;
        *(s32 *)(temp_s1 + 0x80) = 0;
        *(s32 *)(temp_s1 + 0x88) = 0;
        *(s32 *)(temp_s1 + 0x98) = 0;
    }
    return temp_v0;
}
