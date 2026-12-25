/* Reference: OpenRAC/rac3-decomp@cd0e7c20fd8a93116566ba2e024fa2f3536bd30c
 * src/frontbin/3AA9D8.c func_003AACC0.
 * Independently reconstructed from RAC4 PAL retail. */
#include "common.h"
#include "names/game.h"

typedef struct {
    f32 prefix[2];
    f32 start_tangent;
    f32 end_tangent;
} Curve;
extern f32 hermite_interpolate(f32, f32, f32, f32, f32);
/* Evaluates an ease curve from 0 to 1 with the curve's two tangents at the factor. */
void ease_hermite_evaluate(const Curve *curve, f32 *output, f32 t)
{
    *output = hermite_interpolate(t, 0.0f, curve->start_tangent, curve->end_tangent, 1.0f);
}
