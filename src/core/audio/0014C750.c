/* cflags: -fno-opt-stack */
#include "common.h"

extern f32 func_0014C6B0(f32);

/* Scales each input by arg3 and maps it through func_0014C6B0 into out, reusing the previous output when the scaled value repeats. */
void func_0014C750(f32 *in, s32 n, f32 scale, f32 *out) {
    f32 prev;
    f32 cur;
    f32 v;

    prev = *in++ * scale;
    *out++ = func_0014C6B0(prev);
    n--;
    while (n-- > 0) {
        cur = *in++ * scale;
        if (cur != prev) {
            v = func_0014C6B0(cur);
        } else {
            v = out[-1];
        }
        *out++ = v;
        prev = cur;
    }
}
