#include "common.h"
#include "names/levels.h"

/* Returns 1 when the object is in state 2. */
s32 sign_marker_is_enabled(void *moby) {
    return *(u8*)((u8*)moby + 0x20) == 0x2;
}
