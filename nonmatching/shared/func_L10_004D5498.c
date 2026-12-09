/* cflags: -mvu0-use-vf0-vf3 */
/* SIZE ours 196 / disc 212. The heading setup groups the VU0 square root and leaves out retail's scratch stores and interleaving.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L10_004D5498 nonmatching/shared/func_L10_004D5498.c --diff
 */
#include "vu0.h"

extern f32 func_004539F0(f32, f32);
extern f32 func_00453B58(f32, f32);

void func_L10_004D5498(u8 *object, u8 *p, vu0_q direction)
{
    vu0_q squares;
    vu0_q horizontal;
    vu0_q vector;
    f32 elevation;
    f32 azimuth;

    p[0x450] = 60;
    p[0x451] = (p[0x451] + 1) & 1;
    p[0x452 + p[0x451]] = 60;

    __asm__(
        "qmtc2 %3, %2\n\t"
        "vmul.xyzw %0, %2, %2\n\t"
        "vaddy.x %0, %0, %0y\n\t"
        "vsqrt Q, %0x\n\t"
        "vwaitq\n\t"
        "vaddq.x %1, $vf0, Q"
        : "=&j"(squares), "=&j"(horizontal), "=&j"(vector) : "r"(direction));
    elevation = func_004539F0(vec_x(horizontal), vec_z(direction));
    *(f32 *)(p + 0x454 + p[0x451] * 4) = elevation;
    azimuth = func_004539F0(vec_x(direction), vec_y(direction));
    *(f32 *)(p + 0x45C + p[0x451] * 4) =
        func_00453B58(*(f32 *)(object + 0xF8), azimuth);
}
