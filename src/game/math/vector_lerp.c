/* cflags: -mvu0-use-vf0-vf3 -fno-schedule-insns */
#include "vu0.h"
#include "names/game.h"

/* Interpolate XYZ as a + (b - a) * t. */
vu0_q vector_lerp(vu0_q a, vu0_q b, f32 t)
{
    vu0_q delta, factor;

    /* Transfer b and the scale at their first use. VADD keeps a.w. */
    __asm__("qmtc2 %2, %0\n\t"
            "vsub.xyz %0, %0, %3\n\t"
            "qmtc2 %4, %1\n\t"
            "vmulx.xyz %0, %0, %1x"
            : "=&j"(delta), "=&j"(factor)
            : "r"(b), "j"(a), "r"((s64)vu0_bits(t)));
    return vu0_add_xyz(a, delta);
}
