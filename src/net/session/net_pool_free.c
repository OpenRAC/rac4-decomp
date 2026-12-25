/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { char _p0[8]; u32 unit; char _pC[4]; u32 base; u8 *map; } NetPool;
/* Frees the pool allocation that starts at addr by clearing its map bytes; ignores addresses not
   on a block boundary. */
void net_pool_free(NetPool *pool, u32 address) {
    u32 offset;
    u32 index;
    u32 blocks;
    u32 i;
    if (pool == 0) {
        return;
    }
    if (address == 0) {
        return;
    }
    offset = address - pool->base;
    if (offset % pool->unit != 0) {
        return;
    }
    index = offset / pool->unit;
    blocks = pool->map[index] & 0x7F;
    for (i = 0; i < blocks; i++) {
        pool->map[index + i] = 0;
    }
}
