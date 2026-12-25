#include "common.h"

/* Returns whether the pvar flag at +0xC is set. */
s32 func_L01_00465E98(char *moby) {
    return *(u8 *)(*(char **)(moby + 172) + 12) != 0;
}
