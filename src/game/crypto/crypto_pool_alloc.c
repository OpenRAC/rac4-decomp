/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

s32 lib_malloc(s32 value);
s32 pool_track_or_free(s32, s32 *, s32);
/* Allocates size bytes, stores the address in *block_out and tracks it in the pool `pool`. Returns 0 or 0x206
   when out of memory, or the tracking error. */
s32 crypto_pool_alloc(s32 pool, s32 *block_out, s32 size) {
    s32 block = lib_malloc(size);
    *block_out = block;
    if (block == 0) {
        return 0x206;
    }
    return pool_track_or_free(pool, block_out, size);
}
