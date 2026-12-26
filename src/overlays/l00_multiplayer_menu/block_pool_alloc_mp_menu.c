/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    u8 *base;
    u32 size;
    s32 block_size;
    u32 used;
    s32 count;
    void **free_list;
} BlockPool;

/* Takes a block from the pool's free list, or cuts a new one from its memory; 0 when it is full. */
void *block_pool_alloc_mp_menu(BlockPool *pool) {
    void **block = pool->free_list;
    u32 off, end;

    if (block != 0) {
        pool->free_list = *block;
        pool->count++;
        return block;
    }
    off = pool->used;
    end = off + pool->block_size;
    if (pool->size >= end) {
        u8 *base = pool->base;
        pool->used = end;
        pool->count++;
        return base + off;
    }
    return 0;
}
