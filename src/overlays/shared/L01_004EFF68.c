#include "common.h"

extern f32 func_L00_005E9F38(f32 *, f32 *, f32, f32, f32, f32);

// If the value differs from f18, update the pair at f18/f20 and lower the f24 limit to f14 + f18.
s32 func_L01_004EFF68(f32 a, void *unused, u8 *s, f32 b, f32 c) {
    f32 sum;

    if (a == *(f32 *)(s + 0x18)) {
        return 0;
    }
    func_L00_005E9F38((f32 *)(s + 0x18), (f32 *)(s + 0x20), a, c, c, b);
    sum = *(f32 *)(s + 0x14) + *(f32 *)(s + 0x18);
    if (sum < *(f32 *)(s + 0x24)) {
        *(f32 *)(s + 0x24) = sum;
    }
    return 1;
}
