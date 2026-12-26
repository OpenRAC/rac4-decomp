#include "common.h"
#include "names/levels.h"

/* Returns 1 when the flag byte at pvars +0x1D5 is set. */
s32 rig_is_released(char *moby) {
    return *(u8 *)(*(char **)(moby + 172) + 469) != 0;
}
