/* cflags: -mvu0-use-vf0-vf3 */
/* SIZE ours 116 / disc 124. The probe's VU0 block changes constant, stack, and call argument scheduling.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L05_00569978 nonmatching/shared/func_L05_00569978.c --diff
 */
#include "vu0.h"

extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);
extern const f32 D_0023F2A0[];

f32 func_L05_00569978(vu0_q position)
{
    union {
        vu0_q vector;
        f32 lane[4];
    } top, bottom;
    vu0_q upper, lower, margin;

    __asm__(
        "qmtc2 %5, %3\n\t"
        "vmove.xyzw %2, %3\n\t"
        "qmtc2 %6, %4\n\t"
        "vaddx.z %2, %2, %4x\n\t"
        "sqc2 %3, %0\n\t"
        "sqc2 %3, %1\n\t"
        "qmtc2 %7, %4\n\t"
        "vsubx.z %3, %3, %4x\n\t"
        "sqc2 %2, %0\n\t"
        "sqc2 %3, %1"
        : "=m"(top.vector), "=m"(bottom.vector), "=&j"(upper), "=&j"(lower), "=&j"(margin)
        : "r"(position), "r"(0x4280051F), "r"(0x3F000000));
    if (func_00441088(&top.vector, &bottom.vector, 0x1002, NULL, 0) != 0) {
        return D_0023F2A0[2];
    }
    return top.lane[2];
}
