#include "common.h"
#include "names/game.h"

// Linear interpolation of four floats: out[i] = (1 - t) * a[i] + t * to[i].
void curve_lerp_float4(s32 unused0, f32 *out, f32 *from, f32 *to, f32 t) {
    f32 one_minus_t = 1.0f - t;
    out[0] = one_minus_t * from[0] + t * to[0];
    out[1] = one_minus_t * from[1] + t * to[1];
    out[2] = one_minus_t * from[2] + t * to[2];
    out[3] = one_minus_t * from[3] + t * to[3];
}
