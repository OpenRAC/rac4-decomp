/* cflags: -mno-split-addresses */
#include "common.h"

s32 *func_L01_00584068(s32);

/* Returns the first of 64 entries whose value, read through func_L01_00584068, equals the
   argument, or -1. */
s32 func_L01_003CC3C0(s32 value) {
    s32 i;

    i = 0;
loop_1:
    if (*func_L01_00584068(i) != value) {
        i += 1;
        if (i >= 0x40) {
            return -1;
        }
        goto loop_1;
    }
    return i;
}
