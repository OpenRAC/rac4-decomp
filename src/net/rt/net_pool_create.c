/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct NetBlockPool {
    s32 f0;
    u32 size;
    u32 block_size;
    u32 block_count;
    u8 *blocks;
    u8 *block_map;
} NetBlockPool;

extern void libc_memset(void *, s32, s32);
extern s32 dme_heap_alloc(u8 **, u64);

/* Allocates a block pool of size bytes cut into blocks of elem bytes with one map byte per
   block. Returns 0, 2 for bad arguments or an allocation error. */
s32 net_pool_create(NetBlockPool *pool, u32 size, u32 block_size) {
    s32 error;

    if (pool == NULL) {
        return 2;
    }
    if (size & 3) {
        return 2;
    }
    if (block_size & 3) {
        return 2;
    }
    if (block_size >= size) {
        return 2;
    }
    libc_memset(pool, 0, 0x18);
    error = dme_heap_alloc(&pool->blocks, size);
    if (error != 0) {
        return error;
    }
    pool->size = size;
    pool->block_size = block_size;
    pool->f0 = 0;
    pool->block_count = size / block_size;
    if (size % block_size < pool->block_count) {
        pool->block_count = pool->block_count - (pool->block_count - size % block_size) / block_size;
    }
    pool->block_map = pool->blocks + pool->block_count * pool->block_size;
    libc_memset(pool->block_map, 0, pool->block_count);
    return 0;
}
