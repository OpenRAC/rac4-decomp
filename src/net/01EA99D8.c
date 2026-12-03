/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern u32 D_001681B0[];

// Seeds the 624-word table at D_001681B0, then folds up to arg1 words of arg0 into it.
void func_01EA99D8(s32 *arg0, u32 arg1) {
    u32 *var_a3;
    s32 *var_a0;
    u32 var_a1;
    u32 var_a2;
    s32 var_t0;

    var_a1 = (arg1 >= 0x270U) ? 0x26FU : arg1;
    var_a0 = arg0;
    var_a3 = D_001681B0;
    var_a2 = -1;
    var_a3[625] = 0x26F;
    var_a3[0] = var_a2;
    var_a3 += 1;
    var_t0 = 0x270;
    do {
        if (var_a1 != 0) {
            var_a2 ^= *var_a0;
            var_a0 += 1;
            var_a1 -= 1;
        }
        var_a2 = (var_a2 >> 0x1B) | (var_a2 << 5);
        var_t0 -= 1;
        var_a2 *= 0x10DCD;
        *var_a3 = var_a2;
        var_a3 += 1;
    } while (var_t0 != 0);
}
