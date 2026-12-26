#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    f32 opposite_side_weight;
    f32 scale;
} ArcCostWeights;

extern f32 math_sin(f32);

/* Weights the turn between two angles in radians: the integral of 1 - sin(angle/2) from b to a,
   scaled by the second weight, with angles on the other side of zero scaled by the first and the
   wrap past pi split off. */
f32 angle_arc_cost(f32 a, f32 b, ArcCostWeights *weights)
{
    f32 arc;
    f32 t;
    f32 s;

    if (a < 0.0f) {
        return angle_arc_cost(-a, -b, weights);
    }
    arc = a - b;
    if (__builtin_fabsf(arc) < 3.1415927f) {
        if (b < 0.0f) {
            t = angle_arc_cost(a, 0.0f, weights);
            return t + weights->opposite_side_weight * angle_arc_cost(-b, 0.0f, weights);
        }
        if (a < b) {
            return weights->opposite_side_weight * angle_arc_cost(b, a, weights);
        }
    } else {
        t = angle_arc_cost(3.1415927f, a, weights);
        return weights->opposite_side_weight * t + angle_arc_cost(3.1415927f, -b, weights);
    }
    s = math_sin((3.1415927f - a) * 0.5f);
    s = s - math_sin((3.1415927f - b) * 0.5f);
    s = s + s;
    return weights->scale * (arc + s);
}
