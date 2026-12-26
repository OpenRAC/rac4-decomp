#include "common.h"
#include "names/levels.h"

/* Returns whether the moby is in state 1. */
s32 timed_turner_is_turning(void *moby) {
    return *(u8*)((u8*)moby + 0x20) == 0x1;
}
