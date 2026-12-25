/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 func_L00_005BD140(s32, s32, f32);

/* Blends two colors by a factor and writes the result to the four corner colors of a quad at
   +0x40. */
void quad_set_blended_color(s32 quad, s32 color_a, s32 color_b, f32 blend) {
    u32 corner;
    s32 i;

    corner = (u32)(quad + 0x40);
    i = 3;
    do {
        i -= 1;
        *(s32 *)corner = func_L00_005BD140(color_a, color_b, blend);
        corner += 4;
    } while (i >= 0);
}
