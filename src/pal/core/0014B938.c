/* cflags: -fno-opt-stack @divpad */
#include "common.h"

extern const f32 D_001A0198[];
extern f32 func_00148648(const f32 *left, const f32 *right, s32 count);
extern f32 func_001484E8(const s32 *steps, s32 unused, const f32 *samples,
                         f32 frequency, s32 length, f32 gain);
extern s32 func_0014BBE0__pal(f32 *spectrum, f32 *peak, f32 low, f32 high);
extern s32 func_0014BCC8__pal(f32 *samples, s32 *peaks, s32 *best);
extern void func_0014BE70__pal(f32 *spectrum, s32 *peaks, s32 *count, s32 *best);
extern void func_0014C028__pal(f32 *spectrum, s32 index, s32 *peaks, s32 *count, s32 *best);
extern f32 func_0014C168(s32 index, const s32 *steps, s32 unused, const f32 *samples, s32 length, f32 gain, f32 *score);

/* Builds a 74-slot spectrum from the D_001A0198 table, picks peaks, refines the first, last and best with func_0014C168 into freqs/scores; returns the count. */
s32 func_0014B938__pal(const f32 *samples, s32 length, const s32 *steps, s32 unused, f32 *freqs, f32 *scores, s32 *selected, f32 low, f32 high)
{
    s32 peaks[5];
    f32 spectrum[74];
    f32 saved;
    s32 best;
    s32 count;
    f32 score;
    f32 gain;
    s32 index;
    s32 last;
    s32 found;
    s32 i;
    s32 p;

    gain = func_00148648(samples, samples, length) + 1e-6f;
    gain = 10.0f / gain;
    for (i = 0; i < 74; i += 2) {
        spectrum[i] = func_001484E8(steps, unused, samples, D_001A0198[i], length, gain);
    }
    for (i = 1; i < 74; i += 2) {
        spectrum[i] = spectrum[i - 1];
    }
    index = func_0014BBE0__pal(spectrum, &saved, low, high);
    found = 0;
    {
        f32 t = saved;
        saved = spectrum[index];
        spectrum[index] = t;
    }
    count = func_0014BCC8__pal(spectrum, peaks, &best);
    func_0014BE70__pal(spectrum, peaks, &count, &best);
    func_0014C028__pal(spectrum, index, peaks, &count, &best);
    {
        f32 t = saved;
        saved = spectrum[index];
        spectrum[index] = t;
    }
    last = count - 1;
    for (i = 0; i < count; i++) {
        if (i == 0 || i == last || i == best) {
            if (i == best) {
                *selected = found;
            }
            p = peaks[i];
            score = spectrum[p];
            freqs[found] = func_0014C168(p, steps, unused, samples, length, gain, &score);
            if (p == index) {
                score = score < high ? (high + score) * 0.5f : score;
            }
            scores[found] = score;
            found++;
        }
    }
    count = found;
    return count;
}
