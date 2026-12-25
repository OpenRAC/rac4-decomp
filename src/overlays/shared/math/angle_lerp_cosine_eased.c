#include "common.h"
#include "names/game.h"
#include "names/levels.h"

/* Scalar angular interpolation, with reference to OpenRAC/rac2-decomp
 * src/levels/shared/L00_00316F60.c, func_L00_0031ABE0,
 * commit 99f35ac2c084fc59cdf3d631f8f960a825e7a49c, GPL-3.0.
 * RAC4 operation grouping and targets follow retail, including the original VU call. */
extern f32 math_cos(f32 angle);
extern f32 angle_add(f32 angle, f32 delta);
extern f32 angle_sub(f32 to, f32 from);

/* Eases from one angle towards another on a cosine curve: `from` at phase 0, `to` at phase 1. */
f32 angle_lerp_cosine_eased(f32 from, f32 to, f32 phase)
{
    f32 difference = angle_sub(to, from);
    f32 weight = (1.0f - math_cos(phase * 3.1415927f)) * 0.5f;

    return angle_add(from, difference * weight);
}
