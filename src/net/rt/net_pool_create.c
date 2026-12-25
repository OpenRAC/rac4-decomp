/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Pool {
    s32 f0;
    u32 f4;
    u32 f8;
    u32 fC;
    u8 *f10;
    u8 *f14;
} Pool;

extern void libc_memset(void *, s32, s32);
extern s32 dme_heap_alloc(u8 **, u64);

/* Allocates a block pool of size bytes cut into blocks of elem bytes with one map byte per
   block. Returns 0, 2 for bad arguments or an allocation error. */
s32 net_pool_create(Pool *pool, u32 size, u32 block_size) {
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
    error = dme_heap_alloc(&pool->f10, size);
    if (error != 0) {
        return error;
    }
    pool->f4 = size;
    pool->f8 = block_size;
    pool->f0 = 0;
    pool->fC = size / block_size;
    if (size % block_size < pool->fC) {
        pool->fC = pool->fC - (pool->fC - size % block_size) / block_size;
    }
    pool->f14 = pool->f10 + pool->fC * pool->f8;
    libc_memset(pool->f14, 0, pool->fC);
    return 0;
}
