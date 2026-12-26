/* cflags: @divpad -ffast-math */
#include "common.h"
#include "names/levels.h"

extern f32 func_L00_005BCE30(f32);

// Clamp a/denominator to [-1, 1] and pass it to func_L00_005BCE30.
f32 asin_clamped_ratio(f32 numerator, f32 denominator) {
    f32 ratio = numerator / denominator;
    ratio = ratio < 1.0f ? ratio : 1.0f;
    ratio = ratio > -1.0f ? ratio : -1.0f;
    return func_L00_005BCE30(ratio);
}
