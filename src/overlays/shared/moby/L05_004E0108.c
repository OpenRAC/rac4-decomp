#include "common.h"

/* Returns 1 when the moby's state is 5. */
s32 func_L05_004E0108(u8 *moby) {
    return moby[0x20] == 5;
}
