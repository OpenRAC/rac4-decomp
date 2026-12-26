#include "common.h"
#include "names/levels.h"

typedef struct BlockPool {
    u32 unk0;
    u32 itemSize;
    u32 stride;
    u32 linkOffset;
    u8 *data;
    u32 total;
    u32 count;
    u8 *free;
} BlockPool;

u32 mp_block_pool_align(u32 arg0, u32 arg1);

/* Builds a fixed-size block pool in the given memory: a header, then every whole block linked
   into a free list. Returns the pool. */
BlockPool *mp_block_pool_initialize(BlockPool *pool, u32 size, u32 itemSize, u32 align) {
    u32 off;
    u32 remaining;
    u8 *cur;
    u8 *prev;

    pool->itemSize = itemSize;
    pool->linkOffset = mp_block_pool_align(itemSize, 4);
    pool->stride = mp_block_pool_align(pool->linkOffset + 4, align);
    pool->count = 0;
    off = mp_block_pool_align((u32)(pool + 1), align) - (u32)pool;
    pool->data = (u8 *)pool + off;
    remaining = size - off;
    cur = pool->data;
    prev = NULL;
    while (remaining >= pool->stride) {
        u8 *next = cur + pool->stride;
        *(u8 **)(cur + pool->linkOffset) = next;
        prev = cur;
        cur = next;
        remaining -= pool->stride;
        pool->count++;
    }
    pool->total = pool->count;
    if (prev != NULL) {
        *(u8 **)(prev + pool->linkOffset) = NULL;
    }
    pool->free = pool->data;
    return pool;
}
