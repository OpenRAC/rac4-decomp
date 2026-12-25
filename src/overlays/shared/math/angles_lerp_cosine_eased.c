#include "common.h"
#include "names/game.h"
#include "names/levels.h"

/* Three-component angular interpolation, adapted from OpenRAC/rac2-decomp
 * src/levels/shared/L00_00316F60.c, func_L00_0031AD40,
 * commit 99f35ac2c084fc59cdf3d631f8f960a825e7a49c, GPL-3.0.
 * RAC4 targets, float constant, component order and ABI checked against retail. */
extern f32 math_cos(f32 angle);
extern f32 angle_add(f32 angle, f32 delta);
extern f32 angle_sub(f32 to, f32 from);

/* Eases three angles from one set towards another on a cosine curve. */
void angles_lerp_cosine_eased(f32 *output, const f32 *from, const f32 *to, f32 phase)
{
    f32 weight = (1.0f - math_cos(phase * 3.1415927f)) * 0.5f;

    output[0] = angle_add(from[0], angle_sub(to[0], from[0]) * weight);
    output[1] = angle_add(from[1], angle_sub(to[1], from[1]) * weight);
    output[2] = angle_add(from[2], angle_sub(to[2], from[2]) * weight);
}
