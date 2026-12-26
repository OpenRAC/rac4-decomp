#include "common.h"
#include "names/game.h"

extern s32 block_pool_alloc();

/* Returns `block_pool_alloc`() when arg1 is nonzero and the word at 0xC is not below arg1, else 0. */
s32 block_pool_alloc_sized(void *arg0, u32 arg1) {
    if (*(u32 *)((char *)arg0 + 0xC) < arg1 || arg1 == 0) {
        return 0;
    }
    return block_pool_alloc();
}
