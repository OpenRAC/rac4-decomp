/* cflags: -fno-opt-stack @divpad */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

extern const f32 voice_period_table[];
extern f32 voice_dot_product(const f32 *left, const f32 *right, s32 count);
extern f32 voice_score_period_candidate(const s32 *steps, s32 unused, const f32 *samples,
                         f32 frequency, s32 length, f32 gain);
extern s32 voice_track_period(f32 *spectrum, f32 *peak, f32 low, f32 high);
extern s32 voice_collect_correlation_maxima(f32 *samples, s32 *peaks, s32 *best);
extern void voice_reject_short_period(f32 *spectrum, s32 *peaks, s32 *count, s32 *best);
extern void voice_insert_peak_candidate(f32 *spectrum, s32 index, s32 *peaks, s32 *count, s32 *best);
extern f32 voice_refine_period_index(s32 index, const s32 *steps, s32 unused, const f32 *samples, s32 length, f32 gain, f32 *score);

/* Builds a 74-slot spectrum from the `voice_period_table` table, picks peaks, refines the first, last and best with `voice_refine_period_index` into freqs/scores; returns the count. */
s32 voice_search_period_candidates(const f32 *samples, s32 length, const s32 *steps, s32 unused, f32 *freqs, f32 *scores, s32 *selected, f32 low, f32 high)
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

    gain = voice_dot_product(samples, samples, length) + 1e-6f;
    gain = 10.0f / gain;
    for (i = 0; i < 74; i += 2) {
        spectrum[i] = voice_score_period_candidate(steps, unused, samples, voice_period_table[i], length, gain);
    }
    for (i = 1; i < 74; i += 2) {
        spectrum[i] = spectrum[i - 1];
    }
    index = voice_track_period(spectrum, &saved, low, high);
    found = 0;
    {
        f32 t = saved;
        saved = spectrum[index];
        spectrum[index] = t;
    }
    count = voice_collect_correlation_maxima(spectrum, peaks, &best);
    voice_reject_short_period(spectrum, peaks, &count, &best);
    voice_insert_peak_candidate(spectrum, index, peaks, &count, &best);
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
            freqs[found] = voice_refine_period_index(p, steps, unused, samples, length, gain, &score);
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
