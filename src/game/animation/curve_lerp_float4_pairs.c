#include "common.h"
#include "names/game.h"

// Interpolate four float pairs of a, (a[2], a[3]) up to (a[8], a[9]): out[i] =
// (1 - t) * first + t * second.
void curve_lerp_float4_pairs(f32 *curve, f32 *out, f32 t) {
    f32 one_minus_t = 1.0f - t;
    out[0] = one_minus_t * curve[2] + t * curve[3];
    out[1] = one_minus_t * curve[4] + t * curve[5];
    out[2] = one_minus_t * curve[6] + t * curve[7];
    out[3] = one_minus_t * curve[8] + t * curve[9];
}
