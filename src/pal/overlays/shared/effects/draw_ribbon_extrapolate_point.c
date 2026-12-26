#include "vu0.h"
#include "names/pal/levels.h"

// Extrapolates point n-1 from points n-3 and n-2 (x, y and z; w is point n-2's).
void draw_ribbon_extrapolate_point(vu0_q *points, s32 n)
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
