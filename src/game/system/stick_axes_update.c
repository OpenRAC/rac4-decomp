/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"
typedef struct Control {
    u8 unknown0[0x120];
    f32 horizontal, vertical;
} Control;
typedef struct Axes {
    f32 first, vertical, horizontal;
} Axes;
extern f32 math_approach(f32 *value, f32 target, f32 step);
/* Moves two smoothed axis values toward the negated stick values by step, clamps them to -1 to 1
   and writes them to output. */
void stick_axes_update(const Control *input, f32 *output, Axes *axes, f32 step)
{
    f32 target[2];
    f32 horizontal, vertical;
    target[0] = -input->horizontal;
    target[1] = -input->vertical;
    math_approach(&axes->horizontal, target[0], step);
    horizontal = axes->horizontal;
    horizontal = horizontal > 1.0f ? 1.0f : horizontal;
    horizontal = horizontal < -1.0f ? -1.0f : horizontal;
    axes->horizontal = horizontal;
    output[0] = horizontal;
    math_approach(&axes->vertical, target[1], step);
    vertical = axes->vertical;
    vertical = vertical > 1.0f ? 1.0f : vertical;
    vertical = vertical < -1.0f ? -1.0f : vertical;
    axes->vertical = vertical;
    output[1] = vertical;
}
