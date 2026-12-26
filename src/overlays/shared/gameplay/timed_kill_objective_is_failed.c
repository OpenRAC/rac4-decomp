/* cflags: @divpad -mno-split-addresses */
#include "common.h"

#include "pal/difficulty_threshold.h"
#include "names/levels.h"
#include "names/resident_data.h"

/* Check for a count below the difficulty threshold with no pending work. */
s32 timed_kill_objective_is_failed(ThresholdObject *object)
{
    ThresholdState *state = object->state;
    s32 scale = state->scale;
    s32 percent = state->percentage[game_difficulty];
    s32 limit = (s32)((f32)scale * (f32)percent / 100.0f + 0.5f);

    if (state->pending <= 0) {
        if (state->count < limit) {
            return 1;
        }
    }
    return 0;
}
