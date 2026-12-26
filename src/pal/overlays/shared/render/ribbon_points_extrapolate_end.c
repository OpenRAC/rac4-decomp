#include "vu0.h"
#include "names/pal/levels.h"

// Extrapolates the entry before index n from the two entries before it:
// points[n - 1].xyz = 2 * points[n - 2].xyz - points[n - 3].xyz (w of points[n - 2]).
void ribbon_points_extrapolate_end(vu0_q *points, s32 n)
{
    __asm__ __volatile__(
        "lqc2 $vf2, %1\n"
        "lqc2 $vf3, %2\n"
        "vmove.xyzw $vf1, $vf2\n"
        "vsub.xyz $vf1, $vf1, $vf3\n"
        "vadd.xyz $vf2, $vf2, $vf1\n"
        "sqc2 $vf2, %0\n"
        : "=m"(points[n - 1]) : "m"(points[n - 2]), "m"(points[n - 3]) : "vf1", "vf2", "vf3");
}
