#include "common.h"

/* Returns 1 when the moby's state is 7, the state a path mover enters at the end of its path. */
s32 func_L06_004C7210(u8 *moby) {
    return moby[0x20] == 7;
}
