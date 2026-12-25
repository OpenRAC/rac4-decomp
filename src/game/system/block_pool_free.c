#include "common.h"
#include "names/game.h"

typedef struct Pool {
    char pad0[0x14];
    s32 count;
    void *freeList;
} Pool;

/* Returns a block to the pool's free list and lowers its count; does nothing for null. */
void block_pool_free(Pool *pool, void **block) {
    if (block != NULL) {
        *block = pool->freeList;
        pool->freeList = block;
        pool->count = pool->count - 1;
    }
}
