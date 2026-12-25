#include "common.h"
#include "names/levels.h"

/* Stores the block routine of the hash context and returns 0. */
s32 sha1_set_block_callback(u8 *ctx, s32 callback) {
    *(s32 *)(ctx + 0xBC) = callback;
    return 0;
}
