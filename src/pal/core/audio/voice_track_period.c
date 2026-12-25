#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

extern const f32 voice_period_table[];

/* Finds the strongest candidate period within 0.75 to 1.333 times center, writes its score
   (raised halfway toward floor when below it) and returns its index. */
s32 voice_track_period(f32 *scores, f32 *score_out, f32 previous_period, f32 floor)
{
    f32 lower;
    f32 upper;
    f32 maximum;
    f32 current;
    u32 index;
    u32 maximumIndex;

    lower = previous_period * 0.75f;
    upper = previous_period * 1.333f;
    index = 0;
    while (voice_period_table[index] < lower) {
        index++;
    }

    maximum = scores[index];
    maximumIndex = index;
    do {
        current = scores[index];
        if (maximum < current) {
            maximum = current;
            maximumIndex = index;
        }
        index += 1U;
    } while ((s32)index < 0x4A && voice_period_table[index] <= upper);

    if (maximum < floor) {
        *score_out = (floor + maximum) * 0.5f;
    } else {
        *score_out = maximum;
    }
    return (s32)maximumIndex;
}
