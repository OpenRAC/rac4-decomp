/* cflags: -fno-opt-stack */
#include "common.h"
extern void func_00147D10(f32 *arg0, f32 *arg1, s32 arg2, f32 *arg3);
extern void func_00147D88(f32 *arg0, s32 arg1, s32 *arg2, f32 *arg3);
extern s32 func_00149208(f32 *values, s32 count);
extern void func_00149370__pal(f32 *values, s32 count, f32 *peaks, s32 *peak_count, f32 scale);
extern f32 func_00148DD8(f32 value);
extern s32 func_0014B938__pal(f32 *values, s32 count, f32 *peaks, s32 peak_count, f32 *candidates, f32 *weights,
                         s32 *choice, f32 x, f32 y);
extern s32 func_0014D010(s32 arg0, f32 fparg0);
extern f32 func_0014CDF8(const f32 *real, const f32 *imaginary, s32 length, f32 frequency);
extern s32 func_001492B8(f32 *arg0, s32 arg1, s32 arg2);
extern void func_00149360(f32 *a0, f32 f12, f32 f13);

/* Builds 92 power bins, scales them by 1/peak, scores the candidates, stores the choice in state and returns it. */
f32 func_00148F20__pal(const f32 *real, const f32 *imaginary, void *state)
{
    f32 spectrum[92];
    f32 weights[4];
    f32 candidates[4];
    f32 scores[4];
    f32 peaks[48];
    s32 i;
    f32 peak;
    s32 peak_count;
    s32 choice;
    s32 count;
    s32 found;
    f32 result;

    func_00147D10((f32 *)real, (f32 *)imaginary, 92, spectrum);
    func_00147D88(spectrum, 92, &i, &peak);
    count = func_00149208(spectrum, 86);
    func_00149370__pal(spectrum, count, peaks, &peak_count, peak);
    if (peak > 0.0f) {
        peak = 1.0f / peak;
    }
    for (i = count - 1; i >= 0; i--) {
        spectrum[i] *= peak;
        spectrum[i] = func_00148DD8(spectrum[i]);
    }
    found = func_0014B938__pal(spectrum, count, peaks, peak_count, candidates, weights, &choice,
                          ((f32 *)state)[0], ((f32 *)state)[1]);
    count = func_0014D010(count, candidates[found - 1]);
    for (i = found - 1; i >= 0; i--) {
        scores[i] = func_0014CDF8(real, imaginary, count, candidates[i]);
    }
    choice = func_001492B8(scores, found, choice);
    result = candidates[choice];
    func_00149360(state, result, weights[choice]);
    return result;
}
