/* cflags: -mvu0-use-vf0-vf11 */
/* BYTES 124/196 (40 words differ).
 * The reordered VU0 operations reach the 196-byte extent. Coefficient
 * transfer scheduling and VU0 register allocation remain different.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_L05_00491340 nonmatching/shared/func_L05_00491340.c --diff
 */
#include "vu0.h"

vu0_q func_L05_00491340(vu0_q p0, vu0_q p1, vu0_q p2, vu0_q p3, f32 t)
{
    union {
        f32 value;
        s32 bits;
    } factor;
    vu0_q a, b, c, d;
    vu0_q linear, cubic, quadratic, term1, term2, term3;
    vu0_q two, three, four, five, half, parameter;
    s64 tbits;

    factor.value = t;
    tbits = factor.bits;
    __asm__("qmtc2 %1, %0" : "=j"(three) : "r"(0x40400000));
    __asm__("qmtc2 %1, %0" : "=j"(a) : "r"(p0));
    __asm__("qmtc2 %1, %0" : "=j"(b) : "r"(p1));
    linear = a;
    __asm__("vsub.xyz %0, $vf0, %0" : "+j"(linear));
    term1 = b;
    __asm__("qmtc2 %1, %0" : "=j"(two) : "r"(0x40000000));
    __asm__("vmulx.xyz %0, %0, %1x" : "+j"(term1) : "j"(three));
    cubic = linear;
    __asm__("qmtc2 %1, %0" : "=j"(five) : "r"(0x40A00000));
    __asm__("vadd.xyz %0, %0, %1" : "+j"(cubic) : "j"(term1));
    __asm__("qmtc2 %1, %0" : "=j"(c) : "r"(p2));
    quadratic = a;
    __asm__("vmulx.xyz %0, %0, %1x" : "+j"(quadratic) : "j"(two));
    term1 = b;
    __asm__("qmtc2 %1, %0" : "=j"(four) : "r"(0x40800000));
    __asm__("vmulx.xyz %0, %0, %1x" : "+j"(term1) : "j"(five));
    term2 = c;
    __asm__("vmulx.xyz %0, %0, %1x" : "+j"(term2) : "j"(three));
    term3 = c;
    __asm__("qmtc2 %1, %0" : "=j"(d) : "r"(p3));
    __asm__("vmulx.xyz %0, %0, %1x" : "+j"(term3) : "j"(four));
    __asm__("vsub.xyz %0, %0, %1" : "+j"(cubic) : "j"(term2));
    __asm__("vsub.xyz %0, %0, %1" : "+j"(quadratic) : "j"(term1));
    __asm__("qmtc2 %1, %0" : "=j"(parameter) : "r"(tbits));
    __asm__("vadd.xyz %0, %0, %1" : "+j"(quadratic) : "j"(term3));
    __asm__("vadd.xyz %0, %0, %1" : "+j"(cubic) : "j"(d));
    __asm__("vmulx.xyz %0, %0, %1x" : "+j"(cubic) : "j"(parameter));
    __asm__("vsub.xyz %0, %0, %1" : "+j"(quadratic) : "j"(d));
    __asm__("vmulx.xyz %0, %0, %1x" : "+j"(cubic) : "j"(parameter));
    __asm__("vmulx.xyz %0, %0, %1x" : "+j"(quadratic) : "j"(parameter));
    __asm__("vmulx.xyz %0, %0, %1x" : "+j"(cubic) : "j"(parameter));
    __asm__("vmulx.xyz %0, %0, %1x" : "+j"(quadratic) : "j"(parameter));
    __asm__("vadd.xyz %0, %0, %1" : "+j"(linear) : "j"(c));
    __asm__("vadd.xyz %0, %0, %1" : "+j"(cubic) : "j"(quadratic));
    __asm__("vmulx.xyz %0, %0, %1x" : "+j"(linear) : "j"(parameter));
    __asm__("vmulx.xyz %0, %0, %1x" : "+j"(b) : "j"(two));
    __asm__("vadd.xyz %0, %0, %1" : "+j"(cubic) : "j"(linear));
    __asm__("qmtc2 %1, %0" : "=j"(half) : "r"(0x3F000000));
    __asm__("vadd.xyz %0, %0, %1" : "+j"(cubic) : "j"(b));
    __asm__("vmulx.xyz %0, %0, %1x" : "+j"(cubic) : "j"(half));
    return cubic;
}
