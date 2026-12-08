/* cflags: -mvu0-use-vf0-vf2 */
/* SIZE ours 208 / disc 216. Rotated corner calculations differ in the interleaving of floating-point arithmetic and VU0 stores.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L05_004D66C0 nonmatching/shared/func_L05_004D66C0.c --diff
 */
#include "vu0.h"

extern const f32 D_L05_003ADE78[][2];
extern f32 func_00453928(f32);
extern f32 func_00453940(f32);

void func_L05_004D66C0(const u8 *source, vu0_q *vertices, f32 scale, f32 angle)
{
    f32 cosine = func_00453928(angle);
    f32 sine = func_00453940(angle);
    const f32 (*corners)[2] = D_L05_003ADE78;
    s32 remaining = 3;

    do {
        union {
            f32 value;
            s32 bits;
        } x, y;
        f32 first = (*corners)[0];
        f32 second = (*corners++)[1];
        vu0_q point;
        vu0_q scalar;

        x.value = (first * cosine - second * sine) * scale;
        y.value = (second * cosine + first * sine) * scale;
        __asm__(
            "lqc2 %0, %3\n\t"
            "sqc2 %0, %2\n\t"
            "qmtc2 %4, %1\n\t"
            "vaddx.x %0, %0, %1x\n\t"
            "sqc2 %0, %2\n\t"
            "qmtc2 %5, %1\n\t"
            "vaddx.y %0, %0, %1x\n\t"
            "sqc2 %0, %2"
            : "=&j"(point), "=&j"(scalar), "=m"(*vertices)
            : "m"(*(const vu0_q *)(source + 0x20)), "r"(x.bits), "r"(y.bits));
        vertices++;
    } while (--remaining >= 0);
}
