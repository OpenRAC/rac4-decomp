/* cflags: @divpad -mno-split-addresses */
#include "common.h"

#include "pal/difficulty_threshold.h"

/* Check the full count or the difficulty threshold when the pending check allows it. */
s32 func_L01_004B0758(ThresholdObject *object)
{
    ThresholdState *state = object->state;
    s32 scale = state->scale;
    s32 percent = state->percentage[D_0021DF64];
    s32 count = state->count;
    s32 limit = (s32)((f32)scale * (f32)percent / 100.0f + 0.5f);

    if (count >= scale || ((state->override != 0 || state->pending <= 0) && count >= limit)) {
        return 1;
    }
    return 0;
}
