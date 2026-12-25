#include "common.h"
#include "vu0.h"

/* Return 1 if any of the x, y, or z lanes of arg0 is strictly greater than arg1. */
s32 func_L00_00695490(vu0_q arg0, f32 arg1) {
    return arg1 < vec_x(arg0) || arg1 < vec_y(arg0) || arg1 < vec_z(arg0);
}
