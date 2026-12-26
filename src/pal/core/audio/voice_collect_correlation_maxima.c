/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

extern const f32 voice_period_table[];
extern void voice_find_peak(f32 *arg0, s32 arg1, s32 *arg2, f32 *arg3);

/* Collects up to five falling maxima of samples into peaks, stores the last strong one's slot in best, returns the count. */
s32 voice_collect_correlation_maxima(f32 *samples, s32 *peaks, s32 *best)
{
    s32 idx;
    f32 val;
    f32 prev = -1.0f;
    f32 thr;
    s32 n = 73;
    s32 count = 0;
    s32 sel = 0;

    while (count < 5) {
        voice_find_peak(samples, n + 1, &idx, &val);
        if (val < prev * 0.78f) {
            break;
        }
        *peaks = idx;
        if (prev * 0.84f <= val) {
            sel = count;
        }
        prev = val;
        n = idx;
        thr = voice_period_table[n] * 0.8333333f;
        peaks++;
        count++;
        if (thr < voice_period_table[0]) {
            break;
        }
        while (thr < voice_period_table[n]) {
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
