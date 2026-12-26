#include "common.h"
#include "names/pal/core.h"

extern f32 func_00136788(f32, f32);

/* Apply a dead band of 16 on either side of the current value. */
s16 voice_compute_gain_correction(void *object, s16 requested)
{
    s32 selected = requested;
    f32 selected_float;
    f32 current;
    f32 delta;
    f32 excess;
    f32 value;
    f32 adjusted;

    if (requested <= 0) {
        selected = 176;
    }
    selected_float = (f32) selected;
    current = *(f32 *) ((s8 *) object + 4);
    delta = selected_float - current;

    if ((delta <= 16.0f) && (-16.0f <= delta)) {
        excess = 0.0f;
    } else if (delta < -16.0f) {
        excess = delta + 16.0f;
    } else {
        excess = delta - 16.0f;
    }

    if (excess == 0.0f) {
        return 0;
    }

    if (excess < 0.0f) {
        value = -func_00136788(10.0f, -excess * 0.01764706f);
        if (value < -1.0592537f) {
            value = -1.0592537f;
        }
        adjusted = (value + 1.0f) * 4000.0f;
    } else {
        value = func_00136788(10.0f, excess * 0.01764706f);
        if (value > 1.0592537f) {
            value = 1.0592537f;
        }
        adjusted = (value - 1.0f) * 4000.0f;
    }
    return (s16) (s32) adjusted;
}
