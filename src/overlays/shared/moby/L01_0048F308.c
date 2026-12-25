#include "common.h"

/* Returns 1 when the flag byte at pvars +0x1D5 is set. */
s32 func_L01_0048F308(char *moby) {
    return *(u8 *)(*(char **)(moby + 172) + 469) != 0;
}
