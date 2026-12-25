#include "common.h"

/* Returns 1 for surface types 1 and 3, which are treated as burning ground. */
s32 func_L01_004F32A8(s32 surface) {
    if ((surface == 1) || (surface == 3)) {
        return 1;
    }
    return 0;
}
