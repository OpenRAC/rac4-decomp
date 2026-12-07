#include "common.h"
#include "vu0.h"

/* Return 1 if either the x or y lane of arg0 is strictly greater than arg1. */
s32 func_L01_00651F40(vu0_q arg0, f32 arg1) {
    return arg1 < vec_x(arg0) || arg1 < vec_y(arg0);
}
