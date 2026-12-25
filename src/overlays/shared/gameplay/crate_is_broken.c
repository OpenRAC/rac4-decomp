#include "common.h"
#include "names/levels.h"

/* Returns whether the crate's broken flag in its variables is set. */
s32 crate_is_broken(void *crate) {
    return *(u32*)(*(u32*)((u8*)crate + 0xac) + 0x224) != 0;
}
