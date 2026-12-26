/* cflags: @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0xDAC];
    f32 initialDuration;
} Timeline;

typedef struct {
    s32 count;
    u8 pad04[0xC];
    vu0_q segments[1]; /* w is the duration */
} Sequence;

static inline vu0_q *get_segment(Sequence *sequence, s32 index)
{
    return &sequence->segments[index];
}

/* Advance the sequence, consuming the fraction of the tick spent in each segment. */
f32 carrier_advance_along_path(Timeline *timeline, Sequence *sequence, s32 *index, f32 position, f32 delta)
{
    f32 remaining = 1.0f;

    while (remaining > 0.0f) {
        f32 start = 0.0f;
        f32 duration;
        f32 step;
        f32 fraction;
        vu0_q *segment;
        s32 i;

        if (position < 0.0f) {
            *index = -1;
            duration = timeline->initialDuration;
            if (duration <= start)
                duration = 1.0f;
            step = delta / duration * remaining;
            if (position + step >= start) {
                fraction = (start - position) / step;
                position = start;
                *index = 0;
                remaining -= fraction * remaining;
            } else {
                position += step;
                remaining = 0.0f;
            }
        } else {
            i = (s32)position;
            segment = get_segment(sequence, i);
            *index = i;
            duration = vu0_lane_w(*segment);
            if (duration <= start)
                duration = 1.0f;
            step = delta / duration * remaining;
            if (position + step - i >= 1.0f && i < sequence->count - 1) {
                fraction = (step - (position + step - i - 1.0f)) / step;
                position += step * fraction;
                remaining -= fraction * remaining;
                *index = (s32)position;
            } else {
                position += step;
                remaining = 0.0f;
            }
        }
    }
    return position;
}
