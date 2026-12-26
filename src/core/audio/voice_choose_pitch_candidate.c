#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern f32 voice_pitch_preference_ratios[];
extern f32 voice_pitch_last_candidate_ratio[];

/* Picks candidate 0, preferred or the last one of count scores, moving to a later one only when it
   scores at least a set fraction of the earlier one. */
s32 voice_choose_pitch_candidate(f32 *scores, s32 count, s32 preferred) {
    s32 last = count - 1;
    s32 result = 0;

    if (preferred < last) {
        s32 off = preferred * 4;

        if ((preferred == 0) || (voice_pitch_preference_ratios[0] * scores[0] <= scores[preferred])) {
            f32 *e = (f32 *)(off + (s32)(u8 *)scores);
            result = preferred;
            if (voice_pitch_preference_ratios[1] * *e <= scores[last])
                result = last;
        }
    } else {
        if (voice_pitch_last_candidate_ratio[0] * scores[0] <= scores[last])
            result = last;
    }
    return result;
}
