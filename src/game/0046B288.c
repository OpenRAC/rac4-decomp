/* cflags: @divpad -ffast-math */
#include "common.h"

s32 func_0046B288(s32 n, f32 cur, f32 step, f32 rate, f32 limit) {
    f32 total = 0.0f;
    f32 thr = step;
    f32 rem = (f32)n;
    f32 scale = 1.0f;
    f32 next;
    f32 d;

    while (rem > 0.0f) {
        if (cur < thr) {
            d = thr - cur;
            d = d < rem ? d : rem;
            total += d;
            rem -= d;
        }
        next = scale * rate;
        if (next < limit) {
            total += rem / scale * limit;
            break;
        }
        scale = next;
        rem *= rate;
        thr += step * scale;
    }
    return (s32)total;
}
