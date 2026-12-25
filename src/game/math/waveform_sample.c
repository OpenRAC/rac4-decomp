/* cflags: */
/* C from the PAL source src/pal/game/math/waveform_sample.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"

extern f32 math_sin(f32);
extern f32 math_cos(f32);

/* Returns a value from 0 to 1 of a periodic waveform at the given phase (wrapped to one period).
   Shape 0 is constant 1, 1 and 2 ramps, 3 and 4 sine and cosine, 5 square, 6 to 8 triangles. */
f32 waveform_sample(void *context, s32 shape, f32 phase)
{
    f32 result = 0.0f;

    if (phase < 0.0f || phase > 1.0f) {
        phase -= (f32)(s32)phase;
        if (phase < 0.0f)
            phase += 1.0f;
    }

    switch (shape) {
    case 1:
        result = phase;
        break;
    case 2:
        result = 1.0f - phase;
        break;
    case 3:
        result = math_sin(((phase - 0.5f) * 2.0f) * 3.1415927f) * 0.5f + 0.5f;
        break;
    case 4:
        result = math_cos(((phase - 0.5f) * 2.0f) * 3.1415927f) * 0.5f + 0.5f;
        break;
    case 5:
        result = 0.0f;
        if (phase < 0.5f) {
    case 0:
            result = 1.0f;
        }
        break;
    case 6:
        if (phase < 0.5f)
            result = phase * 2.0f;
        else
            result = (0.5f - (phase - 0.5f)) * 2.0f;
        break;
    case 7:
        if (phase > 0.5f)
            goto zero;
        if (phase < 0.25f)
            result = phase * 4.0f;
        else
            result = (0.25f - (phase - 0.25f)) * 4.0f;
        break;
    case 8:
        if (phase < 0.5f) {
zero:
            result = 0.0f;
            break;
        }
        if (phase < 0.75f)
            result = (phase - 0.5f) * 4.0f;
        else
            result = (0.25f - (phase - 0.75f)) * 4.0f;
        break;
    }

    return result;
}
