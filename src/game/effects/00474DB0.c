/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

extern u32 color_mix(u32, u32, f32);

/* Calls `color_mix` with the same arguments and returns its result. */
u32 func_00474DB0(u32 arg0, u32 arg1, f32 amount) {
    return color_mix(arg0, arg1, amount);
}
