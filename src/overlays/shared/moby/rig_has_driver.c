#include "common.h"
#include "names/levels.h"

/* Returns 1 when the flag byte at pvars +0x1D4 is set. */
s32 rig_has_driver(void *moby) {
    return *(u8*)(*(u32*)((u8*)moby + 0xac) + 0x1d4) != 0;
}
