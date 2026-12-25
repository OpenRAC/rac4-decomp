#include "common.h"
/* Returns true when the course timer has reached zero. */
s32 func_L02_004CC300(void *moby) {
    return (*(s16 *)((u8 *)((*(void **)((u8 *)(moby) + 0xAC))) + 0x84)) == 0;
}
