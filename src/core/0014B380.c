/* cflags: @divpad */
#include "common.h"

// Clamps the two inputs, blends them by a ratio chosen from the sign and size of the difference, and clamps the result to 0..1.
f32 func_0014B380(f32 *arg0, f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3) {
    f32 var_f0;
    f32 var_f14;
    f32 var_f1;

    var_f14 = fparg2;
    if (*arg0 < 0.1f) {
        *arg0 = 0.1f;
    }
    if (var_f14 < 0.1f) {
        var_f14 = 0.1f;
    }
    if (fabsf(fparg1 - fparg0) < 0.15f) {
        var_f0 = (fparg1 + fparg0) * 0.5f;
        goto clamp;
    }
    if (fparg3 < 0.35f) {
        if (fparg0 < fparg1) {
            goto block_15;
        }
        goto block_14;
    }
    if (!(fparg0 < fparg1)) {
        goto block_15;
    }
block_14:
    var_f0 = (fparg1 * fparg3) / var_f14;
    goto clamp;
block_15:
    var_f1 = fparg0 * fparg3;
    var_f0 = var_f1 / *arg0;
clamp:
    if (var_f0 < 0.0f) {
        var_f0 = 0.0f;
    }
    if (var_f0 > 1.0f) {
        var_f0 = 1.0f;
    }
    *arg0 = var_f14;
    return var_f0;
}
