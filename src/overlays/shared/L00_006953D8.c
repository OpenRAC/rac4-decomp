#include "common.h"
#include "vu0.h"

/* Return 1 if any of the x, y, or z lanes of arg0 is strictly less than arg1. */
s32 func_L00_006953D8(vu0_q arg0, f32 arg1) {
    return vec_x(arg0) < arg1 || vec_y(arg0) < arg1 || vec_z(arg0) < arg1;
}
