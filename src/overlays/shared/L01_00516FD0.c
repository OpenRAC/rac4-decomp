#include "common.h"

/* Returns whether the moby's state is other than 4. */
s32 func_L01_00516FD0(u8 *moby) {
    return moby[0x20] != 4;
}
