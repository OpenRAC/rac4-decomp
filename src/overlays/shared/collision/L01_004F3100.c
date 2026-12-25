#include "common.h"

/* Returns 1 for surface types 0xB and 0xD, over which a walker treats the ground as 16 units
   lower. */
s32 func_L01_004F3100(s32 surface) {
    if ((surface == 0xB) || (surface == 0xD)) {
        return 1;
    }
    return 0;
}
