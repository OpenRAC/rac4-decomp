#include "common.h"

/* Returns 1 when the moby is in mode 8 and state 27. */
s64 func_L01_0046AB88(void *moby) {
    s64 result;
    int matches;

    result = 0;
    if (*(u8 *)((u8 *)moby + 0x69) == 8) {
        matches = *(u8 *)((u8 *)moby + 0x20) == 0x1B;
        result = matches;
    }
    return result;
}
