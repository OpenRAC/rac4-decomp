#include "common.h"
#include "names/levels.h"

/* Returns 1 when the object is in state 3. */
s32 pooled_moby_is_active(void *moby) {
    return *(u8*)((u8*)moby + 0x20) == 0x3;
}
