#include "common.h"
#include "vu0.h"

extern f32 func_004725D8(f32, f32);

/* A vector of three random numbers between low and range. */
vu0_q func_00477B90(f32 range) {
    f32 low = -range;
    f32 x = func_004725D8(low, range);
    f32 y = func_004725D8(low, range);
    f32 z = func_004725D8(low, range);

    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}
