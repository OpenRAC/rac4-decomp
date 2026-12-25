#include "common.h"

/* Returns 1 when the first word of the moby's pvars is positive. */
s32 func_L41_0043A328(u8 *moby) {
    return *(s32 *)(*(u8 **)(moby + 0xAC)) > 0;
}
