#include "common.h"
#include "names/core.h"

extern f32 D_001A0388[];
extern f32 D_001A0390[];

/* Picks candidate 0, preferred or the last one of count scores, moving to a later one only when it
   scores at least a set fraction of the earlier one. */
s32 voice_choose_pitch_candidate(f32 *scores, s32 count, s32 preferred) {
    s32 last = count - 1;
    s32 result = 0;

    if (preferred < last) {
        s32 off = preferred * 4;

        if ((preferred == 0) || (D_001A0388[0] * scores[0] <= scores[preferred])) {
            f32 *e = (f32 *)(off + (s32)(u8 *)scores);
            result = preferred;
            if (D_001A0388[1] * *e <= scores[last])
                result = last;
        }
    } else {
        if (D_001A0390[0] * scores[0] <= scores[last])
            result = last;
    }
    return result;
}
