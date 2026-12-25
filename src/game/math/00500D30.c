/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 color_mix(s32, s32, f32);

/* Blends two colors by fraction with `color_mix` and stores the result. */
void func_00500D30(s32 *out, s32 *from, s32 *to, f32 fraction) {
    *out = color_mix(*from, *to, fraction);
}
