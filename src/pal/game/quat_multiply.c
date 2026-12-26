#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

// Quaternion product: out = a * b (x, y, z vector part, w scalar part).
void quat_multiply(vu0_q *out, vu0_q *a, vu0_q *b)
{
    __asm__ __volatile__(
        "lqc2 $vf15, 0(%1)\n"
        "lqc2 $vf16, 0(%2)\n"
        "vmul.xyzw $vf17, $vf15, $vf16\n"
        "vopmula.xyz ACC, $vf15, $vf16\n"
        "vmaddaw.xyz ACC, $vf15, $vf16w\n"
        "vmaddaw.xyz ACC, $vf16, $vf15w\n"
        "vopmsub.xyz $vf22, $vf16, $vf15\n"
        "vsubax.w ACC, $vf17, $vf17x\n"
        "vmsubay.w ACC, $vf0, $vf17y\n"
        "vmsubz.w $vf22, $vf0, $vf17z\n"
        "sqc2 $vf22, 0(%0)\n"
        : : "r"(out), "r"(a), "r"(b) : "memory", "vf15", "vf16", "vf17", "vf22");
}
