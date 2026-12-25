#include "common.h"

/* Returns 0 for surface types 0, 1, 3, 5, 6, 8 and 11 to 13, on which a walker does not set a
   foot, and 1 for the rest. */
s32 func_L01_004F3220(s32 surface) {
    switch (surface) {
    case 0:
    case 1:
    case 3:
    case 5:
    case 6:
    case 8:
    case 11:
    case 12:
    case 13:
        return 0;
    default:
        return 1;
    }
}
