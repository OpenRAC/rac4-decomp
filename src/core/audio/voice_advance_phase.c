#include "common.h"
#include "names/core.h"

/* Advances the running phase by step samples at the mean of the old and new spacing, wraps it to
   -pi..pi and writes it. */
void voice_advance_phase(void *state, f32 *phase_out, s32 step, f32 spacing) {
    f32 phase;
    f32 turns;
    s32 rounded;

    phase = *(f32 *)state +
        (((spacing + *(f32 *)((s8 *)state + 8)) * 0.0061359233f) * (f32)step);
    turns = phase * 0.15915494f;
    if (turns > 0.0f) {
        f32 half = 0.5f;
        rounded = (s32)(turns + half);
    } else {
        f32 half = 0.5f;
        rounded = (s32)(turns - half);
    }
    phase -= (f32)rounded * 6.2831855f;
    *phase_out = phase;
    *(f32 *)state = phase;
    *(f32 *)((s8 *)state + 8) = spacing;
}
