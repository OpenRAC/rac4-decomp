#include "common.h"
#include "names/game.h"

extern s32 color_mix(s32, s32, f32);

/* Blends four pairs of values with `color_mix` at t; probably four colors. */
void curve_lerp_color4(s32 unused0, s32 *out, s32 *from, s32 *to, f32 t) {
    out[0] = color_mix(from[0], to[0], t);
    out[1] = color_mix(from[1], to[1], t);
    out[2] = color_mix(from[2], to[2], t);
    out[3] = color_mix(from[3], to[3], t);
}
