#include "common.h"

/* Returns 1 when the byte at +0x20 (a moby's state) is 2 or more. */
s32 func_L02_004BFF08(u8 *moby) {
    return moby[0x20] >= 2;
}
