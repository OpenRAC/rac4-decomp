/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"
extern const f32 voice_period_table[];
extern f32 voice_score_period_candidate(const s32 *steps, s32 unused, const f32 *samples,
                         f32 frequency, s32 length, f32 gain);
/* Scores the periods halfway to the table neighbors of entry index and returns the best one,
   updating score. */
f32 voice_refine_period_index(s32 index, const s32 *positions, s32 unused, const f32 *weights, s32 length, f32 gain, f32 *score)
{
    f32 candidates[2];
    f32 best = *(const f32 *)((u32)voice_period_table + ((u32)index << 2));
    s32 count = 0;
    s32 i;
    if (index > 0) {
        f32 previous = *(const f32 *)((u32)voice_period_table + (((u32)index - 1u) << 2));
        candidates[count++] = (best + previous) * 0.5f;
    }
    index = (s32)((u32)index + 1u);
    if (index < 74) {
        f32 next = *(const f32 *)((u32)voice_period_table + ((u32)index << 2));
        candidates[count++] = (best + next) * 0.5f;
    }
    for (i = 0; i < count; i++) {
        f32 frequency = candidates[i];
        f32 value = voice_score_period_candidate(positions, unused, weights, frequency, length, gain);
        if (*score < value) {
            *score = value;
            best = frequency;
        }
    }
    return best;
}
