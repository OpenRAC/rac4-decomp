/* cflags: @divpad -ffast-math */
#include "common.h"

extern void func_L00_005BCE30(f32);

// Clamp a/denominator to [-1, 1] and pass it to func_L00_005BCE30.
void func_L00_0058FCA0(f32 numerator, f32 denominator) {
    f32 ratio = numerator / denominator;
    ratio = ratio < 1.0f ? ratio : 1.0f;
    ratio = ratio > -1.0f ? ratio : -1.0f;
    func_L00_005BCE30(ratio);
}
