/* cflags: @divpad */
#include "common.h"

f32 func_0048AFF8(f32 *a0) {
    f32 max = 0.0f;
    s32 i;
    for (i = 2; i >= 0; i--, a0++) {
        f32 v = *a0;
        f32 neg_v = -v;
        f32 d;
        if (v < 0.0f) {
            if (v < -1.0f) {
                d = (-1.0f - v) / neg_v;
            } else {
                d = 0.0f;
            }
        } else {
            if (v > 1.0f) {
                d = (1.0f - v) / neg_v;
            } else {
                d = 0.0f;
            }
        }
        if (max < d) {
            max = d;
        }
    }
    return max;
}
