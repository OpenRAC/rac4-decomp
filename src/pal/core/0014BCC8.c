/* cflags: -fno-opt-stack */
#include "common.h"

extern const f32 D_001A0198[];
extern void func_00147D88(f32 *arg0, s32 arg1, s32 *arg2, f32 *arg3);

/* Collects up to five falling maxima of samples into peaks, stores the last strong one's slot in best, returns the count. */
s32 func_0014BCC8__pal(f32 *samples, s32 *peaks, s32 *best)
{
    s32 idx;
    f32 val;
    f32 prev = -1.0f;
    f32 thr;
    s32 n = 73;
    s32 count = 0;
    s32 sel = 0;

    while (count < 5) {
        func_00147D88(samples, n + 1, &idx, &val);
        if (val < prev * 0.78f) {
            break;
        }
        *peaks = idx;
        if (prev * 0.84f <= val) {
            sel = count;
        }
        prev = val;
        n = idx;
        thr = D_001A0198[n] * 0.8333333f;
        peaks++;
        count++;
        if (thr < D_001A0198[0]) {
            break;
        }
        while (thr < D_001A0198[n]) {
            n--;
        }
        while (n >= 0 && samples[n] < samples[n + 1]) {
            n--;
        }
        if (n < 0) {
            break;
        }
    }
    *best = sel;
    return count;
}
