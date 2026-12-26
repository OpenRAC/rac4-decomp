/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

s32 crypto_pool_alloc(s32, s32 *, s32);
extern void mem_copy_checked(s32 a0, s32 a1, s32 a2);
/* Allocates a3 bytes from the pool and copies a3 bytes from a2 into them. Returns 0 or the
   allocation error. */
s32 pool_alloc_copy(s32 pool, s32 *block_out, s32 source, s32 size) {
    s32 result = crypto_pool_alloc(pool, block_out, size);
    if (result != 0) {
        return result;
    }
    mem_copy_checked(*block_out, source, size);
    return 0;
}
