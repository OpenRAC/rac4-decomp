#include "common.h"

#include "vu0.h"
typedef int u128 __attribute__((mode(TI)));
extern s32 *func_L01_0068EC48(u8 *arg0);
extern s32 func_L00_007020F0(s32, s32, s32);
extern void *func_L00_005EEF50(u128, u128, f32, f32, f32, void *, s32, s32, s32, f32, f32, s32, s32 *, s32, s32, s32, s32);
extern u8 D_003B1D10[];

/* Builds a parameter block from a template, computes an angle from the object's 0x26E4 value and stores the call result at +0x44. */
void func_L01_0040AB18(u8 *arg0, u8 *arg1, u128 arg2) {
    u8 sp20[0x18];
    u8 sp40[0x10];
    u8 *s4;
    s32 *s2;
    f32 temp_f0;

    s4 = *(u8 **)(arg0 + 0xAC);
    __builtin_memcpy(sp20, D_003B1D10, 0x18);
    s2 = func_L01_0068EC48(arg1);
    temp_f0 = (f32)func_L00_007020F0(*(s32 *)(arg1 + 0x26E4), 7, 3);
    *(s32 *)(s4 + 0x44) = (s32)func_L00_005EEF50(arg2, *(u128 *)(arg1 + 0x5C0), ((temp_f0 * 0.01f) + 0.125f) * 3.1415927f, 0.78539819f, temp_f0 + 14.0f, sp40, 0, 0, (s32)s2, 0.0f, 0.0f, 0, (s32 *)sp20, 1, *(s16 *)(arg1 + 0x2F8), 0, 0);
}
