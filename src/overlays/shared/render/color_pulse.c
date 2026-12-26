/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

f32 func_L00_005BCE18();
s32 func_L00_005BD140(s32, s32, f32);

/* Blends the two colors by a sine of the pulse phase, mapped from -1..1 to 0..1. */
s32 color_pulse(s32 color_a, s32 color_b) {
    return func_L00_005BD140(color_a, color_b, (func_L00_005BCE18() * 0.5f) + 0.5f);
}
