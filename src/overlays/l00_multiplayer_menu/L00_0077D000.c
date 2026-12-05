#include "common.h"

typedef struct Pool {
    u32 unk0;
    u32 itemSize;
    u32 stride;
    u32 linkOffset;
    u8 *data;
    u32 total;
    u32 count;
    u8 *free;
} Pool;

u32 func_L00_0077CFE0(u32 arg0, u32 arg1);

Pool *func_L00_0077D000(Pool *pool, u32 size, u32 itemSize, u32 align) {
    u32 off;
    u32 remaining;
    u8 *cur;
    u8 *prev;

    pool->itemSize = itemSize;
    pool->linkOffset = func_L00_0077CFE0(itemSize, 4);
    pool->stride = func_L00_0077CFE0(pool->linkOffset + 4, align);
    pool->count = 0;
    off = func_L00_0077CFE0((u32)(pool + 1), align) - (u32)pool;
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
