#include "common.h"

/* Method that stores 0x80, the size of one DES key schedule, and returns 0. */
s32 func_L00_005314D8(s32 *size_out) {
    *size_out = 0x80;
    return 0;
}
