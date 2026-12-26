#include "common.h"
#include "names/levels.h"

/* Returns whether the moby is in state 2. */
s32 hazard_emitter_is_open(void *moby) {
    return *(u8*)((u8*)moby + 0x20) == 0x2;
}
