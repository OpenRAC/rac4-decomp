/* cflags: @divpad -fno-opt-stack */
/* Not matched: PAL SCES_532.85.
 * BYTES 11/756 (3 words differ), same size.
 * Argument setup at the first func_001488B8 call is ordered differently (retail puts mov.s $f15
 * before the jal and $t0 in the delay slot; ours swaps them); the second call matches.
 * Reproduce: python3 tools/check_func.py --version pal func_0014C3B8 nonmatching/pal/core/func_0014C3B8.c --diff
 */
#include "common.h"

extern void func_00149150(f32 **table, s32 *count);
extern void func_001488B8(f32 *score, s32 length, f32 *samples, s32 *steps, f32 *frequency,
                          f32 step, f32 low, f32 high, f32 total);

/* Pitch refinement: picks the nearest table frequency, then refines it with two func_001488B8 passes. */
s32 func_0014C3B8(f32 *samples, f32 *input, s32 length, f32 *total_out, f32 frequency,
                  f32 *frequency_out, f32 *score_out) {
    s32 steps[100];
    f32 *table;
    s32 count;
    f32 score;
    f32 best_freq;
    f32 best;
    f32 dist;
    f32 width;
    f32 total;
    f32 low;
    f32 high;
    f32 offset;
    f32 step;
    f32 scale;
    s32 idx;
    s32 i;
    s32 j;

    scale = 2048.0f;
    for (j = 0; j < length; j++) {
        steps[j] = (s32)(input[j] * scale + 0.001f + 0.5f);
    }
    func_00149150(&table, &count);
    best_freq = frequency;
    idx = 0;
    best = best_freq - table[0];
    best = best * best;
    for (i = 1; i < count; i++) {
        dist = (best_freq - table[i]) * (best_freq - table[i]);
        if (dist < best) {
            best = dist;
            idx = i;
        }
    }
    if (idx != 0) {
        width = table[idx] - table[idx - 1];
        if ((u32)idx < (u32)(count - 1)) {
            width = (table[idx + 1] - table[idx - 1]) * 0.5f;
        }
    } else {
        width = table[1] - table[0];
    }
    total = 1e-10f;
    for (j = 0; j < length; j++) {
        total += samples[j];
    }
    offset = width * 0.75f;
    score = 0.0f;
    step = width * 0.375f;
    low = best_freq - offset;
    if (low < 8.0f) {
        low = 8.0f;
    }
    high = best_freq + offset;
    if (high > 160.0f) {
        high = 160.0f;
    }
    func_001488B8(&score, length, samples, steps, &best_freq, step, low, high, total);
    offset = width * 0.25f;
    step = width * 0.125f;
    low = best_freq - offset;
    if (low < 8.0f) {
        low = 8.0f;
    }
    high = best_freq + offset;
    if (high > 160.0f) {
        high = 160.0f;
    }
    func_001488B8(&score, length, samples, steps, &best_freq, step, low, high, total);
    *total_out = total;
    score *= 0.5f;
    *score_out = score / total;
    *frequency_out = best_freq;
    return 0;
}
