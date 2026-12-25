/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

extern u32 color_mix(u32, u32, f32);

/* Calls `color_mix` with the same arguments, dropping the result. */
void func_00474DB0(u32 arg0, u32 arg1, f32 amount) {
    color_mix(arg0, arg1, amount);
}
