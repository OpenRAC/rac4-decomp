/* cflags: -O2 -G8 -mno-check-zero-division */
#include "common.h"
#include "names/core.h"

/* voice_fourth_root: Approximate the fourth root of input with a quadratic after rescaling small
 * values by decades. */
f32 voice_fourth_root(f32 input)
{
    f32 x = input + 1.0e-7f;
    f32 scale = 1.0f;

    /* Each decade of rescaling contributes a fourth-root factor. */
    while (x < 0.1f) {
        x *= 10.0f;
        scale *= 0.56234133f;
    }
    input = x * -0.48015624f + 1.00009716f;
    input = x * input + 0.46449155f;
    return input * scale;
}
