#include "common.h"

extern f32 func_L00_005E6118(f32, f32);
extern u8 D_396BD0[];

// Returns at once if (arg1, arg2) is already in the object's +0x264 list; otherwise takes the
// first free entry of D_396BD0, links it at the head and sets its two floats.
void func_L05_00492038(u8 *arg0, s32 arg1, s32 arg2) {
    u8 *temp_a0;
    u8 *var_v1;
    u8 *var_s0;
    s32 var_v1_2;

    temp_a0 = *(u8 **)(arg0 + 0xAC);
    var_v1 = *(u8 **)(temp_a0 + 0x264);
    if (var_v1 != 0) {
        while (var_v1 != 0) {
            if (*(s32 *)(var_v1 + 4) == arg1 && *(s32 *)var_v1 == arg2) {
                return;
            }
            var_v1 = *(u8 **)(var_v1 + 8);
        }
    }
    var_s0 = D_396BD0;
    var_v1_2 = 0;
    for (;;) {
        var_v1_2 += 1;
        if (*(s32 *)var_s0 == 0) {
            *(u8 **)(var_s0 + 8) = *(u8 **)(temp_a0 + 0x264);
            *(u8 **)(temp_a0 + 0x264) = var_s0;
            *(s32 *)var_s0 = arg1;
            *(s32 *)(var_s0 + 4) = arg2;
            *(s32 *)(var_s0 + 0xC) = 0;
            *(f32 *)(var_s0 + 0x10) = func_L00_005E6118(0.0f, 1.0f);
            *(f32 *)(var_s0 + 0x14) = func_L00_005E6118(0.0f, 1.0f);
            break;
        }
        var_s0 += 0x20;
        if (var_v1_2 >= 0x64) {
            break;
        }
    }
}
