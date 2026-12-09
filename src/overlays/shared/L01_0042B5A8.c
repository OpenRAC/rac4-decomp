/* cflags: -mno-split-addresses */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));
extern void func_L00_005E8188(s32, u128, s32, s32, f32, f32, s32, s32, f32);
extern u8 *func_L00_00700690(s32, s32);
extern s32 func_L00_007020F0(s32, s32, s32);
extern s32 func_L00_00702148(s32, s32);
extern f32 D_00220990[4];

// Build the flag word from five checks on the object's state, then call func_L00_005E8188 with a scaled value.
void func_L01_0042B5A8(u8 *arg0, u128 arg1, f32 fparg0) {
    u8 *temp_s0;
    s32 var_s1;
    s32 temp_v0;
    u8 temp_s0_2;

    temp_s0 = *(u8 **)(arg0 + 0xAC);
    var_s1 = 0x800;
    if ((func_L00_00702148(*(s32 *)(*(u8 **)(temp_s0 + 0xB0) + 0x26E4), 9) ^ 3) == 0) {
        var_s1 = 0x800800;
    }
    var_s1 = ((func_L00_00702148(*(s32 *)(*(u8 **)(temp_s0 + 0xB0) + 0x26E4), 9) ^ 7) == 0) ? (var_s1 | 0x80) : var_s1;
    var_s1 = ((func_L00_00702148(*(s32 *)(*(u8 **)(temp_s0 + 0xB0) + 0x26E4), 9) ^ 8) == 0) ? (var_s1 | 0x40) : var_s1;
    var_s1 = ((func_L00_00702148(*(s32 *)(*(u8 **)(temp_s0 + 0xB0) + 0x26E4), 9) ^ 6) == 0) ? (var_s1 | 0x100) : var_s1;
    var_s1 = ((func_L00_00702148(*(s32 *)(*(u8 **)(temp_s0 + 0xB0) + 0x26E4), 9) ^ 5) == 0) ? (var_s1 | 0x400) : var_s1;
    temp_s0_2 = func_L00_00700690(9, 0)[0x2F];
    temp_v0 = func_L00_007020F0(*(s32 *)(*(u8 **)(temp_s0 + 0xB0) + 0x26E4), 9, 4);
    if (temp_v0 > 0) {
        var_s1 |= 0x20;
        temp_s0_2 = temp_s0_2 + temp_v0;
    }
    func_L00_005E8188((s32)arg0, arg1, var_s1, 1, 0.3f, fparg0, temp_s0_2, 0,
                      (((f32)temp_v0 * D_00220990[0]) + 1.0f) * 0.5f);
}
