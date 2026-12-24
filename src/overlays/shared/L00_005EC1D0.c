#include "common.h"
#include "vu0.h"

extern f32 func_00472630(f32, f32);

/* A vector whose x, y and z are random values from low to high. */
vu0_q func_L00_005EC1D0(f32 low, f32 high) {
    f32 x = func_00472630(low, high);
    f32 y = func_00472630(low, high);
    f32 z = func_00472630(low, high);
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}
