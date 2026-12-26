#include "common.h"
#include "names/levels.h"

/* Returns whether the byte at offset 0x2DF of the moby's private data is set. */
s32 node_is_hidden(void *moby) {
    return *(u8*)(*(u32*)((u8*)moby + 0xac) + 0x2df) != 0;
}
