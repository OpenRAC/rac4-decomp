#include "common.h"

/* Returns whether the moby's state is 2 or higher. */
s32 func_L01_003C9D20(u8 *moby) {
    return moby[0x20] >= 2;
}
