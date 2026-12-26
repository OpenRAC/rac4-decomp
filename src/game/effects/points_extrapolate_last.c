#include "vu0.h"
#include "names/game.h"

// Extrapolates the last point of a list: pts[n - 1] = pts[n - 2] + (pts[n - 2] - pts[n - 3]) (x, y and z; w is pts[n - 2]'s).
void points_extrapolate_last(vu0_q *pts, s32 count)
{
    __asm__ __volatile__(
        "lqc2 $vf2, %1\n"
        "lqc2 $vf3, %2\n"
        "vmove.xyzw $vf1, $vf2\n"
        "vsub.xyz $vf1, $vf1, $vf3\n"
        "vadd.xyz $vf2, $vf2, $vf1\n"
        "sqc2 $vf2, %0\n"
        : "=m"(pts[count - 1]) : "m"(pts[count - 2]), "m"(pts[count - 3]) : "vf1", "vf2", "vf3");
}
