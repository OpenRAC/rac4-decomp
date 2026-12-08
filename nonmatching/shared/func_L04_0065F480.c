/* cflags: -mvu0-use-vf0-vf3 */
/* SIZE ours 128 / disc 136. The vertical probe groups VU0 operations; retail interleaves them with stack and argument setup and loads the margin twice.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L04_0065F480 nonmatching/shared/func_L04_0065F480.c --diff
 */
#include "vu0.h"

extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);
extern const vu0_q D_0023EE60[];

void func_L04_0065F480(void *object, vu0_q *position)
{
    vu0_q top;
    vu0_q bottom;
    vu0_q upper, lower, margin;

    __asm__(
        "qmtc2 %6, %4\n\t"
        "lqc2 %3, %5\n\t"
        "vmove.xyzw %2, %3\n\t"
        "vaddx.z %2, %2, %4x\n\t"
        "sqc2 %3, %0\n\t"
        "sqc2 %3, %1\n\t"
        "vsubx.z %3, %3, %4x\n\t"
        "sqc2 %2, %0\n\t"
        "sqc2 %3, %1"
        : "=m"(top), "=m"(bottom), "=&j"(upper), "=&j"(lower), "=&j"(margin)
        : "m"(*position), "r"(0x41200000));
    if (func_00441088(&top, &bottom, 4, object, 0) != 0) {
        *position = D_0023EE60[0];
    } else {
        *position = bottom;
    }
}
