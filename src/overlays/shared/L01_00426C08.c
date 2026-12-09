#include "common.h"

typedef int u128 __attribute__((mode(TI)));
extern u8 *func_L00_005DD000(s32 arg0, s32 arg1);
extern void func_L00_005DD4A0(void *);
extern void func_L00_005F0A80(void *a0, s32 a1, u128 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, f32 f0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, s32 s0, s32 s1, s32 s2, s32 s3);

// Create an object with func_L00_005DD000, fill its fields, then call func_L00_005F0A80 and func_L00_005DD4A0 on it.
void func_L01_00426C08(u128 arg0, u128 arg1, f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3, f32 fparg4) {
    u8 *temp_v0;

    temp_v0 = func_L00_005DD000(0x1A53, 1);
    if (temp_v0 != NULL) {
        temp_v0[0x30] = 0xFF;
        *(u16 *)(temp_v0 + 0x32) = 0xFF;
        temp_v0[0x31] = 1;
        *(u128 *)(temp_v0 + 0x10) = arg0;
        temp_v0[0x20] = 0;
        func_L00_005F0A80(temp_v0, 0x1F, arg1, 0xFF, 0xB4, 0, 0, 0x23, fparg0, fparg1, fparg2, fparg3, fparg4, -1.0f, 1.0f, 1.0f, 0, 3, 0, 0xA);
        func_L00_005DD4A0(temp_v0);
    }
}
