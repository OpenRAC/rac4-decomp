#include "common.h"
#include "names/levels.h"

/* Returns whether the moby's dormant word (pvars +0xF0) is set. */
s32 falling_explosive_is_dormant(void *moby) {
    return *(u32*)(*(u32*)((u8*)moby + 0xac) + 0xf0) != 0;
}
