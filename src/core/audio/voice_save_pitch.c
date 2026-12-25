#include "common.h"
#include "names/core.h"

/* Stores two values in state, the period and its strength. */
void voice_save_pitch(f32 *state, f32 period, f32 strength) {
    state[0] = period;
    state[1] = strength;
}
