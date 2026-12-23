/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct {
    s32 f0;
    u8 *base;
    u32 size;
    s32 elem;
    u32 used;
    s32 count;
    void **free;
} Pool;

/* Takes a block from the pool's free list, or cuts a new one from its memory; 0 when it is full. */
void *func_L00_006A8FC0(Pool *pool) {
    void **block = pool->free;
    u32 off, end;

    if (block != 0) {
        pool->free = *block;
        pool->count++;
        return block;
    }
    off = pool->used;
    end = off + pool->elem;
    if (pool->size >= end) {
        u8 *base = pool->base;
        pool->used = end;
        pool->count++;
        return base + off;
    }
    return 0;
}
