/* cflags: @divpad */
#include "common.h"
/* Reference: OpenRAC/rac3-decomp src/levels/shared/L01_0044ABD0.c, func_0044AE78. */
#include "vu0.h"
#include "names/game.h"

/* Wraps an angle in radians into the range from -pi to pi. */
f32 angle_wrap(f32 angle) {
    f32 fraction;

    angle += 3.14159274f;
    angle /= 6.28318548f;
    fraction = angle - trunc_float_asm(angle);
    angle = fraction * 6.28318548f;
    return angle - 3.14159274f;
}
