/* cflags: @divpad -mno-split-addresses */
#include "common.h"

#include "pal/difficulty_threshold.h"
#include "names/levels.h"
#include "names/resident_data.h"

/* Check the full count or the difficulty threshold when the pending check allows it. */
s32 timed_kill_objective_is_complete(ThresholdObject *object)
{
    ThresholdState *state = object->state;
    s32 scale = state->scale;
    s32 percent = state->percentage[game_difficulty];
    s32 count = state->count;
    s32 limit = (s32)((f32)scale * (f32)percent / 100.0f + 0.5f);

    if (count >= scale || ((state->override != 0 || state->pending <= 0) && count >= limit)) {
        return 1;
    }
    return 0;
}
