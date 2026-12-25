#include "common.h"
/* Returns 1 when the halfword at +0x76 of the moby's pvars is 0, else 0. */
s32 func_L10_004DCCE8(void *moby) {
    return (*(s16 *)((u8 *)((*(void **)((u8 *)(moby) + 0xAC))) + 0x76)) == 0;
}
