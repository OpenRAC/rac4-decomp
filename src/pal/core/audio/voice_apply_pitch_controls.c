/* cflags: @divpad */
#include "common.h"
#include "names/pal/core.h"

typedef struct {
    u8 pad00[0x18];
    f32 factor;
    f32 offset;
    u8 pad20[0x10];
    f32 multiplier;
    f32 gain;
} Parameters;

/* Applies the gain to the level and scales and offsets the pitch frequency, clamped to 50..1000
   Hz, returning it as a period. */
void voice_apply_pitch_controls(const Parameters *params, f32 *level, f32 *period)
{
    f32 frequency;
    f32 minimum = 50.0f;
    f32 maximum = 1000.0f;

    *level *= params->gain;
    *period = 8000.0f / *period;
    frequency = *period * params->factor * params->multiplier + params->offset;
    *period = frequency;
    if (frequency < minimum) {
        *period = minimum;
    }
    if (*period > maximum) {
        *period = maximum;
    }
    *period = 8000.0f / *period;
}
