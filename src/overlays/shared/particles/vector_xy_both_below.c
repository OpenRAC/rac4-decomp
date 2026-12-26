#include "common.h"
#include "vu0.h"
#include "names/levels.h"

/* Return 1 if both the x and y lanes of arg0 are strictly less than arg1. */
s32 vector_xy_both_below(vu0_q arg0, f32 arg1) {
    return vec_x(arg0) < arg1 && vec_y(arg0) < arg1;
}
