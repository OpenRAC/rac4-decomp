#include "common.h"
#include "vu0.h"

/* Return 1 if the x, y, and z lanes of v are all strictly less than t. */
s32 func_L00_00695380(vu0_q arg0, f32 arg1) {
    return vec_x(arg0) < arg1 && vec_y(arg0) < arg1 && vec_z(arg0) < arg1;
}
