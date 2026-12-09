/*
 * SIZE ours 96 / disc 104. The float bit transfer and base adjustment use fewer instructions, and restores come after the VU block.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L01_0059F1A8 nonmatching/shared/func_L01_0059F1A8.c --diff
 */
#include "vu0.h"

extern vu0_q func_0047AA40(f32);

/* Apply the object's orientation to the vector produced for this angle. */
vu0_q func_L01_0059F1A8(u8 *object, f32 angle)
{
    union {
        f32 scalar;
        u32 bits;
    } scale;
    vu0_q direction = func_0047AA40(angle);
    vu0_q result;
    const vu0_q *axes = (const vu0_q *)(object + 0xC0);

    scale.scalar = angle;
    __asm__(
        "qmtc2 %1, $vf3\n\t"
        "lqc2 $vf2, %3\n\t"
        "qmtc2 %2, $vf1\n\t"
        "vaddx.z $vf3, $vf0, $vf1x\n\t"
        "lqc2 $vf1, %4\n\t"
        "vmulax.xyzw ACC, $vf2, $vf3x\n\t"
        "vmadday.xyzw ACC, $vf1, $vf3y\n\t"
        "lqc2 $vf2, %5\n\t"
        "vmaddaz.xyzw ACC, $vf2, $vf3z\n\t"
        "vmaddw.xyzw $vf1, $vf0, $vf3w\n\t"
        "qmfc2 %0, $vf1"
        : "=r"(result)
        : "r"(direction), "r"(scale.bits), "m"(axes[0]), "m"(axes[1]), "m"(axes[2])
        : "vf1", "vf2", "vf3");
    return result;
}
