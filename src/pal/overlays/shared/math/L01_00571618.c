#include "common.h"
#include "names/pal/game.h"

typedef struct {
    f32 f0;
    f32 f4;
} Type1;

extern f32 math_sin(f32);

/* Weights the turn between two angles in radians: the integral of 1 - sin(angle/2) from b to a,
   scaled by the second weight, with angles on the other side of zero scaled by the first and the
   wrap past pi split off. */
f32 func_L01_00571618(f32 a, f32 b, Type1 *weights)
{
    f32 arc;
    f32 t;
    f32 s;

    if (a < 0.0f) {
        return func_L01_00571618(-a, -b, weights);
    }
    arc = a - b;
    if (__builtin_fabsf(arc) < 3.1415927f) {
        if (b < 0.0f) {
            t = func_L01_00571618(a, 0.0f, weights);
            return t + weights->f0 * func_L01_00571618(-b, 0.0f, weights);
        }
        if (a < b) {
            return weights->f0 * func_L01_00571618(b, a, weights);
        }
    } else {
        t = func_L01_00571618(3.1415927f, a, weights);
        return weights->f0 * t + func_L01_00571618(3.1415927f, -b, weights);
    }
    s = math_sin((3.1415927f - a) * 0.5f);
    s = s - math_sin((3.1415927f - b) * 0.5f);
    s = s + s;
    return weights->f4 * (arc + s);
}
