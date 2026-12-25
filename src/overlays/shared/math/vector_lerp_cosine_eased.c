/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern f32 math_cos(f32);

/* Eases from a to b by t on a cosine curve (xyz; w is a's). Returns a for t 0 and b for t 1. */
vu0_q vector_lerp_cosine_eased(vu0_q a, vu0_q b, f32 t)
{
    vu0_q delta;
    vu0_q scale;
    vu0_q result;
    f32 k;

    if (t == 0.0f) {
        return a;
    }
    if (t == 1.0f) {
        return b;
    }
    __asm__("vsub.xyz %0, %1, %2" : "=j"(delta) : "0"(b), "j"(a));
    k = (1.0f - math_cos(t * 3.1415927f)) * 0.5f;
    /* qmtc2 takes a 64-bit GPR: widen the bits of k to 64 bits. */
    __asm__("qmtc2.ni %2, %1\n\tvmulx.xyz %0, %0, %1x"
            : "+j"(delta), "=&j"(scale)
            : "r"((s64)*(s32 *)&k));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(result) : "0"(a), "j"(delta));
    return result;
}
