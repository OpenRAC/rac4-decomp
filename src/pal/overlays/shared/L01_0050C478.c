/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"

/* Returns 1 when the moby is in mode 5 and state 0x1A. */
s64 func_L01_0050C478(void *arg0) {
    s64 result = 0;

    if (*((u8 *)arg0 + 0x69) == 5) {
        s32 equal = *((u8 *)arg0 + 0x20) == 26;
        result = equal;
    }

    return result;
}
