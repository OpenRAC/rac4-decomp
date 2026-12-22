/* cflags: @divpad */
#include "common.h"
/* Reference: OpenRAC/rac3-decomp src/levels/shared/L01_0044ABD0.c, func_0044AE78. */
#include "vu0.h"

f32 func_00477680(f32 value) {
    f32 fraction;

    value += 3.14159274f;
    value /= 6.28318548f;
    fraction = value - trunc_float_asm(value);
    value = fraction * 6.28318548f;
    return value - 3.14159274f;
}
