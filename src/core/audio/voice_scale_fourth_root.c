/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"

extern f32 voice_fourth_root(f32);

/* Scales each input by arg3 and maps it through `voice_fourth_root` into out, reusing the previous output when the scaled value repeats. */
void voice_scale_fourth_root(f32 *in, s32 n, f32 scale, f32 *out) {
    f32 prev;
    f32 cur;
    f32 v;

    prev = *in++ * scale;
    *out++ = voice_fourth_root(prev);
    n--;
    while (n-- > 0) {
        cur = *in++ * scale;
        if (cur != prev) {
            v = voice_fourth_root(cur);
        } else {
            v = out[-1];
        }
        *out++ = v;
        prev = cur;
    }
}
