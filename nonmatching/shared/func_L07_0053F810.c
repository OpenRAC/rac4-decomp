/* cflags: -mvu0-use-vf0-vf3 */
/* BYTES 46/164 (13 words differ). The interpolation uses different VU0 registers and saves registers later.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L07_0053F810 nonmatching/shared/func_L07_0053F810.c --diff
 */
#include "vu0.h"

extern f32 func_L01_00594A10(f32, f32, f32);

void func_L07_0053F810(vu0_q *position, f32 *rotation, const vu0_q *start,
                     const f32 *start_rotation, const vu0_q *end,
                     const f32 *end_rotation, f32 t)
{
    union {
        f32 value;
        s32 bits;
    } factor;
    vu0_q base = *start;
    vu0_q delta = *end;
    vu0_q scalar;

    factor.value = t;
    __asm__("vsub.xyz %0, %0, %1" : "+j"(delta) : "j"(base));
    __asm__("qmtc2 %1, %0" : "=j"(scalar) : "r"((s64)factor.bits));
    __asm__("vmulx.xyz %0, %0, %1x" : "+j"(delta) : "j"(scalar));
    __asm__("vadd.xyz %0, %0, %1" : "+j"(base) : "j"(delta));
    *position = base;

    rotation[2] = func_L01_00594A10(start_rotation[2], end_rotation[2], t);
    rotation[1] = func_L01_00594A10(start_rotation[1], end_rotation[1], t);
    rotation[0] = func_L01_00594A10(start_rotation[0], end_rotation[0], t);
}
