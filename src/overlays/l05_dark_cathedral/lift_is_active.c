#include "common.h"
#include "names/levels.h"

/* Returns 1 when the flag byte at +0xBD of the moby's private data is nonzero. */
s32 lift_is_active(void *moby) {
    return *(u8*)(*(u32*)((u8*)moby + 0xAC) + 189) != 0;
}
