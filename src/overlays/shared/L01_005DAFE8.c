/* cflags: -mno-split-addresses */
#include "common.h"

extern s32 D_222EC0[];
f32 func_L00_005E9B68(f32, f32, f32);

// Stores fparg0 into *arg0 when the flag is set and they differ; otherwise returns 1 unless a helper result is zero.
s32 func_L01_005DAFE8(f32 *arg0, f32 fparg0) {
    if (D_222EC0[0] != 0) {
        if (*arg0 != fparg0) {
            *arg0 = fparg0;
            return 1;
        }
        return 0;
    }
    if (func_L00_005E9B68(fparg0, 0.0f, 0.1f) != 0.0f) {
        return 1;
    }
    return 0;
}
