/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

f32 func_L00_005BCE18(f32);
f32 func_L00_005BCFE8(f32, f32);
s32 func_L00_005BD140(s32, s32, f32);

/* Returns the blend of the two colors at the current pulse phase and then advances the phase by
   step. */
s32 color_pulse_step(f32 *phase, s32 color_a, s32 color_b, f32 step) {
    f32 blend;

    blend = (func_L00_005BCE18(*phase) * 0.5f) + 0.5f;
    *phase = func_L00_005BCFE8(*phase, step);
    return func_L00_005BD140(color_a, color_b, blend);
}
