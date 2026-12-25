#include "common.h"

/* Returns whether the moby is in state 3. */
s32 func_L01_003C9CD8(u8 *moby) {
    return moby[0x20] == 3;
}
